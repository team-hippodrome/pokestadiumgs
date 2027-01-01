#include "global.h"
#include "fragment79.h"
#include "38A00.h"
#include "dp_intro.h"
#include "3280.h"
#include "pokemon.h"

/* Stores viewport rectangle coordinates (x, y, width, height) into a BattleCameraController. */
void BattleCam_SetViewportRect(BattleCameraController *arg0, s16 a1, s16 a2, s16 a3, s16 a4) {
    arg0->unk_9A = a1;
    arg0->unk_9C = a2;
    arg0->unk_9E = a3;
    arg0->unk_A0 = a4;
}
/* Applies viewport dimensions, perspective projection (near 20, far 6400), and eye/at vectors to a battle CameraNode. */
void BattleCam_ApplyViewportAndView(S1_unk_D_86002F34_00C *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    GeoCamera_SetViewport(arg0, arg1, arg2, arg3, arg4);
    GeoCamera_SetPerspective(arg0, arg0->unk_24.fovy, 20.0f, 6400.0f);
    GeoCamera_SetEyeAtUp(arg0, arg0->unk_60.eye.x, arg0->unk_60.eye.y, arg0->unk_60.eye.z,
                  arg0->unk_60.at.x, arg0->unk_60.at.y,
                  arg0->unk_60.at.z, 0);
}

/* Splits the 320x240 display into top (0,0,320,120) and bottom (0,120,320,120) viewports and enables the secondary camera. */
void BattleCam_EnableHorizontalSplit(void) {

    BattleCam_SetViewportRect(sMainCamController, 0, 0, 0x140, 0x78);
    BattleCam_ApplyViewportAndView(&sMainBattleCamera, sMainCamController->unk_9A, sMainCamController->unk_9C,
                  sMainCamController->unk_9E, (s32)sMainCamController->unk_A0);
    BattleCam_SetViewportRect(sSubCamController, 0, 0x78, 0x140, 0x78);
    BattleCam_ApplyViewportAndView(&sSubBattleCamera, sSubCamController->unk_9A, sSubCamController->unk_9C,
                  sSubCamController->unk_9E, (s32)sSubCamController->unk_A0);
    sSubBattleCamera.unk_00.unk_01 = (u8)(sSubBattleCamera.unk_00.unk_01 | 0x10);
}
/* Splits the 320x240 display into left (0,0,160,240) and right (160,0,160,240) viewports and enables the secondary camera. */
void BattleCam_EnableVerticalSplit(void) {
    BattleCam_SetViewportRect(sMainCamController, 0, 0, 0xA0, 0xF0);
    BattleCam_ApplyViewportAndView(&sMainBattleCamera, sMainCamController->unk_9A, sMainCamController->unk_9C,
                  sMainCamController->unk_9E, (s32)sMainCamController->unk_A0);
    BattleCam_SetViewportRect(sSubCamController, 0xA0, 0, 0xA0, 0xF0);
    BattleCam_ApplyViewportAndView(&sSubBattleCamera, sSubCamController->unk_9A, sSubCamController->unk_9C,
                  sSubCamController->unk_9E, (s32)sSubCamController->unk_A0);
    sSubBattleCamera.unk_00.unk_01 = (u8)(sSubBattleCamera.unk_00.unk_01 | 0x10);
}
/* Reapplies the current viewport rectangles of both camera controllers and keeps the secondary camera active during split-screen wipes. */
void BattleCam_RefreshSplitViewports(void) {
    BattleCam_ApplyViewportAndView(&sMainBattleCamera, sMainCamController->unk_9A, sMainCamController->unk_9C,
                  sMainCamController->unk_9E, (s32)sMainCamController->unk_A0);
    BattleCam_ApplyViewportAndView(&sSubBattleCamera, sSubCamController->unk_9A, sSubCamController->unk_9C,
                  sSubCamController->unk_9E, (s32)sSubCamController->unk_A0);
    sSubBattleCamera.unk_00.unk_01 = (u8)(sSubBattleCamera.unk_00.unk_01 | 0x10);
}
/* Restores the primary camera to fullscreen (320x240), disables the secondary camera, clears secondary stages, and resets both actors' animType. */
void BattleCam_RestoreFullscreenViewport(void) {
    if (sSubBattleCamera.unk_00.unk_01 & 0x10) {
        sMainCamController->unk_9A = 0;
        sMainCamController->unk_9C = 0;
        sMainCamController->unk_9E = 0x140;
        sMainCamController->unk_A0 = 0xF0;
        BattleCam_ApplyViewportAndView(&sMainBattleCamera, sMainCamController->unk_9A, sMainCamController->unk_9C,
                      sMainCamController->unk_9E, (s32)sMainCamController->unk_A0);
        sSubBattleCamera.unk_00.unk_01 &= 0xFFEF;
        sMainBattleCamera.unk_00.unk_01 |= 0x10;
    }
    BattleAnim_ResetSubCameraStages();
    BattleActor_ClearAnimType(sSide0BattleActor);
    BattleActor_ClearAnimType(sSide1BattleActor);
}
/* Switches rendering exclusively to the secondary camera viewport, disabling the primary camera and clearing primary camera stages. */
void BattleCam_ActivateSecondaryCamera(void) {
    BattleCam_ApplyViewportAndView(&sSubBattleCamera, sSubCamController->unk_9A, sSubCamController->unk_9C,
                  sSubCamController->unk_9E, (s32)(sSubCamController->unk_A0));
    sMainBattleCamera.unk_00.unk_01 = (u8)(sMainBattleCamera.unk_00.unk_01 & 0xFFEF);
    BattleAnim_ResetMainCameraStages();
}
/* Switches rendering exclusively to the primary camera viewport, disabling the secondary camera and clearing secondary camera stages. */
void BattleCam_ActivatePrimaryCamera(void) {
    BattleCam_ApplyViewportAndView(&sMainBattleCamera, sMainCamController->unk_9A, sMainCamController->unk_9C,
                  sMainCamController->unk_9E, (s32)(sMainCamController->unk_A0));
    sSubBattleCamera.unk_00.unk_01 = (u8)(sSubBattleCamera.unk_00.unk_01 & 0xFFEF);
    BattleAnim_ResetSubCameraStages();
}

/* Allocates the two 0xA4-byte BattleCameraController structs (sMainCamController and sSubCamController) and binds their camera nodes. */
void BattleCam_AllocControllers(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1) {
    sMainCamController = main_pool_alloc(0xA4, 0);
    sMainCamController->camera = arg0;
    sSubCamController = main_pool_alloc(0xA4, 0);
    sSubCamController->camera = arg1;
}

/* Initializes near (20.0), far (6400.0), and vertical FOV (45.0) on both battle cameras and clears all stage callbacks. */
void BattleCam_ResetCameraPlanes(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1) {
    arg0->unk_24.near = 20.0f;
    arg0->unk_24.far = 6400.0f;
    arg0->unk_24.fovy = 45.0f;
    arg1->unk_24.near = 20.0f;
    arg1->unk_24.far = 6400.0f;
    arg1->unk_24.fovy = 45.0f;
    BattleAnim_ResetMainCameraStages();
    BattleAnim_ResetSubCameraStages();
}
/* Returns the BattleCameraController owning the given CameraNode (sMainCamController for primary, sSubCamController for secondary). */
BattleCameraController *BattleCam_GetController(S1_unk_D_86002F34_00C *arg0) {
    if (arg0 == sMainCamController->camera)
        return sMainCamController;
    return sSubCamController;
}

/* Copies an actor's camera metrics (damping, deadzone radius, vertical offset, base distance, and base anchor unk_634) into the controller and camera target. */
void BattleCam_LoadActorBaseMetrics(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2) {
    sActiveCamController = BattleCam_GetController(arg0);
    sActiveCamController->unk_84 = arg1->unk_644;
    sActiveCamController->unk_80 = arg1->unk_640;
    sActiveCamController->unk_7C = arg1->unk_654;
    sActiveCamController->unk_74 = arg1->unk_64C;
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_5C.x, arg1->unk_634.x,
                                 arg1->unk_634.y, arg1->unk_634.z);
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_50.x, arg1->unk_634.x,
                                 arg1->unk_634.y, arg1->unk_634.z);
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, sActiveCamController->unk_5C.x,
                                 sActiveCamController->unk_5C.y, sActiveCamController->unk_5C.z);
}
/* mkdraft:BattleCam_ApplyRawOffsetPreset begin */

/* mkdraft:BattleCam_InitSideOriginPreset begin */
void BattleCam_ApplyRawOffsetPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2) {
    s16 var_s2;
    s16 var_t6 = 1;
    BattleCameraPreset *temp_v1;

    sActiveCamController = BattleCam_GetController(arg0);
    if (BattleScene_U16ArrayContains(arg1->unk_61F, sCamLockedFacingTransforms, 8) != 0) {
        var_s2 = (s16)BattleActor_GetDefaultFacingAngle(arg1);
    } else {
        var_s2 = arg1->displayObject.unk_01E.y;
    }
    if (var_s2 < 0) {
        var_t6 = -1;
    }
    BattleCam_LoadActorBaseMetrics(arg0, arg1, var_s2);
    temp_v1 = &sBattleCameraPresets[arg2];
    sActiveCamController->unk_90 = temp_v1->rotationX;
    sActiveCamController->unk_92 = (temp_v1->rotationY * var_t6) + var_s2;
    sActiveCamController->unk_74 *= temp_v1->distance;
    sActiveCamController->unk_88 = temp_v1->verticalFieldOfView;
    arg0->unk_24.fovy = 45.0f;
    sActiveCamController->unk_88 = 45.0f;
    Camera_ComputeEyeFromAngles(&sActiveCamController->unk_50, &arg0->unk_60.eye, sActiveCamController->unk_74,
                  sActiveCamController->unk_90, (s32)sActiveCamController->unk_92);
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_68, arg0->unk_60.eye.x,
                                 arg0->unk_60.eye.y,
                                 arg0->unk_60.eye.z);
}
/* mkdraft:BattleCam_ApplyRawOffsetPreset end */

