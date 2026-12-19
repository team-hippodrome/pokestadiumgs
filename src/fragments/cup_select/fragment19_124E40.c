#include "global.h"
#include "fragment19.h"
#include "44E70.h"
#include "audio_cue_dispatch.h"
#include "38A00.h"
#include "3A00.h"
#include "3D630.h"
#include "3FBE0.h"
#include "3280.h"
#include "4CC20.h"
#include "geo.h"


/* Adds two Vec2s screen-space vectors component-wise (arg0 = arg1 + arg2). */
void CupSelect_AddVec2s(Vec2s *arg0, Vec2s *arg1, Vec2s *arg2) { arg0->x = arg1->x + arg2->x; arg0->y = arg1->y + arg2->y; }

/* Computes a 45-frame periodic 0..255 trapezoidal highlight intensity waveform from frame counter arg0. */
s32 CupSelect_ComputeHighlightPulse(u32 arg0) {
    s32 value = arg0 % 45;
    s32 result;

    if (value < 5) {
        result = value * 255 / 5;
    } else if (value < 10) {
        result = 255;
    } else if (value < 40) {
        result = 255 - (value * 255 - 2550) / 30;
    } else {
        result = 0;
    }
    return result;
}

extern f32 (*D_8160BD18)(f32);
extern f32 (*D_8160BD1C)(f32);
/* Advances one division banner's cosine-eased slide animation (state 1: slide-in, 3: cancel slide-out, 4: confirm split-exit). */
void CupSelect_UpdateBannerSlide(u8 *arg0) {
    s32 pad; // FAKE
    f32 ratio;
    f32 cos_ratio;

    switch (*(u16 *)(arg0 + 0x2D4)) {
    case 1: {
        s32 max = sBannerSlideInFrames;
        *(s16 *)(arg0 + 0x2D6) += 1;
        if (*(s16 *)(arg0 + 0x2D6) < max) {
            ratio = (f32)*(s16 *)(arg0 + 0x2D6) / (f32)max;
            cos_ratio = D_8160BD18(ratio);
            *(s16 *)(arg0 + 0x2DE) = (s16)(s32)(((f32)*(s16 *)(arg0 + 0x2E6) - (f32)*(s16 *)(arg0 + 0x2E6) * cos_ratio) + (D_8160BD18(ratio) * (f32)*(s16 *)(arg0 + 0x2E6) < (f32)*(s16 *)(arg0 + 0x2E6) ? 0.5f : -0.5f));
            cos_ratio = D_8160BD1C(ratio);
            *(s16 *)(arg0 + 0x2E0) = (s16)(s32)(((f32)*(s16 *)(arg0 + 0x2E8) - (f32)*(s16 *)(arg0 + 0x2E8) * cos_ratio) + (D_8160BD1C(ratio) * (f32)*(s16 *)(arg0 + 0x2E8) < (f32)*(s16 *)(arg0 + 0x2E8) ? 0.5f : -0.5f));
        } else {
            *(s16 *)(arg0 + 0x2D4) = 2;
            *(s16 *)(arg0 + 0x2DE) = 0;
            *(s16 *)(arg0 + 0x2E0) = 0;
            if (*(s16 *)(arg0 + 0x2DC) != 0) {
                func_800226C0(0xB0);
            }
        }
        break;
    }
    case 3: {
        s32 max = sBannerSlideOutFrames;
        *(s16 *)(arg0 + 0x2D6) += 1;
        if (*(s16 *)(arg0 + 0x2D6) < max) {
            ratio = (f32)*(s16 *)(arg0 + 0x2D6) / (f32)max;
            cos_ratio = D_8160BD18(ratio);
            *(s16 *)(arg0 + 0x2DE) = (s16)(s32)((f32)*(s16 *)(arg0 + 0x2E6) * cos_ratio + (0.0f < (f32)*(s16 *)(arg0 + 0x2E6) * D_8160BD18(ratio) ? 0.5f : -0.5f));
            cos_ratio = D_8160BD1C(ratio);
            *(s16 *)(arg0 + 0x2E0) = (s16)(s32)((f32)*(s16 *)(arg0 + 0x2E8) * cos_ratio + (0.0f < (f32)*(s16 *)(arg0 + 0x2E8) * D_8160BD1C(ratio) ? 0.5f : -0.5f));
        } else {
            *(s16 *)(arg0 + 0x2D4) = 0;
            *(s16 *)(arg0 + 0x2DE) = 0;
            *(s16 *)(arg0 + 0x2E0) = 0;
        }
        break;
    }
    case 4: {
        s32 max = sBannerConfirmExitFrames;
        *(s16 *)(arg0 + 0x2D6) += 1;
        if (*(s16 *)(arg0 + 0x2D6) < max) {
            ratio = (f32)*(s16 *)(arg0 + 0x2D6) / (f32)max;
            cos_ratio = D_8160BD18(ratio);
            *(s16 *)(arg0 + 0x2DE) = (s16)(s32)((f32)*(s16 *)(arg0 + 0x2EA) * cos_ratio + (0.0f < (f32)*(s16 *)(arg0 + 0x2EA) * D_8160BD18(ratio) ? 0.5f : -0.5f));
            cos_ratio = D_8160BD1C(ratio);
            *(s16 *)(arg0 + 0x2E0) = (s16)(s32)((f32)*(s16 *)(arg0 + 0x2EC) * cos_ratio + (0.0f < (f32)*(s16 *)(arg0 + 0x2EC) * D_8160BD1C(ratio) ? 0.5f : -0.5f));
        } else {
            *(s16 *)(arg0 + 0x2D4) = 0;
            *(s16 *)(arg0 + 0x2DE) = *(s16 *)(arg0 + 0x2EA);
            *(s16 *)(arg0 + 0x2E0) = *(s16 *)(arg0 + 0x2EC);
        }
        break;
    }
    case 0:
    case 2:
        break;
    }
}


