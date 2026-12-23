#include "global.h"
#include "controller.h"
#include "fragment79.h"
#include "24610.h"
#include "641E0.h"
#include "36300.h"
#include "25080.h"
#include "4420.h"
#include "638E0.h"
#include "3280.h"
#include "3EA20.h"
#include "3FBE0.h"
#include "41B60.h"

/* Blends FOV toward target and runs target tracking plus target-relative orbit unless actor state unk_61F is in the locked-facing set sCamLockedFacingTransforms. */
void BattleCam_UpdateSurfTracking(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {

    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_ApproachF(&arg0->unk_24.fovy, sActiveCamController->unk_88, 0.05f);
    if (BattleScene_U16ArrayContains(arg1->unk_61F,
            sCamLockedFacingTransforms, 8) == 0) {
        BattleCam_TrackActorTarget(arg0, arg1);
        BattleCam_UpdateOrbitAroundTarget(arg0, arg1);
    }
}

/* Enables left/right vertical split-screen on the primary controller (or sets split animType=3 on secondary) and applies the selected camera preset. */
void BattleCam_InitVerticalSplitPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    if (sActiveCamController == sMainCamController) {
        BattleCam_EnableVerticalSplit();
        BattleActor_ShowModel(arg1);
    } else {
        BattleActor_SetSplitAnimType(arg1);
    }
    BattleCam_ApplyPresetWithFaintHeight(arg0, arg1, sActiveCamController->unk_98);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}

/* Shows the actor on primary (or sets split animType=3 on secondary) and applies the selected camera preset without changing viewport bounds. */
void BattleCam_InitSplitSidePreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    if (sActiveCamController == sMainCamController) {
        BattleActor_ShowModel(arg1);
    } else {
        BattleActor_SetSplitAnimType(arg1);
    }
    BattleCam_ApplyPresetWithFaintHeight(arg0, arg1, sActiveCamController->unk_98);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}

/* Applies damped sinusoidal camera shake (vertical and lateral perpendicular to view rotationY) to the primary battle camera. */
void BattleAnim_UpdateCameraWave(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    f32 vertical;
    f32 distance;
    f32 offset;
    s16 angle;
    s16 elevation;
    sActiveCamController = BattleCam_GetController(arg0);
    if (sActiveCamController != sSubCamController) {
        Vec3f_CalculateDistanceAngles(&arg0->unk_60.eye, &arg0->unk_60.at, &distance, &elevation, &angle);
        sActiveCamController->unk_96 += 14560;
        BattleAnim_ApproachF(&sActiveCamController->unk_8C, 0.0f, 0.16f);
        offset = sActiveCamController->unk_8C * D_80088E50[(u16) sActiveCamController->unk_96 >> 4];
        vertical = offset / 3.0f;
        arg0->unk_60.eye.y += vertical;
        arg0->unk_60.at.y += vertical;
        arg0->unk_60.eye.x += offset * D_80087E50[(u16)(angle + 16384) >> 4];
        arg0->unk_60.at.x += offset * D_80087E50[(u16)(angle + 16384) >> 4];
    }
}