/* Sets the primary camera shake amplitude (sMainCamController->unk_8C) and resets the oscillation phase (unk_96) to 0. */
void BattleCam_SetShakeAmplitude(f32 arg0) {
    sMainCamController->unk_8C = arg0;
    sMainCamController->unk_96 = 0;
}
/* Updates the primary controller's anchor and smoothed target positions directly from an actor's bone anchor plus vertical offset unk_7C. */
void BattleCam_SetAnchorFromActorBone(ActivePokemon *arg0) {
    Vec3f values;

    BattleActor_GetCameraBoneAnchor(arg0, &values);
    Vec3f_SetComponentsDuplicate(&sMainCamController->unk_5C.x, values.x,
                                 values.y + sMainCamController->unk_7C, values.z);
    Vec3f_SetComponentsDuplicate(&sMainCamController->unk_50.x, values.x,
                                 values.y + sMainCamController->unk_7C, values.z);
}
/* Smoothly interpolates the camera eye toward an orbit point at 1.3x preset distance while ramping blend speed toward 0.15 and clamping eye.y >= 10.0. */
void BattleCam_ApproachWideOrbitEye(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, BattleCameraController *arg2, Vec3f *arg3) {
    Vec3f target;
    Vec3f pos;
    f32 distance;
    s16 angle1;
    s16 angle0;

    BattleAnim_ApproachF(&arg2->unk_44, 0.15f, 0.03f);
    Camera_ComputeEyeFromAngles(arg3, &target, arg2->unk_40 * 1.3f, arg2->unk_3C,
                  arg2->unk_3E);
    Vec3f_SetComponentsDuplicate(&pos, arg0->unk_60.eye.x,
                                 arg0->unk_60.eye.y,
                                 arg0->unk_60.eye.z);
    Vec3f_CalculateDistanceAngles(&pos, &target, &distance, &angle0, &angle1);
    Camera_ComputeEyeFromAngles(&pos, &arg0->unk_60.eye, arg2->unk_44 * distance, angle0, angle1);
    if (arg0->unk_60.eye.y <= 10.0f) {
        arg0->unk_60.eye.y = 10.0f;
    }
}
/* Snaps or smoothly blends the camera eye toward the controller's orbit point around arg3 and clamps eye.y >= 10.0. */
void BattleCam_ApproachPresetOrbitEye(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, BattleCameraController *arg2, Vec3f *arg3) {
    extern u16 sCamSnapOrbitPresets[];
    Vec3f target;
    Vec3f pos;
    f32 distance;
    s16 angle1;
    s16 angle0;
    f32 padding[2];
    f32 scaled;
    if (BattleScene_U16ArrayContains((u16) arg2->unk_98, sCamSnapOrbitPresets, 12) != 0) {
        Camera_ComputeEyeFromAngles(arg3, &target, arg2->unk_40,
                                    arg2->unk_3C, arg2->unk_3E);
        Vec3f_SetComponentsDuplicate(&pos, arg0->unk_60.eye.x,
                                     arg0->unk_60.eye.y,
                                     arg0->unk_60.eye.z);
        Vec3f_CalculateDistanceAngles(&pos, &target, &distance, &angle0, &angle1);
        Camera_ComputeEyeFromAngles(&pos, &arg0->unk_60.eye, distance, angle0, angle1);
        if (arg0->unk_60.eye.y <= 10.0f) {
            arg0->unk_60.eye.y = 10.0f;
        }
    } else {
        BattleAnim_ApproachF(&arg2->unk_44, arg2->unk_4C, arg2->unk_48);
        Camera_ComputeEyeFromAngles(arg3, &target, arg2->unk_40,
                                    arg2->unk_3C, arg2->unk_3E);
        Vec3f_SetComponentsDuplicate(&pos, arg0->unk_60.eye.x,
                                     arg0->unk_60.eye.y,
                                     arg0->unk_60.eye.z);
        Vec3f_CalculateDistanceAngles(&pos, &target, &distance, &angle0, &angle1);
        Camera_ComputeEyeFromAngles(&pos, &arg0->unk_60.eye, arg2->unk_44 * distance, angle0,
                                    angle1);
        if (arg0->unk_60.eye.y <= 10.0f) {
            arg0->unk_60.eye.y = 10.0f;
        }
    }
}

/* Loads orbit rotationX, facing-mirrored rotationY, actor-scaled distance, and blend rate parameters from sBattleCameraPresets[unk_98] into the controller. */
void BattleCam_LoadOrbitPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, BattleCameraController *arg2, s16 arg3) {
    s32 var_v0;
    BattleCameraPreset *temp_v1;

    var_v0 = 1;
    if (arg3 < 0) {
        var_v0 = -1;
    }
    temp_v1 = &sBattleCameraPresets[arg2->unk_98];
    arg2->unk_3C = temp_v1->orbitRotationX;
    arg2->unk_3E = (temp_v1->orbitRotationY * var_v0) + arg3;
    arg2->unk_40 = temp_v1->orbitDistance * arg1->unk_64C;
    arg2->unk_4C = temp_v1->unk_14;
    arg2->unk_48 = temp_v1->unk_18;
}

/* Rotates a Vec3f's X and Z components around the Y axis by a binary angle using the global sine (D_80087E50) and cosine (D_80088E50) lookup tables. */
void BattleCam_RotateVec3fXZ(Vec3f *arg0, Vec3f *arg1, s16 arg2) {
    s32 index;

    index = (u16)arg2 >> 4;
    arg0->x = arg1->x * D_80088E50[index] + arg1->z * D_80087E50[index];
    arg0->z = -arg1->x * D_80087E50[index] + arg1->z * D_80088E50[index];
}
/* mkdraft:BattleCam_ComputeActorTargetPoint begin */

// Sets the model target point at sActiveCamController + 0x5C and + 0x50 from position, which
// BattleCam_RotateVec3fXZ fills from arg1 + 0x634 and the yaw tables at D_80087E50/D_80088E50.
// Height is arg1 + 0x638 plus a 200 unit base with species offsets from arg1 + 0x1A.
// The result is copied to the eye at arg0 + 0xB4. While the arg1 + 0x7EA flag is set,
// BattleActor_GetOffsetBoneAnchor supplies an alternate position whose distance is compared against the
// radius at sActiveCamController + 0x80 before the eye is refreshed.

/* Computes an actor's camera target point from its world position, rotated anchor offset, Fly/Dig/faint height overrides, and live bone deadzone check. */
void BattleCam_ComputeActorTargetPoint(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2, s32 arg3, s32 arg4) {
    Vec3f position;
    s16 species;
    f32 height;
    f32 offset;
    f32 distance;
    s16 angle1;
    s16 angle2;

    sActiveCamController = BattleCam_GetController(arg0);
    sActiveCamController->unk_84 = arg1->unk_644;
    sActiveCamController->unk_80 = arg1->unk_640;
    sActiveCamController->unk_7C = arg1->unk_654;
    sActiveCamController->unk_74 = arg1->unk_64C;
    if (BattleScene_U16ArrayContains((u16)arg3, sCamForwardLeadPresets, 24) != 0) {
        if (arg1->displayObject.modelId == 95) {
            sActiveCamController->unk_78 = BattleActor_GetCameraBaseDistance(arg1) * 0.2f;
        } else {
            sActiveCamController->unk_78 = BattleActor_GetCameraBaseDistance(arg1) * 0.6f;
        }
    } else {
        sActiveCamController->unk_78 = 0.0f;
    }
    BattleCam_RotateVec3fXZ(&position, &arg1->unk_634.x, arg2);
    position.x += arg1->displayObject.unk_024.x;
    position.z += arg1->displayObject.unk_024.z;
    position.x += sActiveCamController->unk_78 * D_80087E50[(u16)arg2 >> 4];
    position.z += sActiveCamController->unk_78 * D_80088E50[(u16)arg2 >> 4];
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_5C.x, position.x, arg1->unk_634.y,
                                 position.z);
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_50.x, position.x, arg1->unk_634.y,
                                 position.z);
    if (((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg1)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0) ||
        ((arg1->unk_7F4 & 8) != 0)) {
        offset = 200.0f + arg1->unk_634.y;
        height = offset;
        species = arg1->displayObject.modelId;
        if (species == HOOTHOOT) {
            height = offset + 30.0f;
        }
        if (species == DODUO) {
            height = offset + 50.0f;
        }
        if (species == DODRIO) {
            height = offset + 50.0f;
        }
        Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_5C.x, position.x, height, position.z);
        Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_50.x, position.x, height, position.z);
    }
    if ((sActiveSnapshotPtr->command == 8) || (sActiveSnapshotPtr->command == 4)) {
        if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg1)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
            sActiveCamController->unk_5C.y = 30.0f;
            sActiveCamController->unk_50.y = 30.0f;
        }
    } else {
        if (((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg1)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) ||
            ((arg1->unk_7F4 & 0x10) != 0)) {
            sActiveCamController->unk_5C.y = 30.0f;
            sActiveCamController->unk_50.y = 30.0f;
        }
    }
    if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg1)].hp == 0) {
        if (arg4 == 1) {
            sActiveCamController->unk_5C.y = 50.0f;
            sActiveCamController->unk_50.y = 50.0f;
        }
    }
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, sActiveCamController->unk_5C.x,
                                 sActiveCamController->unk_5C.y, sActiveCamController->unk_5C.z);
    if (arg1->unk_7EA != 0) {
        if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg1)].status != 0x20) {
            BattleActor_GetOffsetBoneAnchor(arg1, &position, sActiveCamController);
            Vec3f_CalculateDistanceAngles(&position, &sActiveCamController->unk_50, &distance, &angle1, &angle2);
            if (sActiveCamController->unk_80 < distance) {
                Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_5C.x, position.x, position.y, position.z);
                Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, sActiveCamController->unk_5C.x,
                                             sActiveCamController->unk_5C.y,
                                             sActiveCamController->unk_5C.z);
            }
        }
    }
}
/* mkdraft:BattleCam_ComputeActorTargetPoint end */

extern s16 sSendOutCamTrackBuffer[];

/* Advances six per-channel frame counters and samples the DMA-loaded Poké Ball send-out camera track (sSendOutCamTrackBuffer) for camera eye and target coordinates. */
void BattleCam_StepSendOutTrack(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    f32 scale;
    s16 side;
    sActiveCamController = BattleCam_GetController(arg0);
    side = BattleActor_GetSideSign(arg1);
    if (sSendOutCamTrackId == 5)
        scale = 0.085f;
    else
        scale = 0.1f;
    sActiveCamController->unk_68 += 1.0f;
    if (sActiveCamController->unk_68 >= sSendOutCamTrackDescs[sSendOutCamTrackId][0]) {
        sActiveCamController->unk_68 = sSendOutCamTrackDescs[sSendOutCamTrackId][0];
    }
    arg0->unk_60.eye.z =
        ((f32)(&sSendOutCamTrackBuffer[sSendOutCamTrackDescs[sSendOutCamTrackId][6]])[(s16)sActiveCamController->unk_68] * scale) *
        (D_80088E50[(u16)(arg1->displayObject.unk_01E.y + 0x4000) >> 4] * side);
    sActiveCamController->unk_6C += 1.0f;
    if (sActiveCamController->unk_6C >= sSendOutCamTrackDescs[sSendOutCamTrackId][1]) {
        sActiveCamController->unk_6C = sSendOutCamTrackDescs[sSendOutCamTrackId][1];
    }
    arg0->unk_60.eye.y =
        (f32)(&sSendOutCamTrackBuffer[sSendOutCamTrackDescs[sSendOutCamTrackId][7]])[(s16)sActiveCamController->unk_6C] * 0.1f;
    sActiveCamController->unk_70 += 1.0f;
    if (sActiveCamController->unk_70 >= sSendOutCamTrackDescs[sSendOutCamTrackId][2]) {
        sActiveCamController->unk_70 = sSendOutCamTrackDescs[sSendOutCamTrackId][2];
    }
    arg0->unk_60.eye.x =
        ((f32)(&sSendOutCamTrackBuffer[sSendOutCamTrackDescs[sSendOutCamTrackId][8]])[(s16)sActiveCamController->unk_70] * scale) * side +
        (side * -150);
    sActiveCamController->unk_5C.x += 1.0f;
    if (sActiveCamController->unk_5C.x >= sSendOutCamTrackDescs[sSendOutCamTrackId][3]) {
        sActiveCamController->unk_5C.x = sSendOutCamTrackDescs[sSendOutCamTrackId][3];
    }
    arg0->unk_60.at.z =
        ((f32)(&sSendOutCamTrackBuffer[sSendOutCamTrackDescs[sSendOutCamTrackId][9]])[(s16)sActiveCamController->unk_5C.x] * scale) *
        (D_80088E50[(u16)(arg1->displayObject.unk_01E.y + 0x4000) >> 4] * side);
    sActiveCamController->unk_5C.y += 1.0f;
    if (sActiveCamController->unk_5C.y >= sSendOutCamTrackDescs[sSendOutCamTrackId][4]) {
        sActiveCamController->unk_5C.y = sSendOutCamTrackDescs[sSendOutCamTrackId][4];
    }
    arg0->unk_60.at.y =
        (f32)(&sSendOutCamTrackBuffer[sSendOutCamTrackDescs[sSendOutCamTrackId][10]])[(s16)sActiveCamController->unk_5C.y] * 0.1f;
    sActiveCamController->unk_5C.z += 1.0f;
    if (sActiveCamController->unk_5C.z >= sSendOutCamTrackDescs[sSendOutCamTrackId][5]) {
        sActiveCamController->unk_5C.z = sSendOutCamTrackDescs[sSendOutCamTrackId][5];
    }
    arg0->unk_60.at.x =
        ((f32)(&sSendOutCamTrackBuffer[sSendOutCamTrackDescs[sSendOutCamTrackId][11]])[(s16)sActiveCamController->unk_5C.z] * scale) * side +
        (side * -150);
}

