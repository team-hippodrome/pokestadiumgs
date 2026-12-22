#include "global.h"
#include "fragment17.h"
#include "8470.h"
#include "4F800.h"
#include "47580.h"
#include "44E70.h"
#include "7A50.h"
#include "C180.h"
#include "4EE50.h"
#include "35D60.h"
#include "65820.h"
#include "controller.h"

/* Copies the 3-byte RGB glow color for Gen 1 game IDs 1..4 (Red #FF0000, Green #00FF00, Blue #0000FF, Yellow #FFFF00) into arg0; returns 1 on match, 0 otherwise. */
s32 AreaSelect_GetGen1GlowColor(u8 *arg0, u16 arg1) {
    typedef struct { u8 a, b, c; } Color;
    u8 *src = NULL;
    s32 result = 0;
    switch (arg1) {
    case 1: src = sGen1GlowColorRed; break;
    case 2: src = sGen1GlowColorGreen; break;
    case 3: src = sGen1GlowColorBlue; break;
    case 4: src = sGen1GlowColorYellow; break;
    }
    if (src != NULL) {
        *(Color *)arg0 = *(Color *)src;
        result = 1;
    }
    return result;
}

/* mkdraft:AreaSelect_FindFreeGbParticleSlot begin */
/* Scans the 30 12-byte sparkle particle slots starting at arg0 + 0x24 and returns the first inactive index, or -1 if full. */
s32 AreaSelect_FindFreeGbParticleSlot(void *arg0) {
    s32 i;
    s32 ret;

    ret = -1;
    for (i = 0; i != 30; i++) {
        if (*(s16 *)((u8 *)arg0 + 0x24 + i * 0xC) == 0) {
            ret = i;
            break;
        }
    }
    return ret;
}
/* mkdraft:AreaSelect_FindFreeGbParticleSlot end */

/* Initializes one Gen 1 sparkle particle at a random polar offset within radius 32 of the cartridge center using SINS/COSS tables, with random scale in [0.2, 0.5] and age 0. */
void AreaSelect_InitGbParticle(AreaSelectGbParticle *arg0, s32 arg1, s32 arg2) {
    u16 angle;
    f32 radius;
    s32 index;

    angle = guRandom() & 0xFFFF;
    radius = (s32)guRandom() % 33;
    arg0->unk0 = 1;
    arg0->unk2 = 0;
    arg0->unk4 = ((f32)((s32)guRandom() % 101) * sGbParticleScaleRange) / 100.0f + sGbParticleScaleMin;
    index = (s32)angle >> 4;
    arg0->unk8 = (s16)(s32)(D_80088E50[index] * radius + (f32)arg1);
    arg0->unkA = (s16)(s32)(D_80087E50[index] * radius + (f32)arg2);
}

extern s32 ResourceManager_GetTexture();
extern s32 Texture_LoadBlock(u8 *);
/* Increments the age of every active Gen 1 sparkle particle in a port's 30-slot pool and deactivates particles once age reaches 10 frames. */
void AreaSelect_UpdateGbParticles(u8 *arg0) {
    s32 i;
    AreaSelectGbParticle *particle;

    for (i = 0; i < 30; i++) {
        particle = (AreaSelectGbParticle *)(arg0 + 36) + i;
        if (particle->unk0 != 0) {
            particle->unk2++;
            if (particle->unk2 >= 10) {
                particle->unk0 = 0;
            }
        }
    }
}

/* Renders all active sparkle particles for a Gen 1 cartridge using texture archive 0x93 entry 0, setup DL sGbParticleSetupDL, and the Gen 1 RGB tint with alpha fading linearly from 255 to 0 over 10 frames. */
void AreaSelect_DrawGbParticles(void *arg0, u16 arg1) {
    u8 *cursor;
    f32 bias;
    u8 color[3];
    f32 width;
    f32 height;
    f32 scale;
    s32 draw_width;
    s32 alpha;
    s32 i;
    u16 *texture;
    AreaSelectGbParticle *particle;
    texture = (u16 *)ResourceManager_GetTexture(147, 0);
    AreaSelect_GetGen1GlowColor(color, arg1);
    gSPDisplayList(D_800D0510++, sGbParticleSetupDL);
    Texture_LoadBlock((u8 *)texture);
    cursor = arg0;
    for (i = 0; i < 30; i++) {
        particle = (AreaSelectGbParticle *)((u8 *)arg0 + 36) + i;
        if (particle->unk0 != 0) {
            alpha = 255 - particle->unk2 * 255 / 10;
            scale = particle->unk4 * 2.0f;
            width = (f32)(u32)texture[0] * scale;
            height = (f32)(u32)texture[1] * scale;
            bias = width > 0.0f ? 0.5f : -0.5f;
            draw_width = (s32)(bias + width);
            bias = height > 0.0f ? 0.5f : -0.5f;
            gDPPipeSync(D_800D0510++);
            {
                Gfx *packet = D_800D0510++;

                packet->words.w0 = _SHIFTL(G_SETPRIMCOLOR, 24, 8);
                packet->words.w1 = (_SHIFTL(color[1], 16, 8) | _SHIFTL(color[2], 8, 8)) | _SHIFTL(color[0], 24, 8) | (alpha & 0xFF);
            }
            if (particle->unk4 > 0.001f) {
                GfxRect_DrawTextured((s16)(s32)((f32)particle->unk8 - width / 2),
                    (s16)(s32)((f32)particle->unkA - height / 2),
                    draw_width, (s32)(bias + height), 0, 0,
                    (s16)(s32)(1024.0f / scale), (s16)(s32)(1024.0f / scale), 0);
            }
        }
    }
}

extern void _bzero(void *, s32);
/* Zeroes all 30 sparkle particle slots (360 bytes at arg0 + 36) for a single Gen 1 glow record. */
void AreaSelect_ClearGbParticles(u8* arg0) {
    _bzero(arg0 + 36, 360);
}

/* mkdraft:AreaSelect_AreGbParticlesFinished begin */

// Returns 1 when no slot of the four 0x18C-byte records at sGbGlowEffects is in use
// (each record holds 30 12-byte slots from +0x24, with an s16 at slot offset 0).
/* Returns 1 when every sparkle particle across all 4 controller-port glow records (120 slots total) is inactive; used to delay finishing the Game Pak Check exit. */
s32 AreaSelect_AreGbParticlesFinished(void) {
    s32 i;
    s32 j;
    s32 result;

    result = 1;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 30; j++) {
            if (*(s16 *)((u8 *)&sGbGlowEffects + i * 0x18C + 0x24 + j * 12) != 0) {
                result = 0;
                break;
            }
        }
    }
    return result;
}
/* mkdraft:AreaSelect_AreGbParticlesFinished end */

extern s32 ResourceManager_LoadTextureFile(s32);
/* Zeroes the 4-port Gen 1 glow/particle array (0x630 bytes at sGbGlowEffects) and preloads texture archives 0x95 (149, glow halo) and 0x93 (147, sparkle). */
void AreaSelect_InitGbGlowSystem(void) {
    _bzero(&sGbGlowEffects, 0x630);
    ResourceManager_LoadTextureFile(0x95);
    ResourceManager_LoadTextureFile(0x93);
}

/* Returns 1 if the low byte game ID is 1, 2, 3, or 4 (Pokemon Red, Green, Blue, or Yellow), else 0. */
s32 AreaSelect_IsGen1GameId(s32 a0){s32 v1=0;s32 *p=&a0;a0&=0xFF;if(a0==1||a0==2||a0==3||a0==4)v1=1;return v1;}

/* Starts the idle pulsing glow (state 1, scale 1.5, alpha 128, randomized timer in 0..23) when the port holds a Gen 1 cartridge. */
void AreaSelect_StartGbIdleGlow(void *arg0, s32 arg1)
{
  if (AreaSelect_IsGen1GameId(arg1 & 0xFF) != 0)
  {
    *((s16 *) (((u8 *) arg0) + 0)) = 1;
    *((s16 *) (((u8 *) arg0) + 2)) = (s16) (guRandom() % 24U);
    *((s16 *) (((u8 *) arg0) + 0xA)) = 0x80;
    *((f32 *) (((u8 *) arg0) + 0x10)) = 1.5f;
  }
  if (!arg1)
  {
  }
}

/* Transitions an idle Gen 1 glow record (state 1) into its confirm burst (state 2), snapshotting current alpha, white-blend, and scale and clearing old particles. */
void AreaSelect_StartGbBurstGlow(u8 *arg0, u8 arg1) { s32 result = AreaSelect_IsGen1GameId(arg1); *(u16 *)(arg0 + 4) = arg1; if (result != 0 && *(s16 *)arg0 == 1) { *(s16 *)arg0 = 2; *(s16 *)(arg0 + 2) = 0; *(s16 *)(arg0 + 8) = *(s16 *)(arg0 + 6); *(s16 *)(arg0 + 12) = *(s16 *)(arg0 + 10); *(f32 *)(arg0 + 20) = *(f32 *)(arg0 + 16); _bzero(arg0 + 36, 0x168); } }

#define ROUND_F(x) ((s32)((x) + ((0.0f < (x)) ? 0.5f : -0.5f)))

