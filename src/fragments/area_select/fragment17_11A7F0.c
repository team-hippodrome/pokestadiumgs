#include "global.h"
#include "fragment17.h"
#include "44E70.h"
#include "4CC20.h"

/* Spawns 16 radial star particles evenly spaced around 360 degrees (step 4096 = 22.5 deg, offset 2048 = 11.25 deg) at speed 4.0 and initial Y bias -6.0. */
void AreaSelect_InitConfirmBurstParticles(s16 *arg0) {
    s16 *origin = arg0 + 2;
    f32 *particle = (f32 *) ((u8 *) arg0 + 0x18);
    s32 i;

    for (i = 0; i < 16; i++) {
        particle[0] = origin[0];
        particle[1] = origin[1];
        particle[2] = 1.0f;
        particle[3] = 1.0f;
        particle[4] = D_80087E50[(u16)(i * 4096 + 2048) >> 4] * sConfirmBurstSpeed;
        particle[5] = 0.0f - D_80088E50[(u16)(i * 4096 + 2048) >> 4] * sConfirmBurstSpeed + sConfirmBurstInitVelY;
        particle += 6;
    }
}
/* mkdraft:AreaSelect_UpdateConfirmBurst begin */

/* Advances all 16 burst particles under gravity 0.2/frame^2, holds alpha at 255 for 10 frames, then fades to 0 over 30 frames (sConfirmBurstFadeFrames) before deactivating. */
void AreaSelect_UpdateConfirmBurst(s16 *arg0)
{
  AreaSelectBurstParticle *e;
  s16 *o;
  s32 i;
  s32 v;
  f32 vx;
  f32 t;

  arg0[1] += 1;
  e = (AreaSelectBurstParticle *) ((u8 *) arg0 + 0x18);
  o = arg0 + 2;
  v = arg0[1] - 10;
  if (v < 0)
  {
    v = 0;
  }
  arg0[4] = 0xFF - (s32) ((u32) v * 0xFF) / sConfirmBurstFadeFrames;
  if (arg0[4] > 0)
  {
    for (i = 0; i < 16; i += 4)
    {
      vx = e[0].vel_x;
      t = (sConfirmBurstGravity * ((f32) arg0[1])) + e[0].vel_y;
      e[0].center_x = (vx * ((f32) arg0[1])) + ((f32) o[0]);
      e[0].center_y = (t * ((f32) arg0[1])) + ((f32) o[1]);
      vx = e[1].vel_x;
      t = (sConfirmBurstGravity * ((f32) arg0[1])) + e[1].vel_y;
      e[1].center_x = (vx * ((f32) arg0[1])) + ((f32) o[0]);
      e[1].center_y = (t * ((f32) arg0[1])) + ((f32) o[1]);
      vx = e[2].vel_x;
      t = (sConfirmBurstGravity * ((f32) arg0[1])) + e[2].vel_y;
      e[2].center_x = (vx * ((f32) arg0[1])) + ((f32) o[0]);
      e[2].center_y = (t * ((f32) arg0[1])) + ((f32) o[1]);
      vx = e[3].vel_x;
      t = (sConfirmBurstGravity * ((f32) arg0[1])) + e[3].vel_y;
      e[3].center_x = (vx * ((f32) arg0[1])) + ((f32) o[0]);
      e[3].center_y = (t * ((f32) arg0[1])) + ((f32) o[1]);
      e += 4;
    }
  }
  else
  {
    arg0[0] = 0;
  }
}
/* mkdraft:AreaSelect_UpdateConfirmBurst end */

/* mkdraft:AreaSelect_DrawConfirmBurst begin */
extern AreaSelectBurstParticle sConfirmBurstParticles[16];