/* Initializes camera visibility, side anchor (-150 * side, 20, 0), 45-degree FOV, and resets the six send-out track frame counters before stepping frame 0. */
void BattleCam_InitSendOutTrack(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2) {
    BattleCameraController *temp_v0;
    temp_v0 = BattleCam_GetController(arg0);
    sActiveCamController = temp_v0;
    BattleAnim_PrepareSoloActorForCamera(arg0, arg1);
    sActiveCamController->unk_50.x = BattleActor_GetSideSign(arg1) * -150.0f;
    sActiveCamController->unk_50.y = 20.0f;
    sActiveCamController->unk_50.z = 0.0f;
    sActiveCamController->unk_74 = 180.0f;
    arg0->unk_24.fovy = 45.0f;
    sActiveCamController->unk_88 = 45.0f;
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_68, -1.0f, -1.0f, -1.0f);
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_5C.x, -1.0f, -1.0f, -1.0f);
    BattleCam_StepSendOutTrack(arg0, arg1);
}
/* mkdraft:BattleCam_StepOrBlendSendOutTrack begin */

/* Steps the pre-baked send-out track when arg4 is 0, or smoothly blends rotationX toward -0xFA4 and eye/at height toward the orbit target once arg4 is nonzero. */
void BattleCam_StepOrBlendSendOutTrack(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, f32 arg2, f32 arg3, f32 arg4, s16 arg5) {
    Vec3f target;
    Vec3f pos;
    f32 zero = 0.0f;
    f32 speed = 0.15f;
    f32 accel = 0.03f;
    f32 distance;
    s16 angle1;
    s16 angle0;
    s32 target_angle = -0xFA4;
    s16 step = arg5;

    sActiveCamController = BattleCam_GetController(arg0);
    if (arg4 != zero) {
        BattleAnim_StepToS16(&sActiveCamController->unk_3C, target_angle, step);
        BattleAnim_ApproachF(&sActiveCamController->unk_44, speed, accel);
        BattleAnim_ApproachF(&arg0->unk_60.at.y, arg3, sActiveCamController->unk_44 * arg4);
        sActiveCamController->unk_50.y = arg0->unk_60.at.y;
        Camera_ComputeEyeFromAngles(&sActiveCamController->unk_50, &target, arg2, sActiveCamController->unk_3C,
                      sActiveCamController->unk_3E);
        Vec3f_SetComponentsDuplicate(&pos, arg0->unk_60.eye.x,
                                     arg0->unk_60.eye.y,
                                     arg0->unk_60.eye.z);
        Vec3f_CalculateDistanceAngles(&pos, &target, &distance, &angle0, &angle1);
        Camera_ComputeEyeFromAngles(&pos, &arg0->unk_60.eye, sActiveCamController->unk_44 * distance, angle0, angle1);
        return;
    }
    BattleCam_StepSendOutTrack(arg0, arg1);
}
/* mkdraft:BattleCam_StepOrBlendSendOutTrack end */

/* mkdraft:BattleCam_InitSideOriginPreset begin */
// BattleCam_InitSideOriginPreset battle-camera setter; sibling of BattleCam_ApplyRawOffsetPreset (same store pairs).
// The Camera_ComputeEyeFromAngles first argument must be spelled arg0 + 0xB4, not sActiveCamController + 0x10
// (a different address: sActiveCamController = BattleCam_GetController(arg0) = arg0 + 0x64, so +0x10 is
// arg0 + 0x74): the target hoists `addiu a0, s0, 0xB4` out of arg0 across the
// multu/mflo pair, which only schedules when a0 is arg0-relative.

/* Positions the camera around a side's default stage origin (-150 * side, 20, 0) at distance 50 using angles from BattleCameraPreset sBattleCameraPresets[arg2]. */
void BattleCam_InitSideOriginPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2) {
    s16 angle;
    s16 side;
    BattleCameraPreset *record;
    f32 speed;
    record = sBattleCameraPresets;
    side = 1;
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_PrepareSoloActorForCamera(arg0, arg1);
    if (BattleScene_U16ArrayContains(arg1->unk_61F, sCamLockedFacingTransforms, 8)) {
        angle = BattleActor_GetDefaultFacingAngle(arg1);
    } else {
        angle = arg1->displayObject.unk_01E.y;
    }
    if (angle < 0) {
        side = -1;
    }
    sActiveCamController->unk_44 = 0.0f;
    BattleCam_ComputeActorTargetPoint(arg0, arg1, angle, arg2, 1);
    sActiveCamController->unk_90 = record[arg2].rotationX;
    sActiveCamController->unk_92 = (record[arg2].rotationY * side) + angle;
    sActiveCamController->unk_74 *= record[arg2].distance;
    sActiveCamController->unk_88 = record[arg2].verticalFieldOfView;
    arg0->unk_24.fovy = 45.0f;
    sActiveCamController->unk_88 = 45.0f;
    speed = (f32)side * -150.0f;
    arg0->unk_60.at.x = speed;
    sActiveCamController->unk_50.x = speed;
    arg0->unk_60.at.y = 20.0f;
    sActiveCamController->unk_50.y = 20.0f;
    arg0->unk_60.at.z = 0.0f;
    sActiveCamController->unk_50.z = 0.0f;
    sActiveCamController->unk_74 = 50.0f;
    Camera_ComputeEyeFromAngles(&arg0->unk_60.at, &arg0->unk_60.eye, sActiveCamController->unk_74,
                  sActiveCamController->unk_90, (s32)sActiveCamController->unk_92);
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_68, arg0->unk_60.eye.x,
                                 arg0->unk_60.eye.y,
                                 arg0->unk_60.eye.z);
}
/* mkdraft:BattleCam_InitSideOriginPreset end */

/* Smoothly transitions the camera during switch-in by stepping orbit rotationX toward -0xE38, blending target Y toward arg3, and interpolating eye toward distance arg2. */
void BattleCam_ApproachSwitchInOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    Vec3f target;
    Vec3f pos;
    f32 distance;
    s16 angle1;
    s16 angle0;

    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_StepToS16(&sActiveCamController->unk_3C, -0xE38, (s16)arg5);
    BattleAnim_ApproachF(&arg0->unk_60.at.y, arg3, sActiveCamController->unk_44 * arg4);
    sActiveCamController->unk_50.y = arg0->unk_60.at.y;
    BattleAnim_ApproachF(&sActiveCamController->unk_44, 0.15f, 0.03f);
    Camera_ComputeEyeFromAngles(&sActiveCamController->unk_50, &target, arg2, sActiveCamController->unk_3C,
                  sActiveCamController->unk_3E);
    Vec3f_SetComponentsDuplicate(&pos, arg0->unk_60.eye.x,
                                 arg0->unk_60.eye.y,
                                 arg0->unk_60.eye.z);
    Vec3f_CalculateDistanceAngles(&pos, &target, &distance, &angle0, &angle1);
    Camera_ComputeEyeFromAngles(&pos, &arg0->unk_60.eye, sActiveCamController->unk_44 * distance, angle0, angle1);
}
/* Steps orbit rotationX toward 0xAAA by 100 per frame and smoothly blends the camera eye toward the orbit point around arg3 with eye.y >= 5.0 clamping. */
void BattleCam_ApproachElevatedOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, BattleCameraController *arg2, Vec3f *arg3) {
    Vec3f target;
    Vec3f pos;
    f32 distance;
    s16 angle1;
    s16 angle0;
    f32 speed = 0.2f;
    f32 accel = 0.06f;

    BattleAnim_StepToS16(&arg2->unk_3C, 0xAAA, 100);
    BattleAnim_ApproachF(&arg2->unk_44, speed, accel);
    Camera_ComputeEyeFromAngles(arg3, &target, arg2->unk_40, arg2->unk_3C,
                  arg2->unk_3E);
    Vec3f_SetComponentsDuplicate(&pos, arg0->unk_60.eye.x,
                                 arg0->unk_60.eye.y,
                                 arg0->unk_60.eye.z);
    Vec3f_CalculateDistanceAngles(&pos, &target, &distance, &angle0, &angle1);
    Camera_ComputeEyeFromAngles(&pos, &arg0->unk_60.eye, arg2->unk_44 * distance, angle0, angle1);
    if (arg0->unk_60.eye.y <= 5.0f) {
        arg0->unk_60.eye.y = 5.0f;
    }
}
/* Computes the actor target point (including fainted Y=50 override) and applies BattleCameraPreset sBattleCameraPresets[arg2], using 80-degree FOV for wide presets 0x24/0x25/0x26 and 45-degree FOV otherwise. */
void BattleCam_ApplyPresetWithFaintHeight(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2) {
    s16 var_a2;
    s16 var_t6 = 1;
    BattleCameraPreset *temp_v1;

    sActiveCamController = BattleCam_GetController(arg0);
    if (BattleScene_U16ArrayContains(arg1->unk_61F, sCamLockedFacingTransforms, 8) != 0) {
        var_a2 = (s16)BattleActor_GetDefaultFacingAngle(arg1);
    } else {
        var_a2 = arg1->displayObject.unk_01E.y;
    }
    if (var_a2 < 0) {
        var_t6 = -1;
    }
    sActiveCamController->unk_44 = 0.0f;
    BattleCam_ComputeActorTargetPoint(arg0, arg1, var_a2, arg2, 1);
    temp_v1 = &sBattleCameraPresets[arg2];
    sActiveCamController->unk_90 = temp_v1->rotationX;
    sActiveCamController->unk_92 = (temp_v1->rotationY * var_t6) + var_a2;
    sActiveCamController->unk_74 *= temp_v1->distance;
    sActiveCamController->unk_88 = temp_v1->verticalFieldOfView;
    if ((arg2 == 0x24) || (temp_v1 == &sBattleCameraPresetWide37) || (temp_v1 == &sBattleCameraPresetWide38)) {
        arg0->unk_24.fovy = 80.0f;
        sActiveCamController->unk_88 = 80.0f;
    } else {
        arg0->unk_24.fovy = 45.0f;
        sActiveCamController->unk_88 = 45.0f;
    }
    Camera_ComputeEyeFromAngles(&sActiveCamController->unk_50, &arg0->unk_60.eye, sActiveCamController->unk_74,
                                sActiveCamController->unk_90, (s32)sActiveCamController->unk_92);
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_68, arg0->unk_60.eye.x,
                                 arg0->unk_60.eye.y,
                                 arg0->unk_60.eye.z);
}
/* Applies BattleCameraPreset sBattleCameraPresets[arg2] identically to BattleCam_ApplyPresetWithFaintHeight but passes arg4=0 to omit the fainted Y=50 override. */
void BattleCam_ApplyPresetDirect(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2) {
    s16 var_a2;
    s16 var_t6 = 1;
    BattleCameraPreset *temp_v1;

    sActiveCamController = BattleCam_GetController(arg0);
    if (BattleScene_U16ArrayContains(arg1->unk_61F, sCamLockedFacingTransforms, 8) != 0) {
        var_a2 = (s16)BattleActor_GetDefaultFacingAngle(arg1);
    } else {
        var_a2 = arg1->displayObject.unk_01E.y;
    }
    if (var_a2 < 0) {
        var_t6 = -1;
    }
    sActiveCamController->unk_44 = 0.0f;
    BattleCam_ComputeActorTargetPoint(arg0, arg1, var_a2, arg2, 0);
    temp_v1 = &sBattleCameraPresets[arg2];
    sActiveCamController->unk_90 = temp_v1->rotationX;
    sActiveCamController->unk_92 = (temp_v1->rotationY * var_t6) + var_a2;
    sActiveCamController->unk_74 *= temp_v1->distance;
    sActiveCamController->unk_88 = temp_v1->verticalFieldOfView;
    if ((arg2 == 0x24) || (temp_v1 == &sBattleCameraPresetWide37) || (temp_v1 == &sBattleCameraPresetWide38)) {
        arg0->unk_24.fovy = 80.0f;
        sActiveCamController->unk_88 = 80.0f;
    } else {
        arg0->unk_24.fovy = 45.0f;
        sActiveCamController->unk_88 = 45.0f;
    }
    Camera_ComputeEyeFromAngles(&sActiveCamController->unk_50, &arg0->unk_60.eye, sActiveCamController->unk_74,
                                sActiveCamController->unk_90, (s32)sActiveCamController->unk_92);
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_68, arg0->unk_60.eye.x,
                                 arg0->unk_60.eye.y,
                                 arg0->unk_60.eye.z);
}
/* mkdraft:BattleCam_HoldCurrentEye begin */

