#include "global.h"
#include "fragment19.h"
#include "3280.h"
#include "39C70.h"
#include "3A00.h"
#include "3FBE0.h"
#include "4420.h"
#include "44E70.h"
#include "47580.h"
#include "4CC20.h"
#include "4EE50.h"
#include "4F800.h"
#include "517E0.h"
#include "71E10.h"
#include "8470.h"
#include "BF50.h"
#include "audio_cue_dispatch.h"
#include "dp_intro.h"
#include "fragments/battle_setup_ui_support/fragment18.h"
#include "controller.h"

extern u8 D_1000000;


// Start of this file's .data (0x82305A70); CupSelect_StepBgWipeGrid's and CupSelect_UpdateCupLabelSlide's
// statics follow, then sInfoWindowOpenFrames..sHeaderBarColorSecondary.
s8 *sCupSelectParams = NULL;
CupSelectCupEntry sCupEntries[4] = {
    { 0, 1, 8, 0, 8, 0, 0, 640, { -1, 1, 3, -1 }, 24, 28, { -32768, 16384, -16384, 0 } },
    { 1, 4, 9, 2, 9, 0, 2, 640, { 0, 2, 3, -1 }, 16, 8, { 28672, 12288, -20480, -4096 } },
    { 3, 1, 11, 3, 10, 0, 3, 640, { 1, -1, 3, -1 }, 36, 12, { -24576, 24576, -8192, 8192 } },
    { 2, 4, 10, 1, 11, 1, 1, -640, { -1, -1, -1, 1 }, 20, 8, { -28672, 20480, -12288, 4096 } },
};
u8 sCupLabelBars[] = {
    0x00, 0x01, 0x8C, 0x00, 0xDC, 0x00, // Little Cup bar 1, flip=1, #8C00DC
    0x00, 0x01, 0xAA, 0x1E, 0xFA, 0x00, // Little Cup bar 2, flip=1, #AA1EFA
    0x00, 0x01, 0x78, 0x00, 0xF0, 0x00, // Poke Cup bar 1, flip=1, #7800F0
    0x00, 0x01, 0x96, 0x1E, 0xFF, 0x00, // Poke Cup bar 2, flip=1, #961EFF
    0x00, 0x01, 0x64, 0x00, 0xFF, 0x00, // Prime Cup bar 1, flip=1, #6400FF
    0x00, 0x01, 0x82, 0x1E, 0xFF, 0x00, // Prime Cup bar 2, flip=1, #821EFF
    0x00, 0x00, 0xA0, 0x00, 0xD2, 0x00, // Challenge Cup bar 1, flip=0, #A000D2
    0x00, 0x00, 0xBE, 0x1E, 0xF0, 0x00, // Unused Challenge Cup bar 2, flip=0, #BE1EF0
};
u32 sCupSelectGeoLayout[] = {
    0x0C000000, 0x05000000, 0x0B00002D, 0x00000000, 0x028001E0, 0x00000000, 0xFDBD0000, 0x00000243,
    0x05000000, 0x0D000000, 0x05000000, 0x0F000000, 0x05000000, 0x0A000000, (u32)D_80126420, 0x06000000,
    0x06000000, 0x06000000, 0x06000000, (u32)&D_1000000,
};

// Wipe setup words at 0x82305E68, written by CupSelect_InitScreen. It is the first object of this
// file's .bss (pinned in datamig_bss.ld) so the transition header lands at 0x82305EB0. The
// function reaches it through a pointer local: as1 then shares the `lui $at` of the
// unk_04/unk_06 stores and IDO reloads unk_38 for every call, as retail does. The other
// functions still use the sCursorCup/sCursorDivision/sUiLayoutScript symbols for the same words.
static CupSelectSetup sCupSelectSetup;
// The fallback color word precedes the transition state and its next halfword.
// CupSelect_CupNameTextNodeCallback and CupSelect_CupLevelTextNodeCallback copy this color into their node channels.
static CupSelectCupLabelSlideHeader sCupLabelSlideHeader;
static CupSelectCupLabelSlideTracks sCupLabelSlideTracks;
// Loader-cleared halfwords and float between the transition rows and sBgWipeHeader.
// They are defined here only so that IDO lays this object's .bss out in address order
// (see datamig_bss.ld). Other code still names them sInfoWindowState and sInfoWindowScale.
static s16 sInfoWindowPad;
static s16 sInfoWindowStateSlot;
static s16 sInfoWindowTimerSlot;
static f32 sInfoWindowScaleSlot;

// The fragment loader clears these adjacent-halfword state records.
//@src/2CA0.c

static CupSelectBgWipeHeader sBgWipeHeader;

// Starts the background wipe; arg0 != 0 runs it in reverse (cells fade out).
/* Initializes the 15x20 tile background wipe; arg0 != 0 runs it in reverse (fading out cup wallpaper). */
void CupSelect_StartBgWipe(s32 arg0) {
    s16 *base;
    f32 value;
    s32 i;
    CupSelectBgWipeCell *entries;

    base = sCupSelectStateWords;
    base[0x80 / 2] = arg0;
    base[0x7C / 2] = 1;
    base[0x7E / 2] = -1;
    if (base[0x80 / 2] == 0) {
        value = 0.0f;
    } else {
        value = 1.0f;
    }
    entries = (CupSelectBgWipeCell *)(base + 0x7C / 2);
    for (i = 0; i < 300; i++) {
        entries[i + 1].timer = -1;
        entries[i + 1].alpha = value;
    }
}

/* Clears background wipe state on fresh entry, or starts a reverse tile wipe when returning from Pokemon Entry. */
void CupSelect_InitBgWipeState(void) {
    CupSelectBgWipeHeader *state = &sBgWipeHeader;
    if (sCupSelectParams[2] == 0) {
        state->state = 0;
        state->counter = 0;
        sBgWipeReverse = 0;
    } else {
        CupSelect_StartBgWipe(1);
    }
}

/* Returns 1 if the 15x20 background tile wipe is idle (state 0). */
s32 CupSelect_IsBgWipeIdle(void) {
    return sBgWipeStateVal == 0;
}

/* Returns 1 if the forward 15x20 background tile wipe has finished covering the screen (state 2). */
s32 CupSelect_IsBgWipeComplete(void) {
    return sBgWipeStateVal == 2;
}

// One cell of the 15x20 screen-wipe grid at sBgWipeStateVal (rows of 20, stored flat).

// Steps the grid wipe: opens alternating rows from opposite sides, fades each opened
// cell over sBgWipeCellFadeFrames frames, and sets the state to 2 (or 0 when reversed) once every
// cell is done. sBgWipeCellFadeFrames is a function static (at 0x82305B84):
// as an extern IDO reloads it after every cell store instead of keeping it in a temp.
/* Steps the 15x20 tile wipe grid one frame, sweeping alternating rows from opposite screen edges. */
void CupSelect_StepBgWipeGrid(CupSelectBgWipe *w) {
    static s32 sBgWipeCellFadeFrames = 10;
    s32 done = 1;
    s32 lim;
    s32 i;
    s32 j;
    CupSelectBgWipeCell *cell;
    s32 idx;

    w->counter++;
    lim = w->counter * 2;
    if (lim >= 20) {
        lim = 19;
    }
    for (i = 0; i < 15; i++) {
        for (j = 0; j < 20; j++) {
            idx = i * 20 + j;
            cell = &w->cells[idx];
            if (!(i & 1)) {
                if (j <= lim && cell->timer < 0) {
                    cell->timer = 0;
                }
            } else {
                if (j >= 19 - lim && cell->timer < 0) {
                    cell->timer = 0;
                }
            }
            if (cell->timer >= 0) {
                if (cell->timer < sBgWipeCellFadeFrames) {
                    cell->timer++;
                    cell->alpha = (f32)cell->timer / (f32)sBgWipeCellFadeFrames;
                } else {
                    cell->alpha = 1.0f;
                }
                if (w->reverse) {
                    cell->alpha = 1.0f - cell->alpha;
                }
            }
        }
    }
    for (i = 0; i < 15; i++) {
        for (j = 0; j < 20; j++) {
            idx = i * 20 + j;
            cell = &w->cells[idx];
            if (!w->reverse) {
                if (cell->alpha < 1.0f) {
                    done = 0;
                    break;
                }
            } else {
                if (0.0f < cell->alpha) {
                    done = 0;
                    break;
                }
            }
        }
    }
    if (done) {
        if (!w->reverse) {
            w->state = 2;
            w->counter = 0;
        } else {
            w->state = 0;
            w->counter = 0;
        }
    }
}

// Runs CupSelect_StepBgWipeGrid on sBgWipeStateVal only while that state halfword is 1; states 0 and 2
// (tested by CupSelect_IsBgWipeIdle and CupSelect_IsBgWipeComplete) do nothing here.
/* Per-frame background wipe updater; advances the 15x20 tile grid while state is active (1). */
void CupSelect_UpdateBgWipe(void) {
    s16 *state; // FAKE: switching on sBgWipeStateVal directly does not match; diff score 275 without it.

    state = &sBgWipeStateVal;
    // karodo; diff score 275 without it.
    if (1) {}
    switch (*state) {
        case 0:
            break;

        case 1:
            CupSelect_StepBgWipeGrid((CupSelectBgWipe *)&sBgWipeStateVal);
            break;

        case 2:
            break;
    }
}

