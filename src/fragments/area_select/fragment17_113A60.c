#include "global.h"
#include "fragment17.h"
#include "44E70.h"
#include "4F800.h"
#include "audio_cue_dispatch.h"
#include "4CC20.h"


// The fragment loader clears these two-halfword transition-control records.
//@src/2CA0.c
static AreaSelectTransitionState sMobileFlashState;
static AreaSelectTransitionState sAreaSelectUnk_822105EC;
/* Transition fade state at sMessageWindowAnimAlias: mode, step, current x/y/z/w and the
 * x/y/z/w targets. Local storage (not extern) is what lets as1 share one
 * `lui $at` across the field stores, as the retail object does. */
static s16 sMessageWindowAnim[14];

extern s16 sCursorTimer;
extern s16 sCursorPosX, sCursorPosY;
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
/* Captures 'MWIN' base rect (59, 363, 500, 85) and border margins (22, 22) into sMessageWindowAnim, setting mode 1 (collapsed message bar) and step 0. */
void AreaSelect_InitMessageWindowAnim(s16 *arg0) {
    s16 *v0 = &sMessageWindowAnimAlias;
    v0[0] = 1;
    v0[1] = 0;
    v0[8] = arg0[4];
    v0[9] = arg0[5];
    v0[10] = arg0[6];
    v0[11] = arg0[7];
    v0[12] = arg0[6] - arg0[0x14];
    v0[13] = arg0[7] - arg0[0x15];
    *(Pair16_b2 *)&sMessageWindowCurX = *(Pair16_b2 *)&v0[8];
    v0[4] = v0[10];
    v0[5] = v0[11];
    v0[6] = v0[4] - v0[12];
    v0[7] = v0[5] - v0[13];
}

/* Steps the 4-frame linear resize of 'MWIN': mode 3 expands (59,363,500,85) -> (59,336,500,112) (mode 2); mode 4 collapses back to base (mode 1). */
void AreaSelect_UpdateMessageWindowAnim(void) {
    s16 step;
    s16 y;
    s32 z;
    s16 *st = sMessageWindowAnim;

    switch (st[0]) {
        case 1:
        case 2:
            return;
        case 3:
            step = st[1] + 1;
            if (step < 4) {
                st[2] = (0x3B - st[8]) * step / 4 + st[8];
                st[3] = (0x150 - st[9]) * step / 4 + st[9];
                y = (0x1F4 - st[10]) * step / 4 + st[10];
                z = (0x70 - st[11]) * step / 4 + st[11];
                st[1] = step; z = (s16)z;
            } else {
                st[0] = 2;
                st[2] = 0x3B;
                st[3] = 0x150;
                y = 0x1F4;
                st[1] = 0;
                z = 0x70;
            }
            st[6] = y - st[12];
            st[7] = z - st[13];
            st[5] = z;
            st[4] = y;
            break;
        case 4:
            step = st[1] + 1;
            if (step < 4) {
                st[2] = (st[8] - 0x3B) * step / 4 + 0x3B;
                st[3] = (st[9] - 0x150) * step / 4 + 0x150;
                y = (st[10] - 0x1F4) * step / 4 + 0x1F4;
                z = (st[11] - 0x70) * step / 4 + 0x70;
                st[1] = step; z = (s16)z;
            } else {
                st[0] = 1;
                st[2] = st[8];
                st[3] = st[9];
                y = st[10];
                z = st[11];
                z = (s16)z;
                st[1] = 0;
            }
            st[6] = y - st[12];
            st[7] = z - st[13];
            st[5] = z;
            st[4] = y;
            break;
    }
}


/* Sets sMessageWindowAnim.mode (3 = expand for Battle Now! submenu, 4 = collapse) and resets step = 0. */
void AreaSelect_SetMessageWindowAnimMode(s32 arg0) {
    sMessageWindowAnimAlias = arg0;
    ((s16 *)&sMessageWindowAnimAlias)[1] = 0;
}

/* Draws the bottom message-window UI tree (sMessageWindowUiTree), and when sMessageWindowAnim.mode == 2 (fully expanded), also draws the Battle Now! submenu tree (sSubMenuUiTree). */
void AreaSelect_DrawMessageAndSubmenu(void) {
    UiTree_Draw(sMessageWindowUiTree);
    if (sMessageWindowAnimAlias == 2) {
        UiTree_Draw(sSubMenuUiTree);
    }
}

/* Zeroes the 2-halfword state and timer of the Mobile Stadium unlock flash (sMobileFlashState). */
void AreaSelect_ResetMobileFlashState(s16 *arg0) {
    arg0[0] = 0;
    arg0[1] = 0;
}


