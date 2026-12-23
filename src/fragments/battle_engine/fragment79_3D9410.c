#include "global.h"
#include "fragment79.h"
#include "6E850.h"
#include "geo.h"

extern f32 __sinf(f32);
/* Marks both AuxiliaryEffect sparkle pool slots in sAuxSparklePoolPtr inactive. */
void AuxiliaryEffect_Init(void) {
    u8 *ptr = *(u8 **)&sAuxSparklePoolPtr;
    s32 i = 0;
    while (i != 2) {
        i += 1;
        *(u16 *)ptr = 0;
        ptr += 0x1E4;
    }
}

/* Allocates one of the two AuxiliaryEffect sparkle pool slots and resets its 20 sparkle nodes. */
s16 AuxiliaryEffect_Alloc(void) {
    AuxiliaryEffect* var_a0;
    AuxiliaryEffectNode* var_v1;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        var_a0 = &((AuxiliaryEffect *)sAuxSparklePoolPtr)[i];
        if (var_a0->unk_000 == 0) {
            var_v1 = &var_a0->unk_004[0];
            for (j = 0; j < 20; j++, var_v1++) {
                var_v1->unk_00 = 0;
                var_v1->unk_04 = 0;
                var_v1->unk_08 = 1.0f;
                var_v1->unk_0C.x = 0.0f;
                var_v1->unk_0C.y = 0.0f;
                var_v1->unk_0C.z = 0.0f;
            }
            var_a0->unk_000 = 1;
            return i;
        }
    }
    return -1;
}

/* Spawns one falling billboard sparkle node inside an allocated AuxiliaryEffect slot at the given 3D position. */
void AuxiliaryEffect_Spawn(s16 arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4, f32 arg5) {
    s32 i;
    AuxiliaryEffect* temp_v0 = &((AuxiliaryEffect *)sAuxSparklePoolPtr)[arg0];
    AuxiliaryEffectNode* var_v1;

    if (temp_v0->unk_000 != 0) {
        var_v1 = &temp_v0->unk_004[0];
        for (i = 0; i < 20; i++, var_v1++) {
            if (var_v1->unk_00 == 0) {
                var_v1->unk_00 = 1;
                var_v1->unk_04 = 0;
                var_v1->unk_06 = arg4;
                var_v1->unk_08 = arg5;
                var_v1->unk_0C.x = arg1;
                var_v1->unk_0C.y = arg2;
                var_v1->unk_0C.z = arg3;
                return;
            }
        }
    }
}

/* Ticks all 20 sparkle nodes in an AuxiliaryEffect slot, expiring finished nodes and applying -0.75 Y fall speed. */
void AuxiliaryEffect_Update(s16 arg0) {
    AuxiliaryEffect* temp_v0 = &((AuxiliaryEffect *)sAuxSparklePoolPtr)[arg0];
    AuxiliaryEffectNode* var_v1;
    s32 i;

    if (temp_v0->unk_000 != 0) {
        var_v1 = &temp_v0->unk_004[0];
        for (i = 0; i < 20; i++, var_v1++) {
            if (var_v1->unk_00 == 1) {
                var_v1->unk_04++;
                if (var_v1->unk_06 < var_v1->unk_04) {
                    var_v1->unk_00 = 0;
                }
                var_v1->unk_0C.y -= 0.75f;
            }
        }
    }
}

extern u32 Gfx_AllocDisplayList(s32);
extern Gfx sAuxSparkleBillboardDL[];
/* Draws one camera-billboarded AuxiliaryEffect sparkle sAuxSparkleBillboardDL pulsing in scale by sin(age * pi / 10). */
Gfx* AuxiliaryEffect_DrawOne(Gfx* gfx, AuxiliaryEffectNode* node, Mtx* billboard_matrix) {
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    Mtx* model_matrix;
    Mtx translation_matrix;
    Mtx scale_matrix;

    x = node->unk_0C.x;
    y = node->unk_0C.y;
    z = node->unk_0C.z;
    scale = node->unk_08;
    scale *= __sinf((node->unk_04 * M_PI_F) / 10.0f);

    guScale(&scale_matrix, scale, scale, scale);
    guTranslate(&translation_matrix, x, y, z);
    model_matrix = (Mtx *)Gfx_AllocDisplayList(sizeof(Mtx) * 1);
    guMtxCatL(&scale_matrix, &translation_matrix, model_matrix);
    guMtxCatL(billboard_matrix, model_matrix, model_matrix);

    gSPMatrix(gfx++, model_matrix, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 200);
    gSPDisplayList(gfx++, sAuxSparkleBillboardDL);
    gSPPopMatrix(gfx++, G_MTX_MODELVIEW);

    return gfx;
}

/* Computes the camera-transposed billboard matrix and draws all active sparkle nodes in an AuxiliaryEffect slot. */
Gfx* AuxiliaryEffect_Draw(s16 slot, Gfx* gfx) {
    AuxiliaryEffect* effect = &((AuxiliaryEffect *)sAuxSparklePoolPtr)[slot];
    AuxiliaryEffectNode* node;
    s32 i;
    Mtx *billboard_matrix;
    f32 float_matrix[4][4];
    Mtx fixed_matrix;

    if (effect->unk_000 == 0) {
        return gfx;
    }

    billboard_matrix = &fixed_matrix;
    MtxF_TransposeRotation(float_matrix, D_80094908->unk_60.mtxf.mf);
    guMtxF2L(float_matrix, &fixed_matrix);

    node = &effect->unk_004[0];
    for (i = 0; i < 20; i++, node++) {
        if (node->unk_00 == 1) {
            gfx = AuxiliaryEffect_DrawOne(gfx, node, billboard_matrix);
        }
    }

    return gfx;
}

/* Empty unreferenced no-op stub at the end of the AuxiliaryEffect translation unit. */
void func_8416A140(void) {}
/* Empty unreferenced no-op stub following func_8416A140. */
void func_8416A140_padding(void) {}

/* Unreferenced identity passthrough stub returning arg0 unchanged (possible no-op Gfx draw stub; S1 AuxEffect_GetId). */
void *func_8416A150(void *arg0) { return arg0; }