/* Updates camera look-at target, distance, and spherical rotationX/rotationY directly from player 1 controller stick and button inputs for free-camera inspection. */
void BattleAnim_UpdateCameraFromInput(S1_unk_D_86002F34_00C *arg0, u8 *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    arg0->unk_24.fovy = 45.0f;
    switch (sActiveSnapshotPtr->command) {
    case 48: case 49: case 50: case 51: case 52: case 53:
        Vec3f_SetComponentsDuplicate(&(sActiveCamController->camera)->unk_60.at.x, 0.0f, 40.0f, 0.0f);
        if (D_80087200->buttonsHeld & 0x400) sActiveCamController->unk_74 -= 8;
        if (D_80087200->buttonsHeld & 0x800) sActiveCamController->unk_74 += 8;
        sSide1BattleActor->displayObject.unk_000.unk_01 |= 1;
        break;
    default:
        if (sBattleSceneDebugState->unk_90 != 0) {
            if (D_80087200->buttonsHeld & 4) sActiveCamController->camera->unk_60.at.y -= 4;
            if (D_80087200->buttonsHeld & 8) sActiveCamController->camera->unk_60.at.y += 4;
            if (D_80087200->buttonsHeld & 1) sActiveCamController->camera->unk_60.at.x -= 4;
            if (D_80087200->buttonsHeld & 2) sActiveCamController->camera->unk_60.at.x += 4;
            if (D_80087200->buttonsHeld & 0x400) sActiveCamController->unk_74 -= 8;
            if (D_80087200->buttonsHeld & 0x800) sActiveCamController->unk_74 += 8;
            break;
        }
    }
    if (D_80087200->stickXNorm != 0.0f) {
        sActiveCamController->unk_92 += (s16)(D_80087200->stickXNorm * 8.0f);
    }
    if (D_80087200->stickYNorm != 0.0f) {
        sActiveCamController->unk_90 += (s16)(D_80087200->stickYNorm * 8.0f);
    }
    Camera_ComputeEyeFromAngles(&(sActiveCamController->camera)->unk_60.at, &(sActiveCamController->camera)->unk_60.eye,
        sActiveCamController->unk_74, sActiveCamController->unk_90, sActiveCamController->unk_92);
}

/* Tracks non-flying actors, updates camera orbit around target (presets in sCamHitTargetOrbitPresets) or anchor (guarding command 0x11), and applies impact camera shake. */
void BattleCam_UpdateHitReaction(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    s32 index;

    index = BattleActor_GetSideIndex(arg1);
    if (((sActiveSnapshotPtr->sides[index].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) == 0) {
        BattleCam_TrackActorTarget(arg0, arg1);
    }
    if (BattleScene_U16ArrayContains((u16) sActiveCamController->unk_98,
            sCamHitTargetOrbitPresets, 0x10) != 0) {
        BattleCam_UpdateOrbitAroundTarget(arg0, arg1);
    } else {
        BattleCam_UpdateOrbitUnlessCommand17(arg0, arg1);
    }
    BattleAnim_UpdateCameraWave(arg0, arg1);
}

/* Passes the camera's current look-at vector (unk_60.at) to the battle effect system via BattleAnim_GetSharedAnchorPosition. */
void BattleCam_SyncTargetToEffect(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_GetSharedAnchorPosition(&arg0->unk_60.at, 0);
}

/* Sets single-actor visibility, resets the actor to its default stage position, and applies the selected camera preset. */
void BattleCam_InitResetPositionPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_PrepareSoloActorForCamera(arg0, arg1);
    BattleActor_ResetStagePosition(arg1);
    BattleCam_ApplyPresetWithFaintHeight(arg0, arg1, (sActiveCamController->unk_98));
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}

/* Locks vertical FOV to 45.0 and tracks the actor's vertical bone height into camera at.y. */
void BattleCam_UpdateHeightFollow(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    arg0->unk_24.fovy = 45.0f;
    BattleAnim_UpdateCameraHeightTarget(arg0, arg1);
}

/* Sets single-actor visibility, applies the selected camera preset, resets the actor's stage position, and ensures the actor model is visible. */
void BattleCam_InitDigBurrowPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_PrepareSoloActorForCamera(arg0, arg1);
    BattleCam_ApplyPresetWithFaintHeight(arg0, arg1, (sActiveCamController->unk_98));
    BattleActor_ResetStagePosition(arg1);
    BattleActor_ShowModel(arg1);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}

/* Sets main camera FOV to 45 degrees and updates Dig burrow tracking along the actor facing angle. */
void BattleAnim_UpdateBurrowCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    arg0->unk_24.fovy = 45.0f;
    BattleCam_DampenTargetHeight(arg0, arg1);
    BattleCam_UpdateOrbitFromSideFacing(arg0, arg1);
}

