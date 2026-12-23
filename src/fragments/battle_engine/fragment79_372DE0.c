#include "global.h"
#include "fragment79.h"
#include "36300.h"

/* Registers non-zero entries from a battle animation resource table into the global asset pointer table sBattleAnimAssetPointers. */
void BattleAnim_RegisterAssetTable(S1_arg1_func_80019420* arg0) {
    if (arg0 != NULL) {
        do {
            if (arg0->unk_02 != 0) {
                sBattleAnimAssetPointers[arg0->unk_02] = arg0->unk_04;
                arg0++;
            }
        } while (arg0->unk_00 != 0);
    }
}

extern S1_arg1_func_80019420 *BattleAnim_LoadResourceTable(s32);

/* Clears all 520 slots of the battle animation asset pointer table sBattleAnimAssetPointers and registers the resident base resource table 0. */
void BattleAnim_ResetAssetTable(void) {
    s32 i;

    for (i = 0; i < 520; i++) { sBattleAnimAssetPointers[i] = NULL; }
    BattleAnim_RegisterAssetTable(BattleAnim_LoadResourceTable(0));
}
/* Copies the resource IDs from sMoveAnimRecords[arg0].resources up to MOVE_ANIM_RESOURCE_LIST_END into the -1-terminated request list sBattleAnimResourceList. */
void BattleAnim_BuildResourceListForMove(s16 arg0) {
    s32 i = 0;
    u8 *ptr = sMoveAnimRecords[arg0].resources;

    while (*ptr != MOVE_ANIM_RESOURCE_LIST_END) {
        sBattleAnimResourceList[i] = *ptr++;
        i++;
    }
    sBattleAnimResourceList[i] = -1;
}

extern void func_8003F84C(s32, s16 *, u8 *);
extern void PokeIcon_RequestBackgroundForObject(s32);
/* Builds the resource list for animation ID arg1 and queues asynchronous loading into sBattleAnimResourceTablePtrs for session object arg0. */
void BattleAnim_RequestMoveResourcesDefault(s32 arg0, s16 arg1) {
    BattleAnim_BuildResourceListForMove(arg1);
    func_8003F84C(arg0, sBattleAnimResourceList, sBattleAnimResourceTablePtrs);
    PokeIcon_RequestBackgroundForObject(arg0);
}

/* Builds the resource list for move or event animation ID arg1 and queues asynchronous loading into sBattleAnimResourceTablePtrs for session object arg0. */
void BattleAnim_RequestMoveResources(s32 arg0, s16 arg1) {
    BattleAnim_BuildResourceListForMove(arg1);
    func_8003F84C(arg0, sBattleAnimResourceList, sBattleAnimResourceTablePtrs);
    PokeIcon_RequestBackgroundForObject(arg0);
}

/* Duplicate entry point that builds the resource list for animation ID arg1 and queues asynchronous loading into sBattleAnimResourceTablePtrs. */
void BattleAnim_RequestMoveResourcesAlt(s32 arg0, s16 arg1) {
    BattleAnim_BuildResourceListForMove(arg1);
    func_8003F84C(arg0, sBattleAnimResourceList, sBattleAnimResourceTablePtrs);
    PokeIcon_RequestBackgroundForObject(arg0);
}

/* mkdraft:BattleAnim_RegisterAllAssetTables begin */
extern void func_8003F864();

// Registers every asset table linked into the DMA table sBattleAnimResourceTablePtrs (NULL terminated).
// `index` is a leftover counter: its value is never read, and the empty block below is
// all that is left of whatever consumed it in the original source.

/* Finalizes pending resource loads and registers every loaded asset table pointer in the NULL-terminated array sBattleAnimResourceTablePtrs. */
void BattleAnim_RegisterAllAssetTables(void) {
    s32 index = 0;
    S1_arg1_func_80019420 **table = (S1_arg1_func_80019420 **) sBattleAnimResourceTablePtrs;
    S1_arg1_func_80019420 *new_var;

    func_8003F864();
    while ((*table) != NULL) {
        new_var = *table;
        BattleAnim_RegisterAssetTable(new_var);
        table++;
        index++;
        if (index) { } // karodo
    }
}
/* mkdraft:BattleAnim_RegisterAllAssetTables end */

extern unk_D_84190074* sParticleMatrixPool;