/* Draws the 15x20 mosaic grid of 32x32 screen tiles (16x16 RGBA16 blocks scaled 2x) from sCupBgImage. */
void CupSelect_DrawBgWipeGrid(s16 *arg0) {
    s32 pad[1]; // FAKE: reserves original stack slots.
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 index;
    s32 step;
    s32 *texture_base = &sCupBgImage;
    u8 alpha;
    f32 alpha_value;
    CupSelectBgWipeCell *entry;
    Gfx_ResetScreenScissor();
    width = 640;
    height = 480;
    step = 32;
    for (y = 0; y < height; y += step) {
        for (x = 0; x < width; x += step) {
            s32 texture;
            texture = 0;
            index = (y / step) * 20 + (x / step);
            if (((CupSelectBgWipeCell *)arg0)[index + 1].alpha == 1.0f) {
                texture = *texture_base + index * 512;
            }
            if (texture != 0) {
                gDPLoadTextureBlock(D_800D0510++, (u8 *)texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 16, 0,
                    G_TX_CLAMP,G_TX_CLAMP,G_TX_NOMASK,G_TX_NOMASK,G_TX_NOLOD,G_TX_NOLOD);
                gSPTextureRectangle(D_800D0510++, x<<2,y<<2,(x+step)<<2,(y+step)<<2,G_TX_RENDERTILE,0,0,512,512);
            }
        }
    }
    gSPDisplayList(D_800D0510++, D_80094E38);
    for (y = 0; y < height; y += step) {
        for (x = 0; x < width; x += step) {
            s32 texture;
            index = (y / step) * 20 + (x / step);
            entry = &((CupSelectBgWipeCell *)arg0)[index + 1];
            if (entry->alpha > 0.0f && entry->alpha < 1.0f) {
                texture = *texture_base + index * 512;
                gDPPipeSync(D_800D0510++);
                gDPSetEnvColor(D_800D0510++,255,255,255,(s32)((entry->alpha * 255.0f) + ((entry->alpha * 255.0f) > 0.0f ? 0.5f : -0.5f)));
                gDPLoadTextureBlock(D_800D0510++, (u8 *)texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16,16,0,
                    G_TX_CLAMP,G_TX_CLAMP,G_TX_NOMASK,G_TX_NOMASK,G_TX_NOLOD,G_TX_NOLOD);
                gSPTextureRectangle(D_800D0510++,x<<2,y<<2,(x+step)<<2,(y+step)<<2,G_TX_RENDERTILE,0,0,512,512);
            }
        }
    }
}
/* Draws the background pass (arg0 == 0 behind UI, arg0 == 1 over UI); returns 1 when UI drawing should be skipped. */
s32 CupSelect_DrawBgLayer(s32 arg0) {
    s32 pad0; // FAKE
    s32 pad1; // FAKE
    s32 result;

    result = 0;
    // FAKE: sBgWipeStateVal and sBgWipeReverse read through sCupSelectStateWords so IDO does not share their
    // addresses with the &sBgWipeStateVal argument below or hoist the second sBgWipeReverse read.
    switch (sCupSelectStateWords[0x7C / 2]) {
        case 0:
            if (arg0 == 0) {
                Gfx_DrawScreenBackground(sBaseBgImage);
            }
            break;
        case 1:
            if (arg0 == 0) {
                if (sBgWipeReverse != 0) {
                    Gfx_DrawScreenBackground(sBaseBgImage);
                }
            } else {
                CupSelect_DrawBgWipeGrid(&sBgWipeStateVal);
            }
            if (sCupSelectStateWords[0x80 / 2] == 0) {
                result = 1;
            }
            break;
        case 2:
            if (arg0 != 0) {
                Gfx_DrawScreenBackground(sCupBgImage);
            }
            result = 1;
            break;
    }
    return result;
}


/* Starts the staggered horizontal slide-in of all four cup labels when the row transition state is hidden (0). */
void CupSelect_StartCupLabelSlideIn(void) {
    s32 i;
    const s32 enabled = 1;
    if (sCupLabelSlideHeader.state != 0) return;
    sCupLabelSlideHeader.state = enabled;
    sCupLabelSlideHeader.labelsStarted = -enabled;
    sCupLabelSlideTracks.frameCounter = 0;
    for (i = 0; i < 4; i++) {
        sCupLabelSlideTracks.xOffsets[i] = sCupEntries[i].slideStartX;
        sCupLabelSlideTracks.slideTimers[i] = -1;
        sCupLabelSlideTracks.alphas[i] = 0;
        sCupLabelSlideTracks.fadeTimers[i] = 0;
    }
}

/* Starts the simultaneous horizontal slide-out of all four cup labels when they are fully shown (state 2). */
void CupSelect_StartCupLabelSlideOut(void) {
    s16 *state = &sCupLabelSlideState;
    s16 *fields = sCupLabelSlideTracks.slideTimers;
    if (*state != 2) return;
    *state = 3;
    fields[1] = 0;
    fields[2] = 0;
    fields[0] = 0;
    sCupLabelSlideTimer3 = 0;
}

/* Returns 1 if all four cup labels have finished sliding off-screen (state 0). */
s32 CupSelect_AreCupLabelsHidden(void) {
    s32 result = 0;
    if (sCupLabelSlideState == 0) result = 1;
    return result;
}

/* Returns 1 if all four cup labels have finished sliding and fading in (state 2). */
s32 CupSelect_AreCupLabelsShown(void) {
    s32 result = 0;
    if (sCupLabelSlideState == 2) result = 1;
    return result;
}

// Slides each cup label in (case 1), then fades it in; case 3 slides all cup labels back out.
// The frame counts are function statics in this file's .data (0x82305B88..0x82305B93),
// so uopt keeps them in registers across the loops.
/* Steps the cup-label slide-in/fade-in (state 1) and slide-out (state 3) animations each frame. */
void CupSelect_UpdateCupLabelSlide(void) {
    static s32 sSlideInFrames = 5;
    static s32 sSlideOutFrames = 5;
    static s32 sFadeFrames = 10;
    s32 i;
    CupSelectCupEntry *ent;
    s32 done;
    s16 v;
    CupSelectCupEntry *ent2;
    // Writing the counter through a pointer stops uopt from keeping unk_06 in a register
    // across the store, so the second unk_06 read stays in the same temp, as in retail.
    s16 *p = &sCupLabelSlideFrameCounter;

    switch (sCupLabelSlideHeader.state) {
        case 0:
        case 2:
            break;
        case 1:
            if (sCupLabelSlideHeader.labelsStarted < 4) {
                v = *p + 1;
                *p = v;
                if (v % 3 == 0) {
                    sCupLabelSlideHeader.labelsStarted = sCupLabelSlideHeader.labelsStarted + 1;
                }
            }
            for (i = 0, ent = sCupEntries; i < 4; i++, ent++) {
                if (ent->slideOrder < sCupLabelSlideStartedCount) {
                    if (sCupSelectStateWords[0x5A / 2 + i] < sSlideInFrames) {
                        sCupSelectStateWords[0x5A / 2 + i]++;
                    }
                    if (sCupSelectStateWords[0x5A / 2 + i] == 0) {
                        if ((&sCupLabelSlideXOffsets)[i] < 0) {
                            Audio_PlayCue(0xA5);
                        } else {
                            Audio_PlayCue(0xA6);
                        }
                    }
                    if (sCupSelectStateWords[0x5A / 2 + i] < sSlideInFrames) {
                        sCupSelectStateWords[0x52 / 2 + i] = ent->slideStartX - sCupSelectStateWords[0x5A / 2 + i] * ent->slideStartX / sSlideInFrames;
                    } else {
                        sCupSelectStateWords[0x52 / 2 + i] = 0;
                        if (sCupSelectStateWords[0x6A / 2 + i] < sFadeFrames) {
                            sCupSelectStateWords[0x6A / 2 + i]++;
                        }
                        if (sCupSelectStateWords[0x6A / 2 + i] < sFadeFrames) {
                            sCupSelectStateWords[0x62 / 2 + i] = sCupSelectStateWords[0x6A / 2 + i] * 255 / sFadeFrames;
                        } else {
                            sCupSelectStateWords[0x62 / 2 + i] = 255;
                        }
                    }
                }
            }
            done = 1;
            for (i = 0; i < 4; i++) {
                if (sCupSelectStateWords[0x62 / 2 + i] < 255) {
                    done = 0;
                }
            }
            if (done) {
                sCupLabelSlideHeader.state = 2;
            }
            break;
        case 3:
            done = 1;
            for (i = 0, ent = sCupEntries, ent2 = &sCupEntries[1]; i < 4; i += 2, ent += 2, ent2 += 2) {
                if (sCupSelectStateWords[0x5A / 2 + i] < sSlideOutFrames) {
                    sCupSelectStateWords[0x5A / 2 + i]++;
                }
                if (sCupSelectStateWords[0x5A / 2 + i] < sSlideOutFrames) {
                    done = 0;
                    sCupSelectStateWords[0x52 / 2 + i] = sCupSelectStateWords[0x5A / 2 + i] * ent->slideStartX / sSlideOutFrames;
                } else {
                    sCupSelectStateWords[0x52 / 2 + i] = ent->slideStartX;
                }
                if (sCupSelectStateWords[0x5A / 2 + i + 1] < sSlideOutFrames) {
                    sCupSelectStateWords[0x5A / 2 + i + 1]++;
                }
                if (sCupSelectStateWords[0x5A / 2 + i + 1] < sSlideOutFrames) {
                    done = 0;
                    sCupSelectStateWords[0x52 / 2 + i + 1] = sCupSelectStateWords[0x5A / 2 + i + 1] * ent2->slideStartX / sSlideOutFrames;
                } else {
                    sCupSelectStateWords[0x52 / 2 + i + 1] = ent2->slideStartX;
                }
            }
            if (done) {
                sCupLabelSlideHeader.state = 0;
            }
            break;
    }
}