struct AreaSelectGbGlowRecord;
/* Advances a port's Gen 1 glow effect and returns its 0..255 white-flash blend factor. State 1 sine-pulses alpha 128..255 over 24 frames; state 2 ramps scale to 2.0 and blend to 255 over 4 frames while spawning 2 sparkles/frame. */
s32 AreaSelect_UpdateGbGlow(struct AreaSelectGbGlowRecord *arg0, s32 x, s32 y, u8 kind, s32 arg4) {
    s32 value;
    u32 frame;
    s32 i;
    s32 idx;
    s32 period;
    s32 duration;
    s32 slot;

    value = 0;
    *(u16 *)((u8 *)arg0 + 4) = kind;
    if (AreaSelect_IsGen1GameId(kind & 0xFF) == 0 && *(s16 *)arg0 != 0) {
        *(s16 *)arg0 = 0;
    }
    *(s16 *)((u8 *)arg0 + 0x1C) = ((u16 *)arg4)[0] / 2 + x;
    *(s16 *)((u8 *)arg0 + 0x1E) = ((u16 *)arg4)[1] / 2 + y;
    *(s16 *)((u8 *)arg0 + 0x20) = ((u16 *)arg4)[0] / 2 + x;
    *(s16 *)((u8 *)arg0 + 0x22) = y;
    switch (*(s16 *)arg0) {
        case 0:
            break;
        case 1:
            period = sGbGlowPulsePeriod;
            slot = period;
            *(u16 *)((u8 *)arg0 + 2) += 1;
            frame = *(u16 *)((u8 *)arg0 + 2) % slot;
            idx = (u16)((frame << 16) / slot - 0x4000) >> 4;
            *(f32 *)((u8 *)arg0 + 0x10) = 1.5f;
            *(s16 *)((u8 *)arg0 + 0xA) = ROUND_F((D_80087E50[idx] + 1.0f) * 0.5f * 127.0f) + 128;
            /* FAKE: `+ slot * 0` adds no code; without it uopt assigns case 1's
             * registers differently (20 instructions differ). */
            *(s16 *)((u8 *)arg0 + 6) = value = ROUND_F((D_80087E50[idx] + 1.0f) * 0.5f * 128.0f) + slot * 0;
            break;
        case 2:
            duration = sGbGlowBurstDuration;
            if (*(u16 *)((u8 *)arg0 + 2) < duration) {
                /* The (u32) cast puts the increment on the unsigned copy of the
                 * counter that both products below share, as in the ROM. */
                *(u16 *)((u8 *)arg0 + 2) = (u32)*(u16 *)((u8 *)arg0 + 2) + 1;
            }
            *(f32 *)((u8 *)arg0 + 0x10) = (2.0f - *(f32 *)((u8 *)arg0 + 0x14)) * (f32)*(u16 *)((u8 *)arg0 + 2) / (f32)duration + *(f32 *)((u8 *)arg0 + 0x14);
            *(s16 *)((u8 *)arg0 + 0xA) = (s32)((255 - *(s16 *)((u8 *)arg0 + 0xC)) * *(u16 *)((u8 *)arg0 + 2)) / duration + *(s16 *)((u8 *)arg0 + 0xC);
            value = (s32)((255 - *(s16 *)((u8 *)arg0 + 0x8)) * *(u16 *)((u8 *)arg0 + 2)) / duration + *(s16 *)((u8 *)arg0 + 0x8);
            *(s16 *)((u8 *)arg0 + 6) = value;
            if (y >= -31) {
                for (i = 0; i < 2; i++) {
                    slot = AreaSelect_FindFreeGbParticleSlot((u8 *)arg0);
                    if (slot != -1) {
                        AreaSelect_InitGbParticle((AreaSelectGbParticle *)((u8 *)arg0 + 0x24 + slot * 12), *(s16 *)((u8 *)arg0 + 0x1C), *(s16 *)((u8 *)arg0 + 0x1E));
                    }
                }
            }
            AreaSelect_UpdateGbParticles((u8 *)arg0);
            break;
    }
    return value;
}