/* Steps and draws the 16-star confirm burst using setup DL sConfirmBurstSetupDL, texture archive 0x93 entry 0, prim color (with fading alpha), and env color. */
void AreaSelect_DrawConfirmBurst(void) {
    s16 *state;
    f32 bias;
    f32 width;
    f32 height;
    f32 *dims;
    s32 draw_width;
    s32 i;
    u16 *texture;
    AreaSelectBurstParticle *slot;

    state = &sConfirmBurstState;
    if (*state != 0) {
        AreaSelect_UpdateConfirmBurst(state);
    }
    if (*state != 0) {
        texture = (u16 *)sConfirmBurstTexture;
        slot = sConfirmBurstParticles;
        if (texture != 0) {
            gSPDisplayList(D_800D0510++, &sConfirmBurstSetupDL);
            gDPSetColor(D_800D0510++, 0xFA, _SHIFTL(sConfirmBurstPrimColor[1], 16, 8) | _SHIFTL(sConfirmBurstPrimColor[2], 8, 8) | _SHIFTL(sConfirmBurstPrimColor[0], 24, 8) | _SHIFTL(sConfirmBurstAlpha, 0, 8));
            gDPSetColor(D_800D0510++, 0xFB, _SHIFTL(sConfirmBurstEnvColor[1], 16, 8) | _SHIFTL(sConfirmBurstEnvColor[2], 8, 8) | _SHIFTL(sConfirmBurstEnvColor[0], 24, 8) | _SHIFTL(255, 0, 8));
            Texture_LoadBlock((u8 *)texture);
            i = 0;
            do {
                dims = (f32 *)((u8 *)slot + 8);
                width = (f32)(u32)texture[0] * slot->scale_x;
                height = (f32)(u32)texture[1] * slot->scale_y;
                bias = width > 0.0f ? 0.5f : -0.5f;
                draw_width = (s32)(bias + width);
                bias = height > 0.0f ? 0.5f : -0.5f;
                if (dims[0] > 0.001f && dims[1] > 0.001f) {
                    s16 scale_w = (s16)(1024.0f / dims[0]);
                    s16 scale_h = (s16)(1024.0f / dims[1]);

                    GfxRect_DrawTextured((s16)(s32)(slot->center_x - width / 2),
                                         (s16)(s32)(slot->center_y - height / 2),
                                         draw_width, (s32)(bias + height), 0, 0,
                                         scale_w, scale_h, 0);
                }
                i++;
                slot++;
            } while (i != 16);
        }
    }
}
/* mkdraft:AreaSelect_DrawConfirmBurst end */

s32 ResourceManager_GetTexture(s32, s32);

/* Deactivates the confirm burst overlay and caches its star texture from archive 0x93 (147) entry 0. */
void AreaSelect_InitConfirmBurst(void) {
    sConfirmBurstState = 0;
    sConfirmBurstTexture = ResourceManager_GetTexture(0x93, 0);
}

// Starts the overlay when it is idle: stores the position and the two colors
// (sConfirmBurstPrimColor, with alpha sConfirmBurstAlpha = 255, and sConfirmBurstEnvColor) that AreaSelect_DrawConfirmBurst
// draws with. Returns 1 when started and 0 when the overlay was already active.
/* Starts the 16-star burst at (x, y) with the given prim and env RGB triples (alpha 255) when idle; returns 1 if started. */
s32 AreaSelect_StartConfirmBurst(s32 x, s32 y, u8 *color, u8 *color2) {
    s32 result = 0;
    /* The overlay header at 0x822109C0 (sConfirmBurstState above); linker_scripts/us/datamig_bss.ld
     * pins this object's .data there. */
    static AreaSelectConfirmBurstHeader sConfirmBurstHeader = { 0 };

    if (sConfirmBurstHeader.state == 0) {
        sConfirmBurstHeader.state = 1;
        sConfirmBurstHeader.unk_02 = 0;
        sConfirmBurstHeader.x = x;
        sConfirmBurstHeader.y = y;
        *(Color_RGB8 *)sConfirmBurstPrimColor = *(Color_RGB8 *)color;
        result = 1;
        *(Color_RGB8 *)sConfirmBurstEnvColor = *(Color_RGB8 *)color2;
        sConfirmBurstAlpha = 0xFF;
        AreaSelect_InitConfirmBurstParticles(&sConfirmBurstHeader);
    }
    return result;
}
