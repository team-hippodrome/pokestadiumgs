#include "global.h"
#include "fragment79.h"
#include "pokemon.h"
#include "3EA20.h"
#include "36300.h"

/* Copies a three-float vector from arg1 to arg0 and returns arg0. */
f32 *BattleAnim_Vec3fCopy(f32 *arg0, f32 *arg1) {
    arg0[0] = arg1[0];
    arg0[1] = arg1[1];
    arg0[2] = arg1[2];
    return arg0;
}

/* Copies a three-s16 vector from arg1 to arg0 and returns arg0. */
s16 *BattleAnim_Vec3sCopy(s16 *arg0, s16 *arg1) {
    arg0[0] = arg1[0];
    arg0[1] = arg1[1];
    arg0[2] = arg1[2];
    return arg0;
}

/* Steps signed 16-bit value *arg0 toward target arg1 by at most abs(arg2), returning 0 when equal or 1 while still moving. */
s32 BattleAnim_StepToS16(s16* arg0, s16 arg1, s16 arg2) {
    s16 temp_v0 = arg1 - *arg0;

    if (arg2 < 0) {
        arg2 *= -1;
    }

    if (temp_v0 > 0) {
        temp_v0 -= arg2;
        if (temp_v0 >= 0) {
            *arg0 = arg1 - temp_v0;
        } else {
            *arg0 = arg1;
        }
    } else {
        temp_v0 += arg2;
        if (temp_v0 <= 0) {
            *arg0 = arg1 - temp_v0;
        } else {
            *arg0 = arg1;
        }
    }

    if (arg1 == *arg0) {
        return 0;
    }

    return 1;
}

/* Exponentially interpolates *arg0 toward arg1 by fraction arg2 and snaps values within +-0.001 to 0.0f. */
void BattleAnim_ApproachF(f32 *arg0, f32 arg1, f32 arg2) {
    *arg0 = *arg0 + (arg1 - *arg0) * arg2;
    if (*arg0 < D_84189C30 && *arg0 > D_84189C38) {
        *arg0 = 0.0f;
    }
}

/* Sets arg0->x and arg0->z from polar radius arg1 and binary angle arg2 using cosine for X and sine for Z. */
void BattleAnim_Vec3fSetPolarXZ(Vec3f *arg0, f32 arg1, s16 arg2) {
    s32 index;

    index = ((u16) arg2) >> 4;
    arg0->x = D_80088E50[index] * arg1;
    arg0->z = D_80087E50[index] * arg1;
}

/* Initializes an actor's sway-physics launch speed, planar/vertical velocity components from angle arg2, and damping (0.01). */
void BattleAnim_InitSwayOffset(ActivePokemon *arg0, f32 arg1, s16 arg2) {
    (arg0->launchSpeed) = arg1;
    (arg0->unk_5F0.z) = D_80088E50[(u16) arg2 >> 4] * arg1;
    (arg0->unk_5F0.y) = D_80087E50[(u16) arg2 >> 4] * arg1;
    (arg0->swayDamping) = D_84189C40;
}
// Close to Pokemon Stadium's BattleAnim_UpdateSwayPhysicsToTarget; GS takes the downward
// pull as arg4 instead of a 20.0f constant and steers along rotationY + 0x4000 instead of
// an angle argument.
// The callers in this file declare arg1 (target speed) and arg2 (step) as s32 and pass
// IEEE float bit patterns, so both are read back here as f32.
// Field names follow the Pokemon Stadium twin's BattlePlayerEntity (launchSpeed, swayDamping).
void BattleAnim_UpdateSwayPhysics(ActivePokemon *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 sp54;
    f32 sp50;
    UNUSED f32 sp4C;
    UNUSED s32 pad;
    Vec3f sp3C;
    UNUSED s32 pad2;
    f32 temp_fa1;
    f32 temp_fa2;
    f32 var_fa0;

    sp54 = arg0->swayDamping;
    sp50 = arg0->launchSpeed;
    arg0->launchSpeed = Math_StepToF(sp50, *(f32 *)&arg1, *(f32 *)&arg2, *(f32 *)&arg2);

    var_fa0 = arg0->launchSpeed;
    if (*(f32 *)&arg1 <= var_fa0) {
        if (&arg0->unk_5F0) {} // FAKE: removing this empty address test gives diff score 1433
        var_fa0 = 0.0f;
    }

    sp3C.z = D_80088E50[(u16)arg3 >> 4] * var_fa0;
    sp3C.y = D_80087E50[(u16)arg3 >> 4] * var_fa0;

    temp_fa1 = -sp54 * ((sp50 * arg0->unk_5F0.z) + sp3C.z);
    temp_fa2 = -arg4 - (sp54 * ((sp50 * arg0->unk_5F0.y) + sp3C.y));

    arg0->unk_5F0.z = arg0->unk_5F0.z + sp3C.z + (temp_fa1 * D_84189C44);
    arg0->unk_5F0.y = arg0->unk_5F0.y + sp3C.y + (temp_fa2 * D_84189C48);
    sp3C.y = arg0->unk_5F0.y;
    arg0->unk_5F0.x = 0.0f;

    BattleAnim_Vec3fSetPolarXZ(&sp3C, arg0->unk_5F0.z, arg0->displayObject.unk_01E.y + DEG_TO_BINANG(90));
    Vec3f_AddInPlace(&arg0->displayObject.unk_024, &sp3C);
}

/* Hides both afterimage display objects attached to actor arg0 by clearing their visibility bit 0. */
void BattleAnim_HideActorAfterimages(ActivePokemon *arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        arg0->afterimages[i].displayObject.unk_000.unk_01 &= ~1;
    }
}

/* Resets actor position, scale, texture mode, transform ID, afterimages, and restores the main camera up vector to (0, 1, 0). */
void BattleAnim_ResetActorAndCameraUp(ActivePokemon *arg0) {
    BattleActor_ResetStagePosition(arg0);
    Vec3f_SetComponentsDuplicate(&(sMainCamController->camera)->unk_60.up, 0.0f, 1.0f, 0.0f);
    Vec3f_SetComponentsDuplicate(&arg0->displayObject.unk_030, 1.0f, 1.0f, 1.0f);
    (arg0->displayObject.unk_000.unk_02) &= 0xFFFD;
    BattleAnim_HideActorAfterimages(arg0);
    (arg0->displayObject.textureMode) = 0;
    (arg0->unk_61F) = 0xFF;
}

/* Clears an actor's active movement transform type (0xFF), clears transform render flag bit 1, and hides its afterimages. */
void BattleAnim_ClearActorTransformState(ActivePokemon *arg0)
{
  arg0->displayObject.unk_000.unk_02 = (u8) ((arg0->displayObject.unk_000.unk_02) & 0xFFFD);
  arg0->unk_61F = 0xFF;
  BattleAnim_HideActorAfterimages(arg0);
}

/* Repositions an actor and reconciles its visibility, flying altitude, underground hiding, fainted hiding, and sleep/freeze status VFX with snapshot flags. */
void BattleAnim_InitActorFromActionFlags(ActivePokemon *arg0) {
    BattleActor_ResetStagePosition(arg0);
    Vec3f_SetComponentsDuplicate(&arg0->displayObject.unk_030, 1.0f, 1.0f, 1.0f);
    if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0 || (arg0->unk_7F4 & 8) != 0) {
        arg0->displayObject.unk_024.y = arg0->unk_650 + 200.0f;
    }
    if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
        if (arg0->displayObject.modelId != 50 && arg0->displayObject.modelId != 51) BattleActor_HideAndPauseStatusVfx(arg0);
    }
    arg0->displayObject.textureMode = 0;
    if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) != 0 && arg0->displayObject.modelId != 252) BattleAnim_ShowOwnerStatusEffect(arg0, 2);
    if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status == 32 && arg0->displayObject.modelId != 252) BattleAnim_ShowOwnerStatusEffect(arg0, 1);
    if ((arg0->unk_7F4 & 4) != 0) BattleActor_HideAndPauseStatusVfx(arg0);
    if ((arg0->displayObject.unk_054.unk_02 & 1) != 0 && (arg0->unk_7F4 & 2) == 0 && (arg0->unk_7F4 & 1) == 0) BattleAnim_ResumeActorAnimation(arg0);
    if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].hp == 0) BattleActor_HideAndPauseStatusVfx(arg0);
    if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) != 0 && (arg0->displayObject.unk_000.unk_01 & 1) == 0) BattleAnim_HideOwnerStatusEffect(arg0, 2);
    if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status == 32 && (arg0->displayObject.unk_000.unk_01 & 1) == 0) BattleAnim_HideOwnerStatusEffect(arg0, 1);
}

/* Prepares both active Pokemon for a wide camera cut by resetting camera up/shake, showing both actors, syncing action flags, and applying 0.8x Minimize scale. */
void BattleAnim_PrepareBothActorsForCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    f32 f1;
    (arg1->unk_7EA) = 0;
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.up, 0.0f, 1.0f, 0.0f);
    BattleActor_ShowModel(sSide0BattleActor);
    BattleActor_ShowModel(sSide1BattleActor);
    BattleAnim_InitActorFromActionFlags(sSide0BattleActor);
    BattleAnim_InitActorFromActionFlags(sSide1BattleActor);
    if (sActiveSnapshotPtr->sides[0].flags & BATTLE_SNAPSHOT_SIDE_FLAG_MINIMIZED) {
        Vec3f_SetComponentsDuplicate(&sSide0BattleActor->displayObject.unk_030, D_84189C4C, D_84189C4C, D_84189C4C);
    }
    f1 = D_84189C54;
    if (sActiveSnapshotPtr->sides[1].flags & BATTLE_SNAPSHOT_SIDE_FLAG_MINIMIZED) {
        Vec3f_SetComponentsDuplicate(&sSide1BattleActor->displayObject.unk_030, f1, f1, f1);
    }
    BattleCam_SetShakeAmplitude(0.0f);
}