s32 sInfoWindowOpenFrames = 5;
s32 sInfoWindowCloseFrames = 5;
s16 sCursorBobPhase = 0;
Color_RGB8 sHeaderBarColorPrimary = { 0x00, 0x00, 0xFF }; // #0000FF
Color_RGB8 sHeaderBarColorSecondary = { 0x64, 0xFF, 0xFF }; // #64FFFF

/* Resets the bottom description and preview window animation to closed (state 0, timer 0, scale 0.0f). */
void CupSelect_ResetInfoWindow(void) { sCupSelectStateWords[0x74 / 2] = 0; sCupSelectStateWords[0x76 / 2] = 0; (*(f32 *)((u8 *)sCupSelectStateWords + 0x78)) = 0.0f; }

/* Starts the 5-frame vertical unfold animation for the cup description and arena preview windows. */
void CupSelect_OpenInfoWindow(void) {
    sCupSelectStateWords[0x74 / 2] = 1;
    sCupSelectStateWords[0x76 / 2] = 0;
}

/* Starts the 5-frame vertical collapse animation for the cup description and arena preview windows. */
void CupSelect_CloseInfoWindow(void) {
    sCupSelectStateWords[0x74 / 2] = 3;
    sCupSelectStateWords[0x76 / 2] = 0;
}

/* Returns 1 if the description and arena preview windows are fully closed (state 0). */
s32 CupSelect_IsInfoWindowClosed(void) {
    s32 result = 0;
    if (sInfoWindowState == 0) result = 1;
    return result;
}


/* Steps the description and preview window scale factor between 0.0f and 1.0f. */
void CupSelect_UpdateInfoWindow(void) {
    s16 *counter;
    s16 *state;
    f32 *progress;
    s32 limit;

    state = &sInfoWindowState;
    counter = &sInfoWindowTimer;
    progress = &sInfoWindowScale;
    switch (*state) {
    case 1:
        limit = sInfoWindowOpenFrames;
        *counter += 1;
        if (*counter < limit) {
            *progress = (f32)*counter / (f32)limit;
            return;
        }
        *state = 2;
        *progress = 1.0f;
        *counter = 0;
        break;
    case 2:
        break;
    case 3:
        limit = sInfoWindowCloseFrames;
        *counter += 1;
        if (*counter < limit) {
            *progress = 1.0f - ((f32)*counter / (f32)limit);
            return;
        }
        *state = 0;
        *progress = 0.0f;
        *counter = 0;
        break;
    }
}

extern void _bzero(void *, s32);
/* Zero-initializes all 16 cleared-trophy glint slots (224 bytes) in sTrophyGlints. */
void CupSelect_ClearTrophyGlints(void) {
    _bzero(&sTrophyGlints, 224);
}

/* Returns the first inactive (state == 0) slot in the 16-entry sTrophyGlints pool, or NULL if full. */
void *CupSelect_AllocTrophyGlint(void) {
    s32 i;
    void *result = NULL;

    for (i = 0; i < 16; i++) {
        if (*(u16 *)((u8 *)&sTrophyGlints + i * 14 + 2) == 0) {
            result = (u8 *)&sTrophyGlints + i * 14;
            break;
        }
    }
    return result;
}

void *CupSelect_AllocTrophyGlint();

/* Allocates a cleared-trophy glint slot and initializes its screen coordinates (arg0, arg1) and starting cosine phase (arg2). */
void *CupSelect_SpawnTrophyGlint(s32 arg0, s32 arg1, s16 arg2) {
    CupSelectTrophyGlint *glint;

    glint = CupSelect_AllocTrophyGlint();
    if (glint != NULL) {
        glint->state = 1;
        glint->x = (s16) arg0;
        glint->y = (s16) arg1;
        glint->phase = arg2;
    }
    return glint;
}

// Filled textured rectangle from corner (arg0*4-offset, arg1*4-offset) to
// (corner + 4*arg2, corner + 4*arg2), offset = arg2*2, with texel steps
// 0x8000/arg2. The right-edge sums are named s32 locals whose addend is written
// as `4 * arg2` rather than through a `size` local: a shared `size = arg2 * 4`
// expression is commoned before `x` is computed, and x and size then swap
// registers (diff score 50, 7 register lines, same instructions).
// G_TEXRECT keeps 12-bit xl/yl/xh/yh and 16-bit dsdx/dtdy, so the four packet
// corners and both texel steps are truncated to 16 bits here by the (s16) casts.
//@{lib/ultralib/include/PR/gbi.h} gSPTextureRectangle

/* Emits a centered gSPTextureRectangle of size arg2 x arg2 pixels around (arg0, arg1) for a 32x32 glint texture. */
void CupSelect_DrawGlintSprite(s32 arg0, s32 arg1, s16 arg2) {
    s16 x;
    s16 y;
    s32 offset;
    s32 xh;
    s32 yh;
    if (arg2 < 2) {
        return;
    }
    offset = arg2 * 2;
    x = arg0 * 4 - offset;
    y = arg1 * 4 - offset;
    xh = x + 4 * arg2;
    yh = y + 4 * arg2;
    gSPTextureRectangle(D_800D0510++, (s16)x, (s16)y, (s16)xh, (s16)yh, G_TX_RENDERTILE, 0, 0,
                        (s16)(0x8000 / arg2), (s16)(0x8000 / arg2));
}

// Walks the 16 entries of 0x0E bytes that span &sTrophyGlints up to &sCupSelectStateWords.
// The termination test stays at the bottom in `if (++entry == ...) break;` form
// instead of a do-while condition: written as the for-init, the entry address joins
// uopt's loop-invariant hoist group, so the preheader at 0x823012E8 emits `lui %hi`
// for sTrophyGlints, D_80088E50 and sCupSelectStateWords in that order and the three matching
// `addiu %lo` in reverse. A do-while that assigns `entry` in a plain preheader
// statement puts the sTrophyGlints `addiu` first and leaves three words wrong.

/* Updates and draws all active yellow star glints over cleared cup trophies. */
void CupSelect_UpdateAndDrawTrophyGlints(void) {
    CupSelectTrophyGlint *entry;
    u16 *fl;

    gSPDisplayList(D_800D0510++, D_80094E78);
    gDPSetPrimColor(D_800D0510++, 0, 0, 0xFF, 0xFF, 0, 0xFF); // #FFFF00
    Texture_LoadBlock((u8 *)ResourceManager_GetTexture(147, 0));
    // Address of the per-frame "disable" flag word. Reached through this pointer so
    // uopt rematerializes it as `lui %hi` plus a folded `lhu %lo` at each of the three
    // reads; reading sUiFlags directly hoists the address into a ninth saved
    // register and the frame grows from 0x40 to 0x48.
    fl = &sUiFlags;
    for (entry = (CupSelectTrophyGlint *)&sTrophyGlints;;) {
        if (entry->visible != 0) {
            switch (entry->state) {
                case 1:
                    entry->size = (s32)(D_80088E50[(u16)entry->phase >> 4] * 16.0f) + 0x10;
                    CupSelect_DrawGlintSprite(entry->x, entry->y, entry->size);
                    if (!(*fl & 4)) {
                        entry->phase += 0x1000;
                    }
                    if ((u16)entry->phase == 0x8000) {
                        entry->state = 2;
                        entry->timer = (MathUtil_Random16() & 7) + 20;
                    }
                    break;

                case 2:
                    if (!(*fl & 4)) {
                        entry->timer--;
                        if (entry->timer == 0) {
                            entry->state = 1;
                        }
                    }
                    break;
            }
        }
        if (++entry == (CupSelectTrophyGlint *)sCupSelectStateWords) {
            break;
        }
    }
}

/* Returns the currently highlighted ball-class division index (0..3: Poke, Great, Ultra, Master Ball). */
s32 CupSelect_GetDivisionCursor(void) {
    return sCursorDivision;
}

/* UI node callback for 1:1 full-res stadium detail patches ('BABY' = Little/Baby Cup, 'NINT' = Poke/Nintendo Cup, 'CHLG' = Challenge Cup) stamped over the 2x-upscaled 320x240 Stadium map; gated by sUiFlags bit 1. */
s32 CupSelect_StadiumDetailNodeCallback(s32 arg0, u8 *arg1) {
    switch (arg0) {
    case 0:
        arg1[0x28] = 0x11;
        break;
    case 1:
        if (sUiFlags & 2) {
            *(u16 *)(arg1 + 2) |= 2;
        } else {
            *(u16 *)(arg1 + 2) &= 0xFFFD;
        }
        break;
    default:
        break;
    }
    return 0;
}

/* Maps a pair-indexed cup UI node ID (0..7) to its cup slot index (0..3). */
s32 CupSelect_NodeIndexToCupSlot(s32 value) {
    s32 result = 0;
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 0;
        break;
    case 2:
        result = 1;
        break;
    case 3:
        result = 1;
        break;
    case 4:
        result = 2;
        break;
    case 5:
        result = 2;
        break;
    case 6:
        result = 3;
        break;
    case 7:
        result = 3;
        break;
    default:
        break;
    }
    return result;
}