extern s32 ResourceManager_GetTexture();
extern u8 *Texture_GetData(u8 *);
extern void Gfx_LoadTextureBlock(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* 0x10 and 0x14 are typed f32 because those two words hold float bit
   patterns: AreaSelect_StartGbIdleGlow stores 1.5f at 0x10 through a cast, and AreaSelect_StartGbBurstGlow
   copies 0x14 from 0x10 as an f32. With f32 here, AreaSelect_DrawGbGlowEffect hands the 0x10
   word to AreaSelect_DrawGbGlowHalo's f32 parameter without an int-to-float conversion, which
   is the target's plain `lw a2,0x10(s0)`. */

/* Image header returned by ResourceManager_GetTexture for the 0x95 archive entry. */

/* Draws the soft radial glow halo texture (archive 0x95 entry 1) centered behind a Gen 1 cartridge using the Gen 1 RGB tint and current alpha. */
void AreaSelect_DrawGbGlowHalo(s32 arg0, s32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    AreaSelectTextureHeaderShort *sprite;
    s32 width;
    s32 height;
    s32 dsdx;
    s32 dtdy;
    u8 color[3];

    sprite = (AreaSelectTextureHeaderShort *)ResourceManager_GetTexture(0x95, 1);
    dsdx = (s32)((1024.0f / arg2 > 0.0f ? 0.5f : -0.5f) + 1024.0f / arg2);
    dtdy = dsdx;
    if (AreaSelect_GetGen1GlowColor(color, (u16)arg4) != 0) {
        width = (s32)(2.0f * sprite->width * arg2 + (2.0f * sprite->width * arg2 > 0.0f ? 0.5f : -0.5f));
        height = (s32)(2.0f * sprite->height * arg2 + (2.0f * sprite->height * arg2 > 0.0f ? 0.5f : -0.5f));
        gSPDisplayList(D_800D0510++, D_80094E38);
        gDPSetColor(D_800D0510++, G_SETENVCOLOR,
                    (_SHIFTL(color[1], 16, 8) | _SHIFTL(color[2], 8, 8) | _SHIFTL(color[0], 24, 8) |
                     _SHIFTL(arg3, 0, 8)));
        Gfx_LoadTextureBlock(Texture_GetData((u8 *)sprite), sprite->format, sprite->size, sprite->width,
                      sprite->height, 1, 0, 1, 1, 5, 5, 0, 0);
        GfxRect_DrawTextured((s16)(arg0 - width / 2), (s16)(arg1 - height / 2), (s16)width,
                             (s16)height, 0, 0, dsdx, dtdy, 0);
    }
}

extern void AreaSelect_DrawGbParticles(void *, u16);
/* Draws both the radial halo and active sparkle particles for an active Gen 1 glow record at (x + dx, y + dy). */
void AreaSelect_DrawGbGlowEffect(AreaSelectGbGlowRecord *arg0) {
    s16 x;
    s16 y;
    if (arg0->active != 0) {
        x = arg0->x + arg0->dx;
        y = arg0->y + arg0->dy;
        AreaSelect_DrawGbGlowHalo(x, y, arg0->unk10, arg0->unk0A, arg0->flags);
        AreaSelect_DrawGbParticles(arg0, arg0->flags);
    }
}

/* Resets the Game Pak Check background redraw rectangle (sGbCheckBgClipRect) to full-screen (0, 0, 640, 480). */
void AreaSelect_ResetBgClipRect(void) {
    *(u16 *)(sGbBgClipRect + 0) = 0;
    *(u16 *)(sGbBgClipRect + 2) = 0;
    *(u16 *)(sGbBgClipRect + 4) = 0x280;
    *(u16 *)(sGbBgClipRect + 6) = 0x1E0;
}

/* Sets the Game Pak Check background redraw rectangle to (x, y, width, height) for partial per-frame backdrop redraw via func_81600F0C. */
void AreaSelect_SetBgClipRect(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    *(u16 *)(sGbBgClipRect + 0) = arg0;
    *(u16 *)(sGbBgClipRect + 2) = arg1;
    *(u16 *)(sGbBgClipRect + 4) = arg2;
    *(u16 *)(sGbBgClipRect + 6) = arg3;
}

/* Classifies a scanned controller port into status 0..5: 0=valid & saved at Pokemon Center, 1=controller only, 2=no controller, 3=not saved at Pokemon Center, 4=no/bad save file, 5=unsupported pak. */
s32 AreaSelect_GetGbPortStatus(u8 *arg0) { s32 result; if (arg0[1] != 0) { if (arg0[0] == 0) { if (arg0[3] != 0) result = 0; else result = 3; } else result = 4; } else if (arg0[0] == 2) result = 5; else if (arg0[4] != 0) result = 1; else result = 2; return result; }

/* Returns 0 when a port's status is 1 (no Transfer Pak) or 2 (no controller), and 1 whenever a cartridge or error state should be drawn. */
s32 AreaSelect_IsGbPortVisible(void *arg0) {
    s32 var_v1;
    u8 temp_v0;

    temp_v0 = (*(u8 *)((u8 *)(arg0) + (5)));
    var_v1 = 1;
    if ((temp_v0 == 1) || (temp_v0 == 2)) {
        var_v1 = 0;
    }
    return var_v1;
}

// Game Boy save entry per controller port, 0x14 bytes each; AreaSelect_ScanGbPorts fills them.
extern u8 func_800060E8(void);
extern void GbSave_GetTrainerIdAndName(s32, void *);
extern u8 func_8005D8CC(s32);
extern u8 func_8005D92C(s32);
extern u8 func_8005D948(s32);
extern s32 func_8005DDD4(s32);

// Same code as Pokemon Stadium's TransferPak_ScanAllPorts
// (src/fragments/transfer_pak_select/transfer_pak_select.c), refreshing the four
// entries at sGbPortEntries from GbSave_GetTrainerIdAndName's buffer and the per-port getters; GS also
// stores AreaSelect_GetGbPortStatus's status and returns how many entries AreaSelect_IsGbPortVisible accepts.
/* Polls all 4 controller ports via func_800060E8 and Transfer Pak getters into sGbPortEntries[4], copies trainer ID and name, classifies status, and returns the count of visible cartridge ports. */
s32 AreaSelect_ScanGbPorts(void) {
    s32 i;
    s32 count;
    struct {
        u16 id;
        s8 name[14];
    } buffer;
    AreaSelectGbPortEntry *entry;
    u8 controller_bits;

    count = 0;
    controller_bits = func_800060E8();

    for (i = 0; i < 4; i++) {
        entry = (AreaSelectGbPortEntry *)(sGbPortEntries + i * 0x14);
        GbSave_GetTrainerIdAndName(i, &buffer);
        entry->saveState = func_8005D8CC(i);
        entry->gameId = func_8005D92C(i);
        entry->partyCount = func_8005D948(i);
        entry->savedAtPokemonCenter = func_8005DDD4(i);
        entry->connected = (controller_bits & (1 << i)) != 0;
        entry->trainerId = buffer.id;
        HAL_Strcpy(entry->name, buffer.name);
        entry->status = AreaSelect_GetGbPortStatus((u8 *)entry);
        if (AreaSelect_IsGbPortVisible(entry)) {
            count++;
        }
    }
    return count;
}
/* Initializes the 4 controller/cartridge animation records in sGbPortAnims[4] with staggered bob phases (i * 0x4000). Starts in state 0 (pre-hop) when any cart is present, else state 2 (bobbing). */
void AreaSelect_ResetPortAnims(s32 inactive) {
    u8 *p;
    s32 i;

    for (i = 0; i < 4; i++) {
        p = (u8 *)&sGbPortAnims + i * 0x3C;
        if (inactive != 0) {
            *(s16 *)(p + 0) = 0;
        } else {
            *(s16 *)(p + 0) = 2;
        }
        *(u16 *)(p + 2) = i * 0x4000;
        *(u16 *)(p + 4) = 0;
        *(u16 *)(p + 6) = 0;
        *(f32 *)(p + 8) = 0.0f;
        *(f32 *)(p + 0xC) = 0.0f;
    }
}

/* Port animation state 0: holds the controller at its initial bobbed Y offset (sin * 10) and parks the GB cartridge at the pre-insert 'GBD' anchor behind it. */
void AreaSelect_UpdatePortAnimIdle(u8* arg0) {
    s16 var_v0;
    s16 var_v1;
    s16 var_a1;

    var_v0 = *(s16*)(arg0 + 0x18) - *(s16*)(arg0 + 0x10);
    var_v1 = *(s16*)(arg0 + 0x1A) - *(s16*)(arg0 + 0x12);
    var_a1 = *(s16*)(arg0 + 0x12);
    *(s16*)(arg0 + 0x1E) = (s16)(s32)(D_80087E50[*(u16*)(arg0 + 2) >> 4] * 10.0f + (f32)var_a1);
    *(s16*)(arg0 + 0x20) = *(s16*)(arg0 + 0x1C) + var_v0;
    *(s16*)(arg0 + 0x22) = *(s16*)(arg0 + 0x1E) + var_v1;
}

/* mkdraft:AreaSelect_StartCartArcAnim begin */

/* Transitions a port animation from state 0 to state 1 and computes parabolic arc acceleration from 'GBD' to 'GBU' over 15 frames with initial velocity (+-8, -8) px/frame. */
s32 AreaSelect_StartCartArcAnim(s16 *arg0) {
    u8 *p = (u8 *)arg0;
    f32 scale;
    s32 index;
    s32 v;

    if (*(s16 *)(p + 0) == 0) {
        // Store order is the schedule IDO 7.1 produces for this block: the
        // state flag and the 0x20 -> 0x28 copy are written before the four
        // s16 deltas, and the 0x2C/0x2E accumulations close the block.
        *(s16 *)(p + 0) = 1;
        *(B4 *)(p + 0x28) = *(B4 *)(p + 0x20);
        *(s16 *)(p + 0x2C) = *(s16 *)(p + 0x14) - *(s16 *)(p + 0x10);
        *(s16 *)(p + 0x2E) = *(s16 *)(p + 0x16) - *(s16 *)(p + 0x12);
        *(s16 *)(p + 4) = 0;
        *(s16 *)(p + 0x2C) += *(s16 *)(p + 0x1C);
        *(s16 *)(p + 0x2E) += *(s16 *)(p + 0x1E);
        // sGbPortAnims heads the array of 0x3C-byte entries this record belongs
        // to (AreaSelect_ResetPortAnims walks it with the same stride).
        index = (s32)(p - (u8 *)&sGbPortAnims) / 0x3C;
        // The first two entries travel in one direction, the rest in the other.
        if (index >= 2) {
            scale = 0.0f - sCartArcInitVelX;
        } else {
            scale = sCartArcInitVelX;
        }
        // sCartArcDuration[0] is the count whose square is the denominator below.
        // The second expression reads it again rather than reusing v: the
        // f32 store between the two expressions makes retail reload it.
        v = sCartArcDuration[0];
        *(f32 *)(p + 8) = ((f32)(*(s16 *)(p + 0x2C) - *(s16 *)(p + 0x28)) - (f32)v * scale) / (f32)(v * v);
        *(f32 *)(p + 0xC) = ((f32)(*(s16 *)(p + 0x2E) - *(s16 *)(p + 0x2A)) - (f32)sCartArcDuration[0] * sCartArcInitVelY) / (f32)(v * v);
    }
}
/* mkdraft:AreaSelect_StartCartArcAnim end */

// Alignment-1 four-byte blob: the copy from 0x2C to 0x20 is emitted as unaligned
// lwl/lwr + swl/swr word moves, not a plain lw/sw pair.

// Runs on the four 0x3C-byte entries at sGbPortAnims while an entry's state word (+0) is
// 1; AreaSelect_UpdateAllPortAnims dispatches on that word. The state 0 handler AreaSelect_UpdatePortAnimIdle and the
// state 2 handler AreaSelect_UpdatePortAnimBob write the same coordinate halfwords at 0x20/0x22.

/* Port animation state 1: advances the 15-frame parabolic cartridge insertion arc, flips showFront = 1 at frame 7 (moving from 'GBD' behind to 'GBU' in front), and settles into state 2 at frame 15. */
void AreaSelect_UpdateCartArcAnim(u8 *arg0) {
    f32 elapsed;
    f32 offset;
    s32 entry_index;
    f32 x_step;
    f32 y_step;
    f32 x;
    f32 y;
    f32 dead;

    *(s16 *)(arg0 + 4) += 1;
    if (*(s16 *)(arg0 + 4) < sCartArcDuration[0]) {
        // The entry's index within the table picks the offset sign.
        entry_index = (arg0 - (u8 *)&sGbPortAnims) / 0x3C;
        if (entry_index >= 2) {
            offset = 0.0f - sCartArcInitVelX;
        } else {
            offset = sCartArcInitVelX;
        }
        // FAKE: stores x_step into an unused local before x_step is assigned; the dead
        // reference makes the optimizer color x_step ahead of elapsed, and without it
        // diff.py scores 55 instead of 20 (35 from this function).
        dead = x_step;
        elapsed = *(s16 *)(arg0 + 4);
        x_step = *(f32 *)(arg0 + 0x8) * elapsed + offset;
        y_step = *(f32 *)(arg0 + 0xC) * elapsed + sCartArcInitVelY;
        x = (f32)*(s16 *)(arg0 + 0x28) + x_step * elapsed;
        y = (f32)*(s16 *)(arg0 + 0x2A) + y_step * elapsed;
        *(s16 *)(arg0 + 0x20) = (s16)(x + (x > 0.0f ? 0.5f : -0.5f));
        *(s16 *)(arg0 + 0x22) = (s16)(y + (y > 0.0f ? 0.5f : -0.5f));
        if (*(s16 *)(arg0 + 4) >= sCartArcDuration[0] / 2) {
            *(s16 *)(arg0 + 6) = 1;
        }
    } else {
        // Lifetime expired: switch the entry to state 2 and copy the four bytes at
        // 0x2C over the coordinates at 0x20.
        *(s16 *)(arg0 + 0) = 2;
        *(s16 *)(arg0 + 6) = 1;
        *(F82201960_Blob *)(arg0 + 0x20) = *(F82201960_Blob *)(arg0 + 0x2C);
    }
}

/* Port animation state 2: advances bobPhase by 0x400 per frame (64-frame period), bobs the controller vertically by sin * 10 px, and keeps the cartridge locked to its 'GBU' offset. */
void AreaSelect_UpdatePortAnimBob(u8 *arg0) {
    s16 deltaX;
    s16 deltaY;
    s16 y;

    deltaX = *(s16 *)(arg0 + 0x14) - *(s16 *)(arg0 + 0x10);
    deltaY = *(s16 *)(arg0 + 0x16) - *(s16 *)(arg0 + 0x12);
    *(s16 *)(arg0 + 2) += 0x400;
    y = *(s16 *)(arg0 + 0x12);
    *(s16 *)(arg0 + 0x1E) = (s16)(s32)(D_80087E50[(u16)*(s16 *)(arg0 + 2) >> 4] * 10.0f + (f32)y);
    *(s16 *)(arg0 + 0x20) = *(s16 *)(arg0 + 0x1C) + deltaX;
    *(s16 *)(arg0 + 0x22) = *(s16 *)(arg0 + 0x1E) + deltaY;
}

/* Iterates across all 4 entries in sGbPortAnims and dispatches state 0, 1, or 2 updaters. */
void AreaSelect_UpdateAllPortAnims(void) {
    u8 *p = (u8 *)&sGbPortAnims; do {
        switch (*(s16 *)p) {
        case 0: AreaSelect_UpdatePortAnimIdle(p); break;
        case 1: AreaSelect_UpdateCartArcAnim(p); break;
        case 2: AreaSelect_UpdatePortAnimBob(p); break;
        }
        p += 0x3C;
    } while (p != sWindowMorphWin0);
}

/* Returns 1 when all 4 port animation records have reached state 2 (idle bobbing), allowing Game Pak Check to enable A/B input. */
s32 AreaSelect_AreAllPortAnimsDone(void) {
    s32 var_v1;

    var_v1 = 1;
    if (sGbPortAnims != 2) {
        var_v1 = 0;
    }
    if (sGbPort1AnimState != 2) {
        var_v1 = 0;
    }
    if (sGbPort2AnimState != 2) {
        var_v1 = 0;
    }
    if (sGbPort3AnimState != 2) {
        var_v1 = 0;
    }
    return var_v1;
}

/* Snapshots a UI panel node's initial rect and fill inset, sets mode = 1, and stores the target Mode Select message-bar rect (59, 363, 500, 85). */
void AreaSelect_InitWindowMorph(F82201C70_State *arg0, F82201C70_Input *arg1) {
    arg0->mode = 1;
    arg0->flags = 0;
    arg0->current.x = arg1->rect.x;
    arg0->current.y = arg1->rect.y;
    arg0->current.w = arg1->rect.w;
    arg0->current.h = arg1->rect.h;
    *(Vec2s *)&arg0->saved = *(Vec2s *)&arg0->current;
    arg0->saved.w = arg0->current.w;
    arg0->saved.h = arg0->current.h;
    arg0->k0 = 0x3B;
    arg0->k1 = 0x16B;
    arg0->k2 = 0x1F4;
    arg0->k3 = 0x55;
    arg0->currentPair.x = arg1->pair.x;
    arg0->currentPair.y = arg1->pair.y;
    arg0->savedPair.x = arg0->currentPair.x;
    arg0->savedPair.y = arg0->currentPair.y;
    arg0->z0 = 0;
    arg0->z1 = 0;
}

/* Starts the 8-frame window resize transition (mode 1 -> 2, step = 0) and returns 1 if started. */
s32 AreaSelect_StartWindowMorph(void *arg0) {
    s32 var_v1;

    var_v1 = 0;
    if ((*(s16 *)((u8 *)(arg0) + (0))) == 1) {
        var_v1 = 1;
        (*(s16 *)((u8 *)(arg0) + (0))) = 2;
        (*(s16 *)((u8 *)(arg0) + (2))) = 0;
    }
    return var_v1;
}

// Steps the F82201C70_State animation started by AreaSelect_StartWindowMorph: while mode is
// 2, advances the step counter at offset 2 and lerps the four current fields
// (current.x/y/w/h) from their saved values toward the k0..k3 constants over
// eight steps. currentPair.x/y is recomputed to keep the offset savedPair.x/y
// had from the saved width/height (current.w - (saved.w - savedPair.x));
// negative results clamp to zero. One step past seven the current fields snap
// to the k constants and mode becomes 3. Always returns 1.
/* Linearly interpolates the window morph's current rect toward (59, 363, 500, 85) over 8 steps, preserving non-negative fill margins, then snaps to mode 3. */
s32 AreaSelect_UpdateWindowMorph(u8 *arg0) {
    s32 saved_h_minus_pair_y;
    s32 saved_w_minus_pair_x;
    s32 step;

    if (*(s16 *)arg0 == 2) {
        saved_w_minus_pair_x = *(s16 *)(arg0 + 0x10) - *(s16 *)(arg0 + 0x20);
        saved_h_minus_pair_y = *(s16 *)(arg0 + 0x12) - *(s16 *)(arg0 + 0x22);

        if (*(s16 *)(arg0 + 2) < 8) {
            *(s16 *)(arg0 + 2) += 1;
        }

        if (*(s16 *)(arg0 + 2) < 8) {
            step = *(s16 *)(arg0 + 2);
            *(s16 *)(arg0 + 4) =
                ((((*(s16 *)(arg0 + 0x14) - *(s16 *)(arg0 + 0xC)) *
                   step) /
                  8) + *(s16 *)(arg0 + 0xC));
            *(s16 *)(arg0 + 8) =
                ((((*(s16 *)(arg0 + 0x18) - *(s16 *)(arg0 + 0x10)) *
                   step) /
                  8) + *(s16 *)(arg0 + 0x10));
            *(s16 *)(arg0 + 0x1C) = *(s16 *)(arg0 + 8) - saved_w_minus_pair_x;
            if (*(s16 *)(arg0 + 0x1C) < 0) {
                *(s16 *)(arg0 + 0x1C) = 0;
            }
            *(s16 *)(arg0 + 6) =
                ((((*(s16 *)(arg0 + 0x16) - *(s16 *)(arg0 + 0xE)) *
                   step) /
                  8) + *(s16 *)(arg0 + 0xE));
            *(s16 *)(arg0 + 0xA) =
                ((((*(s16 *)(arg0 + 0x1A) - *(s16 *)(arg0 + 0x12)) *
                   step) /
                  8) + *(s16 *)(arg0 + 0x12));
            *(s16 *)(arg0 + 0x1E) = *(s16 *)(arg0 + 0xA) - saved_h_minus_pair_y;
            if (*(s16 *)(arg0 + 0x1E) < 0) {
                *(s16 *)(arg0 + 0x1E) = 0;
            }
        } else {
            *(s16 *)(arg0 + 4) = *(s16 *)(arg0 + 0x14);
            *(s16 *)(arg0 + 8) = *(s16 *)(arg0 + 0x18);
            *(s16 *)(arg0 + 0x1C) = *(s16 *)(arg0 + 8) - saved_w_minus_pair_x;
            *(s16 *)(arg0 + 6) = *(s16 *)(arg0 + 0x16);
            *(s16 *)(arg0 + 0xA) = *(s16 *)(arg0 + 0x1A);
            *(s16 *)(arg0 + 0x1E) = *(s16 *)(arg0 + 0xA) - saved_h_minus_pair_y;
            *(s16 *)(arg0 + 0) = 3;
        }
    }
    return 1;
}

s32 ResourceManager_GetTexture();
/* UI callback for 'N64L' (0) and 'N64R' (1) console sprites. Init saves base positions and hides 'N64R'; update applies the exit Y offset and hides when <= -480. */
s32 AreaSelect_N64ConsoleNodeCb(s32 arg0, u8 *arg1) {
    s32 sp18;
    s32 temp_v1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    temp_v1 = *(s32 *)(arg1 + 0x20);
    switch (arg0) {
    case 0:
        if (temp_v1 == 0) {
            arg1[1] |= 4;
            sp18 = temp_v1;
            ResourceManager_GetTexture(*(u16 *)(arg1 + 0x24), *(u16 *)(arg1 + 0x26), arg1);
        } else {
            *(u16 *)(arg1 + 2) &= 0xFFFD;
        }
        temp_v0 = (u8 *)((u32)&sN64ConsolePos + temp_v1 * 4);
        *(s16 *)(temp_v0 + 0) = 0;
        *(s16 *)(temp_v0 + 2) = 0;
        *(s16 *)(temp_v0 + 8) = *(s16 *)(arg1 + 8);
        *(s16 *)(temp_v0 + 0xA) = *(s16 *)(arg1 + 0xA);
        break;
    case 1:
        temp_v0_2 = (u8 *)((u32)&sN64ConsolePos + (2 * temp_v1) * 2);
        if (sGbExitMinY < *(s16 *)(temp_v0_2 + 2)) {
            *(s16 *)(arg1 + 8) = *(s16 *)(temp_v0_2 + 0) + *(s16 *)(temp_v0_2 + 8);
            *(s16 *)(arg1 + 0xA) = *(s16 *)(temp_v0_2 + 2) + *(s16 *)(temp_v0_2 + 0xA);
            *(u16 *)(arg1 + 2) |= 2;
        } else {
            *(u16 *)(arg1 + 2) &= 0xFFFD;
        }
        break;
    }
    return 0;
}

extern void *Gfx_AllocDisplayList(s32);
extern Mtx D_80094890;
extern s32 Texture_LoadBlock(u8 *);

// Draws a textured band from (x0, y0) to (x1, y1) in an orthographic screen projection: a
// quad whose top edge spans x0 - 3 .. x0 + 4 at row y0 and bottom edge x1 - 3 .. x1 + 4 at
// row y1 (texture s 0..224, t 2048..0), white vertices, decal RGBA combine and translucent
// surface mode, textured with the image ResourceManager_GetTexture(14, 1) returns. The projection setup
// and vertex order follow func_88100C80's gradient quad.
//@src/fragments/30/fragment30_16D4F0.c

/* Draws a 7-pixel-wide white textured ortho quad between controller (x0, y0) and N64 plug (x1, y1) using texture archive 14 entry 1. */
void AreaSelect_DrawControllerCord(s32 x0, s32 y0, s32 x1, s32 y1) {
    // GfxImage_GetCurrent returns the screen dimensions; only the width at +4 and height at +6
    // are read here, as s16.
    void *dims;
    Vtx *vertices;
    Mtx *matrix;
    Vp *viewport;

    dims = GfxImage_GetCurrent();
    vertices = Gfx_AllocDisplayList(sizeof(Vtx) * 4);
    matrix = Gfx_AllocDisplayList(sizeof(Mtx) * 1);
    viewport = Gfx_AllocDisplayList(sizeof(Vp) * 1);

    Gfx_SetViewportDimensions(viewport, ((s16 *)dims)[2], ((s16 *)dims)[3]);

    gSPViewport(D_800D0510++, (u32)viewport & 0x1FFFFFFF);

    guOrtho(matrix, 0.5f, (u16)((s16 *)dims)[2] - 0.5f, (u16)((s16 *)dims)[3] - 0.5f, 0.5f, -2.0f,
            2.0f, 1.0f);
    Gfx_SetVertexAttributes(&vertices[0], x0 - 3, (s16)y0, -1, 0, 2048, 0xFF, 0xFF, 0xFF, 0xFF);
    Gfx_SetVertexAttributes(&vertices[1], x1 - 3, (s16)y1, -1, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    Gfx_SetVertexAttributes(&vertices[2], x0 + 4, (s16)y0, -1, 224, 2048, 0xFF, 0xFF, 0xFF, 0xFF);
    Gfx_SetVertexAttributes(&vertices[3], x1 + 4, (s16)y1, -1, 224, 0, 0xFF, 0xFF, 0xFF, 0xFF);

    gSPDisplayList(D_800D0510++, D_80094F50);
    gDPPipeSync(D_800D0510++);
    gDPSetCycleType(D_800D0510++, G_CYC_1CYCLE);
    gSPClearGeometryMode(D_800D0510++, G_ZBUFFER | G_LIGHTING);
    gDPSetCombine(D_800D0510++, 0xFFFFFF, 0xFFFCF279);
    gDPSetRenderMode(D_800D0510++, 0x00504240, 0);
    gSPTexture(D_800D0510++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gSPPerspNormalize(D_800D0510++, 0xFFFF);
    gSPMatrix(D_800D0510++, (u32)matrix & 0x1FFFFFFF, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(D_800D0510++, (u32)&D_80094890 & 0x1FFFFFFF,
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    Texture_LoadBlock((u8 *)ResourceManager_GetTexture(14, 1));
    gSPVertex(D_800D0510++, (u32)vertices & 0x1FFFFFFF, 4, 0);
    gSP2Triangles(D_800D0510++, 0, 2, 3, 0, 0, 3, 1, 0);
}

extern void AreaSelect_DrawControllerCord(s32, s32, s32, s32);
/* UI callback for 'CNT1'..'CNT4' N64 controller nodes. Hides disconnected ports (status 2) or off-screen exit (<= -480); updates bobbed position and draws the cord to its plug. */
s32 AreaSelect_ControllerNodeCb(s32 arg0, u8 *arg1)
{
  typedef struct
  {
    s16 x;
    s16 y;
  } Pair;
  s32 index = *((s32 *) (arg1 + 0x20));
  u8 *p;
  u8 *q;
  s32 offset;
  switch (arg0)
  {
    case 0:
    {
      p = ((u8 *) (&sGbPortAnims)) + (index * 0x3C);
      *((s16 *) (p + 0x10)) = *((s16 *) (arg1 + 8));
      *((s16 *) (p + 0x12)) = *((s16 *) (arg1 + 0xA));
      *((s16 *) (p + 0x34)) = 0;
      *((s16 *) (p + 0x36)) = 0;
      *((Pair *) (p + 0x1C)) = *((Pair *) (p + 0x10));
    }
 do { } while (0);
      break;

    case 1:
    {
      q = sGbPortEntries + (index * 0x14);
      if (q[5] != 2)
      {
        p = ((u8 *) (&sGbPortAnims)) + (index * 0x3C);
        if (sGbExitMinY < (*((s16 *) (p + 0x36))))
        {
          *((s16 *) (arg1 + 8)) = (*((s16 *) (p + 0x1C))) + (*((s16 *) (p + 0x34)));
          *((s16 *) (arg1 + 0xA)) = (*((s16 *) (p + 0x1E))) + (*((s16 *) (p + 0x36)));
          if (q >= sGbPort2Entry)
          {
            offset = 0x24;
          }
          else
          {
            offset = 0x42;
          }
          *((u16 *) (arg1 + 2)) |= 2;
          AreaSelect_DrawControllerCord((*((s16 *) (arg1 + 8))) + offset, (*((s16 *) (arg1 + 0xA))) + 8, *((s16 *) (p + 0x30)), *((s16 *) (p + 0x32)));
        }
        else
        {
          *((u16 *) (arg1 + 2)) &= 0xFFFD;
        }
      }
      else
      {
        *((u16 *) (arg1 + 2)) &= 0xFFFD;
      }
    }
      break;

  }

  return 0;
}

/* UI callback for 'SDW1'..'SDW4' drop-shadow nodes beneath each controller. Follows the upward exit offset without vertical bobbing; hidden when status == 2. */
s32 AreaSelect_ControllerShadowNodeCb(s32 arg0, u8 *arg1) {
    s32 index = *(s32 *)(arg1 + 0x20);
    u8 *p = (u8 *)&sGbPortAnims + index * 0x3C;

    switch (arg0) {
        case 0:
            *(s16 *)(p + 0x24) = *(s16 *)(arg1 + 8);
            *(s16 *)(p + 0x26) = *(s16 *)(arg1 + 0xA);
            break;

        case 1:
            if (sGbPortEntries[index * 0x14 + 5] != 2) {
                if (sGbExitMinY < *(s16 *)(p + 0x36)) {
                    *(s16 *)(arg1 + 8) = *(s16 *)(p + 0x24) + *(s16 *)(p + 0x34);
                    *(s16 *)(arg1 + 0xA) = *(s16 *)(p + 0x26) + *(s16 *)(p + 0x36);
                    *(u16 *)(arg1 + 2) |= 2;
                } else {
                    *(u16 *)(arg1 + 2) &= ~2;
                }
            } else {
                *(u16 *)(arg1 + 2) &= ~2;
            }
            break;
    }

    return 0;
}

/* Maps GB game ID 1..7 to the odd left-facing cartridge sprite entry (1->11, 2->7, 3->1, 4->15, 5->9, 6->13, 7->3, default 5) for ports 0 and 1. */
s32 AreaSelect_GetLeftCartSpriteIdx(s32 arg0) {
    s32 var_v1;

    var_v1 = US_JP(5, 2);
    switch (arg0) {
        case 1:
            var_v1 = US_JP(11, 5);
            break;
        case 2:
            var_v1 = US_JP(7, 3);
            break;
        case 3:
            var_v1 = US_JP(1, 0);
            break;
        case 4:
            var_v1 = US_JP(15, 7);
            break;
        case 5:
            var_v1 = US_JP(9, 4);
            break;
        case 6:
            var_v1 = US_JP(13, 6);
            break;
        case 7:
            var_v1 = US_JP(3, 1);
            break;
    }

    return var_v1;
}
/* Maps GB game ID 1..7 and side flag (isLeft) to the cartridge sprite entry (even entries 10,6,0,14,8,12,2 for right-facing ports 2-3; delegates to AreaSelect_GetLeftCartSpriteIdx for ports 0-1). */
#ifndef VERSION_JP
s32 AreaSelect_GetCartSpriteIdx(s32 arg0, s32 arg1) {
    s32 sp1C = 4;

    switch (arg0) {
        case 1:
            sp1C = 10;
            break;
        case 2:
            sp1C = 6;
            break;
        case 3:
            sp1C = 0;
            break;
        case 4:
            sp1C = 14;
            break;
        case 5:
            sp1C = 8;
            break;
        case 6:
            sp1C = 12;
            break;
        case 7:
            sp1C = 2;
            break;
    }

    if (arg1 != 0) {
        sp1C = AreaSelect_GetLeftCartSpriteIdx(arg0);
    }

    return sp1C;
}
#endif

extern s32 Texture_DrawFlipped(s32, s32, s32, s32, s32, s32);
extern s32 AreaSelect_UpdateGbGlow(AreaSelectGbGlowRecord *, s32, s32, u8, s32);

/* UI callback for 'GBU1..4' (front, i) and 'GBD1..4' (back, i+0x80) cartridge layers. Selects active layer via showFront, updates/draws Gen 1 glow, and draws the cart with white-flash DL sGbCartFlashSetupDL. */
s32 AreaSelect_GbCartridgeNodeCb(s32 arg0, u8 *arg1)
{
  typedef struct
  {
    s16 x;
    s16 y;
  } Pair;
  s32 flags;
  s32 index;
  s32 var_a1;
  u8 *p;
  u8 *entry;
  s32 var_a2;
#ifndef VERSION_JP
  s32 var_t0;
#endif
  AreaSelectGbGlowRecord *rec;
  s32 result;
  s32 ret;

#ifdef VERSION_JP
  index = *((s32 *) (arg1 + 0x20)) & 0xF;
#endif
  var_a2 = 0;
  if ((*((s32 *) (arg1 + 0x20))) & 0x80)
  {
    var_a2 = 1;
#ifndef VERSION_JP
  }
  index = *((s32 *) (arg1 + 0x20)) & 0xF;
  if (index < 2)
  {
    var_a1 = 1;
  }
  else
  {
    var_a1 = 0;
#endif
  }
  switch (arg0)
  {
    case 0:
    {
      // First source appearance of index * 0x3C; IDO assigns compiler-temp slots in
      // first-appearance order, and this places the `rec` spill at 0x28(sp) as retail has it.
      s32 keep = index * 0x3C;
#ifdef VERSION_JP
      *((u16 *) (arg1 + 0x26)) = AreaSelect_GetLeftCartSpriteIdx(sGbPort0GameId[index * 0x14]);
#else
      *((u16 *) (arg1 + 0x26)) = AreaSelect_GetCartSpriteIdx(sGbPort0GameId[index * 0x14], var_a1);
#endif
      p = ((u8 *) (&sGbPortAnims)) + keep;
      if (var_a2 != 0)
      {
        *((s16 *) (p + 0x18)) = *((s16 *) (arg1 + 8));
        *((s16 *) (p + 0x1A)) = *((s16 *) (arg1 + 0xA));
        *((Pair *) (p + 0x20)) = *((Pair *) (p + 0x18));
      }
      else
      {
        *((s16 *) (p + 0x14)) = *((s16 *) (arg1 + 8));
        *((s16 *) (p + 0x16)) = *((s16 *) (arg1 + 0xA));
      }
      *((s16 *) (p + 0x38)) = 0;
      *((s16 *) (p + 0x3A)) = 0;
      break;
    }

    case 1:
    {
      entry = sGbPortEntries + (index * 0x14);
      if (AreaSelect_IsGbPortVisible(entry) != 0)
      {
        p = ((u8 *) (&sGbPortAnims)) + (index * 0x3C);
        result = ResourceManager_GetTexture(*((u16 *) (arg1 + 0x24)), *((u16 *) (arg1 + 0x26)), (u8 *) var_a2);
        *((s16 *) (arg1 + 8)) = (*((s16 *) (p + 0x20))) + (*((s16 *) (p + 0x38)));
        *((s16 *) (arg1 + 0xA)) = (*((s16 *) (p + 0x22))) + (*((s16 *) (p + 0x3A)));
        if (var_a2 != 0)
        {
          if ((*((s16 *) (p + 6))) != 0)
          {
            *((u16 *) (arg1 + 2)) &= 0xFFFD;
          }
          else
          {
            *((u16 *) (arg1 + 2)) |= 2;
          }
        }
        else
        {
          if ((*((s16 *) (p + 6))) == 0)
          {
            *((u16 *) (arg1 + 2)) &= 0xFFFD;
          }
          else
          {
            *((u16 *) (arg1 + 2)) |= 2;
          }
        }
        if (sGbBurstTriggered != 0)
        {
          AreaSelect_StartGbBurstGlow(((u8 *) (&sGbGlowEffects)) + (index * 0x18C), entry[1]);
        }
        if ((*((u16 *) (arg1 + 2))) & 2)
        {
          rec = (AreaSelectGbGlowRecord *) (((u8 *) (&sGbGlowEffects)) + (index * 0x18C));
          ret = AreaSelect_UpdateGbGlow(rec, *((s16 *) (arg1 + 8)), *((s16 *) (arg1 + 0xA)), entry[1], result);
          AreaSelect_DrawGbGlowEffect(rec);
          if (ret >= 0)
          {
            *((u16 *) (arg1 + 2)) &= 0xFFFD;
            gSPDisplayList(D_800D0510++, sGbCartFlashSetupDL);
            gDPSetPrimColor(D_800D0510++, 0, ret, 0, 0, 0, 0xFF);
#ifdef VERSION_JP
            var_a1 = 0;
#else
            var_t0 = 0;
#endif
            if (rec >= (AreaSelectGbGlowRecord *) sGbGlowEffectPort2)
            {
#ifdef VERSION_JP
              var_a1 = 1;
            }
            Texture_DrawFlipped(*((s16 *) (arg1 + 8)), *((s16 *) (arg1 + 0xA)), result, 0, var_a1, 0);
#else
              var_t0 = 1;
            }
            Texture_DrawFlipped(*((s16 *) (arg1 + 8)), *((s16 *) (arg1 + 0xA)), result, 0, var_t0, 0);
#endif
          }
        }
      }
      else
      {
        *((u16 *) (arg1 + 2)) &= 0xFFFD;
        AreaSelect_ClearGbParticles(((u8 *) (&sGbGlowEffects)) + (index * 0x18C));
      }
      break;
    }
  }

  return 0;
}

/* UI callback for 'PLG1'..'PLG4' front-panel N64 plug icons. Records the plug's screen coordinates (+9, +14) so AreaSelect_ControllerNodeCb can anchor the white cord to it. */
s32 AreaSelect_ControllerPlugNodeCb(s32 arg0, u8 *arg1) {
    void *sp1C; s32 temp_v1; void *temp_v0; s32 sp30; s32 pad0; s32 pad1;
    temp_v1 = *(s32 *)(arg1 + 0x20);
    if (arg0 != 0) {
        if (arg0 == 1) {
            if (sGbPort0Status[temp_v1 * 0x14] != 2) {
                temp_v0 = (u8 *)&sGbPortAnims + (temp_v1 * 0x3C);
                sp1C = temp_v0;
                sp30 = temp_v1;
                UiTree_GetDrawOrigin((s16 *)((u8 *)temp_v0 + 0x30));
                *(s16 *)((u8 *)temp_v0 + 0x30) = *(s16 *)((u8 *)arg1 + 8) + *(s16 *)((u8 *)temp_v0 + 0x30) + 9;
                *(s16 *)((u8 *)temp_v0 + 0x32) = *(s16 *)((u8 *)arg1 + 0xA) + *(s16 *)((u8 *)temp_v0 + 0x32) + 0xE;
                if (sGbExitMinY < *(s16 *)(sN64ConsoleOffsetY + (sp30 * 4))) {
                    *(u16 *)((u8 *)arg1 + 2) = *(u16 *)((u8 *)arg1 + 2) | 2;
                } else {
                    *(u16 *)((u8 *)arg1 + 2) = *(u16 *)((u8 *)arg1 + 2) & 0xFFFD;
                }
            } else {
                *(u16 *)((u8 *)arg1 + 2) = *(u16 *)((u8 *)arg1 + 2) & 0xFFFD;
            }
        }
    }
    return 0;
}

/* UI callback for the animated blue '(A)' button prompt ('ABTN'). Hidden during intro and exit; visible only while bit 2 (0x4) of sGbCheckUiFlags is set. */
s32 AreaSelect_AButtonPromptNodeCb(s32 arg0, u8 *arg1) {
    switch (arg0) {
    case 0:
        *(u16 *)(arg1 + 2) &= 0xFFFD;
        break;
    case 1:
        if (sGbCheckUiFlags & 4) {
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

/* mkdraft:AreaSelect_MessageWindowNodeCb begin */

#ifndef M2C_FIELD /* mkdraft: m2c --valid-syntax helpers */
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

/* UI callback for 'WIN1' (index 1; index 0 color-pulse branch is unbound). Initializes and steps the 8-frame window morph and writes the interpolated rect back into the panel node. */
s32 AreaSelect_MessageWindowNodeCb(s32 arg0, F82201C70_Input *arg1) {
    M2C_UNK *var_t0;
    M2C_UNK *var_t1;
    s32 temp_t2;
    s32 var_a3;
    u32 temp_hi;
    u32 temp_v1;
    u32 var_a2;
    void *temp_a0_2;

    temp_t2 = M2C_FIELD(arg1, s32 *, 0x20);
    switch (arg0) {
    case 0:
        AreaSelect_InitWindowMorph((temp_t2 * 0x28) + sWindowMorphWin0, arg1);
        break;
    case 1:
        if (temp_t2 == 0) {
            /* Dead read of temp_v1 keeps the counter web out of $v0, so the
               counter gets $v1 and the remainder gets $v0. */
            if (temp_v1 == 15) {}
            temp_v1 = *(u32 *) ((u8 *) &sMsg0PulseTimer - 4) + 1;
            temp_hi = temp_v1 % 45U;
            /* One source line for both statements: ugen emits one .loc per
               line, and as1 schedules the counter store before mfhi only when
               no .loc separates them. */
            var_a2 = temp_hi - 0x1E; sWin0PulseTimer = temp_v1;
            var_a3 = 0xF;
            if ((s32) temp_hi < 0x1E) {
                var_a2 = temp_hi;
                var_a3 = 0x1E;
                var_t0 = &sGbCheckPulseColorStart;
                var_t1 = &sGbCheckPulseColorEnd;
            } else {
                var_t0 = &sGbCheckPulseColorEnd;
                var_t1 = &sGbCheckPulseColorStart;
            }
            M2C_FIELD(arg1, s8 *, 0x44) = (s8) (M2C_FIELD(var_t0, u8 *, 0) + ((s32) ((M2C_FIELD(var_t1, u8 *, 0) - M2C_FIELD(var_t0, u8 *, 0)) * var_a2) / var_a3));
            M2C_FIELD(arg1, s8 *, 0x45) = (s8) (M2C_FIELD(var_t0, u8 *, 1) + ((s32) ((M2C_FIELD(var_t1, u8 *, 1) - M2C_FIELD(var_t0, u8 *, 1)) * var_a2) / var_a3));
            M2C_FIELD(arg1, s8 *, 0x46) = (s8) (M2C_FIELD(var_t0, u8 *, 2) + ((s32) ((M2C_FIELD(var_t1, u8 *, 2) - M2C_FIELD(var_t0, u8 *, 2)) * var_a2) / var_a3));
        }
        temp_a0_2 = (temp_t2 * 0x28) + sWindowMorphWin0;
        if (AreaSelect_UpdateWindowMorph(temp_a0_2) != 0) {
            M2C_FIELD(arg1, u16 *, 2) = (u16) (M2C_FIELD(arg1, u16 *, 2) | 2);
            M2C_FIELD(arg1, s16 *, 8) = M2C_FIELD(temp_a0_2, s16 *, 4);
            M2C_FIELD(arg1, s16 *, 0xA) = M2C_FIELD(temp_a0_2, s16 *, 6);
            M2C_FIELD(arg1, s16 *, 0xC) = M2C_FIELD(temp_a0_2, s16 *, 8);
            M2C_FIELD(arg1, s16 *, 0xE) = M2C_FIELD(temp_a0_2, s16 *, 0xA);
            M2C_FIELD(arg1, s16 *, 0x28) = M2C_FIELD(temp_a0_2, s16 *, 0x1C);
            M2C_FIELD(arg1, s16 *, 0x2A) = M2C_FIELD(temp_a0_2, s16 *, 0x1E);
        } else {
            M2C_FIELD(arg1, u16 *, 2) = (u16) (M2C_FIELD(arg1, u16 *, 2) & 0xFFFD);
        }
        break;
    }
    return 0;
}
/* mkdraft:AreaSelect_MessageWindowNodeCb end */

/* UI callback for 'MSG0' (top 'Game Pak Check' header, bit 0x1, pulses #D791FF <-> #FFFF00 over 45 frames) and 'MSG1' (bottom warning text, bit 0x2). */
s32 AreaSelect_MessageTextNodeCb(s32 arg0, u8 *arg1) {
    s32 *var_t0;
    s32 *var_t1;
    s32 mask;
    s32 var_a3;
    u32 temp_hi;
    u32 temp_v1;
    u32 var_a2;
    s32 temp_t2;

    temp_t2 = *(s32 *)(arg1 + 0x20);

    if (arg0 == 0) {
    } else if (arg0 == 1) {
        if (temp_t2 == 0) {
            temp_v1 = *(u32 *)((u8 *)&sWin0PulseTimer + 4) + 1;
            temp_hi = temp_v1 % 45U;
            var_a3 = 0xF;
            /* Empty test on the remainder keeps the counter store after the
               divu, as in retail. */
            if ((s32)temp_hi < 0) {} sMsg0PulseTimer = temp_v1;
            if ((s32) temp_hi < 0x1E) {
                var_a2 = temp_hi;
                var_a3 = 0x1E;
                var_t0 = &sGbCheckPulseColorStart;
                var_t1 = &sGbCheckPulseColorEnd;
            } else {
                var_a2 = temp_hi - 0x1E;
                var_t0 = &sGbCheckPulseColorEnd;
                var_t1 = &sGbCheckPulseColorStart;
            }
            arg1[0x28] = ((u8 *)var_t0)[0] + (s32)((((u8 *)var_t1)[0] - ((u8 *)var_t0)[0]) * var_a2) / var_a3;
            arg1[0x29] = ((u8 *)var_t0)[1] + (s32)((((u8 *)var_t1)[1] - ((u8 *)var_t0)[1]) * var_a2) / var_a3;
            arg1[0x2A] = ((u8 *)var_t0)[2] + (s32)((((u8 *)var_t1)[2] - ((u8 *)var_t0)[2]) * var_a2) / var_a3;
            mask = 1;
            *(F17ColorWord2E0C *)(arg1 + 0x2C) = *(F17ColorWord2E0C *)(arg1 + 0x28);
        } else {
            mask = 2;
        }
        if (sGbCheckUiFlags & mask) {
            *(u16 *)(arg1 + 2) |= 2;
        } else {
            *(u16 *)(arg1 + 2) &= 0xFFFD;
        }
    }
    return 0;
}

extern u8 *Text_GetString(s32, s32);
extern void func_8004C54C(s32, void *);
/* UI callback for 'NAM0'..'NAM3' trainer name labels. Binds dynamic text slot 0x15 to the port's trainer name (status 0/3) or '???' (status 4/5); visible while sGbCheckUiFlags & 0x8. */
s32 AreaSelect_TrainerNameNodeCb(s32 arg0, u8 *arg1) {
    s32 index = *(s32 *)(arg1 + 0x20);
    u8 *data = NULL;
    u8 *record;
    s32 type;

    switch (arg0) {
        case 0:
            break;
        case 1:
            record = sGbPortEntries + index * 0x14;
            type = record[5];
            switch (type) {
                case 0:
                case 3:
                    data = record + 8;
                    break;
                case 4:
                case 5:
                    data = Text_GetString(0x17, 0x40);
                    break;
            }
            if (data != NULL) {
                func_8004C54C(0x15, data);
                if (sGbCheckUiFlags & 8) {
                    *(u16 *)(arg1 + 2) |= 2;
                } else {
                    *(u16 *)(arg1 + 2) &= 0xFFFD;
                }
            } else {
                *(u16 *)(arg1 + 2) &= 0xFFFD;
            }
            break;
    }
    return 0;
}

int sprintf(char *, const char *, ...);
extern void func_8004C54C(s32, void *);
extern u8 * Text_GetString(s32, s32);
/* UI callback for 'ID00'..'ID03' trainer ID labels. Formats the 16-bit ID with '%05d' into sTrainerIdBuf (status 0/3) or binds '*****' (status 4/5) to dynamic slot 0x16. */
s32 AreaSelect_TrainerIdNodeCb(s32 arg0, u8 *arg1) {
    s32 index = *(s32 *)(arg1 + 0x20);
    u8 *data = NULL;
    u8 *record;
    s32 type;

    switch (arg0) {
        case 0:
            break;
        case 1:
            record = sGbPortEntries + index * 0x14;
            type = record[5];
            switch (type) {
                case 0:
                case 3:
                    sprintf(sTrainerIdBuf, sTrainerIdFmt, *(u16 *)(record + 6));
                    data = sTrainerIdBuf;
                    break;
                case 4:
                case 5:
                    data = Text_GetString(0x17, 0x41);
                    break;
            }
            if (data != NULL) {
                func_8004C54C(0x16, data);
                if (sGbCheckUiFlags & 8) {
                    *(u16 *)(arg1 + 2) |= 2;
                } else {
                    *(u16 *)(arg1 + 2) &= 0xFFFD;
                }
            } else {
                *(u16 *)(arg1 + 2) &= 0xFFFD;
            }
            break;
    }
    return 0;
}

/* Init-only UI callback for 'ERR0'..'ERR3'. Hides the template node and saves its pointer in sPortErrorNodes[i] for manual rendering by AreaSelect_DrawPortErrorTexts. */
s32 AreaSelect_PortErrorNodeCb(s32 arg0, u8 *arg1) {
    s32 temp_v0 = *(s32 *)(arg1 + 0x20);
    switch (arg0) {
    case 0:
        *(u16 *)(arg1 + 2) &= 0xFFFD;
        sPortErrorNodes[temp_v0] = arg1;
        break;
    case 1:
        break;
    }
    return 0;
}

/* mkdraft:AreaSelect_Gen1WarpLabelNodeCb begin */

/* UI callback for 'WAP0'..'WAP3' ('Warp to the present time.') labels. Shown only above Gen 1 cartridges (gameId 1..4) and tracks the controller's bobbing and exit offset. */
s32 AreaSelect_Gen1WarpLabelNodeCb(s32 arg0, u8 *arg1) {
    s32 index = *(s32 *)(arg1 + 0x20);
    u8 *p = (u8 *)&sGbPortAnims + index * 0x3C;
    s32 flag = 0;

    switch (arg0) {
        case 0: {
            s16 *q = (s16 *)((u8 *)sGen1WarpLabelOffsets + index * 4);
            q[0] = *(s16 *)(arg1 + 8) - *(s16 *)(p + 0x10);
            q[1] = *(s16 *)(arg1 + 0xA) - *(s16 *)(p + 0x12);
            break;
        }

        case 1: {
            s16 *q = (s16 *)((u8 *)sGen1WarpLabelOffsets + index * 4);
            switch (sGbPort0GameId[index * 0x14]) {
            case 1: case 2: case 3: case 4: flag = 1; break;
            }
            if (flag != 0) {
                if (sGbExitMinY < *(s16 *)(p + 0x36)) {
                    *(u16 *)(arg1 + 2) |= 2;
                    *(s16 *)(arg1 + 8) = *(s16 *)(p + 0x34) + *(s16 *)(p + 0x1C) + q[0];
                    *(s16 *)(arg1 + 0xA) = *(s16 *)(p + 0x36) + *(s16 *)(p + 0x1E) + q[1];
                } else {
                    *(u16 *)(arg1 + 2) &= ~2;
                }
            } else {
                *(u16 *)(arg1 + 2) &= ~2;
            }
            break;
        }
    }

    return 0;
}
/* mkdraft:AreaSelect_Gen1WarpLabelNodeCb end */

/* Font item group 0 callback that emits gDPPipeSync and gDPSetEnvColor(0xFF, 0xFF, 0x00, 0xFF) for inline yellow glyphs from archive 0x142. */
#ifndef VERSION_JP
s32 AreaSelect_SetFontGroupYellowEnv(s32 arg0, s32 arg1) { gDPPipeSync(D_800D0510++); gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0, 0xFF); return 0; }
#endif

extern void AreaSelect_StartGbIdleGlow(void *, s32);
extern void AreaSelect_ResetBgClipRect(void);
extern void AreaSelect_ResetPortAnims(s32);
extern s32 UiNode_SetCallback(s32, s32 (*)(s32, u8 *), s32);
extern s32 AreaSelect_N64ConsoleNodeCb(s32, u8 *);
extern s32 AreaSelect_AButtonPromptNodeCb(s32, u8 *);
extern s32 AreaSelect_ControllerNodeCb(s32, u8 *);
extern s32 AreaSelect_ControllerShadowNodeCb(s32, u8 *);
extern s32 AreaSelect_ControllerPlugNodeCb(s32, u8 *);
extern s32 AreaSelect_GbCartridgeNodeCb(s32, u8 *);
extern s32 AreaSelect_MessageTextNodeCb(s32, u8 *);
extern s32 AreaSelect_TrainerNameNodeCb(s32, u8 *);
extern s32 AreaSelect_TrainerIdNodeCb(s32, u8 *);
extern s32 AreaSelect_PortErrorNodeCb(s32, u8 *);
extern s32 AreaSelect_Gen1WarpLabelNodeCb(s32, u8 *);
extern s32 AreaSelect_SetFontGroupYellowEnv(s32, s32);

/* Initializes phase 0 (Game Pak Check): scans all 4 ports, sets up Gen 1 glow pools, builds UI tree from context->unk_0C, binds all 4CC callbacks and the 'ABTN' keyframe animation, resets the bg clip rect, and configures font item groups. */
void AreaSelect_InitGbCheckScreen(void *arg0)
{
  u8 *state; // FAKE: unused pad local, reserves a stack word; diff score 28 without it.
  struct S1_MemoryBlock *pool;
  void *node;
  s32 count;
  s32 index;
  u8 *entry; // FAKE: unused pad local, reserves a stack word; diff score 28 without it.
  sGbCheckContext = arg0;
  count = AreaSelect_ScanGbPorts();
  AreaSelect_InitGbGlowSystem();
  for (index = 0; index < 4; index++)
  {
    AreaSelect_StartGbIdleGlow((u8 *) (&sGbGlowEffects) + index * 0x18C, sGbPortEntries[index * 0x14 + 1]);
  }
  pool = (struct S1_MemoryBlock *) MainPool_AllocState(main_pool_get_available(), 0);
  sGbCheckUiTree = UiScript_Build((s32) pool, sGbCheckContext->unk_0C);
  MainPool_FinalizeAllocation(pool);
  *((s32 *) sGbCheckContext) = -1;
  _bzero(sWindowMorphWin0, 0x28);
  _bzero(sWindowMorphWin1, 0x28);
  AreaSelect_ResetPortAnims(count);
  sGbCheckUiFlags = 0;
  sGbCheckUiFlags |= 1;
  sGbCheckUiFlags |= 2;
  sGbCheckUiFlags |= 8;
  UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, 0x4E36344C), AreaSelect_N64ConsoleNodeCb, 0);
  UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, 0x4E363452), AreaSelect_N64ConsoleNodeCb, (s32) 1);
  node = UiTree_FindNode(sGbCheckUiTree, 0x4142544E);
  UiNode_SetCallback((s32) node, AreaSelect_AButtonPromptNodeCb, 0);
 UiImageNode_SetAnimationCursor(node, &sAButtonAnimCursor); UiImageNode_PlayAnimation(node, (s32) (&sAButtonAnimData)); index = 0; do { UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, index + 0x504C4731), AreaSelect_ControllerPlugNodeCb, index); UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, index + 0x47425531), AreaSelect_GbCartridgeNodeCb, index); UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, index + 0x47424431), AreaSelect_GbCartridgeNodeCb, index + 0x80); UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, index + 0x434E5431), AreaSelect_ControllerNodeCb, index); UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, index + 0x53445731), AreaSelect_ControllerShadowNodeCb, index); index++; } while (index < 4); UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, 0x57494E31), AreaSelect_MessageWindowNodeCb, (s32) 1); UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, 0x4D534730), AreaSelect_MessageTextNodeCb, 0); UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, 0x4D534731), AreaSelect_MessageTextNodeCb, (s32) 1); index = 0; do { UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, index + 0x4E414D30), AreaSelect_TrainerNameNodeCb, index); UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, index + 0x49443030), AreaSelect_TrainerIdNodeCb, index); UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, index + 0x45525230), AreaSelect_PortErrorNodeCb, index); UiNode_SetCallback(UiTree_FindNode(sGbCheckUiTree, index + 0x57415030), AreaSelect_Gen1WarpLabelNodeCb, index); index++; } while (index != 4); AreaSelect_ResetBgClipRect();