/* Sets main camera FOV to 45 degrees and updates Dig emerge camera tracking around the actor. */
void BattleAnim_UpdateDigEmergeCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    arg0->unk_24.fovy = 45.0f;
    BattleCam_UpdateOrbitAroundAnchor(arg0, arg1);
}

/* Initializes the arena camera preset selected in unk_98 and clears its own stage slot after running once. */
void BattleAnim_InitArenaPresetCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleCam_InitArenaOverviewPreset(arg0, arg1, sActiveCamController->unk_98);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}

/* Empty camera stage callback stub used to fill inactive camera stage slots. */
void func_8411123C(u8 *arg0, s32 arg1) {}

/* Clears all seven stage update callbacks on the primary battle camera controller sMainCamController to the no-op stub. */
void BattleAnim_ResetMainCameraStages(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        sMainCamController->stages[i].update = sEmptyCameraStage.update;
    }
}

/* Clears all seven stage update callbacks on the secondary battle camera controller sSubCamController to the no-op stub. */
void BattleAnim_ResetSubCameraStages(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        sSubCamController->stages[i].update = sEmptyCameraStage.update;
    }
}

/* Installs camera stage callback row arg1 from sCameraStageSetTable onto the primary camera controller sMainCamController with context arg0. */
void BattleAnim_SetMainCameraStageSet(ActivePokemon *arg0, s32 arg1) {
    void (**temp_v0)(S1_unk_D_86002F34_00C *, s32);

    temp_v0 = sCameraStageSetTable[arg1];
    sMainCamController->stages[0].update = temp_v0[0];
    sMainCamController->stages[1].update = temp_v0[1];
    sMainCamController->stages[2].update = temp_v0[2];
    sMainCamController->stages[3].update = temp_v0[3];
    sMainCamController->stages[4].update = temp_v0[4];
    sMainCamController->stages[5].update = temp_v0[5];
    sMainCamController->stages[6].update = temp_v0[6];
    sMainCamController->stages[0].context = (s32) arg0;
    sMainCamController->stages[1].context = (s32) arg0;
    sMainCamController->stages[2].context = (s32) arg0;
    sMainCamController->stages[3].context = (s32) arg0;
    sMainCamController->stages[4].context = (s32) arg0;
    sMainCamController->stages[5].context = (s32) arg0;
    sMainCamController->stages[6].context = (s32) arg0;
}

/* Installs camera stage callback row arg1 from sCameraStageSetTable onto the secondary camera controller sSubCamController with context arg0. */
void BattleAnim_SetSubCameraStageSet(ActivePokemon *arg0, s32 arg1) {
    void (**temp_v0)(S1_unk_D_86002F34_00C *, s32);

    temp_v0 = sCameraStageSetTable[arg1];
    sSubCamController->stages[0].update = temp_v0[0];
    sSubCamController->stages[1].update = temp_v0[1];
    sSubCamController->stages[2].update = temp_v0[2];
    sSubCamController->stages[3].update = temp_v0[3];
    sSubCamController->stages[4].update = temp_v0[4];
    sSubCamController->stages[5].update = temp_v0[5];
    sSubCamController->stages[6].update = temp_v0[6];
    sSubCamController->stages[0].context = (s32) arg0;
    sSubCamController->stages[1].context = (s32) arg0;
    sSubCamController->stages[2].context = (s32) arg0;
    sSubCamController->stages[3].context = (s32) arg0;
    sSubCamController->stages[4].context = (s32) arg0;
    sSubCamController->stages[5].context = (s32) arg0;
    sSubCamController->stages[6].context = arg0;
}