/* UI node callback for cup label background ribbons ('b_p1'..'c_p1'); draws tinted strips offset by cup label slideX. */
s32 CupSelect_CupLabelBarNodeCallback(s32 arg0, u8 *arg1) {
    s32 slot;
    s32 index;
    u8 *entry;

    index = *(s32 *)(arg1 + 0x20);
    entry = sCupLabelBars + index * 6;
    slot = CupSelect_NodeIndexToCupSlot(index);
    if ((arg0 != 0) && (arg0 == 1)) {
        gSPDisplayList(D_800D0510++, D_80094E38);
        CupSelect_DrawCupLabelBarStrip(*(s16 *)(arg1 + 8) + *(s16 *)((u8 *)&sCupSelectStateWords[slot] + 0x52), *(s16 *)(arg1 + 0xA),
                      *(s16 *)(arg1 + 0xC), *(s16 *)(arg1 + 0xE), (Color_RGB8 *)(entry + 2), *(s16 *)entry);
    }
    return 0;
}

/* UI node callback for the 'RULES [R]' prompt ('RTRG' and 'RULE'); shown only when the info window is open and sUiFlags bit 0 is set. */
s32 CupSelect_RulesButtonNodeCallback(s32 arg0, u8 *arg1) {
    switch (arg0) {
    case 0:
        break;
    case 1:
        if (sInfoWindowScale < 1.0f) {
            *(u16 *)(arg1 + 2) &= 0xFFFD;
        } else {
            *(u16 *)(arg1 + 2) |= 2;
            if (sUiFlags & 1) {
                *(u16 *)(arg1 + 2) |= 2;
            } else {
                *(u16 *)(arg1 + 2) &= 0xFFFD;
            }
        }
        break;
    default:
        break;
    }
    return 0;
}

/* UI node callback for the cup description text ('slif'); selects text archive 0x2E entry 8..11 for the highlighted cup. */
s32 CupSelect_CupDescTextNodeCallback(s32 arg0, u8 *arg1)
{
  s16 index;
  index = sCursorCup;
  switch (arg0)
  {
    case 0:
      break;

    case 1:
      if (sInfoWindowScale < 1.0f)
    {
      *((u16 *) (arg1 + 2)) &= 0xFFFD;
      break;
    }
      *((u16 *) (arg1 + 2)) |= 2;
      *((u16 *) (arg1 + 0x30)) = 0x2E;
      *((s16 *) (arg1 + 0x32)) = sCupEntries[index].descTextEntry;
      break;

    default:
      break;

  }

  return 0;
}

extern CupSelectColorWord sCupNameSavedColor1[];
extern CupSelectColorWord sCupNameSavedColor2[];
/* UI node callback for cup name labels ('nam0'..'nam3'); slides, fades, caches text IDs for the division header, and highlights active cup yellow. */
s32 CupSelect_CupNameTextNodeCallback(s32 arg0, u8 *arg1) {
    s32 slot;
    u8 *rec;
    s32 index;
    s32 pad; // FAKE

    index = *(s32 *)(arg1 + 0x20);
    slot = CupSelect_NodeIndexToCupSlot(index);
    switch (arg0) {
        case 0:
            rec = (u8 *)&sCupSelectStateWords[slot];
            sCupNameBasePos[index][0] = *(s16 *)(arg1 + 8);
            sCupNameBasePos[index][1] = *(s16 *)(arg1 + 0xA);
            *(u16 *)(rec + 0xC) = *(u16 *)(arg1 + 0x30);
            *(u16 *)(rec + 0x14) = *(u16 *)(arg1 + 0x32);
            sCupNameSavedColor1[slot] = *(CupSelectColorWord *)(arg1 + 0x28);
            sCupNameSavedColor2[slot] = *(CupSelectColorWord *)(arg1 + 0x2C);
            arg1[0x2B] = arg1[0x2F] = rec[0x63];
            if (0) {} // FAKE
            break;
        case 1:
            rec = (u8 *)&sCupSelectStateWords[slot];
            *(s16 *)(arg1 + 8) = sCupNameBasePos[index][0] + *(s16 *)(rec + 0x52);
            if (slot != sCursorCup) {
                *(CupSelectColorWord *)(arg1 + 0x28) = sCupNameSavedColor1[slot];
                *(CupSelectColorWord *)(arg1 + 0x2C) = sCupNameSavedColor2[slot];
            } else {
                *(CupSelectColorWord *)(arg1 + 0x28) = *(CupSelectColorWord *)(arg1 + 0x2C) = sCupLabelSlideHeader.highlightColor;
            }
            arg1[0x2B] = arg1[0x2F] = rec[0x63];
            break;
        default:
            break;
    }
    return 0;
}

extern CupSelectColorWord sCupLevelSavedColor1[];
extern CupSelectColorWord sCupLevelSavedColor2[];
/* UI node callback for cup level-range subtitles ('lv_0'..'lv_2'); mirrors cup-name sliding, fading, and yellow highlight. */
s32 CupSelect_CupLevelTextNodeCallback(s32 arg0, u8 *arg1) {
    s32 slot;
    u8 *rec;
    s32 index;
    s32 pad; // FAKE

    index = *(s32 *)(arg1 + 0x20);
    slot = CupSelect_NodeIndexToCupSlot(index);
    switch (arg0) {
        case 0:
            sCupLevelBasePos[index][0] = *(s16 *)(arg1 + 8);
            sCupLevelBasePos[index][1] = *(s16 *)(arg1 + 0xA);
            sCupLevelSavedColor1[slot] = *(CupSelectColorWord *)(arg1 + 0x28);
            sCupLevelSavedColor2[slot] = *(CupSelectColorWord *)(arg1 + 0x2C);
            arg1[0x2B] = arg1[0x2F] = ((u8 *)sCupSelectStateWords)[slot * 2 + 0x63];
            break;
        case 1:
            rec = (u8 *)&sCupSelectStateWords[slot];
            *(s16 *)(arg1 + 8) = sCupLevelBasePos[index][0] + *(s16 *)(rec + 0x52);
            if (slot != sCursorCup) {
                *(CupSelectColorWord *)(arg1 + 0x28) = sCupLevelSavedColor1[slot];
                *(CupSelectColorWord *)(arg1 + 0x2C) = sCupLevelSavedColor2[slot];
            } else {
                *(CupSelectColorWord *)(arg1 + 0x28) = *(CupSelectColorWord *)(arg1 + 0x2C) = sCupLabelSlideHeader.highlightColor;
            }
            arg1[0x2B] = arg1[0x2F] = rec[0x63];
            break;
        default:
            break;
    }
    return 0;
}

/* UI node callback for the bottom-left arena preview thumbnail ('imge'); displays the highlighted cup's stadium image. */
s32 CupSelect_CupPreviewImageNodeCallback(s32 arg0, u8 *arg1) {
    s16 index;
    index = sCursorCup;
    switch (arg0) {
    case 0:
        arg1[0x28] = 0x11;
        break;
    case 1:
        if (sInfoWindowScale < 1.0f) {
            *(u16 *)(arg1 + 2) &= 0xFFFD;
            break;
        }
        *(u16 *)(arg1 + 2) |= 2;
        *(s16 *)(arg1 + 0x26) = sCupEntries[index].previewImageEntry;
        break;
    default:
        break;
    }
    return 0;
}

/* UI node callback for the four pointing hand cursors ('te_0'..'te_3'); shows active hand and bobs horizontally. */
s32 CupSelect_CursorHandNodeCallback(s32 arg0, u8 *arg1) {
    s16 *pos;
    s32 offset;
    s16 *src;
    s32 index;

    index = *(s32 *)(arg1 + 0x20);
    switch (arg0) {
        case 0:
            arg1[0x28] = 0x21;
            pos = sCursorHandBasePos[index];
            src = (s16 *)(arg1 + 8);
            pos[0] = src[0];
            pos[1] = src[1];
            break;
        case 1:
            *(u16 *)(arg1 + 2) &= 0xFFFD;
            if (CupSelect_AreCupLabelsShown() == 0) {
                break;
            }
            if (index == sCursorCup) {
                arg0 = sCursorBobPhase;
                *(u16 *)(arg1 + 2) |= 2;
                if (arg0 < 6) {
                    offset = arg0;
                } else {
                    offset = 12 - arg0;
                }
                if (arg1[1] & 1) {
                    offset = -offset;
                }
                pos = sCursorHandBasePos[index];
                *(s16 *)(arg1 + 8) = pos[0] + offset;
                *(s16 *)(arg1 + 0xA) = pos[1];
            }
            // FAKE: sCursorBobPhase re-read through its record table, so IDO does not reuse the
            // address it already formed for the read above.
            arg0 = *(s16 *)((u8 *)sCupEntries + 4 + 0x124);
            if (!(sUiFlags & 4) && index == 0) {
                arg0 = (s16)((arg0 + 1) % 12);
                sCursorBobPhase = arg0;
            }
            break;
        default:
            break;
    }
    return 0;
}