#ifndef VERSION_JP
 ResourceManager_LoadTextureFile(0x142); Font_ClearItemGroups(&sGbCheckFontGroups, 4);
  Font_SetItemGroups((s32) (&sGbCheckFontGroups), 4);
  Font_SetItemGroupAsset(0, ResourceManager_GetTexture(0x142, 1), (s32) AreaSelect_SetFontGroupYellowEnv, 0);
#endif
}

/* mkdraft:AreaSelect_DrawPortErrorTexts begin */

/* Draws per-port orange/red error messages at the saved 'ERR0'..'ERR3' anchors while sGbCheckUiFlags & 0x8: status 4 -> (23,25) 'Saved file not found.', status 3 -> (23,26) 'Please save at a POKeMON CENTER.', status 5 -> (23,27). */
void AreaSelect_DrawPortErrorTexts(void) {
    u8 **slot;
    u8 *record;
    s32 flag; // FAKE: never read; diff score 18 without it.
    s32 result;
    s32 dirty;
    u8 *text;
    u8 *style; // FAKE: never read; diff score 10 without it and its assignment.
    u8 *old_color;
    u8 *new_color;
    s32 font_id;

    if (((*(u16 *)((u8 *)&sGbCheckUiFlags)) & 8) == 0) {
        return;
    }
    Font_ResetDrawState();
    record = sGbPortEntries; slot = sPortErrorNodes;
    do {
        text = *slot;
        style = text + 0x28; // FAKE: same value as new_color below.
        old_color = text + 0x2C;
        new_color = text + 0x28;
        dirty = 0;
        font_id = 0;
        switch (record[5]) {
        case 0: break;
        case 4: font_id = (s32)Text_GetString(23, 25); break;
        case 3: font_id = (s32)Text_GetString(23, 26); break;
        case 5: font_id = (s32)Text_GetString(23, 27); break;
        }
        if (font_id != 0) {
            Font_EnableTwoCycleTexturing();
            Font_SetActive(*(u16 *)(text + 0x24), 1);
            Font_SetLineHeight(*(s8 *)(text + 0x26));
            Font_SetEnvColor(new_color[0], new_color[1], new_color[2], new_color[3]);
            if (*(u32 *)old_color != *(u32 *)new_color) {
                dirty = 1;
                Font_EnableTwoCycleTexturing();
                Font_SetPrimColor(old_color[0], old_color[1], old_color[2], old_color[3]);
            }
            if (font_id != 0) {
                result = UiText_GetAlignment(text[0x27]);
                switch (result) {
                case 2:
                    Font_Printf(*(s16 *)(text + 8), *(s16 *)(text + 0xA), font_id);
                    break;
                case 0:
                    Font_PrintfAligned(*(s16 *)(text + 8), *(s16 *)(text + 0xA), 1, font_id);
                    break;
                case 1:
                    Font_PrintfAligned(*(s16 *)(text + 8), *(s16 *)(text + 0xA), 2, font_id);
                    break;
                }
            }
            if (dirty != 0) {
                Font_DisableTwoCycleTexturing();
            }
        }
        record += 0x14;
    } while (++slot != (u8 **)&sGbGlowEffects);
    Font_EndDraw();
}
/* mkdraft:AreaSelect_DrawPortErrorTexts end */