/* mkdraft:ParticleGfx_PushMatrix begin */
void ParticleGfx_PushMatrix(MtxF* arg0) {
    if (sParticleMatrixPoolIndex < 0x16C) {
        MtxF_ToFixed(&sParticleMatrixPool->unk_0000[sParticleMatrixPoolIndex], arg0);

        gSPMatrix(D_800D0510++, (u32)&sParticleMatrixPool->unk_0000[sParticleMatrixPoolIndex] & 0x1FFFFFFF,
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        sParticleMatrixPoolIndex++;
    }
}
/* mkdraft:ParticleGfx_PushMatrix end */

/* mkdraft:ParticleGfx_Build2DTransformMatrix begin */
void ParticleGfx_Build2DTransformMatrix(MtxF* arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4) {
    f32 temp_fv0 = D_80087E50[(u16) arg3 >> 4] * arg4;
    f32 temp_fv1 = D_80088E50[(u16) arg3 >> 4] * arg4;

    arg0->mf[0][0] = temp_fv1;
    arg0->mf[0][1] = -temp_fv0;
    arg0->mf[0][2] = 0.0f;
    arg0->mf[0][3] = 0.0f;

    arg0->mf[1][0] = temp_fv0;
    arg0->mf[1][1] = temp_fv1;
    arg0->mf[1][2] = 0.0f;
    arg0->mf[1][3] = 0.0f;

    arg0->mf[2][0] = 0.0f;
    arg0->mf[2][1] = 0.0f;
    arg0->mf[2][2] = 1.0f;
    arg0->mf[2][3] = 0.0f;

    arg0->mf[3][0] = arg1;
    arg0->mf[3][1] = arg2;
    arg0->mf[3][2] = 0.0f;
    arg0->mf[3][3] = 1.0f;
}
/* mkdraft:ParticleGfx_Build2DTransformMatrix end */

/* mkdraft:ParticleGfx_Build2DTransformMatrixYScaled begin */
void ParticleGfx_Build2DTransformMatrixYScaled(MtxF* arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4) {
    f32 temp_fv0 = D_80087E50[(u16) arg3 >> 4];
    f32 temp_fv1 = D_80088E50[(u16) arg3 >> 4];

    arg0->mf[0][0] = temp_fv1;
    arg0->mf[0][1] = -temp_fv0;
    arg0->mf[0][2] = 0.0f;
    arg0->mf[0][3] = 0.0f;

    arg0->mf[1][0] = temp_fv0 * arg4;
    arg0->mf[1][1] = temp_fv1 * arg4;
    arg0->mf[1][2] = 0.0f;
    arg0->mf[1][3] = 0.0f;

    arg0->mf[2][0] = 0.0f;
    arg0->mf[2][1] = 0.0f;
    arg0->mf[2][2] = 1.0f;
    arg0->mf[2][3] = 0.0f;

    arg0->mf[3][0] = arg1;
    arg0->mf[3][1] = arg2;
    arg0->mf[3][2] = 0.0f;
    arg0->mf[3][3] = 1.0f;
}
/* mkdraft:ParticleGfx_Build2DTransformMatrixYScaled end */

/* Builds a uniformly scaled 2D transform matrix and loads it through the particle matrix pool. */
void ParticleGfx_Push2DTransform(s16 arg0, s16 arg1, s16 arg2, f32 arg3) {
    MtxF mat;

    ParticleGfx_Build2DTransformMatrix(&mat, arg0, arg1, arg2, arg3);
    ParticleGfx_PushMatrix(&mat);
}

/* Builds a Y-scaled 2D transform matrix and loads it through the particle matrix pool. */
void ParticleGfx_Push2DTransformYScaled(s16 arg0, s16 arg1, s16 arg2, f32 arg3) {
    MtxF mat;

    ParticleGfx_Build2DTransformMatrixYScaled(&mat, arg0, arg1, arg2, arg3);
    ParticleGfx_PushMatrix(&mat);
}

// Rotation (sine/cosine tables D_80087E50/D_80088E50, indexed by the s16 angle >> 4) with
// uniform scale arg3 and translation arg1. Same body as Pokemon Stadium 1
// ParticleGfx_BuildTransformMatrix (src/fragments/particle_math/particle_math_261F90.c there).
void ParticleGfx_BuildTransformMatrix(MtxF* arg0, Vec3f arg1, Vec3s arg2, f32 arg3) {
    f32 temp_fa1;
    f32 temp_fs0;
    f32 temp_fs1;
    f32 temp_ft4;
    f32 temp_fv0;
    f32 temp_fv1;

    temp_ft4 = D_80087E50[(u16) arg2.x >> 4];
    temp_fv0 = D_80088E50[(u16) arg2.x >> 4];

    temp_fv1 = D_80087E50[(u16) arg2.y >> 4];
    temp_fa1 = D_80088E50[(u16) arg2.y >> 4];

    temp_fs0 = D_80087E50[(u16) arg2.z >> 4];
    temp_fs1 = D_80088E50[(u16) arg2.z >> 4];

    arg0->mf[0][0] = ((temp_fa1 * temp_fs1) + (temp_ft4 * temp_fv1 * temp_fs0)) * arg3;
    arg0->mf[0][1] = temp_fv0 * temp_fs0 * arg3;
    arg0->mf[0][2] = ((-temp_fv1 * temp_fs1) + (temp_ft4 * temp_fa1 * temp_fs0)) * arg3;
    arg0->mf[0][3] = 0.0f;

    arg0->mf[1][0] = ((-temp_fa1 * temp_fs0) + (temp_ft4 * temp_fv1 * temp_fs1)) * arg3;
    arg0->mf[1][1] = temp_fv0 * temp_fs1 * arg3;
    arg0->mf[1][2] = ((temp_fv1 * temp_fs0) + (temp_ft4 * temp_fa1 * temp_fs1)) * arg3;
    arg0->mf[1][3] = 0.0f;

    arg0->mf[2][0] = temp_fv0 * temp_fv1 * arg3;
    arg0->mf[2][1] = -temp_ft4 * arg3;
    arg0->mf[2][2] = temp_fv0 * temp_fa1 * arg3;
    arg0->mf[2][3] = 0.0f;

    arg0->mf[3][0] = arg1.x;
    arg0->mf[3][1] = arg1.y;
    arg0->mf[3][2] = arg1.z;
    arg0->mf[3][3] = 1.0f;
}

// As ParticleGfx_BuildTransformMatrix, but arg3 scales only the second row (Stadium 1
// ParticleGfx_BuildTransformMatrixYScaled).
void ParticleGfx_BuildTransformMatrixYScaled(MtxF* arg0, Vec3f arg1, Vec3s arg2, f32 arg3) {
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fs0;
    f32 temp_ft5;
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fa1 = D_80087E50[(u16) arg2.x >> 4];
    temp_fv0 = D_80088E50[(u16) arg2.x >> 4];

    temp_fv1 = D_80087E50[(u16) arg2.y >> 4];
    temp_fa0 = D_80088E50[(u16) arg2.y >> 4];

    temp_ft5 = D_80087E50[(u16) arg2.z >> 4];
    temp_fs0 = D_80088E50[(u16) arg2.z >> 4];

    arg0->mf[0][0] = (temp_fa0 * temp_fs0) + (temp_fa1 * temp_fv1 * temp_ft5);
    arg0->mf[0][1] = temp_fv0 * temp_ft5;
    arg0->mf[0][2] = (-temp_fv1 * temp_fs0) + (temp_fa1 * temp_fa0 * temp_ft5);
    arg0->mf[0][3] = 0.0f;

    arg0->mf[1][0] = ((-temp_fa0 * temp_ft5) + (temp_fa1 * temp_fv1 * temp_fs0)) * arg3;
    arg0->mf[1][1] = temp_fv0 * temp_fs0 * arg3;
    arg0->mf[1][2] = ((temp_fv1 * temp_ft5) + (temp_fa1 * temp_fa0 * temp_fs0)) * arg3;
    arg0->mf[1][3] = 0.0f;

    arg0->mf[2][0] = temp_fv0 * temp_fv1;
    arg0->mf[2][1] = -temp_fa1;
    arg0->mf[2][2] = temp_fv0 * temp_fa0;
    arg0->mf[2][3] = 0.0f;

    arg0->mf[3][0] = arg1.x;
    arg0->mf[3][1] = arg1.y;
    arg0->mf[3][2] = arg1.z;
    arg0->mf[3][3] = 1.0f;
}

/* mkdraft:ParticleGfx_BuildTransformMatrixXYScaled begin */
void ParticleGfx_BuildTransformMatrixXYScaled(MtxF* arg0, Vec3f arg1, Vec3s arg2, f32 arg3, f32 arg4) {
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fs0;
    f32 temp_ft5;
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fa1 = D_80087E50[(u16) arg2.x >> 4];
    temp_fv0 = D_80088E50[(u16) arg2.x >> 4];

    temp_fv1 = D_80087E50[(u16) arg2.y >> 4];
    temp_fa0 = D_80088E50[(u16) arg2.y >> 4];

    temp_ft5 = D_80087E50[(u16) arg2.z >> 4];
    temp_fs0 = D_80088E50[(u16) arg2.z >> 4];

    arg0->mf[0][0] = ((temp_fa0 * temp_fs0) + (temp_fa1 * temp_fv1 * temp_ft5)) * arg3;
    arg0->mf[0][1] = temp_fv0 * temp_ft5 * arg3;
    arg0->mf[0][2] = ((-temp_fv1 * temp_fs0) + (temp_fa1 * temp_fa0 * temp_ft5)) * arg3;
    arg0->mf[0][3] = 0.0f;

    arg0->mf[1][0] = ((-temp_fa0 * temp_ft5) + (temp_fa1 * temp_fv1 * temp_fs0)) * arg4;
    arg0->mf[1][1] = temp_fv0 * temp_fs0 * arg4;
    arg0->mf[1][2] = ((temp_fv1 * temp_ft5) + (temp_fa1 * temp_fa0 * temp_fs0)) * arg4;
    arg0->mf[1][3] = 0.0f;

    arg0->mf[2][0] = temp_fv0 * temp_fv1;
    arg0->mf[2][1] = -temp_fa1;
    arg0->mf[2][2] = temp_fv0 * temp_fa0;
    arg0->mf[2][3] = 0.0f;

    arg0->mf[3][0] = arg1.x;
    arg0->mf[3][1] = arg1.y;
    arg0->mf[3][2] = arg1.z;
    arg0->mf[3][3] = 1.0f;
}
/* mkdraft:ParticleGfx_BuildTransformMatrixXYScaled end */

/* Builds a camera-facing billboard matrix by transposing the view matrix rotation basis, applying uniform scale arg3, and translating to arg2. */
void ParticleGfx_BuildBillboardMatrix(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3) {
    arg0->mf[0][0] = arg1->mf[0][0] * arg3;
    arg0->mf[0][1] = arg1->mf[1][0] * arg3;
    arg0->mf[0][2] = arg1->mf[2][0] * arg3;
    arg0->mf[0][3] = 0.0f;

    arg0->mf[1][0] = arg1->mf[0][1] * arg3;
    arg0->mf[1][1] = arg1->mf[1][1] * arg3;
    arg0->mf[1][2] = arg1->mf[2][1] * arg3;
    arg0->mf[1][3] = 0.0f;

    arg0->mf[2][0] = arg1->mf[0][2] * arg3;
    arg0->mf[2][1] = arg1->mf[1][2] * arg3;
    arg0->mf[2][2] = arg1->mf[2][2] * arg3;
    arg0->mf[2][3] = 0.0f;

    arg0->mf[3][0] = arg2.x;
    arg0->mf[3][1] = arg2.y;
    arg0->mf[3][2] = arg2.z;
    arg0->mf[3][3] = 1.0f;
}

/* Builds a camera-facing billboard matrix by transposing the view matrix basis and scaling only its Y basis row by arg3. */
void ParticleGfx_BuildBillboardMatrixYScaled(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3) {
    arg0->mf[0][0] = arg1->mf[0][0];
    arg0->mf[0][1] = arg1->mf[1][0];
    arg0->mf[0][2] = arg1->mf[2][0];
    arg0->mf[0][3] = 0.0f;

    arg0->mf[1][0] = arg1->mf[0][1] * arg3;
    arg0->mf[1][1] = arg1->mf[1][1] * arg3;
    arg0->mf[1][2] = arg1->mf[2][1] * arg3;
    arg0->mf[1][3] = 0.0f;

    arg0->mf[2][0] = arg1->mf[0][2];
    arg0->mf[2][1] = arg1->mf[1][2];
    arg0->mf[2][2] = arg1->mf[2][2];
    arg0->mf[2][3] = 0.0f;

    arg0->mf[3][0] = arg2.x;
    arg0->mf[3][1] = arg2.y;
    arg0->mf[3][2] = arg2.z;
    arg0->mf[3][3] = 1.0f;
}

/* Builds a camera-facing billboard matrix rotated in-plane by rotationZ arg4 with uniform scale arg3 and translation arg2. */
void ParticleGfx_BuildBillboardRotatedMatrix(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3, s16 arg4) {
    f32 temp_fv0 = D_80087E50[(u16) arg4 >> 4];
    f32 temp_fv1 = D_80088E50[(u16) arg4 >> 4];

    arg0->mf[0][0] = ((arg1->mf[0][0] * temp_fv1) + (arg1->mf[0][1] * temp_fv0)) * arg3;
    arg0->mf[0][1] = ((arg1->mf[1][0] * temp_fv1) + (arg1->mf[1][1] * temp_fv0)) * arg3;
    arg0->mf[0][2] = ((arg1->mf[2][0] * temp_fv1) + (arg1->mf[2][1] * temp_fv0)) * arg3;
    arg0->mf[0][3] = 0.0f;

    arg0->mf[1][0] = ((arg1->mf[0][0] * -temp_fv0) + (arg1->mf[0][1] * temp_fv1)) * arg3;
    arg0->mf[1][1] = ((arg1->mf[1][0] * -temp_fv0) + (arg1->mf[1][1] * temp_fv1)) * arg3;
    arg0->mf[1][2] = ((arg1->mf[2][0] * -temp_fv0) + (arg1->mf[2][1] * temp_fv1)) * arg3;
    arg0->mf[1][3] = 0.0f;

    arg0->mf[2][0] = arg1->mf[0][2] * arg3;
    arg0->mf[2][1] = arg1->mf[1][2] * arg3;
    arg0->mf[2][2] = arg1->mf[2][2] * arg3;
    arg0->mf[2][3] = 0.0f;

    arg0->mf[3][0] = arg2.x;
    arg0->mf[3][1] = arg2.y;
    arg0->mf[3][2] = arg2.z;
    arg0->mf[3][3] = 1.0f;
}

#define COSS(x) D_80088E50[(u16) (x) >> 4]
#define SINS(x) D_80087E50[(u16) (x) >> 4]

/* Builds a camera-facing billboard matrix rotated in-plane by rotationZ arg4 with Y-only scale arg3 and translation arg2. */
void ParticleGfx_BuildBillboardRotatedMatrixYScaled(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3, s16 arg4) {
    f32 temp_fv0 = SINS(arg4);
    f32 temp_fv1 = COSS(arg4);

    arg0->mf[0][0] = (arg1->mf[0][0] * temp_fv1) + (arg1->mf[0][1] * temp_fv0);
    arg0->mf[0][1] = (arg1->mf[1][0] * temp_fv1) + (arg1->mf[1][1] * temp_fv0);
    arg0->mf[0][2] = (arg1->mf[2][0] * temp_fv1) + (arg1->mf[2][1] * temp_fv0);
    arg0->mf[0][3] = 0.0f;

    arg0->mf[1][0] = ((arg1->mf[0][0] * -temp_fv0) + (arg1->mf[0][1] * temp_fv1)) * arg3;
    arg0->mf[1][1] = ((arg1->mf[1][0] * -temp_fv0) + (arg1->mf[1][1] * temp_fv1)) * arg3;
    arg0->mf[1][2] = ((arg1->mf[2][0] * -temp_fv0) + (arg1->mf[2][1] * temp_fv1)) * arg3;
    arg0->mf[1][3] = 0.0f;

    arg0->mf[2][0] = arg1->mf[0][2];
    arg0->mf[2][1] = arg1->mf[1][2];
    arg0->mf[2][2] = arg1->mf[2][2];
    arg0->mf[2][3] = 0.0f;

    arg0->mf[3][0] = arg2.x;
    arg0->mf[3][1] = arg2.y;
    arg0->mf[3][2] = arg2.z;
    arg0->mf[3][3] = 1.0f;
}

// Basis with normalized arg1 as row 1, rows 0 and 2 from cross products with the reference
// vector (sin arg3, 0, cos arg3); scaled by arg4 and translated to arg2. Same body as Stadium 1 ParticleGfx_BuildDirectionMatrix
// (src/fragments/particle_math/particle_math_261F90.c there); Vec3f_Normalize normalizes in place.
extern Vec3f *Vec3f_Normalize(Vec3f *);
extern Vec3f *Vec3f_CrossProduct(Vec3f *, Vec3f *, Vec3f *);
/* Builds a scaled orthonormal basis matrix aligned with direction vector arg1 using reference angle arg3 and translation arg2. */
void ParticleGfx_BuildDirectionMatrix(MtxF* arg0, Vec3f arg1, Vec3f arg2, s16 arg3, f32 arg4) {
    Vec3f sp3C;
    Vec3f sp30;
    Vec3f sp24;

    Vec3f_SetComponentsDuplicate(&sp3C, D_80087E50[(u16) arg3 >> 4], 0.0f, D_80088E50[(u16) arg3 >> 4]);
    Vec3f_Normalize(&arg1);
    Vec3f_CrossProduct(&sp30, &arg1, &sp3C);
    Vec3f_Normalize(&sp30);
    Vec3f_CrossProduct(&sp24, &sp30, &arg1);
    Vec3f_Normalize(&sp24);

    arg0->mf[0][0] = sp30.x * arg4;
    arg0->mf[0][1] = sp30.y * arg4;
    arg0->mf[0][2] = sp30.z * arg4;
    arg0->mf[3][0] = arg2.x;

    arg0->mf[1][0] = arg1.x * arg4;
    arg0->mf[1][1] = arg1.y * arg4;
    arg0->mf[1][2] = arg1.z * arg4;
    arg0->mf[3][1] = arg2.y;

    arg0->mf[2][0] = sp24.x * arg4;
    arg0->mf[2][1] = sp24.y * arg4;
    arg0->mf[2][2] = sp24.z * arg4;
    arg0->mf[3][2] = arg2.z;

    arg0->mf[0][3] = 0.0f;
    arg0->mf[1][3] = 0.0f;
    arg0->mf[2][3] = 0.0f;
    arg0->mf[3][3] = 1.0f;
}

/* Builds a uniformly scaled 3D transform matrix and loads it through the particle matrix pool. */
void ParticleGfx_PushTransformMatrix(Vec3f arg0, Vec3s arg1, f32 arg2) {
    MtxF sp28;

    ParticleGfx_BuildTransformMatrix(&sp28, arg0, arg1, arg2);
    ParticleGfx_PushMatrix(&sp28);
}

/* Builds a Y-scaled 3D transform matrix and loads it through the particle matrix pool. */
void ParticleGfx_PushTransformMatrixYScaled(Vec3f arg0, Vec3s arg1, f32 arg2) {
    MtxF sp28;

    ParticleGfx_BuildTransformMatrixYScaled(&sp28, arg0, arg1, arg2);
    ParticleGfx_PushMatrix(&sp28);
}

/* Builds an XY-scaled 3D transform matrix and loads it through the particle matrix pool. */
void ParticleGfx_PushTransformMatrixXYScaled(Vec3f arg0, Vec3s arg1, f32 arg2, f32 arg3) {
    MtxF sp28;

    ParticleGfx_BuildTransformMatrixXYScaled(&sp28, arg0, arg1, arg2, arg3);
    ParticleGfx_PushMatrix(&sp28);
}

/* Builds a uniformly scaled camera-facing billboard matrix from camera arg0 and loads it through the particle matrix pool. */
void ParticleGfx_PushBillboardMatrix(S1_unk_D_86002F34_00C *arg0, Vec3f arg1, f32 arg2) {
    MtxF mat;

    ParticleGfx_BuildBillboardMatrix(&mat, &arg0->unk_60.mtxf, arg1, arg2);
    ParticleGfx_PushMatrix(&mat);
}

/* Builds a rotationZ-rotated uniformly scaled billboard matrix from camera arg0 and loads it through the particle matrix pool. */
void ParticleGfx_PushBillboardRotatedMatrix(S1_unk_D_86002F34_00C *arg0, Vec3f arg1, f32 arg2, s16 arg3) {
    MtxF mat;

    ParticleGfx_BuildBillboardRotatedMatrix(&mat, &arg0->unk_60.mtxf, arg1, arg2, arg3);
    ParticleGfx_PushMatrix(&mat);
}

/* Builds a Y-scaled billboard matrix from camera arg0 and loads it through the particle matrix pool. */
void ParticleGfx_PushBillboardMatrixYScaled(S1_unk_D_86002F34_00C *arg0, Vec3f arg1, f32 arg2) {
    MtxF mat;

    ParticleGfx_BuildBillboardMatrixYScaled(&mat, &arg0->unk_60.mtxf, arg1, arg2);
    ParticleGfx_PushMatrix(&mat);
}

/* Builds a rotationZ-rotated Y-scaled billboard matrix from camera arg0 and loads it through the particle matrix pool. */
void ParticleGfx_PushBillboardRotatedMatrixYScaled(S1_unk_D_86002F34_00C *arg0, Vec3f arg1, f32 arg2, s16 arg3) {
    MtxF mat;

    ParticleGfx_BuildBillboardRotatedMatrixYScaled(&mat, &arg0->unk_60.mtxf, arg1, arg2, arg3);
    ParticleGfx_PushMatrix(&mat);
}