// A cleared-cup trophy (see CupSelectTrophyContext): shown when its bit is set, fading in with its cup's label; its
// twinkle runs once the label has stopped.
/* UI node callback for cleared-cup trophies ('b_cp', 'ni_0'..'ni_3', 'u_cp', 'ch_0'..'ch_3'). */
s32 CupSelect_ClearedTrophyNodeCallback(s32 arg0, u8 *arg1) {
    s32 one;
    CupSelectTrophyContext *sub;
    s16 index;
    s16 bit;
    u16 *flags;
    CupSelectCupEntry *entry;
    s16 *slot;

    sub = *(CupSelectTrophyContext **)(arg1 + 0x20);
    one = 1;
    index = sub->cupSlot;
    bit = sub->trophyBit;
    flags = sub->clearMask;
    switch (arg0) {
        case 0:
            arg1[0x28] = 0x21;
            sub->baseX = *(s16 *)(arg1 + 8);
            sub->baseY = *(s16 *)(arg1 + 0xA);
            if (*flags & (1 << bit)) {
                entry = &sCupEntries[index];
                sub->glintVisible = CupSelect_SpawnTrophyGlint(sub->baseX + entry->glintOffsetX, sub->baseY + entry->glintOffsetY, entry->glintPhases[bit]);
            } else {
                sub->glintVisible = NULL;
            }
            break;
        case 1:
            if (*flags & (1 << bit)) {
                *(u16 *)(arg1 + 2) |= 2;
                slot = &sCupLabelSlideState + index;
                arg1[0x2F] = arg1[0x33] = slot[11];
                *(s16 *)(arg1 + 8) = slot[3] + sub->baseX;
                // !bug: sub->glintVisible is dereferenced without a NULL check; safe in retail because
                // at most 10 trophies exist for 16 glint slots and clear flags stay fixed.
                if (slot[11] == 0xFF && slot[3] == 0) {
                    *sub->glintVisible = one;
                } else {
                    *sub->glintVisible = 0;
                }
            } else {
                *(u16 *)(arg1 + 2) &= 0xFFFD;
            }
            break;
        default:
            break;
    }
    return 0;
}


/* UI node callback for the arena preview thumbnail border ('i_wi'); draws a vertically scaled 9-slice frame. */
s32 CupSelect_ImageWindowFrameNodeCallback(s32 arg0, u8 *arg1) {
    s32 height;
    s32 trim;
    float scaled;
    if ((arg0 != 0) && (arg0 == 1)) {
        // FAKE: re-evaluates the product the sum below uses. The duplicate expression makes
        // the comparison read $f0 and the sum read $f2; one product shared by both scores 35.
        scaled = (f32) *((s16 *) (arg1 + 0xE)) * sInfoWindowScale;
        height = (s32)(((f32) *((s16 *) (arg1 + 0xE)) * sInfoWindowScale) + ((scaled > 0.0f) ? 0.5f : -0.5f));
        // Assigned before the display-list writes so IDO gives the quotient $t2 and puts
        // `addu at,t2,zero` in the bgez delay slot; the division written inside the call
        // scores 2227.
        trim = (*((s16 *) (arg1 + 0xE)) - height) / 2;
        gSPDisplayList(D_800D0510++, D_80094E38);
        gDPSetRenderMode(D_800D0510++, 0x0F0A4000, 0);
        CupSelect_DrawNineSliceBorder(*((s16 *) (arg1 + 8)), *((s16 *) (arg1 + 0xA)) + trim, *((s16 *) (arg1 + 0xC)), height);
    }
    return 0;
}

/* UI node callback for the color-carrier node ('wi_c'); caches its pointer for CupSelect_DescWindowFrameNodeCallback. */
s32 CupSelect_WindowColorNodeCallback(s32 arg0, s32 arg1) {
    switch (arg0) {
        case 0:
            sInfoWindowColorNode = arg1;
            break;
        case 1:
            break;
        default:
            break;
    }
    return 0;
}

/* Draws the horizontally stretched interior fill texture (archive 44, entry 0) inside a framed window. */
void CupSelect_DrawWindowInteriorFill(s32 x, s32 y, s32 width, s32 height) {
    u8 *tex;
    f32 step;
    f32 pad; // FAKE
    s32 w;
    s32 h;
    f32 scale;

    tex = (u8 *)ResourceManager_GetTexture(44, 0);
    if (tex == NULL) {
        return;
    }
    w = width - 16;
    h = height - 16;
    scale = (f32)w / (f32)(u32)*(u16 *)tex;
    if (scale > 0.0f && w > 0 && h > 0) {
        Texture_LoadBlock(tex);
        step = 1024.0f / scale;
        // FAKE: the unsigned 16U keeps IDO from reusing w and h across the call.
        GfxRect_DrawTextured(x + 8, y + 8, width - 16U, height - 16U, 0, 0,
                             (s32)(((step > 0.0f) ? 0.5f : -0.5f) + step), 1024, 0);
    }
}


/* UI node callback for the bottom description window ('s_wi'); renders both its tinted fill and 9-slice border. */
s32 CupSelect_DescWindowFrameNodeCallback(s32 arg0, s16 *arg1) {
    s32 pad0; // FAKE: with pad1, enlarges the stack frame to 0x30; score 10 without them.
    s32 pad1;
    s32 height;
    s32 trim;
    CupSelectColorNode *color;
    float scaled;
    s32 *state;

    if ((arg0 != 0) && (arg0 == 1)) {
        // FAKE: separate product for the rounding test; without it IDO swaps $f0/$f2 (score 35).
        scaled = (f32)arg1[7] * sInfoWindowScale;
        height = (s32)(((f32)arg1[7] * sInfoWindowScale) + ((scaled > 0.0f) ? 0.5f : -0.5f));
        trim = (arg1[7] - height) / 2;
        gSPDisplayList(D_800D0510++, D_80094E78);
        gDPSetCombine(D_800D0510++, 0xFC50FEA1, 0x33FDFAFD);
        state = &sInfoWindowColorNode;
        if (*state != 0) {
            color = (CupSelectColorNode *)*state;
            gDPSetEnvColor(D_800D0510++, color->env.r, color->env.g, color->env.b, color->env.a);
            gDPSetPrimColor(D_800D0510++, 0, 0, color->prim.r, color->prim.g, color->prim.b, 0xFF);
        }
        CupSelect_DrawWindowInteriorFill(arg1[4], arg1[5] + trim, arg1[6], height);
        gSPDisplayList(D_800D0510++, D_80094E38);
        gDPSetRenderMode(D_800D0510++, 0x0F0A4000, 0);
        CupSelect_DrawNineSliceBorder(arg1[4], arg1[5] + trim, arg1[6], height);
    }
    return 0;
}

/* Computes the number of unlocked divisions (1..max) per cup from sStadiumSaveRecord clear bitmasks. */
void CupSelect_CalcUnlockedDivisions(u8 *arg0) {
    s32 i;
    s32 j;
    u8 flags;

    for (i = 0; i < 4; i++) {
        flags = 0;
        switch (i) {
            case 0:
                flags = sStadiumSaveRecord[6];
                break;
            case 1:
                flags = sStadiumSaveRecord[7];
                break;
            case 2:
                flags = sStadiumSaveRecord[9];
                break;
            case 3:
                flags = sStadiumSaveRecord[8];
                break;
        }
        ((u16 *)(arg0 + 0x1C))[i] = 1;
        for (j = 0; j < 4; j++) {
            if (flags & (1 << j)) {
                ((u16 *)(arg0 + 0x1C))[i] = j + 2;
                if (sCupEntries[i].maxDivisions < ((u16 *)(arg0 + 0x1C))[i]) {
                    ((u16 *)(arg0 + 0x1C))[i] = sCupEntries[i].maxDivisions;
                }
            }
        }
    }
}

/* Copies each cup's cleared-division bitmask from sStadiumSaveRecord into sClearedCupMasks. */
void CupSelect_LoadClearedCupMasks(u8 *arg0) {
    s32 i;
    u8 value;

    for (i = 0; i < 4; i++) {
        value = 0;
        switch (i) {
            case 0:
                value = sStadiumSaveRecord[6];
                break;
            case 1:
                value = sStadiumSaveRecord[7];
                break;
            case 2:
                value = sStadiumSaveRecord[9];
                break;
            case 3:
                value = sStadiumSaveRecord[8];
                break;
        }
        ((u16 *)(arg0 + 0x24))[i] = value;
    }
}

extern s32 UiScript_Load(s32);
extern void UiScript_LoadResources(u8 *, s32 *);
extern void UiNode_SetCallback(void *, void *, void *);
extern s32 func_8004C4B0(s32);
extern void *process_geo_layout(void *, void *);
extern s32 sSelectedRulesData, sGeoRootNode;
extern Color_RGB8 sHeaderBarColorPrimary;
extern Color_RGB8 sHeaderBarColorSecondary;
extern CupSelectTrophyContext sPokeCupTrophies[];
extern CupSelectTrophyContext sPrimeCupTrophy;
extern CupSelectTrophyContext sChallengeCupTrophies[];