/* Resets camera blend progress to 0, sets vertical FOV to 45.0, and snapshots the current camera eye into controller unk_68 without moving the camera. */
void BattleCam_HoldCurrentEye(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2) {
    s16 var_a2;
    s16 var_t6 = 1;

    sActiveCamController = BattleCam_GetController(arg0);
    if (BattleScene_U16ArrayContains(arg1->unk_61F, sCamLockedFacingTransforms, 8) != 0) {
        var_a2 = (s16)BattleActor_GetDefaultFacingAngle(arg1);
    } else {
        var_a2 = arg1->displayObject.unk_01E.y;
    }
    if (var_a2 < 0) {
        var_t6 = -1;
    }
    sActiveCamController->unk_44 = 0.0f;
    arg0->unk_24.fovy = 45.0f;
    sActiveCamController->unk_88 = 45.0f;
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_68, arg0->unk_60.eye.x,
                                 arg0->unk_60.eye.y,
                                 arg0->unk_60.eye.z);
}
/* mkdraft:BattleCam_HoldCurrentEye end */

/* arg2 is an index into the 0x1C-byte camera parameter table at sBattleCameraPresets.
   The retail code reads it as a full word (lw at 0x48(sp), no sign extension),
   so the definition takes s32 even though callers pass an s16. */

/* Sets the camera target directly to the actor's live bone anchor (BattleActor_GetOffsetBoneAnchor) and places the eye using BattleCameraPreset sBattleCameraPresets[arg2] at 45-degree FOV. */
void BattleCam_ApplyLiveAnchorPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2) {
    s16 var_s2;
    s16 var_t6 = 1;
    Vec3f sp30;

    sActiveCamController = BattleCam_GetController(arg0);
    if (BattleScene_U16ArrayContains(arg1->unk_61F, sCamLockedFacingTransforms, 8) != 0) {
        var_s2 = (s16)BattleActor_GetDefaultFacingAngle(arg1);
    } else {
        var_s2 = arg1->displayObject.unk_01E.y;
    }
    sActiveCamController->unk_78 = 0.0f;
    if (var_s2 < 0) {
        var_t6 = -1;
    }
    sActiveCamController->unk_44 = 0.0f;
    sActiveCamController->unk_84 = arg1->unk_644;
    sActiveCamController->unk_80 = arg1->unk_640;
    sActiveCamController->unk_7C = arg1->unk_654;
    sActiveCamController->unk_74 = arg1->unk_64C;
    BattleCam_RotateVec3fXZ(&sp30, &arg1->unk_634.x, var_s2);
    sp30.x += arg1->displayObject.unk_024.x;
    sp30.z += arg1->displayObject.unk_024.z;
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_5C.x, sp30.x, arg1->unk_634.y, sp30.z);
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_50.x, sp30.x, arg1->unk_634.y, sp30.z);
    BattleActor_GetOffsetBoneAnchor(arg1, &sp30, sActiveCamController);
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_5C.x, sp30.x, sp30.y, sp30.z);
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_50.x, sp30.x, sp30.y, sp30.z);
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, sp30.x, sp30.y, sp30.z);
    sActiveCamController->unk_90 = sBattleCameraPresets[arg2].rotationX;
    sActiveCamController->unk_92 = (sBattleCameraPresets[arg2].rotationY * var_t6) + var_s2;
    sActiveCamController->unk_74 *= sBattleCameraPresets[arg2].distance;
    sActiveCamController->unk_88 = sBattleCameraPresets[arg2].verticalFieldOfView;
    arg0->unk_24.fovy = 45.0f;
    sActiveCamController->unk_88 = 45.0f;
    Camera_ComputeEyeFromAngles(&sActiveCamController->unk_50, &arg0->unk_60.eye, sActiveCamController->unk_74,
                  sActiveCamController->unk_90, (s32)sActiveCamController->unk_92);
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_68, arg0->unk_60.eye.x,
                                 arg0->unk_60.eye.y,
                                 arg0->unk_60.eye.z);
}

/* Smoothly tracks the actor's vertical bone height into camera at.y when the bone moves outside 0.6x the actor's deadzone radius. */
void BattleAnim_UpdateCameraHeightTarget(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    Vec3f position;
    f64 separation;
    f32 distance;
    s16 angle_x;
    s16 angle_y;
    sActiveCamController = BattleCam_GetController(arg0);
    BattleActor_GetOffsetBoneAnchor(arg1, &position, sActiveCamController);
    Vec3f_CalculateDistanceAngles(&position, &sActiveCamController->unk_50, &distance, &angle_x, &angle_y);
    separation = distance;
    if (sActiveCamController->unk_80 * 0.6 < separation) {
        BattleAnim_ApproachF(&sActiveCamController->unk_5C.y, position.y, 0.3f);
    }
    arg0->unk_60.at.y = sActiveCamController->unk_5C.y;
}

/* Smoothly raises camera eye.y toward at.y at rate 0.02 whenever the look-at target rises above the camera eye. */
void BattleCam_RaiseEyeToTargetHeight(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    if (arg0->unk_60.at.y <= arg0->unk_60.eye.y) {
        return;
    }
    BattleAnim_ApproachF(&arg0->unk_60.eye.y, arg0->unk_60.at.y, 0.02f);
}
/* Updates camera at.y toward the actor's bone anchor using a 0.9x damped distance pullback whenever unk_5C.y > 0 and displacement exceeds deadzone unk_80. */
void BattleCam_DampenTargetHeight(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    Vec3f target;
    f32 zero = 0.0f;
    f32 damping = 0.9f;
    ActivePokemon *owner = arg1;
    f32 distance;
    s16 angle0;
    s16 angle1;

    sActiveCamController = BattleCam_GetController(arg0);
    if (sActiveCamController->unk_5C.y <= zero) {
        return;
    }
    BattleActor_GetOffsetBoneAnchor(owner, &target, sActiveCamController);
    Vec3f_CalculateDistanceAngles(&target, &sActiveCamController->unk_50, &distance, &angle0, &angle1);
    if (sActiveCamController->unk_80 < distance) {
        Camera_ComputeEyeFromAngles(&target, &sActiveCamController->unk_5C, sActiveCamController->unk_84 * damping * distance, angle0,
                      angle1);
        arg0->unk_60.at.y = sActiveCamController->unk_5C.y;
    }
}
/* mkdraft:BattleCam_TrackActorWithDeadzone begin */

/* Pulls the camera look-at point toward an actor's bone anchor using a 10-band distance curve (0.2x..0.9x), skipping species listed in sCamDeadzoneSkipSpecies and adding +2.0 offset for Sentret (0xA1). */
void BattleCam_TrackActorWithDeadzone(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    Vec3f target;
    s32 table_len = 0x38;
    s32 model = 0xA1;
    f32 bonus = 2.0f;
    f32 distance;
    f32 offset;
    s16 angle0;
    s16 angle1;

    offset = 0.0f;
    sActiveCamController = BattleCam_GetController(arg0);
    if (arg1->unk_7EA == 1) {
        BattleActor_GetOffsetBoneAnchor(arg1, &target, sActiveCamController);
    } else {
        Vec3f_SetComponentsDuplicate(&target, sActiveCamController->unk_50.x,
                                     sActiveCamController->unk_50.y, sActiveCamController->unk_50.z);
    }
    arg1->unk_7EA = 1;
    Vec3f_CalculateDistanceAngles(&target, &arg0->unk_60.at, &distance, &angle0, &angle1);
    if (BattleScene_U16ArrayContains((u16) arg1->displayObject.modelId, sCamDeadzoneSkipSpecies, table_len) != 0) {
        return;
    }
    if (arg1->displayObject.modelId == model) {
        offset = bonus;
    }
    if (distance > sActiveCamController->unk_80) {
        Camera_ComputeEyeFromAngles(&target, &arg0->unk_60.at, distance * 0.2f + offset, angle0, angle1);
    } else if (distance > sActiveCamController->unk_80 * 0.9f) {
        Camera_ComputeEyeFromAngles(&target, &arg0->unk_60.at, distance * 0.3f + offset, angle0, angle1);
    } else if (distance > sActiveCamController->unk_80 * 0.8f) {
        Camera_ComputeEyeFromAngles(&target, &arg0->unk_60.at, distance * 0.4f + offset, angle0, angle1);
    } else if (distance > sActiveCamController->unk_80 * 0.7f) {
        Camera_ComputeEyeFromAngles(&target, &arg0->unk_60.at, distance * 0.5f + offset, angle0, angle1);
    } else if (distance > sActiveCamController->unk_80 * 0.6f) {
        Camera_ComputeEyeFromAngles(&target, &arg0->unk_60.at, distance * 0.6f + offset, angle0, angle1);
    } else if (distance > sActiveCamController->unk_80 * 0.5f) {
        Camera_ComputeEyeFromAngles(&target, &arg0->unk_60.at, distance * 0.7f + offset, angle0, angle1);
    } else if (distance > sActiveCamController->unk_80 * 0.4f) {
        Camera_ComputeEyeFromAngles(&target, &arg0->unk_60.at, distance * 0.8f, angle0, angle1);
    } else if (distance > sActiveCamController->unk_80 * 0.3f) {
        Camera_ComputeEyeFromAngles(&target, &arg0->unk_60.at, distance * 0.9f, angle0, angle1);
    } else if (distance > sActiveCamController->unk_80 * 0.2f) {
        Camera_ComputeEyeFromAngles(&target, &arg0->unk_60.at, distance * 0.9f, angle0, angle1);
    } else if (distance > sActiveCamController->unk_80 * 0.1f) {
        Camera_ComputeEyeFromAngles(&target, &arg0->unk_60.at, distance * 0.9f, angle0, angle1);
    } else {
        Camera_ComputeEyeFromAngles(&target, &arg0->unk_60.at, distance * 0.9f, angle0, angle1);
    }
}
/* mkdraft:BattleCam_TrackActorWithDeadzone end */

/* Applies a mild 12-band distance pullback curve (0.68x..0.99x) when tracking an actor's target point beyond 0.4x deadzone unk_80. */
void BattleAnim_AdjustCameraDistanceMild(BattleCameraController *arg0, f32 distance, s16 angle_x, s16 angle_y, Vec3f *origin, Vec3f *target) {
    if (distance > arg0->unk_80 * 1.5f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.68f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 1.4f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.71f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 1.3f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.72f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 1.2f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.73f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 1.1f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.74f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 1.0f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.75f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 0.9f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.76f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 0.8f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.78f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 0.7f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.80f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 0.6f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.86f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 0.5f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.95f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 0.4f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.99f, angle_x, angle_y);
    }
}
/* Applies a 3-band distance pullback curve (0.60x..0.85x) above 1.4x deadzone unk_80 for wide/tall species Clefable (0x24), Mantine (0xE2), and Donphan (0xE8). */
void BattleAnim_AdjustCameraDistanceLowerBands(BattleCameraController *arg0, f32 distance, s16 angle_x, s16 angle_y, Vec3f *origin,
                                               Vec3f *target) {
    if (distance > arg0->unk_80 * 1.6f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.6f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 1.5f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.75f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 1.4f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.85f, angle_x, angle_y);
    }
}

/* Applies an aggressive 12-band distance pullback curve (0.30x..0.89x) for Tentacruel (0x49), Dewgong (0x57), Victreebel (0x71), and Quilava (0x9C). */
void BattleAnim_AdjustCameraDistanceStrong(BattleCameraController *arg0, f32 distance, s16 angle_x, s16 angle_y, Vec3f *origin, Vec3f *target) {
    if (distance > arg0->unk_80 * 1.5f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.3f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 1.4f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.41f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 1.3f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.42f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 1.2f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.43f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 1.1f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.44f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 1.0f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.45f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 0.9f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.56f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 0.8f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.58f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 0.7f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.6f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 0.6f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.66f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 0.5f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.75f, angle_x, angle_y);
    } else if (distance > arg0->unk_80 * 0.4f) {
        Camera_ComputeEyeFromAngles(origin, target, distance * 0.89f, angle_x, angle_y);
    }
}