/* Prepares a camera cut focused on the actor while keeping its pose intact and resetting only the opponent from snapshot action flags. */
void BattleAnim_PrepareOpponentForCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    (arg1->unk_7EA) = 0;
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.up, 0.0f, 1.0f, 0.0f);
    BattleActor_ShowModel(sSide0BattleActor);
    BattleActor_ShowModel(sSide1BattleActor);
    BattleAnim_InitActorFromActionFlags(BattleActor_GetOpponent(arg1));
    BattleCam_SetShakeAmplitude(0.0f);
}

/* Prepares both active Pokemon for an arena preset camera cut, syncing action flags and applying 0.8x Minimize scale. */
void BattleAnim_PrepareArenaActorsForCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    f32 f1;
    (arg1->unk_7EA) = 0;
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.up, 0.0f, 1.0f, 0.0f);
    BattleActor_ShowModel(sSide0BattleActor);
    BattleActor_ShowModel(sSide1BattleActor);
    BattleAnim_InitActorFromActionFlags(sSide0BattleActor);
    BattleAnim_InitActorFromActionFlags(sSide1BattleActor);
    if (sActiveSnapshotPtr->sides[0].flags & BATTLE_SNAPSHOT_SIDE_FLAG_MINIMIZED) {
        Vec3f_SetComponentsDuplicate(&sSide0BattleActor->displayObject.unk_030, D_84189C58, D_84189C58, D_84189C58);
    }
    f1 = D_84189C60;
    if (sActiveSnapshotPtr->sides[1].flags & BATTLE_SNAPSHOT_SIDE_FLAG_MINIMIZED) {
        Vec3f_SetComponentsDuplicate(&sSide1BattleActor->displayObject.unk_030, f1, f1, f1);
    }
    BattleCam_SetShakeAmplitude(0.0f);
}

/* Prepares a single-actor close-up camera cut by showing actor arg1, hiding its opponent, syncing both from action flags, and resetting camera up/shake. */
void BattleAnim_PrepareSoloActorForCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    (arg1->unk_7EA) = 0;
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.up, 0.0f, 1.0f, 0.0f);
    BattleActor_ShowSelfHideOpponent(arg1);
    BattleAnim_InitActorFromActionFlags(sSide0BattleActor);
    BattleAnim_InitActorFromActionFlags(sSide1BattleActor);
    BattleCam_SetShakeAmplitude(0.0f);
}

/* Prepares a solo close-up camera cut by resetting actor arg1 to base pose/scale/textureMode 0, hiding its opponent, and resetting camera up/shake. */
void BattleAnim_ResetSoloActorForCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    (arg1->unk_7EA) = 0;
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.up, 0.0f, 1.0f, 0.0f);
    BattleActor_ResetStagePosition(arg1);
    Vec3f_SetComponentsDuplicate(&arg1->displayObject.unk_030, 1.0f, 1.0f, 1.0f);
    BattleActor_ShowSelfHideOpponent(arg1);
    (arg1->displayObject.textureMode) = 0;
    BattleCam_SetShakeAmplitude(0.0f);
}

/* Prepares both actors for a Fly ascent camera cut, syncing both from action flags and setting the opponent to idle callback row 0. */
void BattleAnim_PrepareFlyCameraActors(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    (arg1->unk_7EA) = 0;
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.up, 0.0f, 1.0f, 0.0f);
    BattleActor_ShowModel(sSide0BattleActor);
    BattleActor_ShowModel(sSide1BattleActor);
    BattleAnim_InitActorFromActionFlags(sSide0BattleActor);
    BattleAnim_InitActorFromActionFlags(sSide1BattleActor);
    BattleAnim_SetActorCallbackSet(BattleActor_GetOpponent(arg1), 0);
    BattleCam_SetShakeAmplitude(0.0f);
}

/* Prepares both actors for a Dig emerge camera cut, syncing both, idling the opponent, and staging non-Diglett/Dugtrio actors hidden at Y = 30.0. */
void BattleAnim_PrepareDigEmergeCameraActors(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1)
{
  arg1->unk_7EA = 0;
  BattleActor_ResetStagePosition(sSide0BattleActor);
  BattleActor_ResetStagePosition(sSide1BattleActor);
  BattleActor_ShowModel(sSide0BattleActor);
  BattleActor_ShowModel(sSide1BattleActor);
  BattleAnim_InitActorFromActionFlags(sSide0BattleActor);
  BattleAnim_InitActorFromActionFlags(sSide1BattleActor);
  BattleAnim_SetActorCallbackSet(BattleActor_GetOpponent(arg1), 0);
  Vec3f_SetComponentsDuplicate(&arg0->unk_60.up, 0.0f, 1.0f, 0.0f);
  if ((arg1->displayObject.modelId != DIGLETT) && (arg1->displayObject.modelId != DUGTRIO))
  {
    arg1->displayObject.unk_000.unk_01 &= 0xFFFE;
    arg1->displayObject.unk_024.y = 30.0f;
  }
  BattleCam_SetShakeAmplitude(0.0f);
}

/* Prepares a defender-focused camera cut by hiding actor arg0, showing and syncing its opponent, and clearing camera shake. */
void BattleAnim_HideActorAndShowOpponent(ActivePokemon *arg0) {
    (arg0->unk_7EA) = 0;
    BattleActor_ResetStagePosition(BattleActor_GetOpponent(arg0));
    BattleActor_HideAndPauseStatusVfx(arg0);
    BattleActor_ShowModel(BattleActor_GetOpponent(arg0));
    BattleAnim_InitActorFromActionFlags(BattleActor_GetOpponent(arg0));
    BattleCam_SetShakeAmplitude(0.0f);
}

/* Shows both semi-transparent afterimage display objects (alpha 0x80) at the actor's current position, rotation, and scale. */
void BattleAnim_ShowActorAfterimages(ActivePokemon *arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        arg0->afterimages[i].unk_16C = 0;
        arg0->afterimages[i].displayObject.materialAlpha = 0x80;
        arg0->afterimages[i].displayObject.unk_000.unk_01 |= 1;
        BattleAnim_Vec3fCopy(&arg0->afterimages[i].displayObject.unk_024.x, &arg0->displayObject.unk_024.x);
        BattleAnim_Vec3sCopy(&arg0->afterimages[i].displayObject.unk_01E.x, &arg0->displayObject.unk_01E.x);
        BattleAnim_Vec3fCopy(&arg0->afterimages[i].displayObject.unk_030.x, &arg0->displayObject.unk_030.x);
        arg0->afterimages[i].displayObject.unk_01E.y = arg0->displayObject.unk_01E.y;
    }
}

/* mkdraft:BattleAnim_UpdateAfterimageTrails begin */
extern Vec3f sAfterimageTrailRatios;
extern Vec3s sAfterimageRotationYStepLag;

// Places each of the two attached objects on the line from arg0->unk_024 to its own
// unk_024, at a fraction of that distance, and steps its unk_020 rotation toward
// arg0->unk_020 by the caller's step minus that object's reduction.

/* Updates both afterimage display objects to trail behind the actor along interpolated positions and stepped rotationY angles. */
void BattleAnim_UpdateAfterimageTrails(ActivePokemon *arg0, s16 step) {
    s32 i;
    f32 distance;
    s16 rotationX;
    s16 rotationY;
    s16 target;
    Vec3f ratio = sAfterimageTrailRatios;
    Vec3s reduction = sAfterimageRotationYStepLag;

    target = step;
    for (i = 0; i < 2; i++) {
        ModelAnim_SetResourceAnimation(arg0->unk_5C0, &arg0->afterimages[i].displayObject,
                      arg0->displayObject.unk_040.unk_00);
        ModelAnim_SetFrame(&arg0->afterimages[i].displayObject, (s16)(arg0->displayObject.unk_040.unk_08 >> 16));
        Vec3f_CalculateDistanceAngles(&arg0->displayObject.unk_024, &arg0->afterimages[i].displayObject.unk_024, &distance, &rotationX,
                      &rotationY);
        Camera_ComputeEyeFromAngles(&arg0->displayObject.unk_024, &arg0->afterimages[i].displayObject.unk_024, distance * ((f32 *)&ratio)[i],
                      rotationX, rotationY);
        BattleAnim_StepToS16(&arg0->afterimages[i].displayObject.unk_01E.y, arg0->displayObject.unk_01E.y,
                             target - ((s16 *)&reduction)[i]);
    }
}
/* mkdraft:BattleAnim_UpdateAfterimageTrails end */