/* Initializes Cup Select state, loads UI script 0x72 and texture/text archives, attaches all callbacks, and sets up header bars. */
void CupSelect_InitScreen(s32 arg0, s32 arg1) {
    CupSelectSetup *setup = &sCupSelectSetup;
    s32 i;
    void *node;
    s32 fl;
    Color_RGB8 px = sHeaderBarColorPrimary;
    Color_RGB8 py = sHeaderBarColorSecondary;
    s32 one;
    CupSelectCupLabelSlideHeader *hdr = &sCupLabelSlideHeader;
    CupSelectCupLabelSlideTracks *tracks = &sCupLabelSlideTracks;

    // Constants written through `one` so uopt does not colour 1/-1 across the stores.
    one = 1;
    switch (arg0) {
        default:
            setup->cursorCup = one;
            break;
        case 1:
            setup->cursorCup = 0;
            break;
        case 2:
            setup->cursorCup = one;
            break;
        case 3:
            setup->cursorCup = 2;
            break;
        case 4:
            setup->cursorCup = 3;
            break;
    }
    setup->confirmedCup = -one;
    setup->cursorDivision = 0;
    sConfirmedDivision = -one;
    sSelectedRulesData = 0;
    hdr->highlightColor.rgba = 0xFFFF00FF; // #FFFF00, alpha 0xFF (selected cup highlight)
    sCupBgImage = 0;
    hdr->state = 0;
    hdr->labelsStarted = -one;
    // FAKE: the never-taken loop below is fully unrolled, and uopt does not refold its leftover
    // `fl | 0`, so `fl |= 3` stays retail's `or a0,zero,zero; ori a0,a0,3` instead of `li 3`.
    fl = 0;
    tracks->frameCounter = 0;
    for (arg0 = 0; arg0 < 4; arg0++) {
        if (arg0 == 4) {
            fl = fl | arg0;
        }
    }
    fl |= 3;
    sUiFlags = fl;
    for (i = 0; i < 4; i++) {
        if (sCupEntries[i].glintOffsetX) {} // FAKE
        (&sCupLabelSlideState)[i + 3] = sCupEntries[i].slideStartX;
        (&sCupLabelSlideState)[i + 7] = -one;
        (&sCupLabelSlideState)[i + 11] = 0;
        (&sCupLabelSlideState)[i + 15] = 0;
    }
    CupSelect_ClearTrophyGlints();
    setup->uiLayoutScript = UiScript_Load(0x72);
    if (setup->uiLayoutScript != 0) {
        UiScript_LoadResources((u8 *)setup->uiLayoutScript, 0);
    }
    ResourceManager_LoadTextureFile(0x49);
    ResourceManager_LoadTextureFile(0x4D);
    ResourceManager_LoadTextureFile(0x4B);
    ResourceManager_LoadTextureFile(0x2C);
    ResourceManager_LoadTextureFile(0x93);
    func_8004C4B0(0x2E);
    node = MainPool_AllocState((s32)main_pool_get_available(), 0);
    setup->uiTreeRoot = UiScript_Build((s32)node, setup->uiLayoutScript);
    sGeoRootNode = (s32)process_geo_layout(node, (u8 *)sCupSelectGeoLayout);
    MainPool_FinalizeAllocation(node);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x42414259), CupSelect_StadiumDetailNodeCallback, 0);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x4E494E54), CupSelect_StadiumDetailNodeCallback, 0);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x43484C47), CupSelect_StadiumDetailNodeCallback, 0);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x52545247), CupSelect_RulesButtonNodeCallback, 0);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x52554C45), CupSelect_RulesButtonNodeCallback, 0);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x625F7031), CupSelect_CupLabelBarNodeCallback, 0);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x625F7032), CupSelect_CupLabelBarNodeCallback, (void *)1);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x6E5F7031), CupSelect_CupLabelBarNodeCallback, (void *)2);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x6E5F7032), CupSelect_CupLabelBarNodeCallback, (void *)3);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x755F7031), CupSelect_CupLabelBarNodeCallback, (void *)4);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x755F7032), CupSelect_CupLabelBarNodeCallback, (void *)5);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x635F7031), CupSelect_CupLabelBarNodeCallback, (void *)6);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x696D6765), CupSelect_CupPreviewImageNodeCallback, 0);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x695F7769), CupSelect_ImageWindowFrameNodeCallback, 0);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x77695F63), CupSelect_WindowColorNodeCallback, 0);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x735F7769), CupSelect_DescWindowFrameNodeCallback, 0);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x736C6966), CupSelect_CupDescTextNodeCallback, 0);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x6E616D30), CupSelect_CupNameTextNodeCallback, 0);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x6C765F30), CupSelect_CupLevelTextNodeCallback, (void *)1);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x6E616D31), CupSelect_CupNameTextNodeCallback, (void *)2);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x6C765F31), CupSelect_CupLevelTextNodeCallback, (void *)3);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x6E616D32), CupSelect_CupNameTextNodeCallback, (void *)4);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x6C765F32), CupSelect_CupLevelTextNodeCallback, (void *)5);
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x6E616D33), CupSelect_CupNameTextNodeCallback, (void *)6);
    for (i = 0; i < 4; i++) {
        UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x74655F30 + i), CupSelect_CursorHandNodeCallback, (void *)i);
    }
    CupSelect_CalcUnlockedDivisions(sCupSelectStateWords);
    CupSelect_LoadClearedCupMasks(sCupSelectStateWords);
    sLittleCupTrophy[0] = 0;
    sLittleCupTrophy[1] = 0;
    sLittleCupTrophyFlagsPtr = sClearedCupMasks;
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x625F6370), CupSelect_ClearedTrophyNodeCallback, sLittleCupTrophy);
    for (i = 0; i < 4; i++) {
        sPokeCupTrophies[i].cupSlot = 1;
        sPokeCupTrophies[i].trophyBit = i;
        sPokeCupTrophies[i].clearMask = (u16 *)(sClearedCupMasks + 2);
        UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x6E695F30 + i), CupSelect_ClearedTrophyNodeCallback, &sPokeCupTrophies[i]);
    }
    sPrimeCupTrophy.cupSlot = 2;
    sPrimeCupTrophy.trophyBit = 0;
    sPrimeCupTrophyFlagsPtr = sClearedPrimeAndChallengeMasks;
    UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x755F6370), CupSelect_ClearedTrophyNodeCallback, &sPrimeCupTrophy);
    for (i = 0; i != 4; i++) {
        sChallengeCupTrophies[i].cupSlot = 3;
        sChallengeCupTrophies[i].trophyBit = i;
        sChallengeCupTrophies[i].clearMask = (u16 *)(sClearedPrimeAndChallengeMasks + 2);
        UiNode_SetCallback(UiTree_FindNode((void *)setup->uiTreeRoot, 0x63685F30 + i), CupSelect_ClearedTrophyNodeCallback, &sChallengeCupTrophies[i]);
    }
    ModelRenderer_InitDisplayRoots();
    CupSelect_InitBanners();
    CupSelect_InitBgWipeState();
    func_817000A4();
    node = UiTree_FindNode((void *)setup->uiTreeRoot, 0x62617230);
    func_81700974(0, 0, ((s16 *)node)[5], 0x10, Text_GetString(0x2E, 0xD), &px, &py, *(s16 *)sCupSelectParams);
    node = UiTree_FindNode((void *)setup->uiTreeRoot, 0x62617231);
    func_81700974(2, 0, ((s16 *)node)[5], 8, 0, &px, &py, 0);
    if (arg1 == 0) {
        func_81700C70(0);
    }
    CupSelect_ResetInfoWindow();
}

/* Resets font state to style (8, 0) with white color (#FFFFFF) and flushes queued text. */
void CupSelect_FlushQueuedText(void) {
    Font_ResetDrawState();
    Font_SetActive(8, 0);
    Font_SetEnvColor(0, 0xFF, 0xFF, 0xFF);
    Font_EndDraw();
}

/* Draws a tinted horizontal gradient strip from texture (77, 0), optionally mirrored horizontally when flip != 0. */
void CupSelect_DrawCupLabelBarStrip(s32 x, s32 y, s32 width, s32 height, Color_RGB8 *color, s32 flip) {
    u8 *tex;
    f32 scale;
    s32 s;
    f32 step;

    tex = (u8 *)ResourceManager_GetTexture(77, 0);
    if (tex != NULL) {
        scale = (f32)width / (f32)(u32)*(u16 *)tex;
        if (scale > 0.0f && width > 0 && height > 0) {
            gDPPipeSync(D_800D0510++);
            gDPSetEnvColor(D_800D0510++, color->r, color->g, color->b, 255);
            s = 0;
            if (flip != 0) {
                s = (*(u16 *)tex - 1) << 5;
                scale = 0.0f - scale;
            }
            Texture_LoadBlock(tex);
            step = 1024.0f / scale;
            GfxRect_DrawTextured(x, y, width, height, s, 0, (s32)(((step > 0.0f) ? 0.5f : -0.5f) + step), 1024, 0);
        }
    }
}

// Close to func_8260B8CC (fragment20); draws resource 75 instead of 81, returns early when
// ResourceManager_GetTexture finds no resource or height is not positive, and passes the resource to
// Texture_LoadBlock before drawing. Same body as func_82100214 (fragment25).
/* Draws an 8-quad 9-slice window border from the 4-tile horizontal strip in texture (75, 0). */
void CupSelect_DrawNineSliceBorder(s32 x, s32 y, s32 width, s32 height) {
    s32 resource;
    s32 tile_width;
    s32 tile_height;

    resource = ResourceManager_GetTexture(75, 0);
    if (resource != 0 && height > 0) {
        tile_width = ((u16 *)resource)[0] / 4;
        tile_height = ((u16 *)resource)[1];
        Texture_LoadBlock((u8 *)resource);
        GfxRect_DrawTextured(x, y, tile_width, tile_height, 0, 0, 1024, 1024, 0);
        GfxRect_DrawTextured(x + tile_width, y, width - tile_width * 2, tile_height,
                             tile_width << 5, 0, 0, 1024, 0);
        GfxRect_DrawTextured(x + width - tile_width, y, tile_width, tile_height,
                             tile_width << 5, 0, 1024, 1024, 0);
        GfxRect_DrawTextured(x, y + tile_height, tile_width, height - tile_height * 2,
                             (tile_width * 2) << 5, 0, 1024, 0, 0);
        GfxRect_DrawTextured(x, y + height - tile_height, tile_width, tile_height,
                             (tile_width * 2) << 5, 0, 1024, 1024, 0);
        GfxRect_DrawTextured(x + tile_width, y + height - tile_height,
                             width - tile_width * 2, tile_height,
                             (tile_width * 3) << 5, 0, 0, 1024, 0);
        GfxRect_DrawTextured(x + width - tile_width, y + height - tile_height,
                             tile_width, tile_height, (tile_width * 3) << 5, 0, 1024, 1024, 0);
        GfxRect_DrawTextured(x + width - tile_width, y + tile_height,
                             tile_width, height - tile_height * 2,
                             (tile_width * 3) << 5, 0, 1024, 0, 0);
    }
}