/* Applies a high-threshold 3-band distance pullback curve (0.60x..0.85x above 1.5x unk_80) specifically for Cyndaquil (0x9B). */
void BattleAnim_AdjustCameraDistance(BattleCameraController *arg0, f32 distance, s16 pitch, s16 angle, Vec3f *from, Vec3f *to) {
    if (distance > arg0->unk_80 * 1.7f) {
        Camera_ComputeEyeFromAngles(from, to, distance * 0.6f, pitch, angle);
    } else if (distance > arg0->unk_80 * 1.6f) {
        Camera_ComputeEyeFromAngles(from, to, distance * 0.75f, pitch, angle);
    } else if (distance > arg0->unk_80 * 1.5f) {
        Camera_ComputeEyeFromAngles(from, to, distance * 0.85f, pitch, angle);
    }
}
/* mkdraft:BattleCam_TrackActorTarget begin */
// Camera placement for the model behind arg0 (sActiveCamController = BattleCam_GetController(arg0)) during
// a move (arg1). Four early returns skip frames where the table entry selected by
// BattleActor_GetSideIndex(arg1) out of sActiveSnapshotPtr has 0x4 set at +0x12 or 0x20 at +0x10, where
// arg1->unk7F4 has 0x10 set, or where the arg1->unk34 timer is at or below 0.1.
//
// pos is filled by BattleActor_GetOffsetBoneAnchor on the first frame (arg1->unk7EA != 1) and from
// sActiveCamController->unk50/54/58 on later frames; arg1->unk7EA is then set to 1. Beyond
// unk80 of the model the target is arg0->unkB4 and Vec3f_CalculateDistanceAngles measures pos against
// it; otherwise the target is unk5C, Vec3f_CalculateDistanceAngles measures unk50 against it, and
// Camera_ComputeEyeFromAngles pulls target 0.9 of the way toward unk50. Both paths copy the target
// back into sActiveCamController->unk5C/unk64 and arg0->unkB4/unkBC.
//
// `height` is sActiveCamController->unk54 for move 0xE8 and in the near path, and the previous
// pos[1] otherwise. One of the BattleAnim_AdjustCameraDistance variants is picked from
// the |height - unk60| error against the unk80 distance bands, and
// BattleAnim_ApproachF(sActiveCamController + 0x60, height, rate) moves unk60 by that fraction.
//
// The arg1->unk1A move table: 0xE8, 0x24 and 0xE2 use AdjustCameraDistanceLowerBands,
// 0x57, 0x9C, 0x49 and 0x71 use AdjustCameraDistanceStrong, 0x9B uses
// AdjustCameraDistance (and the 1.2f/1.1f rate pair), everything else
// AdjustCameraDistanceMild.

/* Smoothly tracks an actor's bone anchor in XZ using species-specific distance bands and in Y using banded interpolation, returning early if underground, frozen, or scaled below 0.1. */
void BattleCam_TrackActorTarget(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    Vec3f pos;
    Vec3f target;
    f32 height;
    f32 distance;
    s16 angle0;
    s16 angle1;
    sActiveCamController = BattleCam_GetController(arg0);
    if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg1)].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) {
        return;
    }
    if ((arg1->unk_7F4) & 0x10) {
        return;
    }
    if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg1)].status) == 0x20) {
        return;
    }
    if ((arg1->displayObject.unk_030.y) <= 0.1f) {
        return;
    }
    {
        if ((arg1->unk_7EA) == 1) {
            BattleActor_GetOffsetBoneAnchor(arg1, &pos, sActiveCamController);
        } else {
            Vec3f_SetComponentsDuplicate(&pos, sActiveCamController->unk_50.x,
                                         sActiveCamController->unk_50.y, sActiveCamController->unk_50.z);
        }
        arg1->unk_7EA = 1;
        Vec3f_CalculateDistanceAngles(&pos, &sActiveCamController->unk_50, &distance, &angle0, &angle1);
        if ((sActiveCamController->unk_80) < distance) {
            Vec3f_CalculateDistanceAngles(&pos, &arg0->unk_60.at, &distance, &angle0, &angle1);
            if ((arg1->displayObject.modelId) == 0xE8) {
                height = sActiveCamController->unk_50.y;
            } else {
                height = pos.y;
            }
            pos.y = sActiveCamController->unk_50.y;
            Vec3f_SetComponentsDuplicate(&target, sActiveCamController->unk_5C.x, pos.y,
                                         sActiveCamController->unk_5C.z);
            if ((arg1->displayObject.modelId) == 0xE8) {
                BattleAnim_AdjustCameraDistanceLowerBands(sActiveCamController, distance, angle0, angle1, &pos,
                                                          &target);
            } else if ((arg1->displayObject.modelId) == 0x24) {
                BattleAnim_AdjustCameraDistanceLowerBands(sActiveCamController, distance, angle0, angle1, &pos,
                                                          &target);
            } else if ((arg1->displayObject.modelId) == 0x57) {
                BattleAnim_AdjustCameraDistanceStrong(sActiveCamController, distance, angle0, angle1, &pos, &target);
            } else if ((arg1->displayObject.modelId) == 0x9C) {
                BattleAnim_AdjustCameraDistanceStrong(sActiveCamController, distance, angle0, angle1, &pos, &target);
            } else if ((arg1->displayObject.modelId) == 0x49) {
                BattleAnim_AdjustCameraDistanceStrong(sActiveCamController, distance, angle0, angle1, &pos, &target);
            } else if ((arg1->displayObject.modelId) == 0xE2) {
                BattleAnim_AdjustCameraDistanceLowerBands(sActiveCamController, distance, angle0, angle1, &pos,
                                                          &target);
            } else if ((arg1->displayObject.modelId) == 0x9B) {
                BattleAnim_AdjustCameraDistance(sActiveCamController, distance, angle0, angle1, &pos, &target);
            } else if ((arg1->displayObject.modelId) == 0x71) {
                BattleAnim_AdjustCameraDistanceStrong(sActiveCamController, distance, angle0, angle1, &pos, &target);
            } else {
                BattleAnim_AdjustCameraDistanceMild(sActiveCamController, distance, angle0, angle1, &pos, &target);
            }
            sActiveCamController->unk_5C.x = target.x;
            arg0->unk_60.at.x = sActiveCamController->unk_5C.x;
            sActiveCamController->unk_5C.z = target.z;
            arg0->unk_60.at.z = sActiveCamController->unk_5C.z;
            distance = height - (sActiveCamController->unk_5C.y);
            if (distance < 0.0f) {
                distance *= -1.0f;
            }
            if ((arg1->displayObject.modelId) == 0x9B) {
                if (((sActiveCamController->unk_80) * 1.2f) < distance) {
                    BattleAnim_ApproachF(&sActiveCamController->unk_5C.y, height, 0.05f);
                } else if (((sActiveCamController->unk_80) * 1.1f) < distance) {
                    BattleAnim_ApproachF(&sActiveCamController->unk_5C.y, height, 0.04f);
                }
            } else if ((sActiveCamController->unk_80) < distance) {
                BattleAnim_ApproachF(&sActiveCamController->unk_5C.y, height, 0.18f);
            } else if (((sActiveCamController->unk_80) * 0.9f) < distance) {
                BattleAnim_ApproachF(&sActiveCamController->unk_5C.y, height, 0.15f);
            } else if (((sActiveCamController->unk_80) * 0.8f) < distance) {
                BattleAnim_ApproachF(&sActiveCamController->unk_5C.y, height, 0.13f);
            } else if (((sActiveCamController->unk_80) * 0.7f) < distance) {
                BattleAnim_ApproachF(&sActiveCamController->unk_5C.y, height, 0.1f);
            } else if (((sActiveCamController->unk_80) * 0.6f) < distance) {
                BattleAnim_ApproachF(&sActiveCamController->unk_5C.y, height, 0.08f);
            } else if (((sActiveCamController->unk_80) * 0.5f) < distance) {
                BattleAnim_ApproachF(&sActiveCamController->unk_5C.y, height, 0.06f);
            }
            arg0->unk_60.at.y = sActiveCamController->unk_5C.y;
            return;
        }
        Vec3f_CalculateDistanceAngles(&sActiveCamController->unk_50, &sActiveCamController->unk_5C, &distance, &angle0, &angle1);
        height = sActiveCamController->unk_50.y;
        Vec3f_SetComponentsDuplicate(&target, sActiveCamController->unk_5C.x, sActiveCamController->unk_50.y,
                                     sActiveCamController->unk_5C.z);
        Camera_ComputeEyeFromAngles(&sActiveCamController->unk_50, &target, distance * 0.9f, angle0, angle1);
        sActiveCamController->unk_5C.x = target.x;
        arg0->unk_60.at.x = sActiveCamController->unk_5C.x;
        sActiveCamController->unk_5C.z = target.z;
        arg0->unk_60.at.z = sActiveCamController->unk_5C.z;
        BattleAnim_ApproachF(&sActiveCamController->unk_5C.y, height, 0.15f);
        arg0->unk_60.at.y = sActiveCamController->unk_5C.y;
    }
}
/* mkdraft:BattleCam_TrackActorTarget end */

/* Updates the camera eye orbit around the current dynamic look-at point (arg0->unk_60.at), invoking target tracking first when actor state unk_61F == 4. */
void BattleCam_UpdateOrbitAroundTarget(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    s16 var_a3;

    sActiveCamController = BattleCam_GetController(arg0);
    if (BattleScene_U16ArrayContains(arg1->unk_61F, sCamLockedFacingTransforms, 8) != 0) {
        if (arg1->unk_61F == 4) {
            BattleCam_TrackActorTarget(arg0, arg1);
        }
        var_a3 = BattleActor_GetDefaultFacingAngle(arg1);
    } else {
        var_a3 = arg1->displayObject.unk_01E.y;
    }
    BattleCam_LoadOrbitPreset(arg0, arg1, sActiveCamController, var_a3);
    BattleCam_ApproachPresetOrbitEye(arg0, arg1, sActiveCamController, &arg0->unk_60.at);
}
/* Updates the camera eye orbit around the actor's fixed base anchor (sActiveCamController->unk_50) using the actor's facing angle. */
void BattleCam_UpdateOrbitAroundAnchor(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    s16 var_a3;

    sActiveCamController = BattleCam_GetController(arg0);
    if (BattleScene_U16ArrayContains(arg1->unk_61F, sCamLockedFacingTransforms, 8) != 0) {
        var_a3 = BattleActor_GetDefaultFacingAngle(arg1);
    } else {
        var_a3 = arg1->displayObject.unk_01E.y;
    }
    BattleCam_LoadOrbitPreset(arg0, arg1, sActiveCamController, var_a3);
    BattleCam_ApproachPresetOrbitEye(arg0, arg1, sActiveCamController, &sActiveCamController->unk_50);
}
/* Updates the camera eye orbit around the actor's fixed base anchor unless the active snapshot command is 0x11 (normal hit reaction). */
void BattleCam_UpdateOrbitUnlessCommand17(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    s16 var_a3;

    sActiveCamController = BattleCam_GetController(arg0);
    if (sActiveSnapshotPtr->command != 0x11) {
        if (BattleScene_U16ArrayContains(arg1->unk_61F, sCamLockedFacingTransforms, 8) != 0) {
            var_a3 = BattleActor_GetDefaultFacingAngle(arg1);
        } else {
            var_a3 = arg1->displayObject.unk_01E.y;
        }
        BattleCam_LoadOrbitPreset(arg0, arg1, sActiveCamController, var_a3);
        BattleCam_ApproachPresetOrbitEye(arg0, arg1, sActiveCamController, &sActiveCamController->unk_50);
    }
}
/* Updates the camera eye orbit around the actor's base anchor using the actor's default side facing angle (sideSign << 14) instead of model rotation. */
void BattleCam_UpdateOrbitFromSideFacing(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleCam_LoadOrbitPreset(arg0, arg1, sActiveCamController, (s16)(BattleActor_GetSideSign(arg1) << 0xE));
    BattleCam_ApproachPresetOrbitEye(arg0, arg1, sActiveCamController, &sActiveCamController->unk_50);
}
/* mkdraft:BattleCam_SetSpeciesCloseUpShot begin */