extern void func_81600F0C(s32, s16, s16, s16, s32);
/* Renders one frame of Game Pak Check: stage frame, clipped backdrop, GB Check UI tree, persistent Maiko UI tree, and port error texts, then submits the frame and increments sGbCheckFrameCount. */
void AreaSelect_DrawGbCheckFrame(void) {
    s32 pad;
    u8 *image;

    image = StageContext_GetCurrentImage();
    BgStage_DrawFrame();
    func_81600F0C(((s32 *)sGbCheckContext)[1], *(s16 *)sGbBgClipRect, sGbBgClipRectY, sGbBgClipRectW, sGbBgClipRectH);
    Gfx_SetScissorRect(&D_800D0510, 0, 0, *(s16 *)(image + 4), *(u16 *)(image + 6));
    UiTree_Draw(sGbCheckUiTree);
    UiTree_Draw(((u8 *)sGbCheckContext->unk_1C));
    AreaSelect_DrawPortErrorTexts();
    BgStage_AdvanceFrame();
    sGbCheckFrameCount += 1;
}

extern s32 sGbIntroTimer, sGbBurstTriggered;

/* Resets the intro delay counter (sGbIntroTimer = 0) and clears sGbBurstTriggered before starting the cartridge hop-in sequence. */
void AreaSelect_InitGbCheckIntro(void) {
    sGbIntroTimer = 0;
    sGbBurstTriggered = 0;
}