/* Initializes movement transform type 3 (Fly ascent) by zeroing velocity vectors and starting upward sway physics at angle 0x4000. */
void BattleAnim_InitFlyAscentMotion(ActivePokemon *arg0) {
    Vec3f_SetComponentsDuplicate(&arg0->unk_5E4, 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate(&arg0->unk_5F0, 0.0f, 0.0f, 0.0f);
    BattleAnim_InitSwayOffset(arg0, sSwayLaunchSpeedDefault, 0x4000);
}

/* Updates movement transform type 3 (Fly ascent), accelerating the actor upward via sway physics and clamping height at +200.0 units. */
void BattleAnim_UpdateFlyAscentMotion(ActivePokemon *arg0) {
    f32 d = arg0->displayObject.unk_024.y - arg0->unk_650;
    if (((arg0->displayObject.unk_024.y - arg0->unk_650)) >= 200.0f) {
        arg0->displayObject.unk_024.y = arg0->unk_650 + 200.0f;
        return;
    }
    BattleAnim_UpdateSwayPhysics(arg0, 0x3FB9999A, 0x3C75C28F, 0x4000, 18.0f);
    if (((arg0->displayObject.unk_024.y - arg0->unk_650)) >= 200.0f) {
        arg0->displayObject.unk_024.y = arg0->unk_650 + 200.0f;
    }
}

/* Subtracts angular step arg1 from actor rotationY accumulator unk_604 and returns 1 when crossing side-signed target angle arg2. */
s32 BattleAnim_StepRotationYAndCheckTarget(ActivePokemon *arg0, s16 arg1, s16 arg2) {
    if (arg0 != sSide0BattleActor) {
        arg2 = -arg2;
    }
    arg0->unk_604 -= arg1;
    if (arg1 > 0) {
        if ((arg0->unk_604 <= arg2) && (arg0->unk_604 > arg2 - arg1)) {
            return 1;
        }
    } else {
        if ((arg0->unk_604 >= arg2) && (arg0->unk_604 < arg2 - arg1)) {
            return 1;
        }
    }
    return 0;
}

/* Initializes movement transform type 4 (Submission spin) by resetting spin counters, capturing rotationY, and seeding sway offset. */
void BattleAnim_InitSubmissionSpin(ActivePokemon *arg0) {
    (arg0->unk_5FE) = 0;
    (arg0->unk_5FC) = 0;
    (arg0->unk_623) = 0;
    (arg0->unk_624) = 0;
    (arg0->unk_604) = (s16) (arg0->displayObject.unk_01E.y);
    BattleAnim_InitSwayOffset(arg0, sSwayLaunchSpeedDefault, 0x4000);
}

/* Updates movement transform type 4 (Submission spin), accelerating through three full rotationY turns before easing back to facing. */
void BattleAnim_UpdateStagedTurn(ActivePokemon *arg0) {
    f32 remaining;
    f32 fraction;
    s16 step;
    if (arg0->unk_623 < 3) {
        arg0->unk_5FE = Math_StepToS32(arg0->unk_5FE, 13104, 364, 364);
        if (BattleAnim_StepRotationYAndCheckTarget(arg0, arg0->unk_5FE, (s16)(BattleActor_GetSideSign(arg0) * 16384)) != 0) {
            arg0->unk_623 += 1;
        }
    }
    if (arg0->unk_623 >= 3 && arg0->unk_624 == 0) {
        remaining = 16384 - arg0->unk_604;
        fraction = (131072.0 - remaining) / 131072.0;
        if (fraction >= 1.0f) fraction -= 1.0f;
        step = (s16)(arg0->unk_5FE * fraction * D_84189C68);
        if (step < 3640) step = 3640;
        arg0->unk_624 = BattleAnim_StepRotationYAndCheckTarget(arg0, step, (s16)(BattleActor_GetSideSign(arg0) * 16384));
        if (arg0->unk_624 != 0) {
            if (arg0 == sSide0BattleActor) arg0->unk_604 = 16384;
            else arg0->unk_604 = -16384;
        }
    }
    arg0->displayObject.unk_01E.y = arg0->unk_604;
}

/* Initializes movement transform type 19 (Rapid Spin) by resetting spin counters, setting 1.3x target Y scale, and seeding upward sway physics. */
void BattleAnim_InitRapidSpinMotion(ActivePokemon *arg0) {

    arg0->unk_5FE = 0;
    arg0->unk_5FC = 0;
    arg0->unk_623 = 0;
    arg0->unk_624 = 0;
    arg0->unk_604 = (s16) arg0->displayObject.unk_01E.y;
    arg0->unk_60C = arg0->displayObject.unk_030.y * D_84189C70;
    Vec3f_SetComponentsDuplicate(&arg0->unk_5E4, 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate(&arg0->unk_5F0, 0.0f, 0.0f, 0.0f);
    BattleAnim_InitSwayOffset(arg0, 1.0f, 0x4000);
}
/* mkdraft:BattleAnim_UpdateRapidSpinMotion begin */

/* Updates movement transform type 19 (Rapid Spin): spins rapidly for 13 revolutions while lifting and stretching Y to 1.3x, then eases back to facing and normal scale. */
void BattleAnim_UpdateRapidSpinMotion(ActivePokemon *arg0) {
    f32 remaining;
    f32 fraction;
    s16 step;
    if (arg0->unk_623 >= 4) {
        BattleAnim_UpdateSwayPhysics(arg0, 0x3F9EB852, 0x3C1374BC, 0x4000, 18.0f);
        if (arg0->unk_650 > arg0->displayObject.unk_024.y) {
            arg0->displayObject.unk_024.y = arg0->unk_650;
        }
    }
    if (arg0->unk_623 < 13) {
        if (arg0->unk_623 >= 4) {
            BattleAnim_ApproachF(&arg0->displayObject.unk_030.y, arg0->unk_60C, 0.2f);
        }
        arg0->unk_5FE = Math_StepToS32(arg0->unk_5FE, 0x3A4C, 0x2D8, 0x2D8);
        if (BattleAnim_StepRotationYAndCheckTarget(arg0, -(s16)arg0->unk_5FE, (s16)(BattleActor_GetSideSign(arg0) << 14)) != 0) {
            arg0->unk_623 += 1;
        }
    }
    if (arg0->unk_623 >= 13 && arg0->unk_624 == 0) {
        BattleAnim_ApproachF(&arg0->displayObject.unk_030.y, arg0->unk_60C / D_84189C74, 0.2f);
        remaining = 16384 - arg0->unk_604;
        fraction = (131072.0 - remaining) / 131072.0;
        if (fraction >= 1.0f) {
            fraction -= 1.0f;
        }
        step = (s16)(arg0->unk_5FE * fraction * D_84189C78);
        if (step < 0x1554) {
            step = 0x1554;
        }
        arg0->unk_624 = BattleAnim_StepRotationYAndCheckTarget(arg0, -step, (s16)(BattleActor_GetSideSign(arg0) << 14));
        if (arg0->unk_624 != 0) {
            if (arg0 == sSide0BattleActor) {
                arg0->unk_604 = 0x4000;
            } else {
                arg0->unk_604 = -0x4000;
            }
            arg0->displayObject.unk_030.y = arg0->unk_60C / D_84189C80;
        }
    }
    arg0->displayObject.unk_01E.y = arg0->unk_604;
}
/* mkdraft:BattleAnim_UpdateRapidSpinMotion end */

/* Initializes movement transform type 20 by resetting angular velocity/state counters and capturing the actor's current rotationY. */
void BattleAnim_InitFaceAwayTurn(ActivePokemon *arg0) {
    arg0->unk_5FE = 0;
    arg0->unk_5FC = 0;
    arg0->unk_623 = 0;
    arg0->unk_624 = 0;
    arg0->unk_604 = arg0->displayObject.unk_01E.y;
}

/* Updates movement transform type 20 by accelerating a rotationY turn until the actor faces the opposite side (facing * -0x4000) and locking there. */
void BattleAnim_UpdateFaceAwayTurn(ActivePokemon *arg0) {
    if ((arg0->unk_623) == 0) {
        (arg0->unk_5FE) = Math_StepToS32((s32) (arg0->unk_5FE), 0x2C14, 0xB6, 0xB6);
        if (BattleAnim_StepRotationYAndCheckTarget(arg0, (arg0->unk_5FE), (s16) (BattleActor_GetSideSign(arg0) * -0x4000)) != 0) {
            (arg0->unk_623) = (s8) ((arg0->unk_623) + 1);
        }
    }
    if ((arg0->unk_623) == 1) {
        (arg0->unk_604) = (s16) (BattleActor_GetSideSign(arg0) * -0x4000);
    }
    (arg0->displayObject.unk_01E.y) = (s16) (arg0->unk_604);
}

/* Initializes movement transform type 5 (Dig burrow spin) by clearing spin counters and capturing the actor's current rotationY. */
void BattleAnim_InitDigSpinMotion(ActivePokemon *arg0) {
    arg0->unk_5FE = 0;
    arg0->unk_5FC = 0;
    arg0->unk_623 = 0;
    arg0->unk_624 = 0;
    arg0->unk_604 = arg0->displayObject.unk_01E.y;
}

/* Updates movement transform type 5 (Dig burrow spin): accelerates through three rotationY revolutions, then continues spinning while sinking to -3.5x model height. */
void BattleAnim_UpdateDigSpinMotion(ActivePokemon *arg0) {
    if (arg0->unk_623 < 3) {
        arg0->unk_5FE = Math_StepToS32(arg0->unk_5FE, 0x3FFC, 0x16C, 0x16C);
        if (BattleAnim_StepRotationYAndCheckTarget(arg0, arg0->unk_5FE, (s16)(BattleActor_GetSideSign(arg0) << 14)) != 0) {
            arg0->unk_623 = arg0->unk_623 + 1;
        }
    }
    if (arg0->unk_623 >= 3) {
        BattleAnim_StepRotationYAndCheckTarget(arg0, arg0->unk_5FE, (s16)(BattleActor_GetSideSign(arg0) << 14));
        arg0->displayObject.unk_024.y = (f32)Math_StepToS32(arg0->displayObject.unk_024.y, (s32)((f64)(-BattleActor_GetModelHeight(arg0)) * 3.5), 5, 5);
    }
    arg0->displayObject.unk_01E.y = arg0->unk_604;
}

/* Initializes movement transform type 6 (Agility dash) by clearing oscillation state and showing both afterimage display objects. */
void BattleAnim_InitAgilityOscillation(ActivePokemon *arg0) {
    arg0->unk_5FE = 0;
    arg0->unk_5FC = 0;
    arg0->unk_623 = 0;
    arg0->unk_624 = 0;
    arg0->unk_60C = 0.0f;
    BattleAnim_ShowActorAfterimages(arg0);
}

extern Vec3f sAgilityOffsetInit;
extern Vec3f sParalysisShiverOffsetInit;

/* Updates movement transform type 6 (Agility dash): ramps sinusoidal lateral sway to 50.0 units and decays back to center while trailing afterimages. */
void BattleAnim_UpdateWideOscillation(ActivePokemon *arg0) {
    f32 distance;
    Vec3f offset = sAgilityOffsetInit;
    switch (arg0->unk_624) {
    case 0:
        BattleAnim_ApproachF(&arg0->unk_60C, 50.0f, 0.1f);
        arg0->unk_5FE += 3640;
        distance = arg0->unk_60C * D_80087E50[(u16)arg0->unk_5FE >> 4];
        BattleAnim_Vec3fSetPolarXZ(&offset, distance, arg0->displayObject.unk_01E.y);
        BattleActor_ResetStagePosition(arg0);
        Vec3f_AddInPlace(&arg0->displayObject.unk_024, &offset);
        if (arg0->unk_60C > 49.0f) arg0->unk_624 = 1;
        BattleAnim_UpdateAfterimageTrails(arg0, 0);
        break;
    case 1:
        BattleAnim_ApproachF(&arg0->unk_60C, 0.0f, 0.1f);
        arg0->unk_5FE += 3640;
        distance = arg0->unk_60C * D_80087E50[(u16)arg0->unk_5FE >> 4];
        BattleAnim_Vec3fSetPolarXZ(&offset, distance, arg0->displayObject.unk_01E.y);
        BattleActor_ResetStagePosition(arg0);
        Vec3f_AddInPlace(&arg0->displayObject.unk_024, &offset);
        if (arg0->unk_60C <= 0.5f) BattleActor_ResetStagePosition(arg0);
        BattleAnim_UpdateAfterimageTrails(arg0, 0);
        break;
    }

}

/* Initializes movement transform type 8 (Seismic Toss camera flip) by resetting camera up to (0, 1, 0) and clearing flip angles. */
void BattleAnim_InitSeismicTossFlip(ActivePokemon *arg0) {
    Vec3f_SetComponentsDuplicate(&(sMainCamController->camera)->unk_60.up, 0.0f, 1.0f, 0.0f);
    (arg0->unk_5FE) = 0;
    (arg0->unk_600) = 0;
    (arg0->unk_5FC) = 0;
    (arg0->unk_623) = 0;
    (arg0->unk_60C) = 0.0f;
}

/* mkdraft:BattleAnim_UpdateSeismicTossFlip begin */

#define COSS(x) D_80088E50[(u16)(x) >> 4]
#define SINS(x) D_80087E50[(u16)(x) >> 4]

// Rotates the camera up axis at 0xC0 by the facing angle at 0x600 about the axis
// perpendicular to the eye(0xA8)->look-at(0xB4) view direction (BattleAnim_GetCameraLookAngles takes the
// view yaw from the same 0xB4 - 0xA8 difference).

/* Updates movement transform type 8 (Seismic Toss camera flip), rotating the main camera up vector around the view axis to -0x8000 (upside down). */
void BattleAnim_UpdateSeismicTossFlip(ActivePokemon *arg0) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    f32 oneMinusCos;

    BattleAnim_StepToS16(&arg0->unk_5FC, 0x5B0, 0x3C);
    BattleAnim_StepToS16(&arg0->unk_600, -0x8000, arg0->unk_5FC);

    dx = sMainCamController->camera->unk_60.at.x - sMainCamController->camera->unk_60.eye.x;
    dy = sMainCamController->camera->unk_60.at.y - sMainCamController->camera->unk_60.eye.y;
    dz = sMainCamController->camera->unk_60.at.z - sMainCamController->camera->unk_60.eye.z;

    distance = sqrtf(dx * dx + dy * dy + dz * dz);

    dirX = dx / distance;
    dirY = dy / distance;
    dirZ = dz / distance;

    oneMinusCos = 1.0 - COSS((u16) arg0->unk_600);

    sMainCamController->camera->unk_60.up.x = (oneMinusCos * dirX * dirY) - (SINS((u16) arg0->unk_600) * dirZ);
    sMainCamController->camera->unk_60.up.y = COSS((u16) arg0->unk_600) + ((oneMinusCos * dirY) * dirY);
    sMainCamController->camera->unk_60.up.z = (SINS((u16) arg0->unk_600) * dirX) + ((oneMinusCos * dirY) * dirZ);
    if (arg0->displayObject.unk_024.y < 0.0f) {
        arg0->displayObject.unk_024.y = 0.0f;
    }
}
/* mkdraft:BattleAnim_UpdateSeismicTossFlip end */

extern ActorOscillationStep sDoubleTeamInitPhases;

/* Initializes movement transform type 7 (Double Team clones) by enabling both afterimages at initial orbit phases sDoubleTeamInitPhases and syncing their pose. */
void BattleAnim_InitDoubleTeamClones(ActivePokemon *arg0) {
    s32 i;
    ActorOscillationStep angles = sDoubleTeamInitPhases;
    for (i = 0; i < 2; i++) {
        arg0->afterimages[i].unk_16C = 0;
        arg0->afterimages[i].unk_16A = ((s16 *)(&angles))[i];
        arg0->afterimages[i].displayObject.materialAlpha = 0;
        arg0->afterimages[i].displayObject.unk_000.unk_01 |= 1;
        BattleAnim_Vec3fCopy(&arg0->afterimages[i].displayObject.unk_024.x, &arg0->displayObject.unk_024.x);
        BattleAnim_Vec3sCopy(&arg0->afterimages[i].displayObject.unk_01E.x, &arg0->displayObject.unk_01E.x);
        Vec3f_SetComponentsDuplicate(&arg0->afterimages[i].displayObject.unk_030, 1.0f, 1.0f, 1.0f);
        ModelAnim_SetFrame(&arg0->afterimages[i].displayObject.unk_000.unk_00, (s16)((arg0->displayObject.unk_040.unk_08) >> 16));
        ModelAnim_SetResourceAnimation(arg0->unk_5C0, &arg0->afterimages[i].displayObject, arg0->displayObject.unk_040.unk_00);
    }
}

/* Updates movement transform type 7 (Double Team clones): oscillates both afterimages laterally around the actor while pulsing main model alpha. */
void BattleAnim_UpdateDoubleTeamClones(ActivePokemon *arg0) {
    typedef struct {
        f32 v[4];
    } BA_Vec4_L;

    s32 i;
    f32 tmp;
    Vec3f sp5C;
    f32 sp4C[4];

    sp5C = sDoubleTeamOffsetInit;
    *(BA_Vec4_L *)sp4C = *(BA_Vec4_L *)sDoubleTeamCloneSigns;
    for (i = 0; i < 2; i++) {
        arg0->afterimages[i].displayObject.materialAlpha = Math_StepToS32(arg0->afterimages[i].displayObject.materialAlpha, 0x80, 0xF, 0xF);
        arg0->afterimages[i].unk_16C = Math_StepToS32(arg0->afterimages[i].unk_16C, 0x222, 0x64, 0x64);
        arg0->afterimages[i].unk_16A += arg0->afterimages[i].unk_16C;
        tmp = (D_80087E50[(u16)arg0->afterimages[i].unk_16A >> 4] * arg0->unk_64C / 4) * sp4C[i];
        BattleAnim_Vec3fSetPolarXZ(&sp5C, tmp, arg0->displayObject.unk_01E.y);
        arg0->afterimages[i].displayObject.unk_024.x = arg0->displayObject.unk_024.x + sp5C.x;
        arg0->afterimages[i].displayObject.unk_024.y = arg0->displayObject.unk_024.y + sp5C.y;
        arg0->afterimages[i].displayObject.unk_024.z = arg0->displayObject.unk_024.z + sp5C.z;
        ModelAnim_SetFrame(&arg0->afterimages[i].displayObject, arg0->displayObject.unk_040.unk_08 >> 0x10);
        ModelAnim_SetResourceAnimation(*(void **)&arg0->unk_5C0, &arg0->afterimages[i], arg0->displayObject.unk_040.unk_00);
    }

    if (arg0->afterimages[0].unk_16A >= 0 && arg0->afterimages[0].unk_16A < 0x4000) {
        arg0->displayObject.materialAlpha = ((D_80088E50[(u16)arg0->afterimages[0].unk_16A >> 4] * D_84189C84 + 1.0f) * 255.0f);
    } else if (arg0->afterimages[0].unk_16A >= 0x4000 && arg0->afterimages[0].unk_16A < 0x8000) {
        arg0->displayObject.materialAlpha = ((D_80088E50[(u16)(arg0->afterimages[0].unk_16A + 0x8000) >> 4] * D_84189C88 + 1.0f) * 255.0f);
    } else if (arg0->afterimages[0].unk_16A >= -0x8000 && arg0->afterimages[0].unk_16A < -0x4000) {
        arg0->displayObject.materialAlpha = ((D_80087E50[(u16)arg0->afterimages[0].unk_16A >> 4] * D_84189C8C + 1.0f) * 255.0f);
    } else if (arg0->afterimages[0].unk_16A >= -0x4000 && arg0->afterimages[0].unk_16A < 0) {
        arg0->displayObject.materialAlpha = ((D_80087E50[(u16)arg0->afterimages[0].unk_16A >> 4] * D_84189C90 + 1.0f) * 255.0f);
    }
    if (arg0->displayObject.materialAlpha < 0x81) {
        arg0->displayObject.materialAlpha = 0x80;
    }
}
// Three-angle rotation table copied from the fragment data blob; the retail
// function copies all six bytes to a stack local before the record loop.
extern AfterimageRotation sFaintAttackInitPhases;

/* Initializes movement transform type 25 (Faint Attack) by enabling both afterimages at initial phases sFaintAttackInitPhases and syncing their animation frame. */
void BattleAnim_InitFaintAttackClones(ActivePokemon *arg0) {
    s32 i;
    AfterimageRotation rotations = sFaintAttackInitPhases;
    for (i = 0; i < 2; i++) {
        arg0->afterimages[i].unk_16C = 0;
        arg0->afterimages[i].unk_16A = rotations.v[i];
        arg0->afterimages[i].displayObject.materialAlpha = 0;
        arg0->afterimages[i].displayObject.unk_000.unk_01 |= 1;
        BattleAnim_Vec3fCopy(&arg0->afterimages[i].displayObject.unk_024.x, &arg0->displayObject.unk_024.x);
        BattleAnim_Vec3sCopy(&arg0->afterimages[i].displayObject.unk_01E.x, &arg0->displayObject.unk_01E.x);
        Vec3f_SetComponentsDuplicate(&arg0->afterimages[i].displayObject.unk_030, 1.0f, 1.0f, 1.0f);
        ModelAnim_SetFrame(&arg0->afterimages[i].displayObject, arg0->displayObject.unk_040.unk_08 >> 16);
        ModelAnim_SetResourceAnimation(arg0->unk_5C0, &arg0->afterimages[i].displayObject, arg0->displayObject.unk_040.unk_00);
    }
}

/* Updates movement transform type 25 (Faint Attack): splits both afterimages laterally up to 90 degrees (0x3F46) while fading the main actor alpha. */
void BattleAnim_UpdateFaintAttackClones(ActivePokemon *arg0) {
    s32 i;
    f32 tmp;
    Vec3f sp64;
    f32 sp54[4];
    s16 angle;
    s16 fangle;

    sp64 = sFaintAttackOffsetInit;
    *(BA_Vec4 *)sp54 = *(BA_Vec4 *)sFaintAttackCloneSigns;
    for (i = 0; i < 2; i++) {
        arg0->afterimages[i].displayObject.materialAlpha = Math_StepToS32(arg0->afterimages[i].displayObject.materialAlpha, 0x80, 0xF, 0xF);
        arg0->afterimages[i].unk_16C = Math_StepToS32(arg0->afterimages[i].unk_16C, 0x222, 0x64, 0x64);
        arg0->afterimages[i].unk_16A = arg0->afterimages[i].unk_16C + arg0->afterimages[i].unk_16A;
        angle = arg0->afterimages[i].unk_16A;
        if (angle >= DEG_TO_BINANG(90)) {
            arg0->afterimages[i].unk_16A = 0x3F46;
            angle = arg0->afterimages[i].unk_16A;
        }
        tmp = (D_80087E50[(u16)angle >> 4] * arg0->unk_64C / 4) * sp54[i];
        BattleAnim_Vec3fSetPolarXZ(&sp64, tmp, arg0->displayObject.unk_01E.y);
        arg0->afterimages[i].displayObject.unk_024.x = arg0->displayObject.unk_024.x + sp64.x;
        arg0->afterimages[i].displayObject.unk_024.y = arg0->displayObject.unk_024.y + sp64.y;
        arg0->afterimages[i].displayObject.unk_024.z = arg0->displayObject.unk_024.z + sp64.z;
        ModelAnim_SetFrame(&arg0->afterimages[i].displayObject, arg0->displayObject.unk_040.unk_08 >> 0x10);
        ModelAnim_SetResourceAnimation(*(void **)&arg0->unk_5C0, &arg0->afterimages[i], arg0->displayObject.unk_040.unk_00);
    }

    fangle = arg0->afterimages[0].unk_16A;
    if (fangle >= 0 && fangle < DEG_TO_BINANG(90)) {
        arg0->displayObject.materialAlpha = ((D_80088E50[(u16)fangle >> 4] * D_84189C94 + 1.0f) * 255.0f);
    } else if (fangle >= DEG_TO_BINANG(90) && fangle < DEG_TO_BINANG(180)) {
        arg0->displayObject.materialAlpha = ((D_80088E50[(u16)(fangle + DEG_TO_BINANG(180)) >> 4] * D_84189C98 + 1.0f) * 255.0f);
    } else if (fangle >= -DEG_TO_BINANG(180) && fangle < -DEG_TO_BINANG(90)) {
        arg0->displayObject.materialAlpha = ((D_80087E50[(u16)fangle >> 4] * D_84189C9C + 1.0f) * 255.0f);
    } else if (fangle >= -DEG_TO_BINANG(90) && fangle < 0) {
        arg0->displayObject.materialAlpha = ((D_80087E50[(u16)fangle >> 4] * D_84189CA0 + 1.0f) * 255.0f);
    }
    if (arg0->displayObject.materialAlpha < 0x81) {
        arg0->displayObject.materialAlpha = 0x80;
    }
}

/* Empty init stub for movement transform type 9 (Minimize). */
void func_84122990(ActivePokemon *arg0) {}

/* Updates movement transform type 9 (Minimize), uniformly stepping actor XYZ scale toward 0.8 at 0.01 per frame. */
void BattleAnim_UpdateMinimizeShrink(ActivePokemon *arg0) {
    f32 rate;
    f32 result;
    if (D_84189CA8 == arg0->displayObject.unk_030.y) {
        return;
    }
    rate = D_84189CB0;
    result = Math_StepToF(arg0->displayObject.unk_030.x, D_84189CB4, rate, rate);
    arg0->displayObject.unk_030.x = result;
    arg0->displayObject.unk_030.y = result;
    arg0->displayObject.unk_030.z = result;
}

/* Initializes movement transform type 10 (Surf wave ride) by resetting state counter unk_623. */
void BattleAnim_InitSurfTerrainRide(ActivePokemon *arg0) {
    arg0->unk_623 = 0;
}

/* Updates movement transform type 10 (Surf wave ride), setting actor Y height and rotationX from the dynamic Surf wave grid. */
void BattleAnim_UpdateTerrainPose(ActivePokemon *arg0) {
    f32 slope;
    arg0->displayObject.unk_024.y = arg0->unk_650 + BattleAnim_SampleTerrainHeightAndSlope(arg0->displayObject.unk_024.x, arg0->displayObject.unk_024.z, &slope);
    arg0->displayObject.unk_01E.x = (s16)slope * 182;
}

/* Initializes movement transform type 13 (Meditate stretch) with phase speed 0x16C, amplitude 0.4, and baseline scale. */
void BattleAnim_InitMeditateStretch(ActivePokemon *arg0) {
    (arg0->unk_5FC) = 0x16C;
    (arg0->unk_5FE) = 0;
    (arg0->unk_600) = 0;
    (arg0->unk_60C) = D_84189CB8;
    (arg0->unk_5F0.x) = arg0->displayObject.unk_030.x;
    (arg0->unk_5E4.x) = arg0->displayObject.unk_030.x;
    (arg0->unk_5F0.y) = arg0->displayObject.unk_030.y;
    (arg0->unk_5F0.z) = arg0->displayObject.unk_030.z;
    (arg0->unk_624) = 0;
}

/* mkdraft:BattleAnim_UpdateMeditateStretch begin */

/* Updates movement transform type 13 (Meditate stretch): stretches Y while narrowing X/Z, then oscillates with 0.8x amplitude damping until settling. */
void BattleAnim_UpdateMeditateStretch(ActivePokemon *arg0) {
    f32 distance;
    f32 base;
    f32 limit;
    switch (arg0->unk_624) {
    case 0:
        if ((arg0->unk_5FC >= 0) && (arg0->unk_5FC < 0x8001)) {
            arg0->unk_5FC += 0x2D;
        }
        arg0->unk_600 = D_80087E50[(u16)(arg0->unk_5FC) >> 4] * 182.0f * 15.0f;
        if ((arg0->unk_5FE >= 0) && (arg0->unk_5FE < 0x4001)) {
            arg0->unk_5FE += arg0->unk_600;
        }
        base = arg0->unk_5E4.x;
        arg0->displayObject.unk_030.x = base - (arg0->unk_60C * D_80087E50[(u16)(arg0->unk_5FE) >> 4]);
        arg0->displayObject.unk_030.y = (arg0->unk_60C * D_80087E50[(u16)(arg0->unk_5FE) >> 4]) + base;
        arg0->displayObject.unk_030.z = base - (arg0->unk_60C * D_80087E50[(u16)(arg0->unk_5FE) >> 4]);
        if (arg0->unk_5FE >= 0x4000) if (arg0->unk_5FE >= 0x4000) {
            arg0->unk_600 = 0x1554;
            arg0->unk_624 = 1;
        }
        return;
    case 1:
        limit = D_84189CBC;
        arg0->unk_5FE += arg0->unk_600;
        distance = arg0->unk_60C * D_80087E50[(u16)(arg0->unk_5FE) >> 4];
        if (distance <= limit) {
            arg0->unk_600 += 0x444;
            arg0->unk_60C *= D_84189CC0;
        }
        base = arg0->unk_5E4.x;
        arg0->displayObject.unk_030.x = base - (arg0->unk_60C * D_80087E50[(u16)(arg0->unk_5FE) >> 4]);
        arg0->displayObject.unk_030.y = (arg0->unk_60C * D_80087E50[(u16)(arg0->unk_5FE) >> 4]) + base;
        arg0->displayObject.unk_030.z = base - (arg0->unk_60C * D_80087E50[(u16)(arg0->unk_5FE) >> 4]);
        if (arg0->unk_60C <= limit) {
            arg0->displayObject.unk_030.x = base;
            arg0->displayObject.unk_030.y = base;
            arg0->displayObject.unk_030.z = base;
        }
        break;
    }
}
/* mkdraft:BattleAnim_UpdateMeditateStretch end */

/* Initializes movement transform type 26 (Belly Drum scale bounce) with velocity 0xAAA, amplitude 0.2, and baseline scale. */
void BattleAnim_InitBellyDrumBounce(ActivePokemon *arg0) {
    f32 temp_fv0;

    (arg0->unk_5FE) = 0;
    (arg0->unk_600) = 0xAAA;
    temp_fv0 = (arg0->displayObject.unk_030.x);
    (arg0->unk_60C) = (f32) D_84189CC4;
    (arg0->unk_5F0.x) = temp_fv0;
    (arg0->unk_5E4.x) = temp_fv0;
    (arg0->unk_5F0.y) = (f32) (arg0->displayObject.unk_030.y);
    (arg0->unk_5F0.z) = (f32) (arg0->displayObject.unk_030.z);
}

/* Updates movement transform type 26 (Belly Drum scale bounce), applying accelerating damped squash-and-stretch until amplitude <= 0.01. */
void BattleAnim_UpdateBellyDrumBounce(ActivePokemon *arg0)
{
  f32 *sample;
  f32 base;
  f32 amplitude;
  s16 velocity;
  velocity = arg0->unk_600;
  do { arg0->unk_5FE += velocity; arg0->unk_600 = velocity + 0x4FA; sample = &D_80087E50[((u16) (arg0->unk_5FE)) >> 4]; arg0->unk_60C *= D_84189CC8; amplitude = arg0->unk_60C; base = arg0->unk_5E4.x; arg0->displayObject.unk_030.x = base - ((*sample) * amplitude); arg0->displayObject.unk_030.y = ((*sample) * amplitude) + base; } while (0);
  arg0->displayObject.unk_030.z = base - ((*sample) * amplitude);
  if (amplitude <= D_84189CCC)
  {
    arg0->displayObject.unk_030.x = base;
    arg0->displayObject.unk_030.y = base;
    arg0->displayObject.unk_030.z = base;
  }
}

/* Initializes movement transform type 14 (Waterfall climb) by zeroing velocity vectors and starting upward sway physics at angle 0x4000. */
void BattleAnim_InitWaterfallClimb(ActivePokemon *arg0) {
    Vec3f_SetComponentsDuplicate(&arg0->unk_5E4, 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate(&arg0->unk_5F0, 0.0f, 0.0f, 0.0f);
    BattleAnim_InitSwayOffset(arg0, sSwayLaunchSpeedDefault, 0x4000);
}

/* Updates movement transform type 14 (Waterfall climb), accelerating the actor upward via sway physics and clamping height at +90.0 units. */
void BattleAnim_UpdateWaterfallClimb(ActivePokemon *arg0) {
    if (arg0->displayObject.unk_024.y - arg0->unk_650 >= 90.0f) {
        arg0->displayObject.unk_024.y = arg0->unk_650 + 90.0f;
        return;
    }
    BattleAnim_UpdateSwayPhysics(arg0, 0x40000000, 0x3B03126F, 0x4000, 18.0f);
    if (arg0->displayObject.unk_024.y - arg0->unk_650 >= 90.0f) {
        arg0->displayObject.unk_024.y = arg0->unk_650 + 90.0f;
    }
}

/* Multiplies 3D vector arg0 in place by the upper-left 3x3 rotation submatrix of MtxF arg1. */
void GalleryCamera_RotateVecByMatrix(S1_Vec3f* arg0, MtxF* arg1) {
    f32 x = (arg1->mf[0][0] * arg0->x) + (arg1->mf[0][1] * arg0->y) + (arg1->mf[0][2] * arg0->z);
    f32 y = (arg1->mf[1][0] * arg0->x) + (arg1->mf[1][1] * arg0->y) + (arg1->mf[1][2] * arg0->z);
    f32 z = (arg1->mf[2][0] * arg0->x) + (arg1->mf[2][1] * arg0->y) + (arg1->mf[2][2] * arg0->z);

    arg0->x = x;
    arg0->y = y;
    arg0->z = z;
}

extern S1_Vec3f sSignedMotionTransInit;
extern S1_Vec3f sBlowAwayTransInit;
extern Vec3s sSignedMotionRotationInit;
extern Vec3s sBlowAwayRotationInit;
/* Initializes movement transform type 11 with a side-signed 29.5-unit Z impulse rotated by the actor's rotationY. */
void BattleAnim_InitSignedRotatedMotion(ActivePokemon *arg0) {
    MtxF matrix;
    S1_Vec3f translation = sSignedMotionTransInit;
    Vec3s rotation = sSignedMotionRotationInit;
    S1_Vec3f position;
    sMotionPreVelDamping = D_84189CD0;
    sMotionLaunchImpulse = 29.5f;
    sMotionPostVelDrag = D_84189CD4;
    sMotionTimeScaleFactor = 0.75f;
    rotation.y = arg0->displayObject.unk_01E.y;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = (f32)BattleActor_GetSideSign(arg0) * sMotionLaunchImpulse;
    Vec3f_SetComponentsDuplicate(&arg0->unk_5E4, 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate(&arg0->unk_5F0, 0.0f, 0.0f, 0.0f);
    MtxF_SetRotationTranslationF(matrix.mf, &translation, &rotation);
    GalleryCamera_RotateVecByMatrix(&position, &matrix);
    arg0->unk_5E4.x = -position.x;
    arg0->unk_5E4.y = -position.y;
    arg0->unk_5E4.z = -position.z;
}

/* Updates movement transform type 11 by integrating damped XZ velocity and adding it to the actor's world position. */
void BattleAnim_UpdateSignedRotatedMotion(ActivePokemon *arg0) {
    arg0->unk_5F0.x *= sMotionPreVelDamping;
    arg0->unk_5F0.z *= sMotionPreVelDamping;
    arg0->unk_5E4.x *= sMotionTimeScaleFactor;
    arg0->unk_5E4.y *= sMotionTimeScaleFactor;
    arg0->unk_5E4.z *= sMotionTimeScaleFactor;
    arg0->unk_5F0.x += arg0->unk_5E4.x;
    arg0->unk_5F0.y += arg0->unk_5E4.y;
    arg0->unk_5F0.z += arg0->unk_5E4.z;
    arg0->unk_5F0.x *= sMotionPostVelDrag;
    arg0->unk_5F0.y *= sMotionPostVelDrag;
    arg0->unk_5F0.z *= sMotionPostVelDrag;
    arg0->unk_5F0.x *= sMotionTimeScaleFactor;
    arg0->unk_5F0.y *= sMotionTimeScaleFactor;
    arg0->unk_5F0.z *= sMotionTimeScaleFactor;
    arg0->displayObject.unk_024.x += arg0->unk_5F0.x;
    arg0->displayObject.unk_024.z += arg0->unk_5F0.z;
}

/* Initializes movement transform type 21 (Whirlwind/Roar blow-away) with a -50.0-unit Z impulse rotated by the actor's rotationY. */
void BattleAnim_InitRotatedMotion(ActivePokemon *arg0) {
    MtxF matrix;
    S1_Vec3f translation = sBlowAwayTransInit;
    Vec3s rotation = sBlowAwayRotationInit;
    S1_Vec3f position;
    sMotionPreVelDamping = 0.5f;
    sMotionLaunchImpulse = 50.0f;
    sMotionPostVelDrag = D_84189CD8;
    sMotionTimeScaleFactor = D_84189CDC;
    rotation.y = arg0->displayObject.unk_01E.y;
    position.z = -sMotionLaunchImpulse;
    position.x = 0.0f;
    position.y = 0.0f;
    Vec3f_SetComponentsDuplicate(&arg0->unk_5E4, 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate(&arg0->unk_5F0, 0.0f, 0.0f, 0.0f);
    MtxF_SetRotationTranslationF(matrix.mf, &translation, &rotation);
    GalleryCamera_RotateVecByMatrix(&position, &matrix);
    arg0->unk_5E4.x = -position.x;
    arg0->unk_5E4.y = -position.y;
    arg0->unk_5E4.z = -position.z;
    arg0->unk_623 = 0;
}

/* Updates movement transform type 21 (Whirlwind/Roar blow-away), translating the actor backward while shrinking XYZ scale toward 0.01 after 5 frames. */
void BattleAnim_UpdateRotatedMotion(ActivePokemon *arg0) {
    f32 step;
    f32 result;
    arg0->unk_5F0.x *= sMotionPreVelDamping;
    arg0->unk_5F0.y *= sMotionPreVelDamping;
    arg0->unk_5F0.z *= sMotionPreVelDamping;
    arg0->unk_5E4.x *= sMotionTimeScaleFactor;
    arg0->unk_5E4.y *= sMotionTimeScaleFactor;
    arg0->unk_5E4.z *= sMotionTimeScaleFactor;
    arg0->unk_5F0.x += arg0->unk_5E4.x;
    arg0->unk_5F0.y += arg0->unk_5E4.y;
    arg0->unk_5F0.z += arg0->unk_5E4.z;
    arg0->unk_5F0.x *= sMotionPostVelDrag;
    arg0->unk_5F0.y *= sMotionPostVelDrag;
    arg0->unk_5F0.z *= sMotionPostVelDrag;
    arg0->unk_5F0.x *= sMotionTimeScaleFactor;
    arg0->unk_5F0.y *= sMotionTimeScaleFactor;
    arg0->unk_5F0.z *= sMotionTimeScaleFactor;
    (arg0->unk_623)++;
    arg0->displayObject.unk_024.x += arg0->unk_5F0.x;
    arg0->displayObject.unk_024.z += arg0->unk_5F0.z;
    arg0->unk_5E4.y = -3.0f;
    if (arg0->unk_623 >= 5) {
        step = D_84189CE0;
        result = Math_StepToF(arg0->displayObject.unk_030.x, D_84189CE4, step, step);
        step = D_84189CE8;
        arg0->displayObject.unk_030.x = result;
        result = Math_StepToF(arg0->displayObject.unk_030.y, D_84189CEC, step, step);
        step = D_84189CF0;
        arg0->displayObject.unk_030.y = result;
        result = Math_StepToF(arg0->displayObject.unk_030.z, D_84189CF4, step, step);
        arg0->displayObject.unk_030.z = result;
    }
}

extern S1_Vec3f sPokeBallThrowTransInit;
extern Vec3s sPokeBallThrowRotationInit;
/* Initializes movement transform type 22 (Poké Ball throw) by placing the actor's Poké Ball off-arena at X = +-710, Y = 20 and setting its launch impulse. */
void BattleAnim_InitAuxiliaryGravityMotion(ActivePokemon *arg0) {
    MtxF matrix;
    S1_Vec3f translation = sPokeBallThrowTransInit;
    Vec3s rotation = sPokeBallThrowRotationInit;
    S1_Vec3f position;
    sMotionPreVelDamping = 0.5f;
    sMotionLaunchImpulse = D_84189CF8;
    sMotionPostVelDrag = D_84189CFC;
    sMotionTimeScaleFactor = D_84189D00;
    rotation.y *= BattleActor_GetSideSign(arg0);
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = sMotionLaunchImpulse;
    Vec3f_SetComponentsDuplicate(&arg0->unk_5E4, 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate(&arg0->unk_5F0, 0.0f, 0.0f, 0.0f);
    Vec3s_SetComponents(&arg0->pokeBall.unk_01E.x, 0, (s16)(BattleActor_GetSideSign(arg0) * 16384), 0);
    if (arg0 == sSide0BattleActor) {
        Vec3f_SetComponentsDuplicate(&arg0->pokeBall.unk_024, (f32)BattleActor_GetSideSign(arg0) * D_84189D04, 20.0f, 0.0f);
    } else {
        Vec3f_SetComponentsDuplicate(&arg0->pokeBall.unk_024, (f32)BattleActor_GetSideSign(arg0) * D_84189D08, 20.0f, 0.0f);
    }
    ModelAnim_SetFrame(&arg0->pokeBall, 0);
    MtxF_SetRotationTranslationF(matrix.mf, &translation, &rotation);
    GalleryCamera_RotateVecByMatrix(&position, &matrix);
    arg0->unk_5E4.x = -position.x;
    arg0->unk_5E4.y = -position.y;
    arg0->unk_5E4.z = -position.z;
    arg0->unk_5F0.y = 50.0f;
}

/* Updates movement transform type 22 (Poké Ball throw), stepping ballistic trajectory and tumbling rotations until landing at Y = 5.0. */
void BattleAnim_UpdateAuxiliaryGravityMotion(ActivePokemon *arg0) {
    arg0->unk_5E4.y = -1.0f;
    arg0->unk_5E4.x *= sMotionTimeScaleFactor;
    arg0->unk_5E4.y *= sMotionTimeScaleFactor;
    arg0->unk_5E4.z *= sMotionTimeScaleFactor;
    arg0->unk_5F0.x += arg0->unk_5E4.x;
    arg0->unk_5F0.y += arg0->unk_5E4.y;
    arg0->unk_5F0.z += arg0->unk_5E4.z;
    arg0->unk_5F0.x *= sMotionPostVelDrag;
    arg0->unk_5F0.y *= sMotionPostVelDrag;
    arg0->unk_5F0.z *= sMotionPostVelDrag;
    arg0->unk_5F0.x *= sMotionTimeScaleFactor;
    arg0->unk_5F0.y *= sMotionTimeScaleFactor;
    arg0->unk_5F0.z *= sMotionTimeScaleFactor;
    arg0->pokeBall.unk_024.x += arg0->unk_5F0.x;
    arg0->pokeBall.unk_024.y += arg0->unk_5F0.y;
    arg0->pokeBall.unk_024.z += arg0->unk_5F0.z;
    if (arg0->pokeBall.unk_024.y <= 5.0f) {
        Vec3s_SetComponents(&arg0->pokeBall.unk_01E.x, 0, 16384, 0);
        arg0->pokeBall.unk_024.y = 5.0f;
        Vec3f_SetComponentsDuplicate(&arg0->unk_5F0, 0.0f, 0.0f, 0.0f);
        Vec3f_SetComponentsDuplicate(&arg0->unk_5E4, 0.0f, 0.0f, 0.0f);
    } else {
        arg0->pokeBall.unk_01E.x += 10922;
        arg0->pokeBall.unk_01E.z += 7281;
        arg0->pokeBall.unk_01E.y += 10922;
    }
}

/* Initializes movement transform type 15 (Stomp/Body Slam squish reaction) with angular phase 0x71C, amplitude 0.4, and baseline scale. */
void BattleAnim_InitSquishHitReaction(ActivePokemon *arg0) {
    (arg0->unk_600) = 0x71C;
    (arg0->unk_60C) = (f32) D_84189D0C;
    (arg0->unk_5F0.x) = (f32) (arg0->displayObject.unk_030.x);
    (arg0->unk_5F0.y) = (f32) (arg0->displayObject.unk_030.y);
    (arg0->unk_5F0.z) = (f32) (arg0->displayObject.unk_030.z);
}

/* mkdraft:BattleAnim_UpdateSquishHitReaction begin */

/* Updates movement transform type 15 (Stomp/Body Slam squish reaction), squashing Y and widening X/Z via decaying negative sine waves. */
void BattleAnim_UpdateSquishHitReaction(ActivePokemon *arg0) {
    s16 angle;
    f32 rate;

    rate = D_84189D10;
    arg0->unk_600 += 0xCCC;
    angle = arg0->unk_600;
    arg0->unk_60C = Math_StepToF(arg0->unk_60C, 0.0f, rate, rate);
    if (angle > 0) {
        angle = -angle;
    }
    arg0->displayObject.unk_030.x = 1.0f - (arg0->unk_60C * D_80087E50[((u16)angle) >> 4]);
    arg0->displayObject.unk_030.y = (arg0->unk_60C * D_80087E50[((u16)angle) >> 4]) + 1.0f;
    arg0->displayObject.unk_030.z = 1.0f - (arg0->unk_60C * D_80087E50[((u16)angle) >> 4]);
}
/* mkdraft:BattleAnim_UpdateSquishHitReaction end */

/* Empty init stub for movement transform type 12 (Withdraw shrink). */
void func_84123914(ActivePokemon *arg0) {}

/* Updates movement transform type 12 (Withdraw shrink for non-shell species), shrinking XYZ scale toward 0 by 0.05 per frame and clamping to 0.001 at <= 0.1. */
void BattleAnim_UpdateWithdrawShrink(ActivePokemon *arg0) {
    extern f32 D_84189D14, D_84189D18, D_84189D1C, D_84189D28;
    extern f64 D_84189D20;
    f32 step;
    f32 result;
    step = D_84189D14;
    result = Math_StepToF(arg0->displayObject.unk_030.x, 0.0f, step, step);
    step = D_84189D18;
    arg0->displayObject.unk_030.x = result;
    result = Math_StepToF(arg0->displayObject.unk_030.y, 0.0f, step, step);
    step = D_84189D1C;
    arg0->displayObject.unk_030.y = result;
    result = Math_StepToF(arg0->displayObject.unk_030.z, 0.0f, step, step);
    arg0->displayObject.unk_030.z = result;
    if (arg0->displayObject.unk_030.y <= D_84189D20) {
        Vec3f_SetComponentsDuplicate(&arg0->displayObject.unk_030, D_84189D28, D_84189D28, D_84189D28);
    }
}

/* Empty init stub for movement transform type 16 (Lasso hit squeeze). */
void func_841239E0(ActivePokemon *arg0) {}

/* Updates movement transform type 16 (Lasso hit squeeze), compressing X/Z and stretching Y proportionally to the ribbon fade ratio from Strip400_GetTailFadeRatio. */
void BattleAnim_UpdateLassoHitSqueeze(ActivePokemon *arg0)
{
  f32 sp1C;
  sp1C = (1.0f - Strip400_GetTailFadeRatio()) * D_84189D2C;
  BattleAnim_ApproachF(&arg0->displayObject.unk_030.x, 1.0f - sp1C, 0.5f);
  BattleAnim_ApproachF(&arg0->displayObject.unk_030.y, 1.0f + sp1C, 0.5f);
  BattleAnim_ApproachF(&arg0->displayObject.unk_030.z, 1.f - sp1C, 0.5f);
}

/* Initializes movement transform type 18 (Rollout hit reaction) by resetting sway/tilt counters and starting sway physics at speed 0.9. */
void BattleAnim_InitRolloutHitReaction(ActivePokemon *arg0) {
    Vec3f_SetComponentsDuplicate(&arg0->unk_5E4, 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate(&arg0->unk_5F0, 0.0f, 0.0f, 0.0f);
    BattleAnim_InitSwayOffset(arg0, 0.9f, 0x4000);
    (arg0->unk_606) = 0;
    (arg0->unk_602) = 0;
    (arg0->unk_623) = 0;
}

/* mkdraft:BattleAnim_UpdateRolloutHitReaction begin */

/* Updates movement transform type 18 (Rollout hit reaction): after 19 frames flattens Z scale to 0.2, tilts rotationX to -0x4000, and floats/sways sideways. */
void BattleAnim_UpdateRolloutHitReaction(ActivePokemon *arg0) {
    f32 sp44[3];
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 radius;
    f32 sp34;
    s32 angle_step;
    s16 sp2E;
    s16 sp2C;

    radius = 12.0f;
    angle_step = DEG_TO_BINANG(10);
    arg0->unk_623 += 1;
    if (arg0->unk_623 >= 0x13) {
        BattleAnim_ApproachF(&arg0->displayObject.unk_030.z, 0.2f, 0.5f);
        BattleAnim_StepToS16(&arg0->unk_606, -0x4000, 0xAAA);
        if (arg0->unk_606 == -0x4000) {
            Vec3f_CalculateDistanceAngles(&(sMainCamController->camera)->unk_60.at, &(sMainCamController->camera)->unk_60.eye, &sp34, &sp2E, &sp2C);
            BattleActor_GetDefaultStagePosition(arg0, sp44);
            arg0->unk_602 = arg0->unk_602 + angle_step;
            temp_fv0 = D_80087E50[((u16)arg0->unk_602) >> 4] * radius;
            arg0->displayObject.unk_024.x = sp44[0] + D_80087E50[((u16)(sp2C + 0x4000)) >> 4] * temp_fv0;
            arg0->displayObject.unk_024.z = sp44[2] + D_80088E50[((u16)(sp2C + 0x4000)) >> 4] * temp_fv0;
            BattleAnim_UpdateSwayPhysics(arg0, 0x3F71EB85, 0x3CCCCCCD, 0x4000, D_84189D30);
            sp2E = (s16)(s32)(D_80087E50[((u16)arg0->unk_602) >> 4] * radius * 262.0f);
            temp_fv0_2 = arg0->unk_650 + 2.0f;
            if (arg0->displayObject.unk_024.y < temp_fv0_2) {
                arg0->displayObject.unk_024.y = temp_fv0_2;
            }
        } else {
            arg0->displayObject.unk_01E.x = arg0->unk_606;
        }
    }
}
/* mkdraft:BattleAnim_UpdateRolloutHitReaction end */

/* Initializes movement transform type 23 (full-paralysis shiver) by clearing oscillation phase, amplitude, and frame counters. */
void BattleAnim_InitParalysisShiver(ActivePokemon *arg0) {
    arg0->unk_5FE = 0;
    arg0->unk_5FC = 0;
    arg0->unk_623 = 0;
    arg0->unk_624 = 0;
    arg0->unk_60C = 0.0f;
}

/* Updates movement transform type 23 (full-paralysis shiver): shakes the actor rapidly at 0.6-unit amplitude for 31 frames then decays to rest. */
void BattleAnim_UpdateTimedOscillation(ActivePokemon *arg0) {
    f32 distance;
    Vec3f offset = sParalysisShiverOffsetInit;
    switch (arg0->unk_624) {
    case 0:
        arg0->unk_623 += 1;
        BattleAnim_ApproachF(&arg0->unk_60C, 0.6f, 0.4f);
        arg0->unk_5FE += 25486;
        distance = arg0->unk_60C * D_80087E50[(u16)arg0->unk_5FE >> 4];
        BattleAnim_Vec3fSetPolarXZ(&offset, distance, arg0->displayObject.unk_01E.y);
        BattleActor_ResetStagePosition(arg0);
        Vec3f_AddInPlace(&arg0->displayObject.unk_024, &offset);
        if (arg0->unk_623 >= 31) arg0->unk_624 = 1;
        break;
    case 1:
        BattleAnim_ApproachF(&arg0->unk_60C, 0.0f, 0.1f);
        arg0->unk_5FE += 16384;
        distance = arg0->unk_60C * D_80087E50[(u16)arg0->unk_5FE >> 4];
        BattleAnim_Vec3fSetPolarXZ(&offset, distance, arg0->displayObject.unk_01E.y);
        BattleActor_ResetStagePosition(arg0);
        Vec3f_AddInPlace(&arg0->displayObject.unk_024, &offset);
        if (arg0->unk_60C <= 0.5f) BattleActor_ResetStagePosition(arg0);
        break;
    }

}

/* Initializes movement transform type 24 (Destiny Bond stretch) with target scale (0.3x, 2.0y, 0.3z) and resets delay/speed counters. */
void BattleAnim_InitDestinyBondStretch(ActivePokemon *arg0) {
    f32 v = arg0->displayObject.unk_030.y;
    f32 s = D_84189D34;
    arg0->unk_5E4.y = v + v;
    arg0->unk_5E4.z = arg0->displayObject.unk_030.z * s;
    arg0->unk_5E4.x = arg0->displayObject.unk_030.x * s;
    arg0->unk_623 = 0;
    arg0->unk_60C = 0.0f;
}

/* Updates movement transform type 24 (Destiny Bond stretch): after a 15-frame delay accelerates scaling X/Z to 0.3x and Y to 2.0x. */
void BattleAnim_UpdateDestinyBondStretch(ActivePokemon *arg0) {
    arg0->unk_623 = arg0->unk_623 + 1;
    if (arg0->unk_623 >= 0xF) {
        f32 limit = D_84189D38;
        f32 step = D_84189D3C;
        f32 current = arg0->unk_60C;
        arg0->unk_60C = Math_StepToF(current, step, limit, limit);
        arg0->displayObject.unk_030.y = Math_StepToF(
            arg0->displayObject.unk_030.y, arg0->unk_5E4.y,
            arg0->unk_60C, arg0->unk_60C);
        arg0->displayObject.unk_030.z = Math_StepToF(
            arg0->displayObject.unk_030.z, arg0->unk_5E4.z,
            arg0->unk_60C, arg0->unk_60C);
        arg0->displayObject.unk_030.x = Math_StepToF(
            arg0->displayObject.unk_030.x, arg0->unk_5E4.x,
            arg0->unk_60C, arg0->unk_60C);
    }
}

/* Dispatches initialization for per-move actor model movement transforms (types 3 through 26, excluding 17). */
void BattleAnim_InitMovementByType(ActivePokemon *arg0, s32 arg1) {
    switch (arg1) {
        case 3:
            BattleAnim_InitFlyAscentMotion(arg0);
            break;
        case 4:
            BattleAnim_InitSubmissionSpin(arg0);
            break;
        case 5:
            BattleAnim_InitDigSpinMotion(arg0);
            break;
        case 6:
            BattleAnim_InitAgilityOscillation(arg0);
            break;
        case 7:
            BattleAnim_InitDoubleTeamClones(arg0);
            break;
        case 8:
            BattleAnim_InitSeismicTossFlip(arg0);
            break;
        case 9:
            func_84122990(arg0);
            break;
        case 10:
            BattleAnim_InitSurfTerrainRide(arg0);
            break;
        case 13:
            BattleAnim_InitMeditateStretch(arg0);
            break;
        case 14:
            BattleAnim_InitWaterfallClimb(arg0);
            break;
        case 15:
            BattleAnim_InitSquishHitReaction(arg0);
            break;
        case 12:
            func_84123914(arg0);
            break;
        case 16:
            func_841239E0(arg0);
            break;
        case 18:
            BattleAnim_InitRolloutHitReaction(arg0);
            break;
        case 19:
            BattleAnim_InitRapidSpinMotion(arg0);
            break;
        case 20:
            BattleAnim_InitFaceAwayTurn(arg0);
            break;
        case 11:
            BattleAnim_InitSignedRotatedMotion(arg0);
            break;
        case 21:
            BattleAnim_InitRotatedMotion(arg0);
            break;
        case 22:
            BattleAnim_InitAuxiliaryGravityMotion(arg0);
            break;
        case 23:
            BattleAnim_InitParalysisShiver(arg0);
            break;
        case 24:
            BattleAnim_InitDestinyBondStretch(arg0);
            break;
        case 25:
            BattleAnim_InitFaintAttackClones(arg0);
            break;
        case 26:
            BattleAnim_InitBellyDrumBounce(arg0);
            break;
    }
}

/* Dispatches per-frame updates for per-move actor model movement transforms (types 3 through 26, excluding 17). */
void BattleAnim_UpdateMovementByType(ActivePokemon *arg0, s32 arg1) {
    switch (arg1) {
        case 3:
            BattleAnim_UpdateFlyAscentMotion(arg0);
            break;
        case 4:
            BattleAnim_UpdateStagedTurn(arg0);
            break;
        case 5:
            BattleAnim_UpdateDigSpinMotion(arg0);
            break;
        case 6:
            BattleAnim_UpdateWideOscillation(arg0);
            break;
        case 7:
            BattleAnim_UpdateDoubleTeamClones(arg0);
            break;
        case 8:
            BattleAnim_UpdateSeismicTossFlip(arg0);
            break;
        case 9:
            BattleAnim_UpdateMinimizeShrink(arg0);
            break;
        case 10:
            BattleAnim_UpdateTerrainPose(arg0);
            break;
        case 13:
            BattleAnim_UpdateMeditateStretch(arg0);
            break;
        case 14:
            BattleAnim_UpdateWaterfallClimb(arg0);
            break;
        case 15:
            BattleAnim_UpdateSquishHitReaction(arg0);
            break;
        case 12:
            BattleAnim_UpdateWithdrawShrink(arg0);
            break;
        case 16:
            BattleAnim_UpdateLassoHitSqueeze(arg0);
            break;
        case 18:
            BattleAnim_UpdateRolloutHitReaction(arg0);
            break;
        case 19:
            BattleAnim_UpdateRapidSpinMotion(arg0);
            break;
        case 20:
            BattleAnim_UpdateFaceAwayTurn(arg0);
            break;
        case 11:
            BattleAnim_UpdateSignedRotatedMotion(arg0);
            break;
        case 21:
            BattleAnim_UpdateRotatedMotion(arg0);
            break;
        case 22:
            BattleAnim_UpdateAuxiliaryGravityMotion(arg0);
            break;
        case 23:
            BattleAnim_UpdateTimedOscillation(arg0);
            break;
        case 24:
            BattleAnim_UpdateDestinyBondStretch(arg0);
            break;
        case 25:
            BattleAnim_UpdateFaintAttackClones(arg0);
            break;
        case 26:
            BattleAnim_UpdateBellyDrumBounce(arg0);
            break;
    }
}