/* Sets an 80-degree FOV close-up camera using the actor's species-specific framing record (arg1->cameraData) rotated into world space. */
void BattleCam_SetSpeciesCloseUpShot(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    f32 sp44;
    f32 sp40;
    f32 zf;
    f32 sp38;
    s16 sp36;
    s16 sp34;

    BattleAnim_PrepareSoloActorForCamera(arg0, arg1);
    arg0->unk_24.fovy = 80.0f;
    sp44 = arg1->displayObject.unk_024.y + arg1->cameraData->unk_04;
    sp40 = (arg1->displayObject.unk_024.x + (arg1->cameraData->unk_00 * (f32)BattleActor_GetSideSign(arg1) *
                                           D_80088E50[(u16) arg1->displayObject.unk_01E.y >> 4])) -
           (arg1->cameraData->unk_08 * D_80087E50[(u16) arg1->displayObject.unk_01E.y >> 4]);
    zf = (arg1->displayObject.unk_024.z + (arg1->cameraData->unk_00 * (f32)BattleActor_GetSideSign(arg1) *
                                         D_80087E50[(u16) arg1->displayObject.unk_01E.y >> 4])) +
         (arg1->cameraData->unk_08 * D_80088E50[(u16) arg1->displayObject.unk_01E.y >> 4]);
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, sp40, sp44, zf);
    sp38 = arg1->cameraData->unk_0C;
    sp36 = arg1->cameraData->unk_10;
    sp34 = arg1->cameraData->unk_12 * BattleActor_GetSideSign(arg1);
    Camera_ComputeEyeFromAngles(&arg0->unk_60.at, &arg0->unk_60.eye, sp38, sp36, sp34);
}
/* mkdraft:BattleCam_SetSpeciesCloseUpShot end */

/* Initializes an arena-centered overview camera at (0, 40, 0) from stadium overview preset table sArenaOverviewCamPresets[arg2] with distance scaled by 50.0. */
void BattleCam_InitArenaOverviewPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_PrepareArenaActorsForCamera(arg0, arg1);
    sActiveCamController->unk_44 = 0.0f;
    sActiveCamController->unk_90 = sArenaOverviewCamPresets[arg2].rotationX;
    sActiveCamController->unk_92 = sArenaOverviewCamPresets[arg2].rotationY;
    sActiveCamController->unk_74 = sArenaOverviewCamPresets[arg2].distance * 50.0f;
    arg0->unk_24.fovy = sActiveCamController->unk_88 = sArenaOverviewCamPresets[arg2].verticalFieldOfView;
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, 0.0f, 40.0f, 0.0f);
    Camera_ComputeEyeFromAngles(&arg0->unk_60.at, &arg0->unk_60.eye, sActiveCamController->unk_74,
                  sActiveCamController->unk_90, sActiveCamController->unk_92);
}

/* Advances the arena overview camera along the orbit preset in sArenaOverviewCamPresets[unk_98] with PAL 50Hz rate compensation and returns remaining eye distance. */
f32 BattleCam_StepArenaOverviewOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    Vec3f target;
    Vec3f pos;
    f32 distance;
    s16 angle1;
    s16 angle0;

    sActiveCamController = BattleCam_GetController(arg0);
    sActiveCamController->unk_3C =
        sArenaOverviewCamPresets[sActiveCamController->unk_98].orbitRotationX;
    sActiveCamController->unk_3E =
        sArenaOverviewCamPresets[sActiveCamController->unk_98].orbitRotationY;
    sActiveCamController->unk_40 =
        sArenaOverviewCamPresets[sActiveCamController->unk_98].orbitDistance * 50.0f;
#ifdef VERSION_JP
    sActiveCamController->unk_4C =
        sArenaOverviewCamPresets[sActiveCamController->unk_98].unk_14;
    sActiveCamController->unk_48 =
        sArenaOverviewCamPresets[sActiveCamController->unk_98].unk_18;
#else
    if (Display_GetRefreshRate() == 0x32) {
        sActiveCamController->unk_4C =
            sArenaOverviewCamPresets[sActiveCamController->unk_98].unk_14 * 1.1f;
        sActiveCamController->unk_48 =
            sArenaOverviewCamPresets[sActiveCamController->unk_98].unk_18 * 1.3f;
    } else {
        sActiveCamController->unk_4C =
            sArenaOverviewCamPresets[sActiveCamController->unk_98].unk_14;
        sActiveCamController->unk_48 =
            sArenaOverviewCamPresets[sActiveCamController->unk_98].unk_18;
    }
#endif
    BattleAnim_ApproachF(&sActiveCamController->unk_44, sActiveCamController->unk_4C, sActiveCamController->unk_48);
    Camera_ComputeEyeFromAngles(&arg0->unk_60.at, &target, sActiveCamController->unk_40,
                  sActiveCamController->unk_3C, sActiveCamController->unk_3E);
    Vec3f_SetComponentsDuplicate(&pos, arg0->unk_60.eye.x,
                                 arg0->unk_60.eye.y,
                                 arg0->unk_60.eye.z);
    Vec3f_CalculateDistanceAngles(&pos, &target, &distance, &angle0, &angle1);
    Camera_ComputeEyeFromAngles(&pos, &arg0->unk_60.eye, sActiveCamController->unk_44 * distance, angle0, angle1);
    return distance;
}
/* Steps the arena overview orbit and clears snapshot duration when the camera arrives within 1.75 units of its target eye position. */
void BattleCam_UpdateArenaOverviewOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    if (BattleCam_StepArenaOverviewOrbit(arg0, arg1) <= 1.75f) {
        BattleSnapshot_SetDuration(0);
        sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
    }
}

// Aims the battle camera arg0 at the model obj = BattleActor_GetOpponent(arg1) of the
// actor arg1. arg0 is a S1_unk_D_86002F34_00C camera: 0xA8 is unk_60.eye and
// 0xB4 is unk_60.at (0x60 + 0x48/0x54), while 0x2C is unk_24.fovy, here set to
// 35 through sActiveCamController + 0x88, the fov target that BattleAnim_ApproachF steps 0x2C
// toward.
//@include/229E0.h
// The eye is arg1's offset 0x634 rotated about Y by arg1's 0x20
// (BattleCam_RotateVec3fXZ), with x replaced by BattleActor_GetSideSign(arg1) * -160, z cleared,
// and y taken from arg1's height offset 0x638. The at point reuses that
// rotation with obj's 0x20 and adds obj's 0x24/0x2C. Its height depends on
// dist = (arg1 0x28 + 0x638) - (obj 0x28 + 0x638), where obj's height is 0 when
// the sActiveSnapshotPtr record's +0x12 bit 4 is set:
//   dist <= -20: arg1 0x28 - 0x638 clamped to 10 is written to arg0 + 0xB4, and
//                the camera height is obj 0x28 + 0x638 - 0x650 plus 10% of 0x638;
//   dist >=  20: arg1 0x28 + 150% of 0x638 goes to arg0 + 0xB4, and the camera
//                height is obj 0x28 + 0x638 - 0x650 minus 10% of 0x638, plus 70%
//                of 0x638 when arg1's 0x1A is 0xD0;
//   otherwise:   obj 0x28 + 0x638 - 0x650 supplies both; BattleAnim_UpdateFlyAscentMotion bounds
//                0x28 against 0x650, which is obj's base height.
//@src/fragments/79/fragment79_38EFE0.c
// A set bit 4 forces the camera height to 10. The final point is copied to the
// camera state at sActiveCamController + 0x50, and Vec3f_CalculateDistanceAngles writes its distance and
// two rotation angles from the eye into that state at 0x40, 0x3C and 0x3E.

/* Positions a 35-degree FOV over-the-shoulder camera behind the actor aimed across the field at the opponent, adjusting vertical aim for height difference, Steelix (0xD0), and underground targets. */
void BattleCam_SetupOverShoulderShot(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2) {
    Vec3f vec;
    ActivePokemon *obj;
    f32 y1;
    f32 fov = 35.0f;
    f32 high = 20.0f;
    f32 y2;
    f32 dist;
    s32 index;
    f32 low = -20.0f;

    obj = BattleActor_GetOpponent(arg1);
    sActiveCamController = BattleCam_GetController(arg0);
    sActiveCamController->unk_88 = fov;
    arg0->unk_24.fovy = sActiveCamController->unk_88;
    sActiveCamController->unk_44 = 0.0f;
    BattleCam_RotateVec3fXZ(&vec, &arg1->unk_634, arg1->displayObject.unk_01E.y);
    vec.x = BattleActor_GetSideSign(arg1) * -160.0f;
    vec.z = 0.0f;
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.eye.x, vec.x, arg1->unk_634.y, 0.0f);
    BattleCam_RotateVec3fXZ(&vec, &arg1->unk_634, obj->displayObject.unk_01E.y);
    vec.x += obj->displayObject.unk_024.x;
    vec.z += obj->displayObject.unk_024.z;
    y1 = arg1->unk_634.y + arg1->displayObject.unk_024.y;
    y2 = obj->unk_634.y + obj->displayObject.unk_024.y;
    index = BattleActor_GetSideIndex(obj);
    if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
        y2 = 0.0f;
    }
    dist = y1 - y2;
    if (dist <= low) {
        vec.y = arg1->displayObject.unk_024.y - arg1->unk_634.y;
        if (vec.y < 10.0f) {
            vec.y = 10.0f;
        }
        Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, vec.x, vec.y, vec.z);
        vec.y = (obj->displayObject.unk_024.y + obj->unk_634.y) + (obj->unk_634.y * 0.1f);
        vec.y = vec.y - obj->unk_650;
    } else if (dist >= high) {
        vec.y = arg1->displayObject.unk_024.y + (arg1->unk_634.y * 1.5f);
        Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, vec.x, vec.y, vec.z);
        vec.y = (obj->displayObject.unk_024.y + obj->unk_634.y) - obj->unk_634.y * 0.1f - obj->unk_650;
        if (arg1->displayObject.modelId == 0xD0) {
            vec.y = vec.y + obj->unk_634.y * 0.7f;
        }
    } else {
        vec.y = obj->displayObject.unk_024.y + obj->unk_634.y;
        vec.y = vec.y - obj->unk_650;
        Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, vec.x, vec.y, vec.z);
    }
    index = BattleActor_GetSideIndex(obj);
    if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
        vec.y = 10.0f;
    }
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_50.x, vec.x, vec.y, vec.z);
    Vec3f_CalculateDistanceAngles(&arg0->unk_60.eye, &vec, &sActiveCamController->unk_40, &sActiveCamController->unk_3C, &sActiveCamController->unk_3E);
}
/* Smoothly pans camera at.y toward the computed over-the-shoulder target height (unk_50.y) and ends the shot once within 0.1 units with duration < 41. */
void BattleCam_UpdateOverShoulderPan(S1_unk_D_86002F34_00C *arg0, u8 *arg1) {
    f32 distance;

    sActiveCamController = BattleCam_GetController(arg0);
    // FAKE: empty test of distance before it is assigned grows the stack frame; diff score 42 without it.
    if (!distance) {
    }
    BattleAnim_ApproachF(&sActiveCamController->unk_44, 0.3f, 0.005f);
    BattleAnim_ApproachF(&arg0->unk_60.at.y, sActiveCamController->unk_50.y, sActiveCamController->unk_44);
    distance = arg0->unk_60.at.y - sActiveCamController->unk_50.y;
    if ((sActiveSnapshotPtr->duration < 41) && (distance < 0.1)) {
        BattleSnapshot_SetDuration(0);
        sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
    }
}
/* Initializes the turn-start focus camera state, selecting preset 0x26 when frozen or 0x24 otherwise, setting target FOV to 80.0, and handling Fly/Dig heights. */
void BattleCam_InitTurnStartFocus(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    Vec3f sp3C;
    Vec3f sp30;
    Vec3f sp24;
    s32 index;

    sActiveCamController = BattleCam_GetController(arg0);
    sActiveCamController->unk_94 = 0;
    sActiveCamController->unk_A2 = 0;
    index = BattleActor_GetSideIndex(arg1);
    if (sActiveSnapshotPtr->sides[index].status == 0x20) {
        sActiveCamController->unk_98 = 0x26;
    } else {
        sActiveCamController->unk_98 = 0x24;
    }
    sActiveCamController->unk_44 = 0.0f;
    sActiveCamController->unk_48 = 0.0f;
    sActiveCamController->unk_84 = arg1->unk_644;
    sActiveCamController->unk_80 = arg1->unk_640;
    sActiveCamController->unk_7C = arg1->unk_654;
    sActiveCamController->unk_74 = arg1->unk_64C;
    sActiveCamController->unk_78 = 0.0f;
    BattleCam_RotateVec3fXZ(&sp3C, &arg1->unk_634.x, arg1->displayObject.unk_01E.y);
    sp3C.x += arg1->displayObject.unk_024.x;
    sp3C.z += arg1->displayObject.unk_024.z;
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_5C.x, sp3C.x, arg1->unk_634.y, sp3C.z);
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_50.x, sp3C.x, arg1->unk_634.y, sp3C.z);
    index = BattleActor_GetSideIndex(arg1);
    if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0) {
        BattleActor_GetOffsetBoneAnchor(arg1, &sp30, sActiveCamController);
        Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_5C.x, sp3C.x, sp30.y, sp3C.z);
        Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_50.x, sp3C.x, sp30.y, sp3C.z);
    }
    index = BattleActor_GetSideIndex(arg1);
    if (((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) ||
        ((arg1->unk_7F4 & 0x10) != 0)) {
        sActiveCamController->unk_5C.y = 30.0f;
        sActiveCamController->unk_50.y = 30.0f;
    }
    Vec3f_SetComponentsDuplicate(&sActiveCamController->unk_68, arg0->unk_60.eye.x,
                                 arg0->unk_60.eye.y,
                                 arg0->unk_60.eye.z);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
    sActiveCamController->unk_88 = 80.0f;
}
/* mkdraft:BattleCam_UpdateTurnStartFocus begin */

