#include "global.h"
#include "fragment79.h"
#include "6E850.h"

// Translation unit for the 26-record trail pool (Stadium 1 counterpart:
// src/fragments/battle_engine/battle_engine_354CD0.c). Its .text starts at 0x84166130 and its
// .rodata at the 16-byte-aligned 0x8418C8E0; the three zero words that end
// fragment79_3D4DA0.c's .rodata (after OwnerAnchoredFourStream_Draw's constants) pad up to that boundary.
// GS adds a live scalar at 0x0C before the pool node's position.
//@src/fragments/79/fragment79_3C60B0.c
extern s16 sLeafTrailPoolPhase, sLeafTrailPoolFrameCount;

// Unlike Stadium 1's fifty-record pool, GS initializes twenty-six records.
void TrailEffectPool_Init(void) {
    Trail50Effect *var_v0 = &sBattleVfxSharedArena[0];
    Trail50EffectNode *var_a0;
    s32 i;
    s32 j;

    sLeafTrailPoolPhase = 0;
    sLeafTrailPoolFrameCount = 0;

    for (i = 0; i < 26; i++, var_v0++) {
        var_v0->active = 0;
        var_v0->unk004 = 0;
        var_v0->unk006 = 0;

        var_a0 = &var_v0->samples[0];

        for (j = 0; j < 10; j++, var_a0++) {
            var_a0->alpha = 0;
            var_a0->scale = 1.0f;
            var_a0->angle = 0.0f;

            var_a0->position.x = 0.0f;
            var_a0->position.y = 0.0f;
            var_a0->position.z = 0.0f;
            var_a0->velocity.x = 0.0f;
            var_a0->velocity.y = 0.0f;
            var_a0->velocity.z = 0.0f;
        }
    }
}
/* Spawns one Razor Leaf or Petal Dance projectile in the 26-slot pool above the user with downward drift. */
void TrailEffectPool_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8,
                           u8 arg9, f32 argA, f32 argB, f32 argC, s16 argD) {
    Trail50Effect *var_v1;
    Trail50EffectNode *var_s0;
    s32 i;
    s32 j;
    Vec3f sp7C;
    Vec3f sp70;
    Vec3f sp64;
    f32 temp_fv1;

    if (sLeafTrailPoolPhase == 2) {
        return;
    }

    temp_fv1 = BattleAnim_GetSecondaryOwnerScale() * 0.5f;

    sp7C.x = arg0;
    sp7C.y = (80.0f * temp_fv1) + arg1;
    sp7C.z = arg2;

    sp70.x = arg3;
    sp70.y = arg4;
    sp70.z = arg5;

    sp64.x = 0.0f;
    sp64.y = temp_fv1 * -2.0;
    sp64.z = 0.0f;

    var_v1 = &sBattleVfxSharedArena[0];

    for (i = 0; i < 26; i++, var_v1++) {
        if (var_v1->active == 0) {
            var_v1->active = 1;
            var_v1->age = 0;
            var_v1->unk004 = 0;
            var_v1->unk006 = argD;
            var_v1->color[0] = arg6;
            var_v1->color[1] = arg7;
            var_v1->color[2] = arg8;
            var_v1->unk024 = sp7C;
            var_v1->unk018 = argC;
            var_v1->unk010 = argA;
            var_v1->unk014 = temp_fv1;

            if (arg0 > 0.0) {
                var_v1->unk008 = -1;
            } else {
                var_v1->unk008 = 1;
            }

            var_s0 = var_v1->samples;
            for (j = 0; j < 10; j++, var_s0++) {
                var_s0->alpha = (arg9 * (9 - j)) / 10;
                var_s0->scale = argB;
                var_s0->angle = ((guRandom() % 120) * TWO_PI_F) / 120.0;
                var_s0->position = sp7C;
                var_s0->velocity = sp70;
                var_s0->acceleration = sp64;
            }
            break;
        }
    }
}

/* Rotates a ribbon cross-section offset vector using (90 deg, angle, angle) Euler angles for leaf/petal trails. */
void TrailEffectPool_RotateVertexOffset(f32 arg0, f32 *arg1, f32 arg2) {
    f32 sp30[4][4];
    f32 angle = (arg0 * 360.0) / (f64)TWO_PI_F;
    guRotateRPYF(sp30, 90.0f, angle, angle);
    guMtxXFMF(sp30, 0.0f, 0.0f, arg2, &arg1[0], &arg1[1], &arg1[2]);
}
extern f32 __sinf(f32);
extern f32 __cosf(f32);