/* Waits 5 frames (sCartArcStartDelay), launches the parabolic cartridge insertion arc on all 4 ports, then returns AreaSelect_AreAllPortAnimsDone(). */
s32 AreaSelect_UpdateGbCheckIntro(void) {
    s16 *p;
    s32 result = 0;

    if (sGbIntroTimer < 0x14) {
        sGbIntroTimer++;
    }
    p = &sGbPortAnims;
    if (sGbIntroTimer == sCartArcStartDelay) {
        do {
            AreaSelect_StartCartArcAnim(p);
            p += 0x1E;
        } while (p != (s16 *)sWindowMorphWin0);
    } else if (sCartArcStartDelay < sGbIntroTimer) {
        if (AreaSelect_AreAllPortAnimsDone() != 0) {
            result = 1;
        }
    }
    return result;
}

extern void Audio_PlayCue(s32);
/* Checks P1 newly pressed buttons: A (0x8000) plays confirm SFX 0x33 and returns 1; B (0x4000) plays cancel SFX 3 and returns -1; otherwise returns 0. */
s32 AreaSelect_PollGbCheckInput(void) { s32 result = 0; if ((*(u16 *)((u8 *)D_80087200 + 8) & 0x8000) != 0) { Audio_PlayCue(0x33); result = 1; } else if ((*(u16 *)((u8 *)D_80087200 + 8) & 0x4000) != 0) { Audio_PlayCue(3); result = -1; } return result; }