// sp40 receives the three floats Vec3f_SetComponentsDuplicate writes, and its 12-byte
// home is what places sp4C at sp+0x4C; sp4C is only reached through its address.

/* Smoothly zooms FOV and camera eye/at onto the acting Pokémon (adjusting orbit for Fly and PAL 50Hz), then holds 20 frames before ending the turn-start focus. */
void BattleCam_UpdateTurnStartFocus(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    Vec3f sp4C;
    Vec3f sp40;
    f32 sp3C;
    s16 sp3A;
    s16 sp38;
    s16 temp_v0_2;
    s16 sp34;
    s16 sp36;

    sp34 = 1;
    sActiveCamController = BattleCam_GetController(arg0);
    switch (sActiveCamController->unk_A2) {
    case 0:
        BattleAnim_ApproachF(&arg0->unk_24.fovy, sActiveCamController->unk_88, 0.02f);
        temp_v0_2 = arg1->displayObject.unk_01E.y;
        if (temp_v0_2 < 0) {
            sp34 = -1;
        }
        sp36 = temp_v0_2;
        BattleAnim_ApproachF(&sActiveCamController->unk_44, sActiveCamController->unk_4C,
                      sActiveCamController->unk_48);
        Vec3f_CalculateDistanceAngles(&sActiveCamController->unk_50, &arg0->unk_60.at, &sp3C, &sp38, &sp3A);
        Vec3f_SetComponentsDuplicate(&sp40, arg0->unk_60.at.x,
                                     arg0->unk_60.at.y,
                                     arg0->unk_60.at.z);
        Vec3f_CalculateDistanceAngles(&sp40, &sActiveCamController->unk_50, &sp3C, &sp38, &sp3A);
        Camera_ComputeEyeFromAngles(&sp40, &arg0->unk_60.at, sp3C * sActiveCamController->unk_44, sp38, sp3A);
        BattleCam_LoadOrbitPreset(arg0, arg1, sActiveCamController, sp36);
#ifndef VERSION_JP
        if (Display_GetRefreshRate() == 0x32) {
            sActiveCamController->unk_48 *= 1.3f;
        }
#endif
        if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg1)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) {
            sActiveCamController->unk_40 *= 1.3f;
            sActiveCamController->unk_3E = sp34 * 0x1555;
        }
        Camera_ComputeEyeFromAngles(&sActiveCamController->unk_50, &sp4C, sActiveCamController->unk_40,
                      sActiveCamController->unk_3C, sActiveCamController->unk_3E);
        Vec3f_SetComponentsDuplicate(&sp40, arg0->unk_60.eye.x,
                                     arg0->unk_60.eye.y,
                                     arg0->unk_60.eye.z);
        Vec3f_CalculateDistanceAngles(&sp40, &sp4C, &sp3C, &sp38, &sp3A);
        Camera_ComputeEyeFromAngles(&sp40, &arg0->unk_60.eye, sp3C * sActiveCamController->unk_44, sp38, sp3A);
        if (sp3C <= 1.75f) {
            sActiveCamController->unk_A2 = 1;
        }
        sActiveCamController->unk_94 = 0;
        break;
    case 1:
        sActiveCamController->unk_94 = sActiveCamController->unk_94 + 1;
        if (sActiveCamController->unk_94 == 0x14) {
            BattleSnapshot_SetDuration(0);
            sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
        }
        break;
    }
}
/* mkdraft:BattleCam_UpdateTurnStartFocus end */

/* Captures the current eye-to-target distance and spherical angles into the controller in preparation for a horizontal pan wipe. */
void BattleCam_CaptureEyeToTargetAngles(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    BattleCameraController *temp_v0;
    temp_v0 = BattleCam_GetController(arg0);
    sActiveCamController = temp_v0;
    Vec3f_CalculateDistanceAngles(&arg0->unk_60.eye, &arg0->unk_60.at, &sActiveCamController->unk_74, &sActiveCamController->unk_90,
                  &sActiveCamController->unk_92);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Rotates the camera look-at direction horizontally toward rotationY = -0x8000 in 0x71C steps per frame while keeping the eye fixed. */
void BattleCam_PanTargetToNegativePi(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_StepToS16(&sActiveCamController->unk_92, -0x8000, 0x71C);
    Camera_ComputeEyeFromAngles(&arg0->unk_60.eye, &arg0->unk_60.at, sActiveCamController->unk_74,
                                sActiveCamController->unk_90, (s32)sActiveCamController->unk_92);
}
/* Captures current eye-to-target angles, immediately offsets rotationY by +0x5555 (120 degrees), and updates the camera look-at point. */
void BattleCam_CaptureAndOffsetRotationY(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    Vec3f_CalculateDistanceAngles(&arg0->unk_60.eye, &arg0->unk_60.at, &sActiveCamController->unk_74, &sActiveCamController->unk_90,
                  &sActiveCamController->unk_92);
    sActiveCamController->unk_92 += 0x5555;
    Camera_ComputeEyeFromAngles(&arg0->unk_60.eye, &arg0->unk_60.at, sActiveCamController->unk_74,
                                sActiveCamController->unk_90, (s32)sActiveCamController->unk_92);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Rotates the camera look-at direction horizontally toward rotationY = 0x4000 in 0x71C steps per frame while keeping the eye fixed. */
void BattleCam_PanTargetToQuarterTurn(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_StepToS16(&sActiveCamController->unk_92, 0x4000, 0x71C);
    Camera_ComputeEyeFromAngles(&arg0->unk_60.eye, &arg0->unk_60.at, sActiveCamController->unk_74,
                                sActiveCamController->unk_90, (s32)sActiveCamController->unk_92);
}

/* Sets vertical FOV to 30.0 and enables the horizontal top/bottom split-screen viewport when running on the primary controller. */
void BattleCam_InitHorizontalSplitView(S1_unk_D_86002F34_00C *arg0, s32 arg1) {

    sActiveCamController = BattleCam_GetController(arg0);
    arg0->unk_24.fovy = 30.0f;
    if (sActiveCamController == sMainCamController) {
        BattleCam_EnableHorizontalSplit();
    }
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}

/* Aims the 30-degree FOV split-screen camera at (0, 30, 0) from (100, 30, 0) for primary or (-100, 30, 0) for secondary. */
void BattleCam_SetSplitSideEyePreset(S1_unk_D_86002F34_00C *arg0, f32 arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    arg0->unk_24.fovy = 30.0;
    Vec3f_SetComponentsDuplicate(&(sActiveCamController->camera)->unk_60.at.x, 0.0f, 30.0f, 0.0f);
    if (sActiveCamController == sMainCamController) {
        Vec3f_SetComponentsDuplicate(&(sActiveCamController->camera)->unk_60.eye.x, 100.0f, 30.0f, 0.0f);
    } else {
        Vec3f_SetComponentsDuplicate(&(sActiveCamController->camera)->unk_60.eye.x, -100.0f, 30.0f, 0.0f);
    }
}

/* Empty camera stage callback occupying slot 0 of camera sequence 23. */
void BattleAnim_ModelDispatch_162(u8 *arg0, s32 arg1) {}

/* Empty camera stage callback occupying slot 1 of camera sequence 23. */
void BattleAnim_ModelDispatch_163(u8 *arg0, s32 arg1) {}

/* Initializes the battle-end celebration camera using preset 0x23 for Onix (0x5F) or Lugia (0xF9) and preset 0x22 otherwise, starting at 70-degree FOV. */
void BattleCam_InitBattleEndWideShot(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    if (arg1->displayObject.modelId == 0x5F) {
        sActiveCamController->unk_98 = 0x23;
    } else if (arg1->displayObject.modelId == 0xF9) {
        sActiveCamController->unk_98 = 0x23;
    } else {
        sActiveCamController->unk_98 = 0x22;
    }
    BattleCam_ApplyPresetWithFaintHeight(arg0, arg1, sActiveCamController->unk_98);
    arg0->unk_24.fovy = 70.0f;
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}

/* Smoothly narrows vertical FOV toward 45.0 while orbiting the camera around the victorious Pokémon's base anchor. */
void BattleCam_UpdateBattleEndZoomOut(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_ApproachF(&arg0->unk_24.fovy, 45.0f, 0.02f);
    BattleCam_UpdateOrbitAroundAnchor(arg0, arg1);
}
/* Sets a fixed 45-degree FOV arena-wide camera at eye (-323, 394, 268) looking at (0, 180, 0) if either side is flying or (0, 40, 0) otherwise. */
void BattleCam_SetFixedArenaWideShot(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    arg0->unk_24.fovy = 45.0f;
    BattleAnim_PrepareBothActorsForCamera(arg0, arg1);
    sActiveCamController->unk_90 = 0x222;
    sActiveCamController->unk_92 = 0;
    sActiveCamController->unk_74 = 500.0f;
    if ((sActiveSnapshotPtr->sides[0].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0 ||
        (sActiveSnapshotPtr->sides[1].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0) {
        Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, 0.0f, 180.0f, 0.0f);
    } else {
        Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, 0.0f, 40.0f, 0.0f);
    }
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.eye.x, -323.0f, 394.0f, 268.0f);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Initializes a low-angle 500-unit stadium orbit around arena center (0, 40, 0), tilting up to (0, 180, 0) with rotationX -0x888 if either side is flying. */
void BattleCam_InitLowArenaOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    arg0->unk_24.fovy = 45.0f;
    BattleAnim_PrepareBothActorsForCamera(arg0, arg1);
    sActiveCamController->unk_90 = 0x222;
    sActiveCamController->unk_92 = 0;
    sActiveCamController->unk_74 = 500.0f;
    if ((sActiveSnapshotPtr->sides[0].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) ||
        (sActiveSnapshotPtr->sides[1].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING)) {
        Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, 0.0f, 180.0f, 0.0f);
        sActiveCamController->unk_90 = (s16)-0x888;
    } else {
        Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, 0.0f, 40.0f, 0.0f);
    }
    Camera_ComputeEyeFromAngles(&arg0->unk_60.at, &arg0->unk_60.eye, sActiveCamController->unk_74,
                                sActiveCamController->unk_90, (s32)sActiveCamController->unk_92);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Advances the low-angle stadium orbit by rotationY += 0xE8 per frame and clamps camera eye.y >= 10.0. */