s32 CupSelect_DrawBgLayer(s32);
extern s32 sGeoRootNode;

/* Renders one complete Cup Select frame: background pass 0, UI/header/text/glints/3D banners, wipe pass 1, and frame submit. */
void CupSelect_DrawFrame(void) {
    BgStage_DrawFrame();
    if (CupSelect_DrawBgLayer(0) == 0) {
        UiTree_Draw(sUiTreeRoot);
        func_81700908();
        CupSelect_FlushQueuedText();
        CupSelect_UpdateAndDrawTrophyGlints();
        Geo_RenderRootNode(sGeoRootNode);
    }
    CupSelect_DrawBgLayer(1);
    BgStage_AdvanceFrame();
}

/* Returns 1 once the reverse entry background wipe has finished (wrapper for CupSelect_IsBgWipeIdle). */
s32 CupSelect_IsEntryWipeFinished(void) {
    return CupSelect_IsBgWipeIdle();
}

extern s32 BattleSetup_GetRulesForRoom(s32 arg0, s32 arg1, s32 arg2);


// Movement-table walk for one entry of sCupEntries (0x24 bytes per entry). The four
// direction bits of the button word at D_80087200+8 select one neighbour index each
// (0x10/0x12/0x14/0x16, negative = not a legal move); the walked index is compared
// against the function-entry value to decide whether the menu position moved.
// The index and the button-word base are read through pointer locals so they stay in
// registers across the four checks instead of being reloaded at each use.

/* Processes cup-list controller input (4-way neighbor graph, A confirm, B cancel, R Rules Viewer). */
s32 CupSelect_HandleCupInput(void) {
    s32 result;
    s16 *index_ptr = &sCursorCup;
    void **pool_ptr = &D_80087200;
    s32 start_index;
    s16 next_a;
    s16 next_b;
    s16 next_c;
    s16 next_d;
    s32 call_result;
    u32 buttons;
    u32 buttons_final;
    CupSelectCupEntry *entry;

    result = 0;
    start_index = *index_ptr;
    if (CupSelect_AreCupLabelsShown() == 0) {
        return 0;
    }
    if (CupSelect_AreBannersHidden() == 0) {
        return 0;
    }
    buttons = *(u16 *)((u8 *)(*pool_ptr) + 8);
    if (buttons & 0x800) {
        entry = &sCupEntries[*index_ptr];
        next_a = entry->neighbors[0];
        if (next_a >= 0) {
            (*index_ptr) = next_a;
            buttons = *(u16 *)((u8 *)(*pool_ptr) + 8);
        }
    }
    if (buttons & 0x400) {
        entry = &sCupEntries[*index_ptr];
        next_b = entry->neighbors[1];
        if (next_b >= 0) {
            (*index_ptr) = next_b;
            buttons = *(u16 *)((u8 *)(*pool_ptr) + 8);
        }
    }
    if (buttons & 0x200) {
        entry = &sCupEntries[*index_ptr];
        next_c = entry->neighbors[2];
        if (next_c >= 0) {
            (*index_ptr) = next_c;
            buttons = *(u16 *)((u8 *)(*pool_ptr) + 8);
        }
    }
    if (buttons & 0x100) {
        entry = &sCupEntries[*index_ptr];
        next_d = entry->neighbors[3];
        if (next_d >= 0) {
            (*index_ptr) = next_d;
        }
    }
    if (start_index != (*index_ptr)) {
        Audio_PlayCue(1);
    }
    {
        entry = &sCupEntries[*index_ptr];
        buttons_final = *(u16 *)((u8 *)(*pool_ptr) + 8);
        if (buttons_final & 0x8000) {
            result = 1;
            sConfirmedCup = (*index_ptr);
            Audio_PlayCue(0x8C);
        } else if (buttons_final & 0x4000) {
            result = 1;
            sConfirmedCup = -1;
            Audio_PlayCue(3);
        } else if (buttons_final & 0x10) {
            call_result = BattleSetup_GetRulesForRoom((u16)entry->cupId, 1, (s32) * (s16 *)sCupSelectParams);
            result = 1;
            sConfirmedCup = -2;
            sSelectedRulesData = BattleRules_GetPreset(call_result);
            Audio_PlayCue(0xD2);
        }
    }
    return result;
}


s32 CupSelect_AreBannersShown();

// Controller-driven counter: sCursorDivision is stepped down/up by the 0x200/0x100
// flags at D_80087200+0x8 and clamped to [0, ceiling]. The ceiling is the u16
// at +0x1C of the record sCupSelectStateWords[sCupSelectStateWords[2]] (s16 index at sCupSelectStateWords+4,
// scaled by two). When the counter differs from the value saved at entry,
// Audio_PlayCue(1) is called. The 0x8000/0x4000 flags latch sConfirmedDivision from the
// counter (or -1) and return 1; otherwise the function returns 0.

/* Processes ball-class division input (Left/Right clamped to unlocked count, A confirm, B cancel). */
s32 CupSelect_HandleDivisionInput(void)
{
    s32 result;
    s32 pad[2]; // Stack spacer: ceiling at 0x20(sp), result at 0x2C(sp).
    s32 ceiling;
    s32 previous;
    s16 counterDown;
    s16 selected;
    s16 counterUp;
    s32 current;
    s32 buttons;
    // Pointer form: each access reloads sCursorDivision through %hi/%lo, matching
    // the two lui/addiu pairs in the target.
    s16 *counterPtr = &sCursorDivision;

    result = 0;
    ceiling = (s32) (*((u16 *) (((u8 *) (&sCupSelectStateWords[*((s16 *) (((u8 *) sCupSelectStateWords) + 4))])) + 0x1C)));
    previous = (s32) (*((s16 *) (((u8 *) sCupSelectStateWords) + 6)));
    if (CupSelect_IsInfoWindowClosed() == 0)
    {
        return 0;
    }
    if (CupSelect_AreBannersShown() == 0)
    {
        return 0;
    }
    if ((*((u16 *) (((u8 *) D_80087200) + 8))) & 0x200)
    {
        counterDown = (*counterPtr) - 1;
        *counterPtr = counterDown;
        if (counterDown < 0)
        {
            *counterPtr = 0;
        }
    }
    if ((*((u16 *) (((u8 *) D_80087200) + 8))) & 0x100)
    {
        counterUp = (*counterPtr) + 1;
        *counterPtr = counterUp;
        if (counterUp >= ceiling)
        {
            counterUp = ceiling - 1;
            // FAKE: dead re-read of the ceiling; diff score 285 without it. The
            // extra load extends the ceiling web so the counter reload colors a0
            // and the clamp keeps its sll/sra truncation.
            ceiling = (*((u16 *) (((u8 *) (&sCupSelectStateWords[*((s16 *) (((u8 *) sCupSelectStateWords) + 4))])) + 0x1C)));
            *counterPtr = counterUp;
        }
    }
    current = *counterPtr;
    if (previous != current)
    {
        Audio_PlayCue(1);
    }
    buttons = *((u16 *) (((u8 *) D_80087200) + 8));
    if (buttons & 0x8000)
    {
        result = 1;
        selected = *counterPtr;
        sConfirmedDivision = selected;
        Audio_PlayCue(0x8D);
    }
    else if (buttons & 0x4000)
    {
        result = 1;
        sConfirmedDivision = -1;
        Audio_PlayCue(3);
    }
    return result;
}

/* Returns 1 once cup labels and info windows are both hidden and 2 settle frames have elapsed. */
s32 CupSelect_WaitRulesExitReady(void) { s32 result = 0; s16 *counter = sCupSelectStateWords; if (CupSelect_AreCupLabelsHidden()) result = 1; if (CupSelect_IsInfoWindowClosed()) result |= 2; if (result == 3) { if (++counter[0] < 2) result = 0; } else result = 0; return result; }

extern void StageLoader_EmitSegments(void);
extern void Audio_FadeOutMusic(s32);

/* Loads the confirmed cup's wallpaper, runs the forward 15x20 tile wipe, and fades BGM once complete. */
s32 CupSelect_UpdateConfirmBgWipe(void) {
    s32 result;
    s32 ready;
    CupSelectCupEntry *entry;
    s16 *counter;

    result = 0;
    entry = &sCupEntries[sConfirmedCup];
    counter = sCupSelectStateWords;
    ready = CupSelect_AreBannersHidden();
    if (ready == 0) {
        return 0;
    }
    if (sCupBgImage == 0) {
        if (++counter[0] >= 2) {
            StageLoader_WaitForRetrace();
            main_pool_pop_state(0x63776C70);
            sCupBgImage = ResourceManager_LoadImage(entry->bgWallpaperId);
            main_pool_push_state(0x63776C70);
            StageLoader_EmitSegments();
            CupSelect_StartBgWipe(0);
            counter[0] = 0;
        }
    } else if (CupSelect_IsBgWipeComplete() != 0) {
        if (++counter[0] >= 2) {
            result = 1;
            Audio_FadeOutMusic(Display_GetRefreshRate());
        }
    }
    return result;
}