/* Resets sGbExitTimer = 0, starts the 'WIN0'/'WIN1' morphs, and sets sGbBurstTriggered = 1 so Gen 1 cartridges burst with sparkles on confirm. */
void AreaSelect_StartGbCheckExit(void) {
    sGbExitTimer = 0;
    AreaSelect_StartWindowMorph(sWindowMorphWin0);
    AreaSelect_StartWindowMorph(sWindowMorphWin1);
    sGbBurstTriggered = 1;
}

#define F17_EASE(n) (((n) > 0 ? (n) : 0))

#define TBL_A ((E368 *)sN64ConsolePos)
#define TBL_B ((E378 *)&sGbPortAnims)

/* Accelerates the N64 console upward immediately (y = t*(t*-14 - 4)) and controllers/carts 4 frames later, clamped to -480. Returns 1 when all are off-screen, WIN1 morph finished, and Gen 1 sparkles ended. */
s32 AreaSelect_UpdateGbCheckExit(void)
{
  s32 result;
  s32 t;
  s32 n;
  s32 lim;
  float new_var3;
  s32 new_var;
  int new_var2;
  s16 a;
  s16 b;
  s16 c;
  s32 v;
  f32 f;
  f32 x;
  f32 yy;
  f32 scale;
  f32 offset;
  u8 *p;
  t = sGbExitTimer;
  if (t < 0x400)
  {
    sGbExitTimer = t + 1;
    t = sGbExitTimer;
  }
  scale = sGbExitAccelY;
  offset = sGbExitInitVelY;
  p = sN64ConsolePos;
 f = t; new_var3 = (f * scale) + offset; if (new_var3 > 0.0f) { } x = f * new_var3; v = ((x > 0.0f) ? (0.5f) : (-0.5f)) + x; lim = sGbExitMinY; a = v; new_var = lim; if (((s16) v) < new_var) { a = new_var; } do { *((s16 *) (p + 2)) = a; p += 4; } while (p < (sN64ConsolePos + 8)); result = 0; n = t - 4; if (n < 0) { if (1) /* FAKE */ { n = 0; } } f = n; yy = (f * scale) + offset; if (yy) { } new_var2 = 0x36; x = f * yy; v = ((x > 0.0f) ? (0.5f) : (-0.5f)) + x; b = v; if (0) { } if (((s16) v) < new_var) { b = new_var; } p = (u8 *) (&sGbPortAnims); if (p != 0) { } do { *((s16 *) (p + new_var2)) = b; p += 0x3C; } while (p < sWindowMorphWin0); n = t - 4; t ^= 0; /* FAKE */ if (n < 0) { n = 0; } f = n; yy = (f * scale) + offset; if (yy) { } x = f * yy; v = ((x > 0.0f) ? (0.5f) : (-0.5f)) + x;
  c = v;
  {
    if (1)
    {
    }
  }
  if (((s16) v) < new_var)
  {
    c = new_var;
  }
  sGbPort0CartExitY = c;
  sGbPort1CartExitY = c;
  if (!v)
  {
  }
  sGbPort2CartExitY = c;
  sGbPort3CartExitY = c;
  if ((((a == new_var) && (b == new_var)) && (c == new_var)) && ((*((s16 *) sWindowMorphWin1)) == 3))
  {
    sGbExitTimer = t - 1;
    if (AreaSelect_AreGbParticlesFinished() != 0)
    {
      result = 1;
    }
  }
  return result;
}