extern void *Vec3f_SetComponentsDuplicate(void *, f32, f32, f32);


/* Geo node callback for each division banner's circular plate model; updates slide, locked/unlocked alpha, transform, and scale. */
s32 CupSelect_BannerPlateNodeCallback(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    u8 padding[0xC]; /* FAKE: only claims stack so the frame is 0x50; without it the frame is 0x48 and the score is 27 */
    s32 index;
    u8 *record;
    Vec2s result;
    f32 scale;
    Vec2s *result_dst = &sSelectedBannerPos;

    index = ((s32)arg1->unk_000.unk_14);
    switch (arg0) {
    case 0:
        /* Per-instance flag array: one s16 flag per 0x2F0-byte slot. */
        *(s16 *)((u8 *)sDivisionBanner0RotZ + index * 0x2F0) = 0;
        break;
    case 2:
        /* Records start 8 bytes past sBannerState's header fields. */
        record = sBannerState + index * 0x2F0 + 8;
        CupSelect_UpdateBannerSlide(record);
        if (*(s16 *)(record + 0x2D4) != 0) {
            /* Index-dependent alpha written to arg1->materialAlpha (+0x1D). */
            if (index < *(s16 *)sBannerState) {
                arg1->materialAlpha = 0xFF;
            } else {
                arg1->materialAlpha = 0x80;
            }
            /* CupSelect_AddVec2s sums two Vec2s near the end of the record. */
            CupSelect_AddVec2s(&result, (Vec2s *)(record + 0x2DE), (Vec2s *)(record + 0x2E2));
            /* Screen position: 320/240 is the screen centre, -579 the fixed depth. */
            Vec3f_SetComponentsDuplicate( (void *)&arg1->unk_024,
                                         (f32)result.x - 320.0f,
                                         240.0f - (f32)result.y,
                                         -579.0f);
            arg1->unk_01E.z = *(s16 *)(record + 0x2DA);
            if (CupSelect_GetDivisionCursor() != index) {
                scale = 1.0f;
            } else {
                /* Only the entry CupSelect_GetDivisionCursor reports as current updates sSelectedBannerPos. */
                scale = 1.05f;
                *result_dst = result;
            }
            Vec3f_SetComponentsDuplicate( (void *)&arg1->unk_030, scale, scale, scale);
        }
        break;
    }
    return 0;
}

extern void *Vec3f_SetComponentsDuplicate(void *, f32, f32, f32);
// The return type must also be applied to the file-scope declaration at
// fragment19_124E40.c:30; Vec3f_SetComponentsDuplicate returns its first argument.