void BattleCam_UpdateLowArenaOrbit(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    BattleCameraController *temp_v0;

    temp_v0 = BattleCam_GetController(arg0);
    sActiveCamController = temp_v0;
    temp_v0->unk_92 = (s16)(temp_v0->unk_92 + 0xE8);
    Camera_ComputeEyeFromAngles(&arg0->unk_60.at, &arg0->unk_60.eye, sActiveCamController->unk_74,
                                sActiveCamController->unk_90, (s32)(sActiveCamController->unk_92));
    if ((f64)(arg0->unk_60.eye.y) <= 10.0) {
        arg0->unk_60.eye.y = 10.0f;
    }
}
/* Initializes a high-angle 550-unit stadium orbit (rotationX = 0x1C70) around arena center (0, 180, 0) if flying or (0, 40, 0) otherwise. */
void BattleCam_InitHighArenaOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    arg0->unk_24.fovy = 45.0f;
    BattleAnim_PrepareBothActorsForCamera(arg0, arg1);
    sActiveCamController->unk_90 = 0x1C70;
    sActiveCamController->unk_92 = 0;
    sActiveCamController->unk_74 = 550.0f;
    if ((sActiveSnapshotPtr->sides[0].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) ||
        (sActiveSnapshotPtr->sides[1].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING)) {
        Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, 0.0f, 180.0f, 0.0f);
    } else {
        Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, 0.0f, 40.0f, 0.0f);
    }
    Camera_ComputeEyeFromAngles(&arg0->unk_60.at, &arg0->unk_60.eye, sActiveCamController->unk_74,
                                sActiveCamController->unk_90, (s32)sActiveCamController->unk_92);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Advances the high-angle stadium orbit by rotationY += 0xE8 per frame around the arena center. */
void BattleCam_UpdateHighArenaOrbit(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    BattleCameraController *temp_v0;

    temp_v0 = BattleCam_GetController(arg0);
    sActiveCamController = temp_v0;
    temp_v0->unk_92 = (s16)(temp_v0->unk_92 + 0xE8);
    Camera_ComputeEyeFromAngles(&arg0->unk_60.at, &arg0->unk_60.eye, sActiveCamController->unk_74,
                                sActiveCamController->unk_90, (s32)(sActiveCamController->unk_92));
}
/* Initializes a mid-angle 550-unit stadium orbit (rotationX = 0x9F4, negated if flying) around arena center. */
void BattleCam_InitEllipticArenaOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    arg0->unk_24.fovy = 45.0f;
    BattleAnim_PrepareBothActorsForCamera(arg0, arg1);
    sActiveCamController->unk_90 = 0x9F4;
    sActiveCamController->unk_92 = 0;
    sActiveCamController->unk_74 = 550.0f;
    if ((sActiveSnapshotPtr->sides[0].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) ||
        (sActiveSnapshotPtr->sides[1].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING)) {
        Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, 0.0f, 180.0f, 0.0f);
        sActiveCamController->unk_90 = (s16)-0x9F4;
    } else {
        Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, 0.0f, 40.0f, 0.0f);
    }
    Camera_ComputeEyeFromAngles(&arg0->unk_60.at, &arg0->unk_60.eye, sActiveCamController->unk_74,
                                sActiveCamController->unk_90, (s32)sActiveCamController->unk_92);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Advances the mid-angle stadium orbit by rotationY += 0xE8 per frame and scales eye.z by 0.6 to trace an elliptical path. */
void BattleCam_UpdateEllipticArenaOrbit(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    BattleCameraController *temp_v0;

    temp_v0 = BattleCam_GetController(arg0);
    sActiveCamController = temp_v0;
    temp_v0->unk_92 = (s16)(temp_v0->unk_92 + 0xE8);
    Camera_ComputeEyeFromAngles(&arg0->unk_60.at, &arg0->unk_60.eye, sActiveCamController->unk_74,
                                sActiveCamController->unk_90, (s32)(sActiveCamController->unk_92));
    arg0->unk_60.eye.z = (f32)((f64)(arg0->unk_60.eye.z) * 0.599999999999999978);
}
/* mkdraft:BattleCam_SetArenaFixedCamera begin */
void BattleCam_SetArenaFixedCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    arg0->unk_24.fovy = (f32)sArenaFixedCameras[sBattleArenaId].fovy;
    BattleAnim_PrepareBothActorsForCamera(arg0, arg1);
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.at.x, (f32)sArenaFixedCameras[sBattleArenaId].at.x,
                                 (f32)sArenaFixedCameras[sBattleArenaId].at.y,
                                 (f32)sArenaFixedCameras[sBattleArenaId].at.z);
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.eye.x, (f32)sArenaFixedCameras[sBattleArenaId].eye.x,
                                 (f32)sArenaFixedCameras[sBattleArenaId].eye.y,
                                 (f32)sArenaFixedCameras[sBattleArenaId].eye.z);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* mkdraft:BattleCam_SetArenaFixedCamera end */

/* Applies the active preset then places the camera eye level (rotationX = 0) at half the preset distance in preparation for a reveal pull-back. */
void BattleCam_InitHalfDistanceLevelShot(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    BattleCam_ApplyPresetWithFaintHeight(arg0, arg1, (sActiveCamController = BattleCam_GetController(arg0))->unk_98);
    BattleCam_LoadOrbitPreset(arg0, arg1, sActiveCamController, arg1->displayObject.unk_01E.y);
    Camera_ComputeEyeFromAngles(&sActiveCamController->unk_50, &arg0->unk_60.eye, sActiveCamController->unk_74 / (f32)2, 0,
                                sActiveCamController->unk_92);
    sActiveCamController->unk_3C = 0;
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Configures single-actor visibility and holds the current camera eye position at 45-degree FOV to begin Poké Ball recall tracking. */
void BattleCam_InitRecallHold(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_PrepareSoloActorForCamera(arg0, arg1);
    BattleCam_HoldCurrentEye(arg0, arg1, sActiveCamController->unk_98);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Shows the acting Pokémon while hiding its opponent (BattleAnim_PrepareSoloActorForCamera) and applies the selected camera preset with faint height support. */
void BattleCam_InitSingleActorPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_PrepareSoloActorForCamera(arg0, arg1);
    BattleCam_ApplyPresetWithFaintHeight(arg0, arg1, sActiveCamController->unk_98);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Resets the fainting Pokémon's transform and scale (BattleAnim_ResetSoloActorForCamera) and applies the selected camera preset without the fainted Y=50 override. */
void BattleCam_InitFaintPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_ResetSoloActorForCamera(arg0, arg1);
    BattleCam_ApplyPresetDirect(arg0, arg1, sActiveCamController->unk_98);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Hides the foreground actor (BattleAnim_HideActorAndShowOpponent) and initializes the 35-degree over-the-shoulder shot aimed at the opponent. */
void BattleCam_InitOverShoulderShot(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_HideActorAndShowOpponent(arg1);
    BattleCam_SetupOverShoulderShot(arg0, arg1, 0);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Ensures both Pokémon are visible with Minimize scaling applied (BattleAnim_PrepareBothActorsForCamera) and applies the selected camera preset. */
void BattleCam_InitBothActorsPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_PrepareBothActorsForCamera(arg0, arg1);
    BattleCam_ApplyPresetWithFaintHeight(arg0, arg1, sActiveCamController->unk_98);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Shows both Pokémon, refreshes opponent action flags (BattleAnim_PrepareOpponentForCamera), and aims the camera directly at the actor's live bone anchor. */
void BattleCam_InitLiveAnchorPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_PrepareOpponentForCamera(arg0, arg1);
    BattleCam_ApplyLiveAnchorPreset(arg0, arg1, sActiveCamController->unk_98);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Shows both Pokémon, resets the opponent to idle (BattleAnim_PrepareFlyCameraActors), and holds the current camera eye for Fly ascent. */
void BattleCam_InitFlyAscentHold(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_PrepareFlyCameraActors(arg0, arg1);
    BattleCam_HoldCurrentEye(arg0, arg1, sActiveCamController->unk_98);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}
/* Resets both Pokémon positions, hides non-Diglett/Dugtrio actors at Y=30 (BattleAnim_PrepareDigEmergeCameraActors), and holds the current camera eye for Dig emergence. */
void BattleCam_InitDigEmergeHold(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_PrepareDigEmergeCameraActors(arg0, arg1);
    BattleCam_HoldCurrentEye(arg0, arg1, sActiveCamController->unk_98);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}

/* Applies a BattleCameraPreset using raw model offsets (BattleCam_ApplyRawOffsetPreset) without altering actor visibility. */
void BattleCam_InitRawOffsetPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleCam_ApplyRawOffsetPreset(arg0, arg1, sActiveCamController->unk_98);
    sActiveCamController->stages[sActiveCamStageIndex].update = sCameraStageNoop;
}

/* Blends vertical FOV toward target, tracks the actor's bone anchor, orbits around the target or base anchor depending on preset table sCamTargetOrbitPresets, and applies camera shake. */
void BattleCam_UpdateStandardTracking(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_ApproachF(&arg0->unk_24.fovy, sActiveCamController->unk_88, 0.05f);
    if (BattleScene_U16ArrayContains(arg1->unk_61F, sCamLockedFacingTransforms, 8) == 0) {
        BattleCam_TrackActorTarget(arg0, arg1);
    }
    if (BattleScene_U16ArrayContains((u16) sActiveCamController->unk_98, sCamTargetOrbitPresets, 0x1C) != 0) {
        BattleCam_UpdateOrbitAroundTarget(arg0, arg1);
    } else {
        BattleCam_UpdateOrbitAroundAnchor(arg0, arg1);
    }
    BattleAnim_UpdateCameraWave(arg0, (s32)arg1);
}

/* Blends FOV, tracks the fainting Pokémon's bone anchor via deadzone curves (BattleCam_TrackActorWithDeadzone), and pulls the camera eye back to 1.3x orbit distance. */
void BattleCam_UpdateFaintTracking(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_ApproachF(&arg0->unk_24.fovy, sActiveCamController->unk_88, 0.05f);
    BattleCam_TrackActorWithDeadzone(arg0, arg1);
    BattleCam_LoadOrbitPreset(arg0, arg1, sActiveCamController, arg1->displayObject.unk_01E.y);
    BattleCam_ApproachWideOrbitEye(arg0, arg1, sActiveCamController, &arg0->unk_60.at);
}

/* Blends FOV, tracks the recalled Pokémon while at.y > 10.0 (else clamping to 10.0), and pulls the camera eye back to 1.3x orbit distance. */
void BattleCam_UpdateRecallTracking(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_ApproachF(&arg0->unk_24.fovy, sActiveCamController->unk_88, 0.05f);
    if (10.0f < arg0->unk_60.at.y) {
        BattleCam_TrackActorTarget(arg0, arg1);
    } else {
        arg0->unk_60.at.y = 10.0f;
    }
    BattleCam_LoadOrbitPreset(arg0, arg1, sActiveCamController, arg1->displayObject.unk_01E.y);
    BattleCam_ApproachWideOrbitEye(arg0, arg1, sActiveCamController, &arg0->unk_60.at);
}

/* Blends FOV, tracks the sent-out Pokémon, and smoothly raises camera orbit rotationX toward 0xAAA during the reveal shot. */
void BattleCam_UpdateRevealOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    sActiveCamController = BattleCam_GetController(arg0);
    BattleAnim_ApproachF(&arg0->unk_24.fovy, sActiveCamController->unk_88, 0.05f);
    BattleCam_TrackActorTarget(arg0, arg1);
    BattleCam_ApproachElevatedOrbit(arg0, arg1, sActiveCamController, &arg0->unk_60.at);
}

#ifdef VERSION_JP
/* In the JP version these two files are one object: its .rodata has no break between them. */
#include "fragment79_380210.c"
#endif