extern Color_RGB8 sMobileFlashStartColor;
extern Color_RGB8 sMobileFlashEndColor;

#define ROUND_82204494(x) (s32)((x) + ((x) > 0.0f ? 0.5f : -0.5f))

// Steps a fade timer: arg0[0] enables it, arg0[1] counts frames. The colour
// blends from sMobileFlashStartColor to sMobileFlashEndColor during the fade-in (sMobileFlashFadeInFrames frames),
// holds (sMobileFlashHoldFrames frames, setting sMobileStadiumVisible), then the alpha fades out over
// sMobileFlashFadeOutFrames frames. Writes RGBA to arg1[0x2C..0x2F] and toggles bit 1 of the
// flags at arg1 + 2. Callers pass only arg0, hence the K&R definition.
/* Steps the 'mo_l' Mobile Stadium unlock flash: fades #73FF6E -> #FFFFFF over 10 frames, holds 5 frames while setting sMobileStadiumVisible = 1, fades alpha out over 30 frames, then hides. Unused in US without RAM edit (Mobile Stadium was JP-only). */
void AreaSelect_UpdateMobileFlash(arg0, arg1)
    s16 *arg0;
    u8 *arg1;
{
    s32 d;
    s16 **pp = &arg0; // arg0 is reloaded from its stack home after each store
    s32 active = 0;
    f32 alpha = 0.0f;
    f32 blend = 0.0f;
    u8 *dst = arg1; // keeps arg1 in a1
    Color_RGB8 from = sMobileFlashStartColor;
    Color_RGB8 to = sMobileFlashEndColor;

    if ((*pp)[0] != 0) {
        s32 a = sMobileFlashFadeInFrames; // read before the counter store, as in retail
        (*pp)[1]++;
        active = 1;
        if ((*pp)[1] < a) {
            alpha = (f32)(*pp)[1] / (f32)a;
            blend = alpha;
        } else if ((*pp)[1] < a + sMobileFlashHoldFrames) {
            alpha = 1.0f;
            blend = alpha;
            // On one line with the next condition: IDO's as1 orders the
            // instructions it hoists from both branches by source line.
            sMobileStadiumVisible = 1; } else if ((*pp)[1] < a + sMobileFlashHoldFrames + sMobileFlashFadeOutFrames) {
            blend = 1.0f;
            d = (*pp)[1] - a - sMobileFlashHoldFrames;
            alpha = blend - (f32)d / (f32)sMobileFlashFadeOutFrames;
        } else {
            blend = 1.0f;
            active = 0;
            (*pp)[0] = 0;
        }
    }
    dst[0x2C] = ROUND_82204494((to.r - from.r) * blend) + from.r;
    dst[0x2D] = ROUND_82204494((to.g - from.g) * blend) + from.g;
    dst[0x2E] = ROUND_82204494((to.b - from.b) * blend) + from.b;
    dst[0x2F] = ROUND_82204494(255.0f * alpha);
    if (active && dst[0x2F] > 0) {
        *(u16 *)(dst + 2) |= 2;
    } else {
        *(u16 *)(dst + 2) &= ~2;
    }
}

/* mkdraft:AreaSelect_StartMobileFlash begin */

/* Starts the Mobile Stadium unlock flash (state = 1, timer = 0) and plays SFX 62 when idle and pending flash flag (0x8220EB94) is set. */
void AreaSelect_StartMobileFlash(void) {
    AreaSelectTransitionState *state = &sMobileFlashState;

    if (*(s16 *)(sSubMenuIconCursor5 + 12) == 0) {
        state->state = 1;
        state->unk_02 = 0;
        Audio_PlayCue(62);
    }
}
/* mkdraft:AreaSelect_StartMobileFlash end */

/* Returns (tmemBudget / width) & ~1: the largest even number of texel rows that fit in TMEM for a given strip width. */
s32 AreaSelect_CalcStripHeight(s32 arg0, s32 arg1) {
    return (arg1 / arg0) & ~1;
}

/* Integer ceiling division ceil(numerator / denominator) used to compute how many horizontal texture strips cover a gate or sprite. */
s32 AreaSelect_DivCeil(s32 arg0, s32 arg1) {
    s32 temp_lo;
    s32 var_v1;

    temp_lo = arg0 / arg1;
    var_v1 = temp_lo;
    if ((arg0 % arg1) > 0) {
        var_v1 = temp_lo + 1;
    }
    return var_v1;
}

extern void GfxImage_SetRenderTarget(Gfx **, s32, s32, u8 *);
extern void Gfx_LoadMultiBlock(u8 *, s32, s32, s32, s32, u32, u32, s32, s32, s32, s32, s32, s32, s32, s32);