/* Advances a leaf/petal trail through swirling hover (phase 0), target-aimed launch, and horizontal acceleration (phase 1). */
void TrailEffectPool_AdvanceNodes(Trail50Effect *arg0) {
    f64 grow = 2.0;
    f32 floor_y = 0.0f;
    f32 gain = 20.0f;
    s32 next_age = 1;
    s32 i;
    f32 wave_scale = arg0->unk014;
    Trail50EffectNode *var_s0 = &arg0->samples[0];
    f32 denom;
    f32 dy;
    Vec3f anchor;
    f64 step = 2.0;
    s32 trigger = 21;

    for (i = 0; i < 10; i++, var_s0++) {
        if (i == 0) {
            var_s0->previous_scale = var_s0->scale;
            var_s0->unk0C = var_s0->angle;
            var_s0->previous_position = var_s0->position;
            var_s0->previous_velocity = var_s0->velocity;

            switch (arg0->age) {
            case 0:
                var_s0->position.x += var_s0->acceleration.x;
                var_s0->position.y += var_s0->acceleration.y;
                var_s0->position.z += var_s0->acceleration.z;
                var_s0->angle += arg0->unk010;
                var_s0->acceleration.x += __sinf(var_s0->angle) * wave_scale;
                var_s0->acceleration.z += __cosf(var_s0->angle) * wave_scale;
                if (arg0->unk004 >= trigger) {
                    arg0->age = next_age;
                    arg0->unk004 = 0;
                    BattleAnim_GetTertiaryOwnerTargetPos(&anchor);
                    denom = Math_AbsF32(anchor.x - var_s0->position.x);
                    if (anchor.y < floor_y) {
                        anchor.y = floor_y;
                    }
                    dy = anchor.y - var_s0->position.y;
                    var_s0->velocity.y = (dy * gain) / denom;
                }
                break;

            case 1:
                var_s0->position.x += var_s0->velocity.x;
                var_s0->position.y += var_s0->velocity.y;
                var_s0->position.z += var_s0->velocity.z;
                var_s0->angle += arg0->unk010;
                if (arg0->unk008 > 0) {
                    var_s0->velocity.x += step;
                    if (var_s0->velocity.x > 20.0f) {
                        var_s0->velocity.x = 20.0f;
                    }
                } else {
                    var_s0->velocity.x -= step;
                    if (var_s0->velocity.x < -20.0f) {
                        var_s0->velocity.x = -20.0f;
                    }
                }
                break;
            }

            var_s0->scale += grow;
            if (arg0->unk018 < var_s0->scale) {
                var_s0->scale = arg0->unk018;
            }
        } else {
            var_s0->previous_scale = var_s0->scale;
            var_s0->unk0C = var_s0->angle;
            var_s0->previous_position = var_s0->position;
            var_s0->previous_velocity = var_s0->velocity;

            var_s0->position = var_s0[-1].previous_position;
            var_s0->angle = var_s0[-1].unk0C;
            var_s0->velocity = var_s0[-1].previous_velocity;
            var_s0->scale = var_s0[-1].previous_scale;
        }
    }
}

/* Advances end-phase shutdown timing and ticks all 26 active leaf/petal trail records. */
s32 TrailEffectPool_IsComplete(void) {
    s32 i;
    Trail50Effect *stream;
    s32 state_flag;

    sLeafTrailPoolFrameCount++;
    // Setup routines initialize this flag to 0 or 1; its getter returns u32.
    //@src/fragments/79/fragment79_377F80.c
    state_flag = BattleAnim_GetImpactPhaseFlag();
    if (state_flag == 1 && sLeafTrailPoolPhase == 0) {
        sLeafTrailPoolEndFrame = sLeafTrailPoolFrameCount + 70;
        sLeafTrailPoolPhase = 1;
    } else if (sLeafTrailPoolPhase == 1) {
        if (sLeafTrailPoolEndFrame - 50 < sLeafTrailPoolFrameCount) {
            sLeafTrailPoolPhase = 2;
        }
    } else if (sLeafTrailPoolPhase == 2) {
        if (sLeafTrailPoolEndFrame < sLeafTrailPoolFrameCount) {
            return -1;
        }
    }
    stream = &sBattleVfxSharedArena[0];
    for (i = 0; i < 26; i++, stream++) {
        if (stream->active == 1) {
            stream->unk004++;
            if (stream->age == 1 && stream->unk006 < stream->unk004) {
                stream->active = 0;
            } else {
                TrailEffectPool_AdvanceNodes(stream);
            }
        }
    }
    return 0;
}