extern void AreaSelect_ResetBgClipRect();
/* Resets the backdrop clip rect to full screen, starts a 5-frame fade-out to opaque, and fades BGM over 15 frames when returning to the title screen. */
void AreaSelect_StartGbCheckCancel(void) { AreaSelect_ResetBgClipRect(); StageFade_StartFromTransparent(5); Audio_FadeOutAllForStage(15); }

/* Runs the 6-state Game Pak Check FSM: 0 wait fade-in + 2f, 1 intro hop-in, 2 poll A/B (A->state 3, B->state 4), 3 exit slide-up -> 5, 4 wait cancel fade-out -> 5. */
s32 AreaSelect_StepGbCheckState(s32 arg0) {
    s32 result;
    s32 state = arg0;

    switch (arg0) {
        case 0:
            if (StageContext_GetFadeMode() == 0) {
                sGbFadeInWaitTimer = sGbFadeInWaitTimerRead + 1;
            }
            if (sGbFadeInWaitTimer >= 2) {
                state = 1;
                AreaSelect_InitGbCheckIntro();
                sGbFadeInWaitTimer = 0;
            }
            break;

        case 1:
            AreaSelect_SetBgClipRect(sBgClipMarginLeft, sBgClipMarginTop,
                          -sBgClipMarginLeft - sBgClipMarginRight + 640,
                          -sBgClipMarginTop - sBgClipMarginBottom + 480);
            if (AreaSelect_UpdateGbCheckIntro()) {
                state = 2;
                sGbCheckUiFlags |= 4;
            }
            break;

        case 2:
            result = AreaSelect_PollGbCheckInput();
            if (result == -1) {
                state = 4;
                AreaSelect_StartGbCheckCancel();
            } else if (result == 1) {
                state = 3;
                *(s32 *)sGbCheckContext = 0;
                AreaSelect_ResetBgClipRect();
                AreaSelect_StartGbCheckExit();
                sGbCheckUiFlags &= ~1;
                sGbCheckUiFlags &= ~2;
                sGbCheckUiFlags &= ~8;
            }
            if (result != 0) {
                sGbCheckUiFlags &= ~4;
            }
            break;

        case 3:
            if (AreaSelect_UpdateGbCheckExit()) {
                state = 5;
            }
            break;

        case 4:
            if (StageContext_GetFadeMode() == 1) {
                state = 5;
            }
            break;
    }
    return state;
}

extern void AreaSelect_UpdateAllPortAnims();
extern void AreaSelect_DrawGbCheckFrame();
s32 AreaSelect_StepGbCheckState(s32);

/* Waits 2 blank frames, fades in over 5 frames, and runs the Game Pak Check main loop (poll, scan ports, update anims, draw frame, step FSM) until state 5. */
void AreaSelect_RunGbCheckLoop(void) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(5);
    do {
        Game_ReadInputs();
        AreaSelect_ScanGbPorts();
        AreaSelect_UpdateAllPortAnims();
        AreaSelect_DrawGbCheckFrame();
        temp_v0 = AreaSelect_StepGbCheckState(var_s0);
        var_s0 = temp_v0;
    } while (temp_v0 != 5);
}