/* Geo node callback for each division banner's text label model; increments pulse timer on index 0 and mirrors plate transform/alpha. */
s32 CupSelect_BannerLabelNodeCallback(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    // 0x2F0-byte records addressed from sBannerState.
    typedef struct { u8 bytes[0x2F0]; } Record;
    s32 result; // FAKE: never referenced; its slot moves position to 0x34 and makes the frame 0x48. Without it the differ scores 39 (frame 0x40).
    s32 selected_index = ((s32)arg1->unk_000.unk_14);
    s32 current_index;
    Record *entry;
    Vec2s position;
    f32 scale;
    u8 *base = sBannerState;
    u16 *counter = &sBannerPulseFrame;

    entry = (Record *)(base + 8 + selected_index * sizeof(Record));
    if ((arg0 != 0) && (arg0 == 2)) {
        if (selected_index == 0) {
            (*counter) += 1;
        }
        if (*(s16 *)((u8 *)entry + 0x2D4) != 0) {
            if (selected_index < *(s16 *)base) {
                arg1->materialAlpha = 0xFF;
            } else {
                arg1->materialAlpha = 0x80;
            }
            CupSelect_AddVec2s(&position, (Vec2s *)((u8 *)entry + 0x2DE), (Vec2s *)((u8 *)entry + 0x2E2));
            Vec3f_SetComponentsDuplicate( (void *)&arg1->unk_024, (f32)position.x - 320.0f, 240.0f - (f32)position.y, -579.0f);
            arg1->unk_01E.z = *(s16 *)((u8 *)entry + 0x2DA);
            current_index = CupSelect_GetDivisionCursor();
            if (current_index != selected_index) {
                scale = 1.0f;
            } else {
                scale = 1.05f;
            }
            Vec3f_SetComponentsDuplicate((u8 *)arg1 + 0x30, scale, scale, scale);
        }
    }
    return 0;
}

extern void *Vec3f_SetComponentsDuplicate(void *, f32, f32, f32);
extern Vec2s sBannerCursorOffset;
extern Vec2s sSelectedBannerPos;
extern u8 sDivisionBanner0State[];
extern void CupSelect_AddVec2s(Vec2s *arg0, Vec2s *arg1, Vec2s *arg2);
/* Geo node callback for the active division's pulsing glow halo; tracks sSelectedBannerPos at 1.1x scale. */
s32 CupSelect_BannerCursorNodeCallback(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    u8 padding[0x14]; // FAKE: reserves stack frame size
    Vec2s sp20;
    s32 temp_v0;

    temp_v0 = CupSelect_GetDivisionCursor();
    if ((arg0 != 0) && (arg0 == 2) && (*(s16 *)(sDivisionBanner0State + (temp_v0 * 0x2F0)) != 0)) {
        CupSelect_AddVec2s(&sp20, &sBannerCursorOffset, &sSelectedBannerPos);
        Vec3f_SetComponentsDuplicate( (void *)&arg1->unk_024,
                                      (f32)sp20.x - 320.0f,
                                      240.0f - (f32)sp20.y,
                                      -579.0f);
        Vec3f_SetComponentsDuplicate( (void *)&arg1->unk_030, 1.1f, 1.1f, 1.1f);
    }
    return 0;
}