/* Advances the 8-state Cup Select screen FSM (0: fade-in, 1: reverse wipe, 2: cup select, 3: division select, 4: rules exit, 5: bg wipe exit, 6: Challenge delay, 7: fade-out, 8: done). */
s32 CupSelect_StepStateMachine(s32 arg0, s32 arg1) {
    s32 result;
    s32 *reset = &sCupBgImage;
    CupSelectCupEntry *entry;
    s16 *timer = sCupSelectStateWords;
    result = arg0;
    switch (arg0) {
    case 0:
        if (StageContext_GetFadeMode() == 0) {
            result = 2;
            if (arg1 != 0) {
                func_81700C0C(0);
            }
            CupSelect_StartCupLabelSlideIn();
            CupSelect_OpenInfoWindow();
        }
        break;
    case 1:
        if (CupSelect_IsEntryWipeFinished() != 0) {
            result = 2;
            if (arg1 != 0) {
                func_81700C0C(0);
            }
            CupSelect_StartCupLabelSlideIn();
            CupSelect_OpenInfoWindow();
            sCupSelectParams[2] = 0;
        }
        break;
    case 2:
        if (CupSelect_HandleCupInput() != 0) {
            timer[3] = 0;
            timer[4] = -1;
            if ((timer[2]) >= 0) {
                entry = &sCupEntries[(timer[2])];
                if (entry->maxDivisions >= 2) {
                    timer[3] = (u16)sCupSelectStateWords[(timer[2]) + 14] - 1;
                    func_81700B8C(2, (const char *)Text_GetString((u16)sCupSelectStateWords[(timer[2]) + 6], (u16)sCupSelectStateWords[(timer[2]) + 10]));
                    func_81700C0C(2);
                    result = 3;
                    CupSelect_ConfigureBanners((u16)entry->cupId, sUnlockedDivisions[timer[2]]);
                    CupSelect_StartBannersSlideIn();
                    CupSelect_StartCupLabelSlideOut();
                    *(u16 *)((u8 *)reset - 38) &= 0xFFFE;
                    CupSelect_CloseInfoWindow();
                } else if (entry->useFadeExit == 0) {
                    result = 5;
                    *reset = 0;
                    *(u16 *)((u8 *)reset - 38) |= 4;
                    *timer = 0;
                } else {
                    result = 6;
                    *timer = 0;
                    Audio_FadeOutAllForStage(15);
                }
            } else if ((timer[2]) == -2) {
                result = 4;
                *timer = 0;
                CupSelect_StartCupLabelSlideOut();
                CupSelect_CloseInfoWindow();
            } else {
                result = 7;
                StageContext_SetClearColor(1);
                StageFade_StartFromTransparent(5);
                Audio_FadeOutAllForStage(15);
            }
        }
        break;
    case 4:
        if (CupSelect_WaitRulesExitReady() != 0) {
            result = 8;
        }
        break;
    case 3:
        if (CupSelect_HandleDivisionInput() != 0) {
            if (timer[4] >= 0) {
                CupSelectCupEntry *entry;
                entry = &sCupEntries[timer[2]];
                if (entry->useFadeExit == 0) {
                    result = 5;
                    *reset = 0;
                    *(u16 *)((u8 *)reset - 38) |= 4;
                    *timer = 0;
                } else {
                    result = 6;
                    *timer = 0;
                    Audio_FadeOutAllForStage(15);
                }
                CupSelect_StartBannersConfirmExit();
            } else {
                result = 2;
                func_81700D44(2);
                CupSelect_StartBannersSlideOut();
                CupSelect_StartCupLabelSlideIn();
                *(u16 *)((u8 *)reset - 38) |= 1;
                CupSelect_OpenInfoWindow();
            }
        }
        break;
    case 5:
        if (CupSelect_UpdateConfirmBgWipe() != 0) {
            result = 8;
        }
        break;
    case 6:
        if (++*timer >= 20) {
            result = 7;
            StageContext_SetClearColor(1);
            StageFade_StartFromTransparent(5);
        }
        break;
    case 7:
        if (StageContext_GetFadeMode() == 1) {
            result = 8;
        }
        break;
    }
    return result;
}
/* Loads the Stadium background, initializes Cup Select, and runs the per-frame update/draw loop until state 8. */
s32 CupSelect_RunScreenLoop(s32 arg0, s32 arg1) {
    s32 result;
    s32 state;
    CupSelectCupEntry *entry;

    result = 0;
    state = 0;
    if (sCupSelectParams[2] != 0) {
        state = 1;
    }
    ResourceManager_Init(263);
    sBaseBgImage = ResourceManager_LoadImage(12);
    CupSelect_InitScreen(arg0, arg1);
    main_pool_push_state(0x63776C70);
    entry = &sCupEntries[sCursorCup];
    sCupBgImage = ResourceManager_LoadImage(entry->bgWallpaperId);
    StageLoader_EmitSegments();
    if (StageContext_GetFadeMode() != 0) {
        StageLoader_RunFrames(2);
        StageFade_StartFromOpaque(5);
    }
    do {
        Game_ReadInputs();
        CupSelect_UpdateBgWipe();
        func_8170024C();
        CupSelect_UpdateCupLabelSlide();
        CupSelect_UpdateInfoWindow();
        CupSelect_UpdateBanners();
        CupSelect_DrawFrame();
        state = CupSelect_StepStateMachine(state, arg1);
    } while (state != 8);
    if (sConfirmedCup == -2) {
        result = 2;
    }
    StageLoader_WaitForRetrace();
    main_pool_pop_state(0x63776C70);
    return result;
}

/* Packs the confirmed cup and division indices as 1-based halfwords ((div + 1) << 16) | (cup + 1), or 0 on cancel. */
s32 CupSelect_PackSelectionResult(void) {
    s16 *p = &sConfirmedCup;
    s32 var_v1 = 0;
    s32 var_a0 = 0;
    if (*p >= 0) var_v1 = *p + 1;
    if (sConfirmedDivision >= 0) var_a0 = sConfirmedDivision + 1;
    return (var_a0 << 16) | var_v1;
}

extern s32 Fragment_LoadAndCall(s32, u8 *, u8 *, s32, s32);
extern void func_80047610(void);
extern void func_8004C398(void);
extern void Save_EnsureBankLoaded(s32);
extern void StageLoader_EmitSegments(void);
extern u8 D_1000000;
extern u8 D_446E30;
extern u8 D_447D00;
extern u8 fragment83_ROM_START;
extern u8 fragment84_ROM_START;

/* Fragment 19 entry point; loads Stadium save data and alternates between Cup Select and Rules Viewer (fragment 83). */
void CupSelect_Main(s32 arg0, s8 *arg1) {
    // FAKE: alias so uopt loads sSelectedRulesData as lui/lw (direct global read hoists its address into an s-register); 1085 without
    s32 *selectedRulesPtr = &sSelectedRulesData;
    s32 var_a1;
    u32 var_s0;
    s32 var_s2;
    s32 var_s3;

    var_s2 = arg0;
    var_s0 = 1;
    var_s3 = 1;
    sCupSelectParams = arg1;
    main_pool_push_state(0x4350534C);
    Font_Init(0x1C, 0);
    Asset_LoadToSegment((u32) ((s32) &D_1000000 & 0x0F000000) >> 0x18, &D_446E30, &D_447D00, 0);
    Save_EnsureBankLoaded(3);
    var_a1 = 0;
    // FAKE: the redundant else arm keeps the two-arm block uopt folds into beqz/b/li (plain ``if (x) var_a1 = 1;'' gives no branch); 300 without
    if (*(s16 *) sCupSelectParams != 0) {
        var_a1 = 1;
    } else {
        var_a1 = 0;
    }
    Save_GetRoundProgress(sStadiumSaveRecord, var_a1);
    StageLoader_EmitSegments();
    do {
        main_pool_push_state(0x6C6F6F70);
        // FAKE: the (s32) dispatch keeps the case constants from being CSE'd with ``var_s0 = 1'' below (uncast switch gives move s0,s4); 200 without
        switch ((s32) var_s0) {
            case 1:
                var_s0 = CupSelect_RunScreenLoop(var_s2, var_s3);
                var_s3 = 0;
                func_8004C398();
                break;
            case 2:
                var_s0 = 1;
                if ((*selectedRulesPtr) != 0) {
                    Fragment_LoadAndCall(((u32) ((s32) &D_82C00000 & 0x0FF00000) >> 0x14) - 0x10, &fragment83_ROM_START, &fragment84_ROM_START, 0, *selectedRulesPtr);
                }
                var_s2 = (sCursorCup + 1) & 0xFFFF;
                break;
        }
        main_pool_pop_state(0x6C6F6F70);
    } while (var_s0 != 0);
    StageLoader_WaitForRetrace();
    func_80047610();
    main_pool_pop_state(0x4350534C);
    // !bug: CupSelect_Main is declared void and discards this return value; callers in
    // src/674D0.c only receive the packed cup/division because $v0 holds it at jr $ra.
    //@src/674D0.c
    CupSelect_PackSelectionResult();
}