// The retail words pack the colour bytes as g, b, r with alpha in the low byte;
// PR/gbi.h's gDPSetPrimColor and gDPSetEnvColor write r, g, b, a, which makes IDO
// emit the byte loads in a different order.
//@src/fragments/19/fragment19_124E40.c
#define gDPSetPrimColor2(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_SETPRIMCOLOR, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8)); _g->words.w1 = (_SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(r, 24, 8) | _SHIFTL(a, 0, 8)); }
#define gDPSetEnvColor2(pkt, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(G_SETENVCOLOR, 24, 8); _g->words.w1 = (unsigned int)(_SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(r, 24, 8) | _SHIFTL(a, 0, 8)); }


/* Renders a gate's animated 32x32 scrolling swirling portal texture into its offscreen GfxImage, swapping to alternate Round 2 prim/env palettes for Battle Now! (#E66414/#C80000) and White City (#FFFF00/#FF5A00) when Round 2 is active. */
void AreaSelect_RenderGateTexture(s32 arg0) {
    u8 *base;
    u8 *state;
    void *tex0;
    void *tex1;
    u8 *prim;
    u8 *env;
    u32 uls;
    u32 ult;
    u32 lrs;
    u32 lrt;

    // Row address in the 52-byte table. IDO places its frame adjustment between
    // the first two multiply steps only when the symbol is the first operand of
    // this sum; the retail prologue has it there.
    base = (u8 *)(sAreaConfigs + arg0 * 52);
    tex0 = (void *)ResourceManager_GetTexture(2, *(u16 *)(base + 0xC));
    tex1 = (void *)ResourceManager_GetTexture(2, *(u16 *)(base + 0xE));
    prim = base + 0x2A;
    env = base + 0x2D;
    if (*(s16 *)(((u8 *)sSceneContext->unk_20)) != 0) {
        switch (arg0) {
        case 0:
            prim = sBattleNowAltPrimColor;
            env = sBattleNowAltEnvColor;
            break;
        case 1:
            prim = sWhiteCityAltPrimColor;
            env = sWhiteCityAltEnvColor;
            break;
        }
    }
    state = (u8 *)(arg0 * 24 + (s32)&sGatePanelStates);
    GfxImage_SetRenderTarget(&D_800D0510, *(s32 *)(state + 4), arg0, prim);
    gSPDisplayList(D_800D0510++, sGateTextureRenderGfx);
    gDPSetPrimColor2(D_800D0510++, 0, *(s16 *)(base + 0x10), prim[0], prim[1], prim[2], 0xFF);
    gDPSetEnvColor2(D_800D0510++, env[0], env[1], env[2], 0xFF);
    Gfx_LoadMultiBlock(Texture_GetData((u8 *)tex0), 0, 0, *(u8 *)((u8 *)tex0 + 4),
                  (s32)*(u8 *)((u8 *)tex0 + 5), (s32)*(u16 *)((u8 *)tex0 + 0),
                  (s32)*(u16 *)((u8 *)tex0 + 2), 1, 0, 0, 0, 5, 5,
                  (s32)*(s16 *)(base + 0x1C), (s32)*(s16 *)(base + 0x1E));
    uls = (u32)(*(f32 *)(state + 8) * 4.0f);
    ult = (u32)(*(f32 *)(state + 0xC) * 4.0f);
    lrs = (u32)((*(f32 *)(state + 8) + 31.0f) * 4.0f);
    lrt = (u32)((*(f32 *)(state + 0xC) + 31.0f) * 4.0f);
    gDPSetTileSize(D_800D0510++, 0, uls, ult, lrs, lrt);
    Gfx_LoadMultiBlock(Texture_GetData((u8 *)tex1), 0x100, 1, *(u8 *)((u8 *)tex1 + 4),
                  (s32)*(u8 *)((u8 *)tex1 + 5), (s32)*(u16 *)((u8 *)tex1 + 0),
                  (s32)*(u16 *)((u8 *)tex1 + 2), 1, 0, 0, 0, 5, 5,
                  (s32)*(s16 *)(base + 0x20), (s32)*(s16 *)(base + 0x22));
    uls = (u32)(*(f32 *)(state + 0x10) * 4.0f);
    ult = (u32)(*(f32 *)(state + 0x14) * 4.0f);
    lrs = (u32)((*(f32 *)(state + 0x10) + 31.0f) * 4.0f);
    lrt = (u32)((*(f32 *)(state + 0x14) + 31.0f) * 4.0f);
    gDPSetTileSize(D_800D0510++, 1, uls, ult, lrs, lrt);
    GfxRect_DrawTextured(0, 0, 0x20, 0x20, 0, 0, 0x400, 0x400, 0);
    *(f32 *)(state + 8) += (f32)*(s16 *)(base + 0x14) * 0.25f;
    if (*(f32 *)(state + 8) >= 32.0f) {
        *(f32 *)(state + 8) -= 32.0f;
    }
    if (*(f32 *)(state + 8) < 0.0f) {
        *(f32 *)(state + 8) += 32.0f;
    }
    *(f32 *)(state + 0xC) += (f32)*(s16 *)(base + 0x16) * 0.25f;
    if (*(f32 *)(state + 0xC) >= 32.0f) {
        *(f32 *)(state + 0xC) -= 32.0f;
    }
    if (*(f32 *)(state + 0xC) < 0.0f) {
        *(f32 *)(state + 0xC) += 32.0f;
    }
    *(f32 *)(state + 0x10) += (f32)*(s16 *)(base + 0x18) * 0.25f;
    if (*(f32 *)(state + 0x10) >= 32.0f) {
        *(f32 *)(state + 0x10) -= 32.0f;
    }
    if (*(f32 *)(state + 0x10) < 0.0f) {
        *(f32 *)(state + 0x10) += 32.0f;
    }
    *(f32 *)(state + 0x14) += (f32)*(s16 *)(base + 0x1A) * 0.25f;
    if (*(f32 *)(state + 0x14) >= 32.0f) {
        *(f32 *)(state + 0x14) -= 32.0f;
    }
    if (*(f32 *)(state + 0x14) < 0.0f) {
        *(f32 *)(state + 0x14) += 32.0f;
    }
}