extern Gfx *Gfx_AllocDisplayList(s32);
extern void func_800459AC(u8 *, u8, u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#define gDPPrim2(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_SETPRIMCOLOR, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8)); _g->words.w1 = (_SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(r, 24, 8) | _SHIFTL(a, 0, 8)); }
#define gDPEnv2(pkt, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(G_SETENVCOLOR, 24, 8); _g->words.w1 = (unsigned int)(_SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(r, 24, 8) | _SHIFTL(a, 0, 8)); }


/* Draws a TextureRenderHeader banner plate or label sprite as horizontal TMEM-sized vertex strips using sBannerSpriteSetupDlist. */
void CupSelect_DrawBannerSprite(s32 x, s32 y, void *texture, u8 *colorTop, u8 *colorBottom, s32 alpha) {
    s32 width;
    Vtx *vertices;
    s32 rows_per_chunk;
    s32 chunk_count;
    s32 remaining_height;
    u8 *chunk;
    s32 i;
    s32 chunk_height;
    s16 dy;
    s32 right_edge;
    u8 *base;

    width = ((TextureRenderHeader *) texture)->width;
    remaining_height = ((TextureRenderHeader *) texture)->height;
    rows_per_chunk = func_80046540(width, 0x1000);
    chunk_count = func_800464F8(remaining_height, rows_per_chunk);
    vertices = Gfx_AllocDisplayList((chunk_count * 4) * (sizeof(Vtx)));
    base = func_8004CA60(texture);
    if (vertices != 0) {
        gSPDisplayList(D_800D0510++, sBannerSpriteSetupDlist);
        gDPPrim2(D_800D0510++, 0, 0, ((u8 *) colorTop)[0], ((u8 *) colorTop)[1], ((u8 *) colorTop)[2], 0xFF);
        gDPEnv2(D_800D0510++, ((u8 *) colorBottom)[0], ((u8 *) colorBottom)[1], ((u8 *) colorBottom)[2],
                alpha);
        for (i = 0; i < chunk_count; i++) {
            chunk_height = (remaining_height < rows_per_chunk) ? (remaining_height) : (rows_per_chunk);
            right_edge = x + width;
            chunk = base + (i * (width * rows_per_chunk));
            dy = y - chunk_height;
            Gfx_SetVertexAttributes(vertices, (s16) x, (s16) y, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 1, (s16) x, (s16) dy, 0, 0, (s16) (chunk_height << 5), 0xFF, 0xFF,
                                    0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 2, (s16) right_edge, (s16) dy, 0, (s16) (width << 5),
                                    (s16) (chunk_height << 5), 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 3, (s16) right_edge, (s16) y, 0, (s16) (width << 5), 0, 0xFF, 0xFF,
                                    0xFF, 0xFF);
            func_800459AC(chunk, ((TextureRenderHeader *) texture)->format, ((TextureRenderHeader *) texture)->size,
                          width, chunk_height, 1, 0, 2, 2, 0, 0, 0, 0);
            gSPVertex(D_800D0510++, vertices, 4, 0);
            gSP2Triangles(D_800D0510++, 0, 1, 2, 0, 0, 2, 3, 0);
            remaining_height = remaining_height - chunk_height;
            y -= chunk_height;
            vertices += 4;
        }
    }
}

extern u8 sPokeCupBannerPlateColors[];
extern u8 sPokeCupHighlightColors[];
extern u8 sChallengeCupBannerPlateColors[];
extern u8 sChallengeCupHighlightColors[];
extern u16 sBannerPulseFrame;
extern s16 sBannerStyle;

extern s32 CupSelect_GetDivisionCursor(void);
extern s32 CupSelect_ComputeHighlightPulse(u32);
extern void CupSelect_DrawBannerSprite(s32, s32, void *, u8 *, u8 *, s32);
extern void func_8003CD84(void);


/* Geo display-list callback drawing a division banner's circular plate (0x49, 2) with cup-themed palette and highlight pulse. */
s32 CupSelect_DrawBannerPlateCallback(s32 arg0, s32 arg1) {
    s32 palette_index;
    s32 blend;
    u8 *target_color;
    u8 color[3];
    u8 shade[3];
    u8 *palette;
    void *sprite;
    // FAKE: unused; IDO places color[3]/shade[3] at 0x40/0x3C only in a 0x50 frame. Score without this line: 196.
    u8 padding[12];

    if ((arg0 != 0) && (arg0 == 5)) {
        palette_index = ((s32)D_8009491C->unk_000.unk_14);
        if (CupSelect_GetDivisionCursor() != palette_index) {
            blend = 0;
        } else {
            blend = CupSelect_ComputeHighlightPulse(sBannerPulseFrame);
        }
        if (sBannerStyle == 1) {
            palette = sPokeCupBannerPlateColors + palette_index * 3;
            target_color = sPokeCupHighlightColors;
        } else {
            palette = sChallengeCupBannerPlateColors + palette_index * 3;
            target_color = sChallengeCupHighlightColors;
        }
        color[0] = palette[0] + ((target_color[0] - palette[0]) * blend) / 0xFF;
        color[1] = palette[1] + ((target_color[1] - palette[1]) * blend) / 0xFF;
        color[2] = palette[2] + ((target_color[2] - palette[2]) * blend) / 0xFF;
        shade[0] = (target_color[3] * blend) / 0xFF;
        shade[1] = (target_color[4] * blend) / 0xFF;
        shade[2] = (target_color[5] * blend) / 0xFF;
        sprite = func_8004C990(0x49, 2);
        CupSelect_DrawBannerSprite(-((s32)*(u16 *)((u8 *)sprite + 0) / 2),
                      (s32)*(u16 *)((u8 *)sprite + 2) / 2,
                      sprite, color, shade,
                      D_8009491C->materialAlpha);
        func_8003CD84();
    }
    return 0;
}

extern u8 sPokeCupBannerLabelColor[];
extern u8 sChallengeCupBannerLabelColor[];
extern u8 sPokeCupHighlightColors[];
extern u8 sChallengeCupHighlightColors[];
extern u8 sDivisionBanner0Texture[];
extern u16 sBannerPulseFrame;
extern s16 sBannerStyle;
extern s32 CupSelect_GetDivisionCursor(void);
extern s32 CupSelect_ComputeHighlightPulse(u32);
extern void CupSelect_DrawBannerSprite(s32, s32, void *, u8 *, u8 *, s32);

/* Geo display-list callback drawing a division banner's ball-class label texture 7px below plate center. */
s32 CupSelect_DrawBannerLabelCallback(s32 arg0, s32 arg1) {
    s32 sp4C;
    // FAKE: never read or written; occupies the two 4-byte slots that move sp4C from 0x44 to 0x4C and grow the frame to 0x50. Score without both: 42.
    s32 pad0;
    s32 pad1;
    s32 weight;
    u8 *prim;
    u8 *env;
    s32 max;
    u16 *coords;
    u8 sp2C[4];
    u8 sp28[4];

    if ((arg0 != 0) && (arg0 == 5)) {
        sp4C = ((s32)D_8009491C->unk_000.unk_14);
        if (CupSelect_GetDivisionCursor() != sp4C) {
            weight = 0;
        } else {
            weight = CupSelect_ComputeHighlightPulse(sBannerPulseFrame);
        }
        if (sBannerStyle == 1) {
            prim = sPokeCupBannerLabelColor;
            env = sPokeCupHighlightColors;
        } else {
            prim = sChallengeCupBannerLabelColor;
            env = sChallengeCupHighlightColors;
        }
        max = 255;
        coords = (u16 *)*(u32 *)(sDivisionBanner0Texture + (sp4C * 0x2F0));
        sp2C[0] = prim[0] + (env[0] - prim[0]) * weight / max;
        sp2C[1] = prim[1] + (env[1] - prim[1]) * weight / max;
        sp2C[2] = prim[2] + (env[2] - prim[2]) * weight / max;
        sp28[0] = env[3] * weight / max;
        sp28[1] = env[4] * weight / max;
        sp28[2] = env[5] * weight / max;
        CupSelect_DrawBannerSprite(-((s32)coords[0] / 2), (s32)coords[1] / 2 - 7, coords, sp2C, sp28, D_8009491C->materialAlpha);
        func_8003CD84();
    }
    return 0;
}

extern Gfx *Gfx_AllocDisplayList(s32);
extern void func_800459AC(u8 *, u8, u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
// Texture data begins after this eight-byte header; same layout as TextureRenderHeader
// in src/4CC20.c.
//@src/4CC20.c


// Packs standard RGBA8888 (R<<24 | G<<16 | B<<8 | A) while evaluating g, b, r, a
// in the exact order that matches IDO instruction scheduling.
#define gDPSetPrimColor2(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_SETPRIMCOLOR, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8)); _g->words.w1 = (_SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(r, 24, 8) | _SHIFTL(a, 0, 8)); }
#define gDPSetEnvColor2(pkt, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(G_SETENVCOLOR, 24, 8); _g->words.w1 = (unsigned int)(_SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(r, 24, 8) | _SHIFTL(a, 0, 8)); }

// Draws a width x height texture at (x, y) as horizontal strips. func_80046540 returns
// how many even rows of this width fit in one 0x1000-texel TMEM tile, and func_800464F8
// rounds the height up to that strip size, so a tall texture is drawn as one four-vertex
// quad per strip with that strip's pixels uploaded by func_800459AC.
//
// The parameters are void * to agree with this file's forward declaration of
// CupSelect_DrawCursorGlowSprite; the texture header is reached through casts rather than through a
// typed local copy, because an extra local shifts the frame from 0xC8 to 0xCC bytes.

/* Draws the cursor highlight glow texture as horizontal TMEM-sized vertex strips using sCursorGlowSetupDlist. */
void CupSelect_DrawCursorGlowSprite(s32 x, s32 y, void *texture, void *colorTop, void *colorBottom, s32 alpha) {
    s32 width;
    Vtx *vertices;
    s32 rows_per_chunk;
    s32 chunk_count;
    s32 remaining_height;
    u8 *chunk;
    s32 i;
    s32 chunk_height;
    s16 dy;
    s32 right_edge;
    u8 *base;

    width = ((TextureRenderHeader *) texture)->width;
    remaining_height = ((TextureRenderHeader *) texture)->height;
    rows_per_chunk = func_80046540(width, 0x1000);
    chunk_count = func_800464F8(remaining_height, rows_per_chunk);
    vertices = Gfx_AllocDisplayList((chunk_count * 4) * (sizeof(Vtx)));
    base = func_8004CA60(texture);
    if (vertices != 0) {
        gSPDisplayList(D_800D0510++, sCursorGlowSetupDlist);
        gDPSetPrimColor2(D_800D0510++, 0, 0, ((u8 *) colorTop)[0], ((u8 *) colorTop)[1], ((u8 *) colorTop)[2], 0xFF);
        gDPSetEnvColor2(D_800D0510++, ((u8 *) colorBottom)[0], ((u8 *) colorBottom)[1], ((u8 *) colorBottom)[2],
                        alpha);
        for (i = 0; i < chunk_count; i++) {
            chunk_height = (remaining_height < rows_per_chunk) ? (remaining_height) : (rows_per_chunk);
            // Right edge of the strip quad. Kept as a named s32: writing x + width inline
            // in the two vertex calls that use it changes the register allocation.
            right_edge = x + width;
            chunk = base + (i * (width * rows_per_chunk));
            dy = y - chunk_height;
            Gfx_SetVertexAttributes(vertices, (s16) x, (s16) y, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 1, (s16) x, (s16) dy, 0, 0, (s16) (chunk_height << 5), 0xFF, 0xFF,
                                    0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 2, (s16) right_edge, (s16) dy, 0, (s16) (width << 5),
                                    (s16) (chunk_height << 5), 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 3, (s16) right_edge, (s16) y, 0, (s16) (width << 5), 0, 0xFF, 0xFF,
                                    0xFF, 0xFF);
            func_800459AC(chunk, ((TextureRenderHeader *) texture)->format, ((TextureRenderHeader *) texture)->size,
                          width, chunk_height, 1, 0, 2, 2, 0, 0, 0, 0);
            gSPVertex(D_800D0510++, vertices, 4, 0);
            gSP2Triangles(D_800D0510++, 0, 1, 2, 0, 0, 2, 3, 0);
            remaining_height = remaining_height - chunk_height;
            y -= chunk_height;
            vertices += 4;
        }
    }
}

/* Geo display-list callback drawing the pulsing cursor glow halo (0x49, 0) around the active division banner. */
s32 CupSelect_DrawBannerCursorCallback(s32 arg0, s32 arg1) {
    u8 *var_a3;
    s32 temp_v1;
    u16 *coords;

    if ((arg0 != 0) && (arg0 == 5)) {
        temp_v1 = CupSelect_ComputeHighlightPulse(sBannerPulseFrame);
        if (sBannerStyle == 1) {
            var_a3 = sPokeCupHighlightColors;
        } else {
            var_a3 = sChallengeCupHighlightColors;
        }
        coords = (u16 *)sBannerCursorTexture;
        CupSelect_DrawCursorGlowSprite(-((s32)coords[0] / 2), (s32)coords[1] / 2, coords, var_a3, var_a3 + 3, temp_v1);
        GeoRender_ApplyMaterialState();
    }
    return 0;
}

extern void *func_80040E80(void *, void *);
extern void func_80037E3C(void *, void *, s32);
extern u8 sBannerPlateGeoLayout[];
extern u8 sBannerLabelGeoLayout[];
extern u8 sBannerCursorGeoLayout[];
extern s16 sBannerLabelTextureIds[][2];
extern s16 sBannerBasePositions[][2];
extern u8 sBannerCursorModel[];
extern u16 sBannerPulseFrame;
extern u8 *sBannerCursorTexture;
extern s32 CupSelect_BannerLabelNodeCallback(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
extern s32 CupSelect_BannerCursorNodeCallback();

extern Rec_823053A8 sDivisionBanners[4];
/* Initializes the four 3D ball-class division banners and shared cursor glow model on Cup Select entry. */
void CupSelect_InitBanners(void) {
    static struct { s16 unk_0; s16 unk_2; s16 unk_4; s16 unk_6; } sBannerStateHeader;
    s32 pad; // FAKE: reserves stack slot
    u8 *pool;
    void *sp4C;
    void *sp48;
    void *sp44;
    s32 i;
    Rec_823053A8 *rec;
    s16 *bb;
    void *f1;
    void *f2;

    _bzero(&sBannerStateHeader, 0xBC8);
    sBannerStateHeader.unk_2 = 0;
    sBannerStateHeader.unk_4 = 0;
    pool = MainPool_AllocState(main_pool_get_available(), 0);
    sp4C = func_80040E80(pool, sBannerPlateGeoLayout);
    sp48 = func_80040E80(pool, sBannerLabelGeoLayout);
    sp44 = func_80040E80(pool, sBannerCursorGeoLayout);
    MainPool_FinalizeAllocation(pool);
    for (i = 0; i < 4; i++) {
        bb = sBannerLabelTextureIds[i];
        f1 = CupSelect_BannerPlateNodeCallback;
        f2 = CupSelect_BannerLabelNodeCallback;
        rec = &sDivisionBanners[i];
        func_8003F018(rec->obj);
        func_80037E3C(rec->obj, f1, i);
        func_8003F114(rec->obj, 0, -1, sp4C);
        func_8003F018(rec->obj2);
        func_80037E3C(rec->obj2, f2, i);
        func_8003F114(rec->obj2, 0, -1, sp48);
        rec->unk_2D0 = func_8004C990(bb[0], bb[1]);
        rec->unk_2D4 = 0;
        rec->unk_2D8 = 0;
        rec->unk_2DC = i;
        rec->unk_2DE = 0x280;
        rec->unk_2E0 = -0x1E0;
        rec->unk_2E2 = sBannerBasePositions[i][0];
        rec->unk_2E4 = sBannerBasePositions[i][1];
        rec->unk_2E6 = 0x280;
        rec->unk_2E8 = -0x1E0;
        rec->unk_2EA = -0x280;
        if ((i & 1) == 0) {
            rec->unk_2EC = -0x1E0;
        } else {
            rec->unk_2EA = 0x280;
            rec->unk_2EC = 0x1E0;
        }
    }
    sBannerPulseFrame = 0;
    func_8003F018(sBannerCursorModel);
    func_80037E3C(sBannerCursorModel, CupSelect_BannerCursorNodeCallback, 0);
    func_8003F114(sBannerCursorModel, 0, -1, sp44);
    sBannerCursorTexture = func_8004C990(0x49, 0);
}



// Starts the banners' slide-in one after another (every sBannerSlideInStaggerFrames frames); state 2 once all are shown.
/* Steps controller state 1: launches banner slide-ins every 4 frames (SFX 0xAF) until all four settle in state 2. */
void CupSelect_StepBannersSlideIn(u8 *arg0) {
    s32 var_s1;
    s32 var_s2;
    s32 var_s6;
    s32 var_v0;
    u8 *temp_s3;
    u8 *var_s0;

    *((s16 *) (arg0 + 6)) = (*((s16 *) (arg0 + 6))) + 1;
    var_s6 = 1;
    var_s2 = (*(s16 *) (arg0 + 6)) / sBannerSlideInStaggerFrames;
    // Written after the division.  With the addition textually first, as1
    // substitutes $4 for $fp in `addiu $16,$30,8` and the saved-register copy
    // becomes `addiu s0,a0,8`; the division expands to a trapping sequence
    // that ends the propagation window, giving the target's `addiu s0,fp,8`.
    var_s0 = arg0 + 8;
    temp_s3 = (var_s2 * 0x2F0) + arg0 + 8;
    var_s1 = 0;
    // Shares the `do` line: the zero initialization then carries the loop's
    // .loc and as1 schedules it after the loop-invariant li group, at 0x5660.
    // On a line of its own it lands at 0x5650, before the li group.
    var_v0 = 0; do {
        if ((temp_s3 >= var_s0) && ((*((s16 *) (var_s0 + 0x2D4))) == 0)) {
            *((s16 *) (var_s0 + 0x2D4)) = 1;
            *((s16 *) (var_s0 + 0x2D6)) = 0;
            func_800226C0(0xAF);
            // FAKE: dead store, read only by the empty comparison below; it
            // keeps var_v0's zero initialization from being deleted, which
            // supplies the target's `or v0,zero,zero`.  Score without: 100.
            var_v0 = var_s1;
        }
        // FAKE: emits no instructions, but keeps var_s2's web loop-carried so
        // the quotient stays in s2 across the jal instead of taking v0.
        // Score without: 647.
        var_s2 ^= 0;
        var_s1 += 0x2F0;
        if ((*((s16 *) (var_s0 + 0x2D4))) != 2) {
            var_s6 = 0;
        }
        var_s0 += 0x2F0;
    } while (var_s1 != 0xBC0);
    // karodo: never taken (var_v0 is 0 or a multiple of 0x2F0); it is the
    // reader that keeps var_v0 live.
    if (var_v0 == 2) {
    }
    if (var_s6 != 0) {
        *((s16 *) (arg0 + 2)) = 2;
        *((s16 *) (arg0 + 6)) = 0;
    }
}

// K&R definition: the second parameter is never read before it is written.
// It only reuses $a1 as scratch, the way the retail code does for its dead zero.
/* Steps controller state 3: launches reverse-order banner slide-outs every 4 frames (SFX 0xB1) until all hide. */
void CupSelect_StepBannersSlideOut(arg0, var_a1)
    u8 *arg0;
{
    s32 var_s1;
    s32 var_s2;
    s32 var_s6;
    s32 q;
    u8 *temp_s2;
    u8 *var_s0;

    *((s16 *) (arg0 + 6)) = (*((s16 *) (arg0 + 6))) + 1;
    var_s6 = 1;
    q = (*(s16 *) (arg0 + 6)) / sBannerSlideOutStaggerFrames;
    var_s2 = -q + 3;
    q = var_s2; // FAKE: a second def of q stops uopt folding (3 - q) * 0x2F0
    temp_s2 = (var_s2 * 0x2F0) + arg0 + 8;
    var_s0 = arg0 + 8; var_s1 = 0; var_a1 = 0; do {
        if ((var_s0 >= temp_s2) && ((*((s16 *) (var_s0 + 0x2D4))) == 2)) {
            *((s16 *) (var_s0 + 0x2D4)) = 3;
            *((s16 *) (var_s0 + 0x2D6)) = 0;
            func_800226C0(0xB1);
            var_a1 = var_s1; // FAKE
        }
        var_s1 += 0x2F0;
        if ((*((s16 *) (var_s0 + 0x2D4))) != 0) {
            var_s6 = 0;
        }
        var_s0 += 0x2F0;
    } while (var_s1 != 0xBC0);
    if (var_a1 == 2) { // FAKE
    }
    if (var_s6 != 0) {
        *((s16 *) (arg0 + 2)) = 0;
        *((s16 *) (arg0 + 6)) = 0;
    }
}

// Moves every shown banner to its place (state 4); the sound plays for banner 0.
/* Steps controller state 4: triggers simultaneous alternating diagonal split-exit on all four banners (SFX 0xB2). */
void CupSelect_StepBannersConfirmExit(u8 *arg0)
{
  s32 var_s2;
  s32 var_s6;
  u8 *var_s0;
  u8 *var_s1;
  var_s6 = 1;
  *((s16 *) (arg0 + 6)) = (*((s16 *) (arg0 + 6))) + 1;
  var_s0 = arg0 + 8;
  var_s1 = arg0;
  var_s2 = 0;
  do
  {
    if ((*((s16 *) (var_s1 + 0x2DC))) == 2)
    {
      *((s16 *) (var_s0 + 0x2D4)) = 4;
      *((s16 *) (var_s0 + 0x2D6)) = 0;
      if ((*((s16 *) (var_s0 + 0x2DC))) == 0)
      {
        func_800226C0(0xB2);
      }
 dummy_label_437240: ;
    }
    var_s2 += 0x2F0;
    var_s1 += 0x2F0;
    if ((*((s16 *) (var_s0 + 0x2D4))) != 0)
    {
      var_s6 = 0;
    }
    var_s0 += 0x2F0;
  }
  while (var_s2 != 0xBC0);
  if (var_s6 != 0)
  {
    *((s16 *) (arg0 + 2)) = 0;
    *((s16 *) (arg0 + 6)) = 0;
  }
}

extern void CupSelect_StepBannersSlideOut();
/* Per-frame dispatcher for the division banner controller state machine. */
void CupSelect_UpdateBanners(void) {
    switch ((*(s16 *)((u8 *)(sBannerState) + (2)))) {      /* irregular */
    case 1:
        CupSelect_StepBannersSlideIn(sBannerState);
        return;
    case 3:
        CupSelect_StepBannersSlideOut(sBannerState);
        return;
    case 4:
        CupSelect_StepBannersConfirmExit(sBannerState);
        /* fallthrough */
    case 0:
        return;
    }
}

/* Configures the division banner color style (1 = Poke Cup, 2 = Challenge Cup) and unlocked full-alpha count. */
void CupSelect_ConfigureBanners(u16 arg0, s32 arg1) {
    s16 *flag;
    s16 *state;
    flag = &sBannerAnimState;
    state = &sBannerStyle;
    switch (arg0) {
    case 1:
        *state = 1;
        break;
    case 2:
        *state = 2;
        break;
    default:
        // !bug: clears sBannerAnimState (*flag) instead of sBannerStyle (*state),
        // leaving the previous cup palette active.
        *flag = 0;
        break;
    }
    *(u16 *)sBannerState = arg1;
}

/* Starts the staggered slide-in of all four ball-class division banners. */
void CupSelect_StartBannersSlideIn(void) {
    *(s16 *)(sBannerState + 2) = 1;
    *(s16 *)(sBannerState + 6) = -1;
}

/* Starts the reverse-order cancel slide-out of all four ball-class division banners. */
void CupSelect_StartBannersSlideOut(void) {
    *(s16 *)(sBannerState + 2) = 3;
    *(s16 *)(sBannerState + 6) = -1;
}

/* Starts the simultaneous diagonal split-exit of all four ball-class division banners upon confirmation. */
void CupSelect_StartBannersConfirmExit(void) {
    *(s16 *)(sBannerState + 2) = 4;
    *(s16 *)(sBannerState + 6) = -1;
}

/* Returns 1 if all four division banners are fully shown on screen (state 2). */
s32 CupSelect_AreBannersShown(void) {
    s32 result = 0;
    if (sBannerAnimState == 2) result = 1;
    return result;
}

/* Returns 1 if all four division banners are hidden/idle (state 0). */
s32 CupSelect_AreBannersHidden(void) {
    s32 result = 0;
    if (sBannerAnimState == 0) result = 1;
    return result;
}