extern void *Gfx_AllocDisplayList(s32);
extern void func_8007D454(void *, f32, f32, f32);
// Draws the 26 pooled trails with texture sBattleAnimAssetPointers[arg1]: an unk014-scaled marker at each
// active record's head sample, then a 20-vertex strip from its 10 samples. Same body as Pokemon
// Stadium 1 Trail50Effect_Draw (src/fragments/battle_engine/battle_engine_354CD0.c there),
// which draws 50 records with a fixed, wrapping texture.
Gfx *TrailEffectPool_Draw(Gfx *arg0, s32 arg1) {
    s32 i;
    s32 j;
    s32 k;
    Trail50EffectNode *temp_s0;
    Trail50Effect *var_s5;
    Vtx *var_s0;
    Vec3f sp184;
    UNUSED s32 pad[15]; // FAKE: unused stack space (also in Stadium 1); sets the frame layout.
    Mtx *temp_v0;
    Mtx sp100;
    Mtx spC0;
    f32 temp_fs1;
    s16 var_s3;
    f32 tmp;

    gDPLoadTextureBlock(arg0++, sBattleAnimAssetPointers[arg1], G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_CLAMP,
                        G_TX_NOMIRROR | G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);

    var_s5 = &sBattleVfxSharedArena[0];
    for (i = 0; i < 26; i++, var_s5++) {
        if (var_s5->active == 1) {
            temp_s0 = &var_s5->samples[0];
            tmp = var_s5->unk014;
            if (temp_s0->position.y > 0.0f) {
                temp_fs1 = (temp_s0->angle * 360.0f) / (f64)TWO_PI_F;
                temp_v0 = Gfx_AllocDisplayList(sizeof(Mtx) * 1);
                guTranslate(temp_v0, temp_s0->position.x, temp_s0->position.y, temp_s0->position.z);
                func_8007D454(&sp100, 90.0f, temp_fs1, temp_fs1);
                guMtxCatL(&sp100, temp_v0, temp_v0);
                guScale(&spC0, tmp, tmp, tmp);
                guMtxCatL(&spC0, temp_v0, temp_v0);

                gSPMatrix(arg0++, temp_v0, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
                gSPDisplayList(arg0++, sLeafPetalHeadQuadDL);
                gSPPopMatrix(arg0++, G_MTX_MODELVIEW);
            }

            var_s5->vertices = Gfx_AllocDisplayList(sizeof(Vtx) * 20);

            var_s0 = var_s5->vertices;
            for (j = 0; j < 10; j++) {
                TrailEffectPool_RotateVertexOffset(temp_s0->angle, &sp184.x, temp_s0->scale * tmp);

                var_s3 = temp_s0->position.y + sp184.y;
                if (var_s3 < 0) {
                    var_s3 = 0;
                }

                var_s0->v.ob[0] = temp_s0->position.x + sp184.x;
                var_s0->v.ob[1] = var_s3;
                var_s0->v.ob[2] = temp_s0->position.z + sp184.z;
                var_s0->v.cn[0] = var_s5->color[0];
                var_s0->v.cn[1] = var_s5->color[1];
                var_s0->v.cn[2] = var_s5->color[2];
                var_s0->v.cn[3] = temp_s0->alpha;
                var_s0++;

                TrailEffectPool_RotateVertexOffset(temp_s0->angle + M_PI_F, &sp184.x, temp_s0->scale * tmp);

                var_s3 = temp_s0->position.y + sp184.y;
                if (var_s3 < 0) {
                    var_s3 = 0;
                }

                var_s0->v.ob[0] = temp_s0->position.x + sp184.x;
                var_s0->v.ob[1] = var_s3;
                var_s0->v.ob[2] = temp_s0->position.z + sp184.z;
                var_s0->v.cn[0] = var_s5->color[0];
                var_s0->v.cn[1] = var_s5->color[1];
                var_s0->v.cn[2] = var_s5->color[2];
                var_s0->v.cn[3] = temp_s0->alpha;
                var_s0++;

                temp_s0++;
            }

            var_s0 = var_s5->vertices;

            gSPDisplayList(arg0++, sLeafTrailStripSetupDL);

            for (k = 0; k < 9; k++) {
                gSPVertex(arg0++, var_s0, 4, 0);
                gSP2Triangles(arg0++, 0, 2, 1, 0, 2, 3, 1, 0);
                var_s0 += 2;
            }
        }
    }

    return arg0;
}