extern void BgStage_DrawFrame(void);
/* Updates a gate's 32x32 offscreen portal texture, restores the main framebuffer, and draws the swirling oval portal in horizontal strips masked by an archive-3 intensity texture. */
void AreaSelect_DrawGatePortal(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *base;
    u16 *hdr;
    s32 step;
    s32 remaining;
    s32 pad[3]; // FAKE
    s32 count;
    u8 *pix;
    s32 i;
    u8 *state;
    s32 h;
    s32 pad2[2]; // FAKE
    f32 t;
    f32 s;

    base = sAreaConfigs + arg1 * 52;
    hdr = (u16 *)ResourceManager_GetTexture(3, *(u16 *)(base + 8));
    step = AreaSelect_CalcStripHeight(hdr[0], 0x800);
    remaining = hdr[1];
    count = AreaSelect_DivCeil(remaining, step);
    pix = Texture_GetData((u8 *)hdr);
    AreaSelect_RenderGateTexture(arg1);
    BgStage_DrawFrame();
    gSPDisplayList(D_800D0510++, D_80094EC0);
    gDPSetEnvColor(D_800D0510++, 255, 255, 255, *(s16 *)(base + 0x12));
    state = (u8 *)(arg1 * 24 + (s32)&sGatePanelStates);
    for (i = 0; i < count; i++) {
        h = (remaining < step) ? remaining : step;
        gDPSetTextureImage(D_800D0510++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, *(u32 *)(*(u8 **)(state + 4) + 8));
        t = (f32)step * (f32)i;
        s = 0.0f;
        gDPSetTile(D_800D0510++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
        gDPLoadSync(D_800D0510++);
        gDPLoadBlock(D_800D0510++, G_TX_LOADTILE, 0, 0, 1023, 256);
        gDPPipeSync(D_800D0510++);
        gDPSetTile(D_800D0510++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
        gDPSetTileSize(D_800D0510++, G_TX_RENDERTILE, 0, 0, (32 - 1) << G_TEXTURE_IMAGE_FRAC, (32 - 1) << G_TEXTURE_IMAGE_FRAC);
        gDPSetTileSize(D_800D0510++, 0, (u32)(s * 4.0f), (u32)(t * 4.0f), (u32)((s + 31.0f) * 4.0f), (u32)((t + 31.0f) * 4.0f));
        Gfx_LoadMultiBlock(pix + hdr[0] * step * i, 0x100, 1, 4, *(u8 *)((u8 *)hdr + 5), hdr[0], step, 1, 0, 2, 2, 0, 0, 0, 0);
        GfxRect_DrawTextured(arg2, arg3 + i * step, hdr[0], h, 0, 0, 0x400, 0x400, 0x100000);
        remaining -= h;
    }
}

/* Draws a gate's vertically sliding shutter door clipped to cut = counter * h / 10 in 4-bit horizontal strips, picking the alternate 'R-2' shutter texture from archive 9 when Round 2 is toggled on. */
void AreaSelect_DrawGateShutter(u8 *arg0, s32 arg1, s16 arg2, s32 arg3, s32 arg4) {
    s32 pad1;
    u16 *tex2;
    s16 x;
    s32 rows;
    u8 *img2;
    s32 w;
    u8 *base;
    s32 rem;
    s32 n;
    u8 *img;
    u8 *c;
    s32 i;
    s32 cut;
    s32 y;
    u16 tw;
    s32 pad2;
    u16 *tex;

    base = sAreaConfigs + arg1 * 52;
    tex = (u16 *)ResourceManager_GetTexture(8, *(u16 *)(base + 0xA));
    w = AreaSelect_CalcStripHeight(tex[0], 0x1000);
    cut = *(s16 *)((u8 *)&sGatePanelStates + arg1 * 24) * tex[1] / 10;
    rem = tex[1] - cut;
    n = AreaSelect_DivCeil(cut, w);
    img = Texture_GetData((u8 *)tex);
    tex2 = NULL;
    if (arg4 && *(s16 *)(base + 6) != -1) {
        tex2 = (u16 *)ResourceManager_GetTexture(9, *(s16 *)(base + 6));
    }
    if (tex2 == NULL) {
        tex2 = (u16 *)ResourceManager_GetTexture(*(u16 *)(arg0 + 0x24), *(u16 *)(arg0 + 0x26));
    }
    c = arg0 + 0x2C;
    img2 = Texture_GetData((u8 *)tex2);
    gSPDisplayList(D_800D0510++, D_80094EC0);
    gDPSetEnvColor2(D_800D0510++, c[0], c[1], c[2], 0xFF);
    if (n > 0) {
        x = arg2;
        arg2 = 0; // FAKE
        i = 0;
        y = arg3;
        do {
            rows = (w > cut) ? cut : w;
            tw = tex2[0];
            Gfx_LoadMultiBlock((u8 *)(tw * rem / 2 + (s32)img2 + tw * w * i / 2), 0, 0, ((u8 *)tex2)[4], ((u8 *)tex2)[5],
                          tw, w, 1, 0, 2, 2, 0, 0, 0, 0);
            Gfx_LoadMultiBlock((u8 *)((s32)img + tex[0] * w * i / 2), 0x100, 1, ((u8 *)tex)[4], ((u8 *)tex)[5], tex[0], w, 1, 0, 2, 2,
                          0, 0, 0, 0);
            GfxRect_DrawTextured(x, y, *(s16 *)tex, rows, 0, 0, 0x400, 0x400, 0x100000);
            y += w;
            cut -= rows;
        } while (++i < n);
    }
}

/* Init callback for the 'eran' ('Please Select') prompt text node. Saves the node pointer to sSceneHeader.unk_08 and hides it during normal tree traversal so AreaSelect_DrawPromptTextNode draws it on top. */
s32 AreaSelect_TitleTextNodeCb(s32 arg0, void *arg1) {
    switch (arg0) {
    case 0:
        sPromptTextNode = arg1;
        *(u16 *)((u8 *)arg1 + 2) &= 0xFFFD;
        break;
    case 1:
        break;
    default:
        break;
    }
    return 0;
}

/* UI callback for the 'c_r_' yellow C-Right button icon. Visible only when sRound2Unlocked (D_8220DA10) != 0. */
s32 AreaSelect_RoundToggleIconNodeCb(s32 arg0, void *arg1) {
    if (arg0 != 0 && arg0 == 1) {
        if (sRound2Unlocked != 0) {
            *(u16 *)((u8 *)arg1 + 2) |= 2;
        } else {
            *(u16 *)((u8 *)arg1 + 2) &= 0xFFFD;
        }
    }
    return 0;
}

/* UI callback for the 'st_m' mode label beside 'c_r_'. Visible when sRound2Unlocked != 0; switches text entry between 0x44 (Round 1) and 0x45 ('STADIUM ROUND 2'). */
s32 AreaSelect_RoundToggleTextNodeCb(s32 arg0, void *arg1) {
    if (arg0 != 0 && arg0 == 1) {
        if (sRound2Unlocked != 0) {
            *(u16 *)((u8 *)arg1 + 2) |= 2;
            if (*(s16 *)((u8 *)sSceneContext->unk_20) == 0) {
                *(u16 *)((u8 *)arg1 + 0x32) = 0x44;
            } else {
                *(u16 *)((u8 *)arg1 + 0x32) = 0x45;
            }
        } else {
            *(u16 *)((u8 *)arg1 + 2) &= 0xFFFD;
        }
    }
    return 0;
}

