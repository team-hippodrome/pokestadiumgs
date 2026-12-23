#include "global.h"
#include "fragment79.h"
#include "fragments/battle_engine_support/fragment27.h"
#include "36300.h"
#include "BF50.h"

extern Vec3f *Vec3f_Normalize(Vec3f *);
/* Computes the normalized unit direction vector from arg1 to arg2, falling back to (0, 0, 1) if the points coincide. */
Vec3f *ParticleMath_NormalizedDirection(Vec3f *arg0, Vec3f arg1, Vec3f arg2) {
    arg0->x = arg2.x - arg1.x;
    arg0->y = arg2.y - arg1.y;
    arg0->z = arg2.z - arg1.z;
    if (arg2.x == arg1.x && arg0->y == 0.0f && arg0->z == 0.0f) {
        arg0->x = 0.0f;
        arg0->y = 0.0f;
        arg0->z = 1.0f;
    } else {
        Vec3f_Normalize(arg0);
    }
    return arg0;
}

/* Computes the world-space point at distance arg1 along the cached camera look ray from the eye position. */
void BattleAnim_GetPointAlongCameraRay(Vec3f *arg0, f32 arg1) {
    arg0->x = sBattleAnimCameraSnapshotPtr->unk_40.x + (arg1 * sBattleAnimCameraSnapshotPtr->unk_58.x);
    arg0->y = sBattleAnimCameraSnapshotPtr->unk_40.y + (arg1 * sBattleAnimCameraSnapshotPtr->unk_58.y);
    arg0->z = sBattleAnimCameraSnapshotPtr->unk_40.z + (arg1 * sBattleAnimCameraSnapshotPtr->unk_58.z);
}

/* Computes the elevation and horizontal rotationY angles from the camera look-at target toward the camera eye position. */
void BattleAnim_GetCameraEyeAngles(s16 *arg0, s16 *arg1) {
    f32 x = sBattleAnimCameraContext->unk_60.eye.x - sBattleAnimCameraContext->unk_60.at.x;
    f32 y = sBattleAnimCameraContext->unk_60.eye.y - sBattleAnimCameraContext->unk_60.at.y;
    f32 z = sBattleAnimCameraContext->unk_60.eye.z - sBattleAnimCameraContext->unk_60.at.z;
    *arg0 = MathUtil_Atan2s(sqrtf(x * x + z * z), y);
    *arg1 = MathUtil_Atan2s(z, x);
}

/* Computes the horizontal rotationY angle from the camera look-at target toward the camera eye position. */
void BattleAnim_GetCameraEyeRotationY(s16 *arg0) {
    f32 x = sBattleAnimCameraContext->unk_60.eye.x - sBattleAnimCameraContext->unk_60.at.x;
    f32 z = sBattleAnimCameraContext->unk_60.eye.z - sBattleAnimCameraContext->unk_60.at.z;
    *arg0 = MathUtil_Atan2s(z, x);
}

/* Computes the elevation and horizontal rotationY angles from the camera eye position toward the look-at target. */
void BattleAnim_GetCameraLookAngles(s16 *arg0, s16 *arg1) {
    f32 x = sBattleAnimCameraContext->unk_60.at.x - sBattleAnimCameraContext->unk_60.eye.x;
    f32 y = sBattleAnimCameraContext->unk_60.at.y - sBattleAnimCameraContext->unk_60.eye.y;
    f32 z = sBattleAnimCameraContext->unk_60.at.z - sBattleAnimCameraContext->unk_60.eye.z;
    *arg0 = MathUtil_Atan2s(sqrtf(x * x + z * z), y);
    *arg1 = MathUtil_Atan2s(z, x);
}

/* Computes the horizontal rotationY angle from the camera eye position toward the look-at target. */
void BattleAnim_GetCameraLookRotationY(s16 *arg0) {
    f32 x = sBattleAnimCameraContext->unk_60.at.x - sBattleAnimCameraContext->unk_60.eye.x;
    f32 z = sBattleAnimCameraContext->unk_60.at.z - sBattleAnimCameraContext->unk_60.eye.z;
    *arg0 = MathUtil_Atan2s(z, x);
}

/* Outputs the cached target-to-eye elevation and horizontal rotationY angles from sBattleAnimCameraSnapshotPtr. */
void BattleAnim_GetCachedEyeAngles(s16 *arg0, s16 *arg1) {
    *arg0 = sBattleAnimCameraSnapshotPtr->unk_76;
    *arg1 = sBattleAnimCameraSnapshotPtr->unk_78;
}

/* Outputs the cached target-to-eye horizontal rotationY angle from sBattleAnimCameraSnapshotPtr. */
void BattleAnim_GetCachedEyeRotationY(s16 *arg0) {
    *arg0 = sBattleAnimCameraSnapshotPtr->unk_78;
}

/* Outputs the cached eye-to-target elevation and horizontal rotationY angles from sBattleAnimCameraSnapshotPtr. */
void BattleAnim_GetCachedLookAngles(s16 *arg0, s16 *arg1) {
    *arg0 = sBattleAnimCameraSnapshotPtr->unk_70;
    *arg1 = sBattleAnimCameraSnapshotPtr->unk_72;
}

/* Outputs the cached eye-to-target horizontal rotationY angle from sBattleAnimCameraSnapshotPtr. */
void BattleAnim_GetCachedLookRotationY(s16 *arg0) {
    *arg0 = sBattleAnimCameraSnapshotPtr->unk_72;
}

/* Snapshots the active battle camera's view matrix, eye, target, look/eye angles, and normalized look/eye directions into sBattleAnimCameraSnapshot. */
void BattleAnim_UpdateCamera(S1_unk_D_86002F34_00C *arg0) {
    unk_D_84190098 *var_s0;

    sBattleAnimCameraContext = arg0;
    sBattleAnimCameraSnapshotPtr = &sBattleAnimCameraSnapshot;
    MtxF_Copy(&sBattleAnimCameraSnapshotPtr->unk_00, &arg0->unk_60.mtxf);
    ParticleMath_CopyVec3f(&sBattleAnimCameraSnapshotPtr->unk_40.x, &arg0->unk_60.eye.x);
    ParticleMath_CopyVec3f(&sBattleAnimCameraSnapshotPtr->unk_4C.x, &arg0->unk_60.at.x);
    var_s0 = sBattleAnimCameraSnapshotPtr;
    BattleAnim_GetCameraLookAngles(&var_s0->unk_70, &var_s0->unk_72);
    var_s0 = sBattleAnimCameraSnapshotPtr;
    BattleAnim_GetCameraEyeAngles(&var_s0->unk_76, &var_s0->unk_78);
    var_s0 = sBattleAnimCameraSnapshotPtr;
    ParticleMath_NormalizedDirection(&var_s0->unk_58, var_s0->unk_40, var_s0->unk_4C);
    var_s0 = sBattleAnimCameraSnapshotPtr;
    ParticleMath_NormalizedDirection(&var_s0->unk_64, var_s0->unk_4C, var_s0->unk_40);
}
