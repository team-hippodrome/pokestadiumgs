#include "global.h"
#include "fragment79.h"

// Four 0x41C-byte streams, each retaining fifteen current/previous samples.
// GS adds a live scalar at 0x0C before the pool node's position.
//@src/fragments/79/fragment79_3C60B0.c
extern s16 sLeafTrailPoolPhase, sLeafTrailPoolFrameCount;

/* Initializes the 4-slot OwnerAnchoredFourStream pool (Poison Sting, Twineedle, Pin Missile) with default 0.16 marker scale. */
void OwnerAnchoredFourStream_Init(void) {
    s32 i;
    s32 j;
    OwnerAnchoredFourStream* var_v0 = (OwnerAnchoredFourStream *)sStingerStreamPoolPtr;
    FourStreamTrailNode* var_a0;

    for (i = 0; i < 4; i++, var_v0++) {
        var_v0->active = 0;
        var_v0->age = 0;
        var_v0->lifetime = 0;
        var_v0->marker_scale = 0.16f;

        var_a0 = &var_v0->samples[0];
        for (j = 0; j < 15; j++, var_a0++) {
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

/* Activates one free stinger stream slot, halving scale when the user is Weedle (species 13). */
void OwnerAnchoredFourStream_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9,
                   f32 argA, f32 argB, f32 argC, s16 argD) {
    s32 i;
    s32 j;
    OwnerAnchoredFourStream* var_v1;
    FourStreamTrailNode* var_s0;
    Vec3f sp64;
    Vec3f sp58;

    sp64.x = arg0;
    sp64.y = arg1;
    sp64.z = arg2;
    sp58.x = arg3;
    sp58.y = arg4;
    sp58.z = arg5;

    var_v1 = (OwnerAnchoredFourStream *)sStingerStreamPoolPtr;
    for (i = 0; i < 4; i++, var_v1++) {
        if (var_v1->active == 0) {
            var_v1->active = 1;
            var_v1->age = 0;
            var_v1->lifetime = argD;
            var_v1->color[0] = arg6;
            var_v1->color[1] = arg7;
            var_v1->color[2] = arg8;
            var_v1->angle_step = argA;

            if (BattleAnim_GetSecondaryOwnerSpecies() == 0xD) {
                var_v1->marker_scale = 0.08f;
                var_v1->scale_limit = argC * 0.5f;
            } else {
                var_v1->marker_scale = 0.16f;
                var_v1->scale_limit = argC;
            }

            var_v1->particle = func_84109B88(sp64, 2);
            if (arg3 < 0.0) {
                var_v1->direction = -1;
            } else {
                var_v1->direction = 1;
            }

            var_s0 = &var_v1->samples[0];
            for (j = 0; j < 15; j++, var_s0++) {
                var_s0->alpha = (arg9 * (0xE - j)) / 15;
                var_s0->scale = argB;
                var_s0->angle = ((guRandom() % 120) * TWO_PI_F) / 120.0;
                var_s0->position = sp64;
                var_s0->velocity = sp58;
            }
            break;
        }
    }
}

/* Computes an X-axis-rotated cross-section offset vector for an OwnerAnchoredFourStream ribbon vertex. */
void OwnerAnchoredFourStream_Update(f32 arg0, f32 *arg1, f32 arg2) {
    UNUSED f32 pad[16]; // FAKE: inherited unused matrix-sized storage.
    f32 sp30[4][4];
    f64 two_pi;
    two_pi = (f64)TWO_PI_F;
    guRotateF(sp30, (arg0 * 360.0) / two_pi, 1.0f, 0.0f, 0.0f);
    guMtxXFMF(sp30, 0.0f, 0.0f, arg2, &arg1[0], &arg1[1], &arg1[2]);
}

/* Advances the stinger head with horizontal acceleration and shifts samples 1..14 along the trail chain. */
void OwnerAnchoredFourStream_UpdateNodeChain(u8 *data) {
    OwnerAnchoredFourStream *arg0 = (OwnerAnchoredFourStream *)data;
    s32 i;
    FourStreamTrailNode* var_s0 = &arg0->samples[0];

    for (i = 0; i < 15; i++, var_s0++) {
        if (i == 0) {
            var_s0->previous_scale = var_s0->scale;
            var_s0->previous_angle = var_s0->angle;

            var_s0->previous_position = var_s0->position;
            var_s0->previous_velocity = var_s0->velocity;

            var_s0->position.x += var_s0->velocity.x;
            var_s0->position.y += var_s0->velocity.y;
            var_s0->position.z += var_s0->velocity.z;

            var_s0->angle += arg0->angle_step;
            if (arg0->direction > 0) {
                var_s0->velocity.x += 0.4;
                if (var_s0->velocity.x > 20.0) {
                    var_s0->velocity.x = 20.0f;
                }
            } else {
                var_s0->velocity.x -= 0.4;
                if (var_s0->velocity.x < -20.0) {
                    var_s0->velocity.x = -20.0f;
                }
            }

            func_84109BA4(arg0->particle, var_s0->position);

            var_s0->scale += 2.0;
            if (arg0->scale_limit < var_s0->scale) {
                var_s0->scale = arg0->scale_limit;
            }
        } else {
            var_s0->previous_scale = var_s0->scale;
            var_s0->previous_angle = var_s0->angle;

            var_s0->previous_position = var_s0->position;
            var_s0->previous_velocity = var_s0->velocity;

            var_s0->position = var_s0[-1].previous_position;
            var_s0->angle = var_s0[-1].previous_angle;
            var_s0->velocity = var_s0[-1].previous_velocity;
            var_s0->scale = var_s0[-1].previous_scale;
        }
    }
}

/* Ticks all 4 OwnerAnchoredFourStream slots, deactivating expired streams and updating active node chains. */
s32 OwnerAnchoredFourStream_IsComplete(void) {
    u8 *ptr = sStingerStreamPoolPtr;
    s32 i = 0;
    do {
        if (*(s16 *)ptr == 1) {
            *(s16 *)(ptr + 2) = *(s16 *)(ptr + 2) + 1;
            if (*(s16 *)(ptr + 4) < *(s16 *)(ptr + 2)) {
                *(s16 *)ptr = 0;
            } else {
                OwnerAnchoredFourStream_UpdateNodeChain(ptr);
            }
        }
        i++;
        ptr += 0x41C;
    } while (i != 4);
    return 0;
}

extern u32 Gfx_AllocDisplayList(s32);
extern void func_8007D454(void *, f32, f32, f32);
// Draws each active owner-anchored stream: a marker_scale-scaled marker at the head sample,
// then a 30-vertex strip from the 15 samples. Same body as Pokemon Stadium 1
// OwnerAnchoredFourStream_Draw (src/fragments/battle_engine/battle_engine_3540B0.c there).
Gfx *OwnerAnchoredFourStream_Draw(Gfx *arg0) {
    s32 i;
    s32 j;
    s32 k;
    FourStreamTrailNode *temp_s0;
    OwnerAnchoredFourStream *var_s5;
    Vtx *var_s0;
    Vec3f sp154;
    UNUSED s32 pad[15]; // FAKE: unused stack space (also in Stadium 1); sets the frame layout.
    Mtx *temp_v0;
    Mtx sp100;
    Mtx spC0;
    s16 var_s3;

    var_s5 = (OwnerAnchoredFourStream *)sStingerStreamPoolPtr;
    for (i = 0; i < 4; i++, var_s5++) {
        if (var_s5->active == 1) {
            temp_s0 = &var_s5->samples[0];
            if (temp_s0->position.y > 0.0f) {
                temp_v0 = (Mtx *)Gfx_AllocDisplayList(sizeof(Mtx) * 1);
                guTranslate(temp_v0, temp_s0->position.x, temp_s0->position.y, temp_s0->position.z);
                func_8007D454(&sp100, (temp_s0->angle * -360.0f * var_s5->direction) / (f64)TWO_PI_F,
                              90 - (var_s5->direction * 90), 0.0f);
                guMtxCatL(&sp100, temp_v0, temp_v0);
                guScale(&spC0, var_s5->marker_scale, var_s5->marker_scale, var_s5->marker_scale);
                guMtxCatL(&spC0, temp_v0, temp_v0);

                gSPMatrix(arg0++, temp_v0, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
                gSPDisplayList(arg0++, sSpikeStingerHeadMeshDL);
                gSPPopMatrix(arg0++, G_MTX_MODELVIEW);
            }

            var_s5->vertices = (Vtx *)Gfx_AllocDisplayList(sizeof(Vtx) * 30);

            var_s0 = var_s5->vertices;
            for (j = 0; j < 15; j++) {
                OwnerAnchoredFourStream_Update(temp_s0->angle, &sp154.x, temp_s0->scale);

                var_s3 = temp_s0->position.y + sp154.y;
                if (var_s3 < 0) {
                    var_s3 = 0;
                }

                var_s0->v.ob[0] = temp_s0->position.x + sp154.x;
                var_s0->v.ob[1] = var_s3;
                var_s0->v.ob[2] = temp_s0->position.z + sp154.z;
                var_s0->v.cn[0] = var_s5->color[0];
                var_s0->v.cn[1] = var_s5->color[1];
                var_s0->v.cn[2] = var_s5->color[2];
                var_s0->v.cn[3] = temp_s0->alpha;
                var_s0++;

                OwnerAnchoredFourStream_Update(temp_s0->angle + M_PI_F, &sp154.x, temp_s0->scale);

                var_s3 = temp_s0->position.y + sp154.y;
                if (var_s3 < 0) {
                    var_s3 = 0;
                }

                var_s0->v.ob[0] = temp_s0->position.x + sp154.x;
                var_s0->v.ob[1] = var_s3;
                var_s0->v.ob[2] = temp_s0->position.z + sp154.z;
                var_s0->v.cn[0] = var_s5->color[0];
                var_s0->v.cn[1] = var_s5->color[1];
                var_s0->v.cn[2] = var_s5->color[2];
                var_s0->v.cn[3] = temp_s0->alpha;
                var_s0++;

                temp_s0++;
            }

            var_s0 = var_s5->vertices;

            gSPDisplayList(arg0++, sStingerTrailSetupDL);

            for (k = 0; k < 14; k++) {
                gSPVertex(arg0++, var_s0, 4, 0);
                gSP2Triangles(arg0++, 0, 2, 1, 0, 2, 3, 1, 0);
                var_s0 += 2;
            }
        }
    }

    return arg0;
}