extern s32 Audio_FadeOutPlayer1Slow(void);
extern void BattleAnim_StopAllEffects(s32);
extern void Audio_PlayVoiceCue(s32, s16, s16, s32, s32);
extern Vec3f sAudioArenaOrigin;
extern Vec3f sAudioReferencePoint;
/* Computes 3D sound angles and distances from the active camera to both Pokemon and the arena origin for spatial audio. */
void BattleAnim_UpdateAudioProjections(S1_unk_D_86002F34_00C *arg0, u8 *arg1) {
    Vec3f origin = sAudioArenaOrigin;
    Vec3f reference = sAudioReferencePoint;
    f32 distance;
    s16 angle;
    s16 pitch;
    f32 reference_distance;
    s16 reference_angle;
    s16 reference_pitch;
    Vec3f_CalculateDistanceAngles(&sSide0BattleActor->displayObject.unk_024, &arg0->unk_60.eye, &distance, &angle, &pitch);
    Audio_SetSoundPosition(0, (f32)pitch, (s32)distance);
    if (sActiveSnapshotPtr->command == 34 || sActiveSnapshotPtr->command == 101) {
        if (sSubBattleCameraFlags & 16) {
            Vec3f_CalculateDistanceAngles(&sSide1BattleActor->displayObject.unk_024, arg1 + 168, &distance, &angle, &pitch);
        } else {
            Vec3f_CalculateDistanceAngles(&sSide1BattleActor->displayObject.unk_024, &arg0->unk_60.eye, &distance, &angle, &pitch);
        }
    } else {
        Vec3f_CalculateDistanceAngles(&sSide1BattleActor->displayObject.unk_024, &arg0->unk_60.eye, &distance, &angle, &pitch);
    }
    Audio_SetSoundPosition(1, (f32)pitch, (s32)distance);
    if (sSubBattleCameraFlags & 16) {
        Vec3f_CalculateDistanceAngles(arg1 + 180, (arg1 + 168), &distance, &angle, &pitch);
        Vec3f_CalculateDistanceAngles(&origin, &reference, &reference_distance, &reference_angle, &reference_pitch);
        pitch = reference_pitch - pitch;
        Vec3f_CalculateDistanceAngles((arg1 + 168), &reference, &distance, &reference_angle, &reference_pitch);
        Audio_SetSoundPosition(2, (f32)pitch, (s32)distance);
    } else {
        Vec3f_CalculateDistanceAngles(&arg0->unk_60.at, &arg0->unk_60.eye, &distance, &angle, &pitch);
        Vec3f_CalculateDistanceAngles(&origin, &reference, &reference_distance, &reference_angle, &reference_pitch);
        pitch = reference_pitch - pitch;
        Vec3f_CalculateDistanceAngles(&arg0->unk_60.eye, &reference, &distance, &reference_angle, &reference_pitch);
        Audio_SetSoundPosition(2, (f32)pitch, (s32)distance);
    }
}

/* Executes all seven active stage callbacks for both battle camera controllers and updates 3D audio projections. */
void BattleAnim_RunCameraStageCallbacks(S1_unk_D_86002F34_00C *arg0, u8 *arg1) {
    for (sActiveCamStageIndex = 0; sActiveCamStageIndex < 7; sActiveCamStageIndex++) {
        sMainCamController->stages[sActiveCamStageIndex].update(arg0, sMainCamController->stages[sActiveCamStageIndex].context);
    }
    for (sActiveCamStageIndex = 0; sActiveCamStageIndex < 7; sActiveCamStageIndex++) {
        sSubCamController->stages[sActiveCamStageIndex].update(arg1, sSubCamController->stages[sActiveCamStageIndex].context);
    }
    BattleAnim_UpdateAudioProjections(arg0, arg1);
}

/* Dispatches battle camera lifecycle operations: allocate controllers (0), run per-frame stages (1/2), or reset lens defaults (3). */
s32 BattleAnim_DispatchCameraLifecycle(s32 arg0, S1_unk_D_86002F34_00C *arg1, u8 *arg2) {

    switch (arg0) {
    case 0:
        BattleCam_AllocControllers(arg1, arg2);
        break;
    case 1:
    case 2:
        BattleAnim_RunCameraStageCallbacks(arg1, arg2);
        break;
    case 3:
        BattleCam_ResetCameraPlanes(arg1, arg2);
        break;
    }
    return 0;
}

extern void _bzero(BattleMonRuntime *, s32);
