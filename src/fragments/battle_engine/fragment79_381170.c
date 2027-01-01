#include "global.h"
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

extern s32 Audio_FadeOutPlayer1Slow(void);
extern void BattleAnim_StopAllEffects(s32);
extern void Audio_PlayVoiceCue(s32, s16, s16, s32, s32);
extern Vec3f sAudioArenaOrigin;
extern Vec3f sAudioReferencePoint;
extern void _bzero(BattleMonRuntime *, s32);

/* Allocates and zero-initializes both ActivePokemon runtime objects, binds their battle team pointers, and allocates sBattleSceneDebugState. */
void BattleAnim_AllocateSideObjects(void) {
    sBattleActors[0] = main_pool_alloc(2040, 0);
    sBattleActors[1] = main_pool_alloc(2040, 0);
    _bzero(sBattleActors[0], 2040);
    _bzero(sBattleActors[1], 2040);
    sSide0BattleActor = sBattleActors[0];
    sSide1BattleActor = sBattleActors[1];
    sSide0BattleActor->unk_66C = sBattleActiveMons[0];
    sSide1BattleActor->unk_66C = sBattleActiveMons[1];
    sSide0BattleActor->teamRoster = sBattleTeams[0];
    sSide0BattleActor->unk_674 = sBattleActivePartyMons[0];
    sSide1BattleActor->teamRoster = sBattleTeams[1];
    sSide1BattleActor->unk_674 = sBattleActivePartyMons[1];
    sBattleSceneDebugState = main_pool_alloc(148, 0);
}

/* Resolves camera preset selector arg1 onto controller unk_98, randomly picking from preset pools for selectors 40 through 50. */
void BattleAnim_SelectCameraPreset(BattleCameraController *arg0, u16 arg1) {
    s32 selector = arg1;
    switch (selector) {
    case 40: arg0->unk_98 = sCamPresetPoolStandard[Math_NextLcg() % 6]; break;
    case 41: arg0->unk_98 = sCamPresetPoolAngled[Math_NextLcg() % 4]; break;
    case 42: arg0->unk_98 = sCamPresetPoolForwardLead[Math_NextLcg() % 6]; break;
    case 43: arg0->unk_98 = sCamPresetPoolForwardAngled[Math_NextLcg() % 4]; break;
    case 44: arg0->unk_98 = sCamPresetPoolSweepIn[Math_NextLcg() % 3]; break;
    case 45: arg0->unk_98 = sCamPresetPoolHighForward[Math_NextLcg() % 3]; break;
    case 46: arg0->unk_98 = sCamPresetPoolLowStandard[Math_NextLcg() % 3]; break;
    case 47: arg0->unk_98 = sCamPresetPoolSideStandard[Math_NextLcg() % 3]; break;
    case 48: arg0->unk_98 = sCamPresetPoolSideForward[Math_NextLcg() % 3]; break;
    case 49: arg0->unk_98 = sCamPresetPoolBreathAttack[Math_NextLcg() % 4]; break;
    case 50: arg0->unk_98 = sCamPresetPoolBreathTarget[Math_NextLcg() % 3]; break;
    default: arg0->unk_98 = selector; break;
    }
}

/* Resets the actor frame timer, clears the battle snapshot hold duration, and clears active actor model transform state. */
void BattleAnim_FinishActorAction(ActivePokemon *arg0) {
    arg0->unk_7E8 = 0;
    BattleSnapshot_SetDuration(0);
    BattleAnim_ClearActorTransformState(arg0);
}

/* Stops active move particle and sprite effects via effect-cleanup mode 1. */
void BattleAnim_ClearActiveEffects(void) {
    BattleAnim_StopAllEffects(1);
}
/* Empty alignment padding stub following BattleAnim_ClearActiveEffects. */
void func_84111C1C_padding(void) {}

/* Stops active move visual effects and starts a slow fade-out on audio player 1. */
void BattleAnim_ClearEffectsAndFadeSfx(void) {
    (void)BattleAnim_StopAllEffects(1);
    (void)Audio_FadeOutPlayer1Slow();
}

/* Stops transient visual effects via effect-cleanup mode 0 without fading audio. */
void BattleAnim_ClearTransientEffects(void) {
    BattleAnim_StopAllEffects(0);
}

/* Returns 1 if the actor model has no event tracks or belongs to the nine species in sFullSleepAnimSpecies that use full sleep animations. */
s32 BattleAnim_UsesFullSleepAnim(ActivePokemon *arg0) {
    u8 *result;
    unk_func_800384C0 *v0;

    v0 = arg0->displayObject.unk_000.unk_0C;
    result = v0->unk_2C(0, 0);
    if ((result[5] - 1 < 0) || (BattleScene_U16ArrayContains((u16) arg0->displayObject.modelId, sFullSleepAnimSpecies, 0x12) != 0)) {
        return 1;
    }
    return 0;
}

/* Returns 1 if the actor model has no event tracks or belongs to the nine species in sSkipEventTrackSpecies whose event track frame updates are skipped. */
s32 BattleAnim_ShouldSkipEventTrack(ActivePokemon *arg0) {
    u8 *result;
    unk_func_800384C0 *v0;

    v0 = arg0->displayObject.unk_000.unk_0C;
    result = v0->unk_2C(0, 0);
    if ((result[5] - 1 < 0) || (BattleScene_U16ArrayContains((u16) arg0->displayObject.modelId, sSkipEventTrackSpecies, 0x12) != 0)) {
        return 1;
    }
    return 0;
}

/* Sets the actor display object animation index from either the Substitute doll resource (model 0xFC) or the actor species resource. */
void BattleAnim_SetActorAnimation(ActivePokemon *arg0, s32 arg1) {
    if (arg0->unk_658 == 0xFC) {
        ModelAnim_SetResourceAnimation(sSubstituteModelContext, &arg0->displayObject, arg1);
    } else {
        ModelAnim_SetResourceAnimation(arg0->unk_5C0, &arg0->displayObject, arg1);
    }
}

/* Triggers the species voice cue for grounded or airborne pose and sets the actor animation frame to arg1. */
void BattleAnim_SetActorFrameWithVoice(ActivePokemon *arg0, s32 arg1) {
    if ((arg0->displayObject.unk_024.y) == 0.0f) {
        Audio_PlayVoiceCue(BattleActor_GetSideIndex(arg0) & 0xFF, (arg0->displayObject.modelId), (arg0->displayObject.unk_040.unk_00), 0, arg1);
    } else {
        Audio_PlayVoiceCue(BattleActor_GetSideIndex(arg0) & 0xFF, (arg0->displayObject.modelId), (arg0->displayObject.unk_040.unk_00), 1, arg1);
    }
    ModelAnim_SetFrame(&arg0->displayObject, (s16) arg1);
}

/* Sets the actor facial/eyelid event track to arg1 unless the event track is currently paused. */
void BattleAnim_SetActorEventTrack(ActivePokemon *arg0, s32 arg1) {
    if ((arg0->displayObject.unk_054.unk_02 & 1) == 0) {
        ModelAnim_SetEventTrack(&arg0->displayObject, arg1);
    }
}


/* Sets the actor event track frame to arg1 unless paused or skipped for the species. */
void BattleAnim_SetActorEventFrame(ActivePokemon *arg0, s32 arg1) {
    if (!((arg0->displayObject.unk_054.unk_02) & 1) && (BattleAnim_ShouldSkipEventTrack(arg0) == 0)) {
        ModelAnim_SetEventFrame(&arg0->displayObject, arg1);
    }
}

/* Detaches a completed actor event track when the Pokemon is neither paused, frozen, asleep, nor exempted by species. */
void BattleAnim_ClearFinishedEventTrack(ActivePokemon *arg0) {
    u16 flags;
    if ((arg0->displayObject.unk_054.unk_02 & 1) != 0) return;
    if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status == 32) return;
    if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) != 0) return;
    if (BattleAnim_UsesFullSleepAnim(arg0) != 0) return;
    if (BattleAnim_ShouldSkipEventTrack(arg0) != 0) return;
    flags = arg0->unk_7F4;
    if ((flags & 2) == 0 && (flags & 1) == 0 &&
        arg0->displayObject.unk_054.unk_04 != 0 && ModelAnim_IsEventTrackDone(&arg0->displayObject) != 0) {
        ModelAnim_SetEventTrack(&arg0->displayObject, -1);
    }
}

/* Returns 1 if the actor has no active event track or its current event track has finished playing. */
s32 BattleAnim_IsEventTrackComplete(ActivePokemon *arg0) {
    if ((arg0->displayObject.unk_054.unk_04) == 0) {
        return 1;
    }
    if (ModelAnim_IsEventTrackDone(&arg0->displayObject) != 0) {
        return 1;
    }
    return 0;
}

/* Pauses the actor display object event track by setting its pause flag. */
void BattleAnim_PauseActorEventTrack(ActivePokemon *arg0) {
    func_8003EF60(arg0);
}

/* Plays a sleeping target hit reaction animation from frame 0, using animation 7 for Voltorb, Weezing, and Crobat or cue 254 otherwise. */
void BattleAnim_PlaySleepingHitAnim(ActivePokemon *arg0) {
    s16 temp = arg0->displayObject.modelId;
    if (temp == 0x64) {
        BattleAnim_SetActorAnimation(arg0, 7);
    } else if (temp == 0x6E) {
        BattleAnim_SetActorAnimation(arg0, 7);
    } else if (temp == 0xA9) {
        BattleAnim_SetActorAnimation(arg0, 7);
    } else {
        BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[254].unk_00);
    }
    BattleAnim_SetActorFrameWithVoice(arg0, 0);
}

/* Empty per-actor post-update stub called every frame for both sides. */
void func_841120A4(ActivePokemon *arg0) {}

/* Starts cue record arg1 on the actor at a frame offset aligned so the animation finishes after arg2 frames. */
void BattleAnim_PlayRecordAlignedFrame(ActivePokemon *arg0, s32 arg1, s32 arg2) {
    s32 pad;

    BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[arg1].unk_00);
    BattleAnim_SetActorEventTrack(arg0, arg0->animationRecords[arg1].unk_01);
    BattleAnim_SetActorFrameWithVoice(arg0, (((arg2 / arg0->displayObject.unk_040.unk_04->unk_0A) + 1) *
        arg0->displayObject.unk_040.unk_04->unk_0A) - arg2);
}

/* Plays cue record arg1 (animation and event track from unk_2D4) on the actor starting from frame 0. */
void BattleAnim_PlayActorCueRecord(ActivePokemon *arg0, s32 arg1) {
    BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[arg1].unk_00);
    BattleAnim_SetActorEventTrack(arg0, arg0->animationRecords[arg1].unk_01);
    BattleAnim_SetActorFrameWithVoice(arg0, 0);
    BattleAnim_SetActorEventFrame(arg0, 0);
}

/* Sets an actor display object animation ID, event track ID, and both animation and event track frames to frame. */
void BattleAnim_SetAnimationAndFrame(ActivePokemon *arg0, s32 animation, s32 event, s32 frame) {
    BattleAnim_SetActorAnimation(arg0, animation);
    BattleAnim_SetActorEventTrack(arg0, event);
    BattleAnim_SetActorFrameWithVoice(arg0, frame);
    BattleAnim_SetActorEventFrame(arg0, frame);
}

/* mkdraft:BattleAnim_PlayActorCueAtFrame begin */
void BattleAnim_PlayActorCueAtFrame(ActivePokemon *arg0, s32 arg1, s32 arg2) {
    BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[arg1].unk_00);
    BattleAnim_SetActorEventTrack(arg0, (u8)arg0->animationRecords[arg1].unk_01);
    BattleAnim_SetActorFrameWithVoice(arg0, arg2);
    BattleAnim_SetActorEventFrame(arg0, arg2);
}
/* mkdraft:BattleAnim_PlayActorCueAtFrame end */

/* Resumes an actor event track, re-enables model animation playback flag 0x20, and clears the active event track. */
void BattleAnim_ResumeActorAnimation(ActivePokemon *arg0) {
    ModelAnim_ResumeEventTrack(&arg0->displayObject);
    arg0->displayObject.unk_000.unk_02 = arg0->displayObject.unk_000.unk_02 | 0x20;
    ModelAnim_SetEventTrack(&arg0->displayObject, -1);
    ModelAnim_SetEventFrame(&arg0->displayObject, 0);
}

/* Starts the sleep cue (record 261) on the actor, playing the full animation for exempted species or only the eyelid event track otherwise. */
void BattleAnim_StartSleepAnimation(ActivePokemon *arg0) {
    if (BattleAnim_UsesFullSleepAnim(arg0) != 0) {
        BattleAnim_PlayActorCueRecord(arg0, 0x105);
    } else {
        arg0->unk_7F4 |= 1;
        BattleAnim_SetActorEventTrack(arg0, (u8)arg0->animationRecords[261].unk_01);
    }
}

/* mkdraft:BattleAnim_ApplySleepPose begin */
void BattleAnim_ApplySleepPose(ActivePokemon *arg0) {
    if (BattleAnim_UsesFullSleepAnim(arg0) != 0) {
        BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[261].unk_00);
        if (arg0->displayObject.modelId == 0x6E) {
            BattleAnim_SetActorEventTrack(arg0, arg0->animationRecords[261].unk_01);
            if (arg0->animationRecords[261].unk_01 >= 0) {
                BattleAnim_SetActorEventFrame(arg0, (arg0->displayObject.unk_054.unk_04)->unk_0A - 1);
            }
        }
        if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
            BattleAnim_SetActorFrameWithVoice(arg0, 0);
        }
    } else {
        arg0->unk_7F4 |= 1;
        BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[261].unk_00);
        BattleAnim_SetActorEventTrack(arg0, arg0->animationRecords[261].unk_01);
        if (arg0->animationRecords[261].unk_01 >= 0) {
            BattleAnim_SetActorEventFrame(arg0, (arg0->displayObject.unk_054.unk_04)->unk_0A - 1);
        }
    }
}
/* mkdraft:BattleAnim_ApplySleepPose end */

/* Rewinds the sleep animation to frame 0 when finished for species that use a full-body sleep animation. */
s32 BattleAnim_LoopFullSleepAnim(ActivePokemon *arg0) {
    if (BattleAnim_UsesFullSleepAnim(arg0)) {
        if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
            BattleAnim_SetActorFrameWithVoice(arg0, 0);
        }
        return 0;
    }
    return 0;
}

/* Freezes the actor in place on its freeze frame (0 for sFreezeFrameZeroSpecies species or Substitute, 6 otherwise), clearing playback flag 0x20 and pausing event tracks. */
void BattleAnim_ApplyFreezePose(ActivePokemon *arg0) {
    ActivePokemon *self = arg0;
    if (self->displayObject.modelId == 0xFC) {
        BattleAnim_SetActorAnimation(self, (self->animationRecords)[251].unk_00);
        BattleAnim_SetActorFrameWithVoice(self, 0);
        self->displayObject.unk_000.unk_02 &= 0xFFDF;
        BattleAnim_PauseActorEventTrack(arg0);
        self->unk_7F4 |= 2;
        return;
    }
    BattleAnim_SetActorAnimation(self, (self->animationRecords)[254].unk_00);
    BattleAnim_SetActorEventTrack(self, (u8)self->animationRecords[254].unk_01);
    if (BattleScene_U16ArrayContains((u16) self->displayObject.modelId, sFreezeFrameZeroSpecies, 10) != 0) {
        BattleAnim_SetActorFrameWithVoice(self, 0);
        BattleAnim_SetActorEventFrame(self, 0);
    } else {
        BattleAnim_SetActorFrameWithVoice(self, 6);
        BattleAnim_SetActorEventFrame(self, 6);
    }
    self->displayObject.unk_000.unk_02 &= 0xFFDF;
    BattleAnim_PauseActorEventTrack(arg0);
    self->unk_7F4 |= 2;
}

/* Sets bit 0 of sActiveSnapshotPtr->flags to notify the battle engine that the current animation reached its primary synchronization point. */
void BattleAnim_SignalPrimaryEventFlag(ActivePokemon *arg0) {
    sActiveSnapshotPtr->flags |= 1;
}

/* Sets bit 2 of sActiveSnapshotPtr->flags to notify the battle engine that the current animation reached its secondary synchronization point. */
void BattleAnim_SignalSecondaryEventFlag(ActivePokemon *arg0) {
    sActiveSnapshotPtr->flags |= 4;
}

/* Empty stub function. */
void func_8411259C(void) {
}

/* Clears all seven presentation callback slots on an actor to the empty callback stub sActorCallbackNoop. */
void BattleAnim_ResetActorCallbacks(ActivePokemon *arg0) {
    s32 i;

    for (i = 0; i < 7; i++) {
        arg0->unk_5C8[i] = sActorCallbackNoop;
    }
}

// Sets an actor's seven presentation callbacks to set arg1 of sActorCallbackSetTable. Set 2 is "<user> used <move>!" on the user's
// actor (the move's animation follows: set 4 attacks, BattleAnim_BeginMoveAnimation; set 9 stat changes, ...).
void BattleAnim_SetActorCallbackSet(ActivePokemon *arg0, s32 arg1) {
    void (**temp_v0)(ActivePokemon *);

    temp_v0 = sActorCallbackSetTable[arg1];
    arg0->unk_5C8[0] = temp_v0[0];
    arg0->unk_5C8[1] = temp_v0[1];
    arg0->unk_5C8[2] = temp_v0[2];
    arg0->unk_5C8[3] = temp_v0[3];
    arg0->unk_5C8[4] = temp_v0[4];
    arg0->unk_5C8[5] = temp_v0[5];
    arg0->unk_5C8[6] = temp_v0[6];
}

/* Executes all seven active presentation callbacks on actor arg0 in order and increments the actor frame counter unk_7E8. */
void BattleAnim_RunObjectCallbacks(ActivePokemon *arg0) {
    for (sActiveActorCallbackSlot = 0; sActiveActorCallbackSlot < 7; sActiveActorCallbackSlot++) {
        arg0->unk_5C8[sActiveActorCallbackSlot](arg0);
    }
    (arg0->unk_7E8)++;
}

/* Clears the opposing actor's callbacks and resets it to its idle animation cue (record 251). */
void BattleAnim_ResetOpponentToIdle(ActivePokemon *arg0) {
    BattleAnim_ResetActorCallbacks(BattleActor_GetOpponent(arg0));
    BattleAnim_PlayActorCueRecord(BattleActor_GetOpponent(arg0), 0xFB);
}

/* Copies species camera/bounding dimensions and resting height from the loaded species metrics record arg0->metricsData onto actor fields. */
void BattleAnim_CopySpeciesMetrics(ActivePokemon *arg0) {
    unk_D_84193E38 *temp_v0;

    temp_v0 = arg0->metricsData;
    arg0->unk_644 = temp_v0->unk_20;
    arg0->unk_640 = temp_v0->unk_1C;
    arg0->unk_654 = temp_v0->unk_0C;
    arg0->unk_64C = temp_v0->unk_04;
    arg0->unk_650 = temp_v0->unk_08;
    arg0->unk_654 = temp_v0->unk_0C;
    arg0->unk_634.x = temp_v0->unk_10;
    arg0->unk_634.y = temp_v0->unk_14;
    arg0->unk_634.z = temp_v0->unk_18;
    arg0->unk_648 = temp_v0->unk_14;
}

extern u8 *sSpeciesCueArchive;
/* DMAs the 5600-byte move-animation cue table for species arg0->unk_658 from ROM into the actor side's slot in sSpeciesCueTableBuffer. */
void BattleAnim_LoadModelResource(ActivePokemon *arg0) {
    u8 *start;
    u8 *end;
    s32 *entry;
    entry = ((s32 (*)[4])sSpeciesCueArchive)[arg0->unk_658];
    start = (u8 *)(entry[0] + *(s32 *)(sSpeciesCueArchive + 4));
    end = start + entry[1];
    Dma_ReadRomChunks(sSpeciesCueTableBuffer + BattleActor_GetSideIndex(arg0) * 5600, start, end, 0);
    arg0->animationRecords = (unk_D_84191210 *)(sSpeciesCueTableBuffer + BattleActor_GetSideIndex(arg0) * 5600);
}

/* Wrapper that loads the species animation cue table during initial actor setup. */
void BattleAnim_LoadInitialCueTable(ActivePokemon *arg0) {
    BattleAnim_LoadModelResource(arg0);
}

/* mkdraft:BattleAnim_InitActorAfterimages begin */

/* Attaches and initializes both hidden afterimage display objects for an actor during initial battle setup. */
void BattleAnim_InitActorAfterimages(ActivePokemon *arg0) {
    s32 index;
    s32 i;
    S1_unk_D_86002F58_004_000 *elem;

    for (i = 0; i < 2; i++) {
        elem = &arg0->afterimages[i].displayObject;
        ModelRenderer_AttachDisplayObject(elem);
        ModelRenderer_ClearDisplayObject(elem);
        Model_InitDisplayObject(elem, 0, arg0->unk_658, *arg0->unk_5C0->loadedModel->unknown08);
        index = BattleActor_GetSideIndex(arg0);
        SceneObject_SetModelVariant(&arg0->displayObject, arg0->displayObject.modelId, sActiveSnapshotPtr->sides[index].dvs);
        ModelAnim_SetResourceAnimation(arg0->unk_5C0, elem, 0);
        elem->unk_000.unk_02 &= ~0x40;
        elem->unk_000.unk_01 &= ~1;
    }
}
/* mkdraft:BattleAnim_InitActorAfterimages end */

/* Attaches an actor display object to the model renderer, initializes its species model and DV variant, and starts idle cue 251. */
void BattleAnim_AttachActorModel(ActivePokemon *arg0, ActivePokemon *arg1, s16 arg2) {
    s32 index;
    ModelRenderer_AttachDisplayObject(&arg1->displayObject);
    ModelRenderer_ClearDisplayObject(&arg1->displayObject);
    Model_InitDisplayObject(&arg1->displayObject, arg2, arg0->unk_658, *arg0->unk_5C0->loadedModel->unknown08);
    index = BattleActor_GetSideIndex(arg0);
    SceneObject_SetModelVariant(&arg1->displayObject, arg1->displayObject.modelId, sActiveSnapshotPtr->sides[index].dvs);
    ModelAnim_SetResourceAnimation(arg0->unk_5C0, &arg1->displayObject, arg0->animationRecords[251].unk_00);
    ModelAnim_SetEventTrack(&arg1->displayObject, (u8)arg0->animationRecords[251].unk_01);
}

/* Initializes an actor's already-attached display object with model ID arg1, geometry arg2, and its side's DV color variant. */
void BattleAnim_InitActorDisplayModel(ActivePokemon *arg0, s16 arg1, void *arg2) {
    s32 index;

    Model_InitDisplayObject(&arg0->displayObject, 0, arg1, arg2);
    index = BattleActor_GetSideIndex(arg0);
    SceneObject_SetModelVariant(&arg0->displayObject, arg1,
        sActiveSnapshotPtr->sides[index].dvs);
}

/* mkdraft:BattleAnim_RefreshActorAfterimages begin */

/* Reinitializes both afterimage display objects with the actor's newly loaded species model and DV variant while keeping them hidden. */
void BattleAnim_RefreshActorAfterimages(ActivePokemon *arg0) {
    s32 index;
    s32 i;
    S1_unk_D_86002F58_004_000 *elem;

    for (i = 0; i < 2; i++) {
        elem = &arg0->afterimages[i].displayObject;
        ModelRenderer_ClearDisplayObject(elem);
        Model_InitDisplayObject(elem, 0, arg0->unk_658, *arg0->unk_5C0->loadedModel->unknown08);
        index = BattleActor_GetSideIndex(arg0);
        SceneObject_SetModelVariant(elem, arg0->displayObject.modelId, sActiveSnapshotPtr->sides[index].dvs);
        ModelAnim_SetFrame(elem, 0);
        ModelAnim_SetResourceAnimation(arg0->unk_5C0, elem, 0);
        elem->unk_000.unk_02 &= ~0x40;
        elem->unk_000.unk_01 &= ~1;
    }
}
/* mkdraft:BattleAnim_RefreshActorAfterimages end */

/* Wrapper that reloads the species animation cue table when switching between normal and Substitute models. */
void BattleAnim_ReloadModelCueTable(ActivePokemon *arg0) {
    BattleAnim_LoadModelResource(arg0);
}

/* Swaps an actor's display model to the Substitute doll (model 252) unless Diglett/Dugtrio is underground, hiding active status VFX. */
void BattleAnim_LoadSpecialModel(ActivePokemon *arg0) {
    if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & 4) != 0) {
        if (arg0->unk_658 == 50 || arg0->unk_658 == 51) {
            return;
        }
    }
    if (arg0->unk_658 != 252) {
        arg0->unk_658 = 252;
        BattleAnim_ReloadModelCueTable(arg0);
        BattleAnim_LoadSpeciesTableRecords(arg0);
        ModelRenderer_ClearDisplayObject(&arg0->displayObject);
        BattleAnim_InitActorDisplayModel(arg0, 252, *sSubstituteModelContext->loadedModel->unknown08);
        BattleAnim_PlayActorCueRecord(arg0, 251);
        BattleAnim_CopySpeciesMetrics(arg0);
        func_841242C0();
        if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status == 0x20) {
            BattleAnim_HideOwnerStatusEffect(arg0, 1);
        }
        if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) != 0) {
            BattleAnim_HideOwnerStatusEffect(arg0, 2);
        }
        arg0->unk_7EA = 0;
    }
}

/* Restores an actor's display model from Substitute back to its active species unk_65C and restores active status VFX. */
void BattleAnim_RefreshSpeciesModel(ActivePokemon *arg0) {
    if (arg0->unk_658 == arg0->unk_65C) return;
    arg0->unk_658 = arg0->unk_65C;
    BattleAnim_ReloadModelCueTable(arg0);
    BattleAnim_LoadSpeciesTableRecords(arg0);
    ModelRenderer_ClearDisplayObject(&arg0->displayObject);
    BattleAnim_InitActorDisplayModel(arg0, arg0->unk_658, *arg0->unk_5C0->loadedModel->unknown08);
    if (arg0->unk_658 == 50 || arg0->unk_658 == 51) arg0->displayObject.unk_000.unk_02 &= ~0x40;
    BattleAnim_PlayActorCueRecord(arg0, 251);
    BattleAnim_CopySpeciesMetrics(arg0);
    func_841242C0();
    BattleActor_ResetStagePosition(arg0);
    if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status == 32) BattleAnim_ShowOwnerStatusEffect(arg0, 1);
    if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) != 0) BattleAnim_ShowOwnerStatusEffect(arg0, 2);
    arg0->unk_7EA = 0;
    arg0->unk_7F4 = 0;
}

/* Synchronizes both active Pokemon models with their snapshot Substitute flags, showing the doll or real species for each side. */
void BattleAnim_SyncBothSubstituteModels(void) {
    if ((sActiveSnapshotPtr->sides[0].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE) {
        BattleAnim_LoadSpecialModel(sSide0BattleActor);
    } else {
        BattleAnim_RefreshSpeciesModel(sSide0BattleActor);
    }
    if ((sActiveSnapshotPtr->sides[1].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE) {
        BattleAnim_LoadSpecialModel(sSide1BattleActor);
        return;
    }
    BattleAnim_RefreshSpeciesModel(sSide1BattleActor);
}

/* Synchronizes actor arg0's model with the acting side's snapshot Substitute flag. */
void BattleAnim_SyncActiveSubstituteModel(ActivePokemon *arg0) {
    s32 index;

    index = BattleActor_GetSideIndex(BattleDispatch_GetActorBySide(sActiveSnapshotPtr->actorSide));
    if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE) != 0) {
        BattleAnim_LoadSpecialModel(arg0);
        return;
    }
    BattleAnim_RefreshSpeciesModel(arg0);
}

/* Restores actor arg0 to its real species model if it is currently displaying the Substitute doll (model 0xFC). */
void BattleAnim_RestoreFromSubstitute(ActivePokemon *arg0) {
    if ((arg0->displayObject.modelId) == 0xFC) {
        BattleAnim_RefreshSpeciesModel(arg0);
    }
}

/* Unconditionally rebuilds an actor's display model, cues, species tables, camera alignment, and afterimages for species unk_65C. */
void BattleAnim_RebuildSpeciesModel(ActivePokemon *arg0) {
    arg0->unk_658 = arg0->unk_65C;
    BattleAnim_ReloadModelCueTable(arg0);
    BattleAnim_LoadSpeciesTableRecords(arg0);
    ModelRenderer_ClearDisplayObject(&arg0->displayObject);
    BattleAnim_InitActorDisplayModel(arg0, arg0->unk_658, *arg0->unk_5C0->loadedModel->unknown08);
    if (arg0->unk_658 == 0x32 || arg0->unk_658 == 0x33) {
        arg0->displayObject.unk_000.unk_02 &= 0xFFBF;
    }
    BattleAnim_PlayActorCueRecord(arg0, 0xFB);
    BattleAnim_CopySpeciesMetrics(arg0);
    func_841242C0();
    BattleActor_ResetStagePosition(arg0);
    if (sSide0BattleActor == arg0) {
        BattleThumbnail_RefreshActor(sSide0ThumbnailState->camera, arg0);
    } else {
        BattleThumbnail_RefreshActor(sSide1ThumbnailState->camera, arg0);
    }
    BattleAnim_RefreshActorAfterimages(arg0);
    arg0->unk_7EA = 0;
    arg0->unk_7F4 = 0;
}

/* Forwards an asynchronous species model load request with color/shiny parameters to the scene loader. */
void BattleAnim_RequestSpeciesModelLoad(SceneLoadContext *arg0, u16 arg1, Func80041FA0State arg2, s32 arg3) {
    SceneLoader_RequestModelLoad(arg0, arg1, arg2, arg3);
}

/* Assigns the loaded 0x20-byte species camera-offset table pointer to arg0->cameraData. */
void BattleAnim_SetActorCameraDataPtr(ActivePokemon *arg0, unk_D_84193DF8 *arg1) {
    arg0->cameraData = arg1;
}

/* Assigns the loaded 0x30-byte species model metrics table pointer to arg0->metricsData. */
void BattleAnim_SetActorMetricsDataPtr(ActivePokemon *arg0, unk_D_84193E38 *arg1) {
    arg0->metricsData = arg1;
}

/* Assigns the loaded 0x20-byte species auxiliary camera/entry table pointer to arg0->auxData. */
void BattleAnim_SetActorAuxDataPtr(ActivePokemon *arg0, unk_D_84193E98 *arg1) {
    arg0->auxData = arg1;
}

// Zero-valued absolute symbol in linker_scripts/us/pokegs.ld; the base built from
// it assembles to `lui $t8, 0; addiu $t8, $t8, 0`.
extern u8 _gp;
extern u8 D_49B780[];

/* DMAs four per-species ROM tables (anchor VFX 0x50, camera 0x20, metrics 0x30, and side-mirrored aux 0x20) for actor unk_658. */
void BattleAnim_LoadSpeciesTableRecords(ActivePokemon *arg0) {
    u8 *p1;
    s32 size1;
    u8 *p2;
    s32 size2;
    u8 *p3;
    s32 size3;
    u8 *p4;
    s32 size4;

    // p1..p4 are D_49B780 plus the low 24 bits of a table row's address.
    size1 = 0x30;
    p1 = (u8 *)((s32)&D_49B780 + (((s32)((arg0->unk_658 * size1 - size1) + &D_22E0)) & 0xFFFFFF));
    size2 = 0x20;
    p2 = (u8 *)((s32)&D_49B780 + (((s32)((arg0->unk_658 * size2 - size2) + &D_5730)) & 0xFFFFFF));
    size3 = 0x20;
    p3 = (u8 *)((s32)&D_49B780 + (((s32)((arg0->unk_658 * size3 - size3) + &_gp)) & 0xFFFFFF));
    size4 = 0x50;
    p4 = (u8 *)((s32)&D_49B780 + (((s32)((arg0->unk_658 * size4 - size4) + &D_8970)) & 0xFFFFFF));
    if (arg0 == sSide0BattleActor) {
        Dma_ReadRomChunks(sSpeciesSpecialCueAnchors[BattleActor_GetSideIndex(arg0)], p4, p4 + size4, 0);
        Dma_ReadRomChunks(&sSpeciesCloseUpCamData[BattleActor_GetSideIndex(arg0)], p3, p3 + size3, 0);
        Dma_ReadRomChunks(&sSpeciesMetricsData[BattleActor_GetSideIndex(arg0)], p1, p1 + size1, 0);
        if (arg0->unk_658 != 0xFC) {
            Dma_ReadRomChunks(&sSpeciesThumbnailFraming[BattleActor_GetSideIndex(arg0)], p2, p2 + size2, 0);
        }
    } else {
        Dma_ReadRomChunks(sSpeciesSpecialCueAnchors[BattleActor_GetSideIndex(arg0)], p4, p4 + size4, 0);
        Dma_ReadRomChunks(&sSpeciesCloseUpCamData[BattleActor_GetSideIndex(arg0)], p3, p3 + size3, 0);
        Dma_ReadRomChunks(&sSpeciesMetricsData[BattleActor_GetSideIndex(arg0)], p1, p1 + size1, 0);
        if (arg0->unk_658 != 0xFC) {
            Dma_ReadRomChunks(&sSpeciesThumbnailFraming[BattleActor_GetSideIndex(arg0)], p2, p2 + size2, 0);
            sSpeciesThumbnailFraming[BattleActor_GetSideIndex(arg0)].unk_08 *= -1.0f;
            sSpeciesThumbnailFraming[BattleActor_GetSideIndex(arg0)].unk_02 *= -1;
            if (sSpeciesThumbnailFraming[BattleActor_GetSideIndex(arg0)].unk_12 != 0x200) {
                p2 = (u8 *)((((s32)((sSpeciesThumbnailFraming[BattleActor_GetSideIndex(arg0)].unk_12 * 0x20 - 0x40) + &D_5730)) & 0xFFFFFF) + (s32)&D_49B780);
                Dma_ReadRomChunks(&sSpeciesThumbnailFraming[BattleActor_GetSideIndex(arg0)], p2, p2 + size2, 0);
            }
        }
    }
    arg0->unk_67C = sSpeciesSpecialCueAnchors[BattleActor_GetSideIndex(arg0)];
    BattleAnim_SetActorCameraDataPtr(arg0, &sSpeciesCloseUpCamData[BattleActor_GetSideIndex(arg0)]);
    BattleAnim_SetActorMetricsDataPtr(arg0, &sSpeciesMetricsData[BattleActor_GetSideIndex(arg0)]);
    if (arg0->unk_658 != 0xFC) {
        BattleAnim_SetActorAuxDataPtr(arg0, &sSpeciesThumbnailFraming[BattleActor_GetSideIndex(arg0)]);
    }
}

/* Returns non-zero while move resource list DMA/loading busy flags (0xD0) remain set in sMoveResourceRequestFlags. */
s32 BattleAnim_IsResourceLoadBusy(ActivePokemon *arg0) {
    return sMoveResourceRequestFlags & 0xD0;
}

/* Polls the active battle resource list load request and returns the remaining load busy flags (0xC0). */
s32 BattleAnim_PollResourceListLoad(ActivePokemon *arg0) {
    SceneLoader_PollResourceListRequest(sMoveResourceRequest);
    return sMoveResourceRequestFlags & 0xC0;
}


/* Polls resource loading and, once complete, registers the loaded asset tables into sBattleAnimAssetPointers and returns 1. */
s32 BattleAnim_TryCommitLoadedResources(ActivePokemon *arg0) {
    if (BattleAnim_PollResourceListLoad(arg0) == 0) {
        BattleAnim_RegisterAllAssetTables(sMoveResourceRequest);
        return 1;
    }
    return 0;
}

/* Holds the snapshot timer indefinitely and requests base battle resource list 0. */
void BattleAnim_RequestBaseResourceList(ActivePokemon *arg0) {
    BattleSnapshot_SetDuration(0xFFFF);
    BattleAnim_RequestMoveResourcesDefault(sMoveResourceRequest, 0);
}

/* Holds the snapshot timer indefinitely and requests the resource list for the actor's queued move ID arg0->unk_618. */
void BattleAnim_RequestMoveResourceList(ActivePokemon *arg0) {
    BattleSnapshot_SetDuration(0xFFFF);
    BattleAnim_RequestMoveResources((s32)sMoveResourceRequest, arg0->unk_618);
}

/* Holds the snapshot timer and, for Future Sight (0xF8) or multi-hit move effects (0x4D/0x1D), clears active VFX and reloads move resources. */
void BattleAnim_RequestHitResourceList(ActivePokemon *arg0) {
    BattleSnapshot_SetDuration(0xFFFF);
    if (arg0->unk_618 != 0xF8) {
        if (Move_GetEffect(sActiveSnapshotPtr->moveId) != 0x4D &&
            Move_GetEffect(sActiveSnapshotPtr->moveId) != 0x1D) {
            return;
        }
    }
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_RequestMoveResources((s32)sMoveResourceRequest, arg0->unk_618);
}

/* Requests battle effect resource list arg0 from the scene loader. */
void BattleAnim_RequestResourceListById(s32 arg0) {
    BattleAnim_RequestMoveResources((s32)sMoveResourceRequest, (s16)arg0);
}

extern u8 sSendOutCamTrackBuffer[];
extern u8 D_49B780[];
/* DMAs stadium camera track resource arg0 from ROM into sSendOutCamTrackBuffer, remapping stage-specific track exceptions. */
void BattleAnim_LoadCameraTrackResource(u8 arg0) {
    u8 *rom;
    if (sBattleArenaId == 20 && arg0 == 0) arg0 = 1;
    if (sBattleArenaId == 25 && arg0 == 3) arg0 = 1;
    sSendOutCamTrackId = arg0;
    rom = D_49B780 + (sSendOutCamTrackRomOffsets[sSendOutCamTrackId] & 0xFFFFFF);
    Dma_ReadRomChunks(sSendOutCamTrackBuffer, rom, rom + sSendOutCamTrackByteSizes[sSendOutCamTrackId][0], 0);
}

extern u8 D_49B780[];
/* DMAs a 16-byte species-specific camera preset record from ROM table D_E0A0 into preset slot 39 of sBattleCameraPresets. */
void BattleAnim_LoadSpeciesCameraPreset(u8 *arg0) {
    u8 *rom;
    unk_func_84113658 *destination;
    unk_func_84113658 record;
    rom = D_49B780 + (((u32)D_E0A0 + (*(s16 *)(arg0 + 26) - 1) * 16) & 0xFFFFFF);
    Dma_ReadRomChunks((u8 *)&record, rom, rom + 16, 0);
    destination = (unk_func_84113658 *)&sBattleCameraPresets[39];
    destination->unk_00 = record.unk_00;
    destination->unk_02 = record.unk_02;
    destination->unk_04 = record.unk_04;
    destination->unk_08 = record.unk_08;
    destination->unk_0A = record.unk_0A;
    destination->unk_0C = record.unk_0C;
}

/* Clears lingering underground, freeze, or sleep status particles once the snapshot no longer reports the corresponding condition. */
void BattleAnim_ClearStaleStatusEffects(ActivePokemon *arg0) {
    s32 index;
    if ((arg0->unk_7F4 & 0x10) != 0) {
        index = BattleActor_GetSideIndex(arg0);
        if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) == 0) { arg0->unk_7F4 &= 0xFFEF; BattleAnim_PruneOwnerPersistentEffects(arg0); }
    }
    if ((arg0->unk_7F4 & 0x20) != 0) {
        index = BattleActor_GetSideIndex(arg0);
        if (sActiveSnapshotPtr->sides[index].status != 0x20) { arg0->unk_7F4 &= 0xFFDF; BattleAnim_PruneOwnerPersistentEffects(arg0); }
    }
    if ((arg0->unk_7F4 & 0x40) != 0) {
        index = BattleActor_GetSideIndex(arg0);
        if ((sActiveSnapshotPtr->sides[index].status & 7) == 0) { arg0->unk_7F4 &= 0xFFBF; BattleAnim_PruneOwnerPersistentEffects(arg0); }
    }
}

/* Empty actor presentation callback stub used to fill inactive slots in sActorCallbackSetTable. */
void func_841137F0(u8 *arg0) {}

/* Loops the actor's standard idle cue (record 251) and retriggers its idle event track every 200 frames. */
void BattleAnim_LoopIdleAnimation(ActivePokemon *arg0) {
    if ((arg0->unk_7E8 % 0xC8) == 0) {
        BattleAnim_SetActorEventTrack(arg0, (u8)arg0->animationRecords[251].unk_01);
        BattleAnim_SetActorEventFrame(arg0, 0);
    }
    if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
        if (arg0->displayObject.unk_040.unk_00 != arg0->animationRecords[251].unk_00) {
            BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[251].unk_00);
        } else {
            BattleAnim_SetActorFrameWithVoice(arg0, 0);
        }
    }
}

/* Loops the actor's airborne Fly idle cue (record 262) and retriggers its event track every 200 frames. */
void BattleAnim_LoopFlyingIdleAnimation(ActivePokemon *arg0) {
    if ((arg0->unk_7E8 % 0xC8) == 0) {
        BattleAnim_SetActorEventTrack(arg0, (u8)arg0->animationRecords[262].unk_01);
        BattleAnim_SetActorEventFrame(arg0, 0);
    }
    if (ModelAnim_IsFinished(&arg0->displayObject) != 0 || arg0->displayObject.unk_040.unk_00 != arg0->animationRecords[262].unk_00) {
        BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[262].unk_00);
        BattleAnim_SetActorFrameWithVoice(arg0, 0);
    }
}

/* Holds Diglett (0x32) or Dugtrio (0x33) at their underground burrow pose frame when the snapshot underground flag is set. */
void BattleAnim_HoldDiglettBurrowPose(ActivePokemon *arg0) {
    s32 index;

    index = BattleActor_GetSideIndex(arg0);
    if (((sActiveSnapshotPtr->sides[index].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
        if (arg0->displayObject.modelId == 0x32) {
            BattleAnim_PlayActorCueAtFrame(arg0, 0x102, 0x28);
            return;
        }
    }
    index = BattleActor_GetSideIndex(arg0);
    if (((sActiveSnapshotPtr->sides[index].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
        if (arg0->displayObject.modelId == 0x33) {
            BattleAnim_PlayActorCueAtFrame(arg0, 0x102, 0x30);
        }
    }
}

/* Overrides an actor's idle animation when flying, underground, frozen, asleep, or fainted, returning 1 if an override applied. */
s32 BattleAnim_ApplyStatusOrStatePose(ActivePokemon *arg0) {
    s32 result;
    s32 index;
    result = 0;
    index = BattleActor_GetSideIndex(arg0);
    if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0) {
        BattleAnim_LoopFlyingIdleAnimation(arg0);
        result = 1;
        goto done;
    }
    index = BattleActor_GetSideIndex(arg0);
    if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0 && arg0->displayObject.modelId != 0x32 &&
        arg0->displayObject.modelId != 0x33) {
        BattleActor_HideAndPauseStatusVfx(arg0);
        result = 1;
        goto done;
    }
    index = BattleActor_GetSideIndex(arg0);
    if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0 && arg0->displayObject.modelId == 0x32) {
        BattleAnim_PlayActorCueAtFrame(arg0, 0x102, 0x28);
        result = 1;
        goto done;
    }
    index = BattleActor_GetSideIndex(arg0);
    if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0 && arg0->displayObject.modelId == 0x33) {
        BattleAnim_PlayActorCueAtFrame(arg0, 0x102, 0x30);
        result = 1;
        goto done;
    }
    index = BattleActor_GetSideIndex(arg0);
    if (sActiveSnapshotPtr->sides[index].status == 0x20) {
        BattleAnim_ApplyFreezePose(arg0);
        result = 1;
        goto done;
    }
    index = BattleActor_GetSideIndex(arg0);
    if ((sActiveSnapshotPtr->sides[index].status & 7) != 0) {
        BattleAnim_ApplySleepPose(arg0);
        result = 1;
        goto done;
    }
    index = BattleActor_GetSideIndex(arg0);
    if (sActiveSnapshotPtr->sides[index].hp == 0) {
        BattleActor_HideAndPauseStatusVfx(arg0);
        result = 1;
    }
done:
    return result;
}

/* Actor callback that enters idle state, applying any status/state pose or resetting to idle cue 251 and clearing stale status VFX. */
void BattleAnim_EnterIdleState(ActivePokemon *arg0) {
    if ((BattleAnim_ApplyStatusOrStatePose(arg0) == 0) && ((arg0->displayObject.unk_040.unk_00) != 0)) {
        BattleAnim_PlayActorCueRecord(arg0, 0xFB);
    }
    BattleAnim_ClearStaleStatusEffects(arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Actor callback that enters idle state and reapplies the 0.8x Minimize scale when the snapshot minimized flag is set. */
void BattleAnim_EnterMinimizedIdleState(ActivePokemon *arg0) {
    s32 index;

    if ((BattleAnim_ApplyStatusOrStatePose(arg0) == 0) && (arg0->displayObject.unk_040.unk_00 != 0)) {
        BattleAnim_PlayActorCueRecord(arg0, 0xFB);
    }
    BattleAnim_ClearStaleStatusEffects(arg0);
    index = BattleActor_GetSideIndex(arg0);
    if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_MINIMIZED) != 0) {
        Vec3f_SetComponentsDuplicate(&arg0->displayObject.unk_030,
            0.8000000119f, 0.8000000119f, 0.8000000119f);
    }
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Per-frame actor idle callback that maintains status/state poses or loops the standard idle animation. */
void BattleAnim_UpdateIdleLoop(ActivePokemon *arg0) {
    if (BattleAnim_ApplyStatusOrStatePose(arg0) == 0) {
        BattleAnim_LoopIdleAnimation(arg0);
    }
}

/* Resets an actor to its status/state override or idle cue 251 and clears stale status VFX without clearing a callback slot. */
void BattleAnim_ResetActorToIdlePose(ActivePokemon *arg0) {
    if ((BattleAnim_ApplyStatusOrStatePose(arg0) == 0) && ((arg0->displayObject.unk_040.unk_00) != 0)) {
        BattleAnim_PlayActorCueRecord(arg0, 0xFB);
    }
    BattleAnim_ClearStaleStatusEffects(arg0);
}

/* Actor callback that clears active VFX and requests rain (0x11C), sun (0x11E), or sandstorm (0x11D) resources on the first idle cut. */
void BattleAnim_RequestWeatherVfxResources(ActivePokemon *arg0) {
    s32 index;
    if (sIdleWeatherSpawned == 0) {
        BattleAnim_ClearActiveEffects();
    }
    if (sIdleWeatherSpawned == 0) {
        index = BattleActor_GetSideIndex(arg0);
        if (((sActiveSnapshotPtr->sides[index].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_RAIN) != 0) {
            BattleAnim_RequestResourceListById(0x11C);
        } else {
            index = BattleActor_GetSideIndex(arg0);
            if (((sActiveSnapshotPtr->sides[index].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_SUN) != 0) {
                BattleAnim_RequestResourceListById(0x11E);
            } else {
                index = BattleActor_GetSideIndex(arg0);
                if (((sActiveSnapshotPtr->sides[index].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_SANDSTORM) != 0)
                    BattleAnim_RequestResourceListById(0x11D);
            }
        }
    }
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Waits for weather resources, spawns active weather VFX, and dispatches idle, time-up, or battle-end camera cuts. */
void BattleAnim_ConfigureGuardedCategoryCamera(ActivePokemon *arg0) {
    u8 blocked = 0;
    if (BattleAnim_TryCommitLoadedResources(arg0) == 0) return;
    if (sIdleWeatherSpawned == 0) {
        if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & 16) != 0) BattleAnim_QueueEventAnim(284, arg0);
        else if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & 32) != 0) BattleAnim_QueueEventAnim(286, arg0);
        else if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & 64) != 0) BattleAnim_QueueEventAnim(285, arg0);
    }
    sIdleWeatherSpawned = 1;
    switch (sActiveSnapshotPtr->command) {
    case 104:
        Announcer_CommentOnTimeUp();
        BattleSnapshot_SetDuration(150);
        BattleAnim_SetMainCameraStageSet(arg0, 4);
        BattleAnim_SetActorCallbackSet(sSide1BattleActor, 0);
        BattleAnim_SetActorCallbackSet(sSide0BattleActor, 0);
        break;
    case 105:
        BattleSnapshot_SetDuration(150);
        Announcer_CommentOnBattleEnd();
        BattleAnim_SetMainCameraStageSet(arg0, 4);
        BattleAnim_SetActorCallbackSet(sSide1BattleActor, 0);
        BattleAnim_SetActorCallbackSet(sSide0BattleActor, 0);
        break;
    case 92:
        BattleSnapshot_SetDuration(300);
        BattleAnim_SetMainCameraStageSet(arg0, 4);
        BattleAnim_SetActorCallbackSet(sSide1BattleActor, 0);
        BattleAnim_SetActorCallbackSet(sSide0BattleActor, 0);
        break;
    case 93:
        BattleSnapshot_SetDuration(300);
        BattleAnim_SetActorCallbackSet(sSide1BattleActor, 0);
        BattleAnim_SetActorCallbackSet(sSide0BattleActor, 0);
        BattleAnim_SetMainCameraStageSet(arg0, 8);
        break;
    case 94:
        BattleSnapshot_SetDuration(300);
        BattleAnim_SetActorCallbackSet(sSide1BattleActor, 0);
        BattleAnim_SetActorCallbackSet(sSide0BattleActor, 0);
        BattleAnim_SetMainCameraStageSet(arg0, 9);
        break;
    case 95:
        if (BattleDispatch_IsSideFrozen(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideUnderground(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideFainted(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (blocked == 0) {
            BattleSnapshot_SetDuration(45);
            sMainCamController->unk_98 = sIdleRoarCamPresetPool[Math_NextLcg() % 7U];
            if (sMainCamController->unk_98 == 5) {
                BattleAnim_SetActorCallbackSet((void *)BattleActor_GetOpponent(arg0), 0);
                BattleAnim_SetMainCameraStageSet(arg0, 12);
                if (BattleDispatch_IsSideFrozen(BattleActor_GetSideIndex(arg0)) != 0 || BattleDispatch_IsSideSleeping(BattleActor_GetSideIndex(arg0)) != 0) BattleAnim_SetActorCallbackSet(arg0, 0);
                else BattleAnim_SetActorCallbackSet(arg0, 1);
            } else {
                BattleAnim_SetMainCameraStageSet(arg0, 0);
                if (BattleDispatch_IsSideFrozen(BattleActor_GetSideIndex(arg0)) != 0 || BattleDispatch_IsSideSleeping(BattleActor_GetSideIndex(arg0)) != 0) BattleAnim_SetActorCallbackSet(arg0, 0);
                else BattleAnim_SetActorCallbackSet(arg0, 1);
            }
        }
        break;
    case 96:
        if (BattleDispatch_IsSideFlying(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideUnderground(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideFainted(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (blocked == 0) {
            BattleSnapshot_SetDuration(61);
            sMainCamController->unk_98 = sIdleOrbitCamPresetPool[Math_NextLcg() % 6U];
            BattleAnim_SetMainCameraStageSet(arg0, 0);
            BattleAnim_SetActorCallbackSet(arg0, 0);
        }
        break;
    case 97:
        if (BattleDispatch_IsSideFlying(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideUnderground(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideFainted(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideFrozen(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (blocked == 0) {
            BattleSnapshot_SetDuration(61);
            BattleAnim_SetMainCameraStageSet(arg0, 7);
            BattleAnim_SetActorCallbackSet(arg0, 0);
        }
        break;
    case 98:
        if (BattleDispatch_IsSideFlying(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideUnderground(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideFainted(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideSleeping(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideFrozen(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (blocked == 0) {
            BattleSnapshot_SetDuration(100);
            BattleAnim_SetMainCameraStageSet(BattleDispatch_GetActorBySide(BattleActor_GetSideIndex(arg0)), 14);
            BattleAnim_SetActorCallbackSet((void *)BattleActor_GetOpponent(arg0), 0);
            arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
        }
        break;
    case 100:
        BattleSnapshot_SetDuration(80);
        BattleAnim_SetMainCameraStageSet(arg0, 28);
        BattleAnim_SetActorCallbackSet(sSide1BattleActor, 0);
        BattleAnim_SetActorCallbackSet(sSide0BattleActor, 0);
        break;
    case 99:
        if (BattleDispatch_IsSideFlying(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideUnderground(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideFainted(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideSleeping(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (BattleDispatch_IsSideFrozen(BattleActor_GetSideIndex(arg0)) != 0) blocked = 1;
        if (blocked == 0) {
            BattleAnim_LoadSpeciesCameraPreset(arg0);
            BattleSnapshot_SetDuration(50);
            sMainCamController->unk_98 = 39;
            BattleAnim_SetMainCameraStageSet(arg0, 12);
            BattleAnim_SetActorCallbackSet((void *)BattleActor_GetOpponent(arg0), 0);
            BattleAnim_SetActorCallbackSet(arg0, 0);
        }
        break;
    }
    if (blocked != 0) arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Queues the attack visual effect for arg0->unk_618 and plays the normal or miss-variant move sound effect. */
void BattleAnim_TriggerMoveEffectAndSfx(ActivePokemon *arg0) {
    s32 result;

    result = BattleActor_GetOpponent(arg0);
    BattleAnim_QueueMoveAttack(arg0->unk_618, arg0, result);
    if ((sActiveSnapshotPtr->animFlags & 7) == 1) {
        Audio_PlayMoveSound(arg0->unk_618,
            arg0->unk_658, 2, arg0);
        return;
    }
    Audio_PlayMoveSound(arg0->unk_618,
        arg0->unk_658, 0, arg0);
}

/* Plays the move sound effect without spawning move VFX for species with built-in animations (Withdraw, Lick, Rollout). */
void BattleAnim_PlayMoveSfxOnly(ActivePokemon *arg0) {
    if (((sActiveSnapshotPtr->animFlags) & 7) == 1) {
        Audio_PlayMoveSound((arg0->unk_618), (arg0->unk_658), 2, arg0);
        return;
    }
    Audio_PlayMoveSound((arg0->unk_618), (arg0->unk_658), 0, arg0);
}

/* Loads animation ID, event track, timing checkpoints, and attacker/defender anchor fields from cue table entry index. */
void BattleAnim_ApplyAnimationRecord(ActivePokemon *arg0, s32 index) {
    unk_D_84191210 *entry;

    entry = &arg0->animationRecords[index];
    arg0->unk_616 = entry->unk_00;
    arg0->unk_617 = *(u8 *)&entry->unk_01;
    arg0->unk_619 = entry->unk_0B[0];
    arg0->unk_61A = entry->unk_0A;
    arg0->unk_61B = entry->unk_04[2];
    arg0->unk_620 = entry->unk_09;
    arg0->unk_61C = entry->unk_02;
    arg0->unk_61D = entry->unk_03;
    arg0->unk_628 = entry->unk_0B[1];
    arg0->unk_62A = entry->unk_0B[2];
    arg0->unk_62C = entry->unk_0B[3];
    arg0->unk_661 = entry->unk_0F;
    BattleActor_GetOpponent(arg0)->unk_628 = BattleActor_GetOpponent(arg0)->animationRecords[index].unk_10;
    BattleActor_GetOpponent(arg0)->unk_62A = BattleActor_GetOpponent(arg0)->animationRecords[index].unk_11;
    BattleActor_GetOpponent(arg0)->unk_62C = BattleActor_GetOpponent(arg0)->animationRecords[index].unk_12;
    BattleActor_GetOpponent(arg0)->unk_661 = BattleActor_GetOpponent(arg0)->animationRecords[index].unk_13;
}

/* Selects the move's camera preset, assigns its model movement transform type unk_61F, and loads its cue record. */
void BattleAnim_ConfigureMoveTransform(ActivePokemon *arg0) {
    u8 id;
    if ((arg0->unk_7EC & 1) == 0) {
        BattleAnim_SelectCameraPreset(sMainCamController, (u16)sMoveCameraPresetTable[arg0->unk_618 - 1].unk_00);
        id = arg0->unk_618;
        if (id == 0x39) { arg0->unk_61F = 10; }
        else if (id == 0x42) { arg0->unk_61F = 4; }
        else if (id == 0x45) { arg0->unk_61F = 8; }
        else if (id == 0x60) { arg0->unk_61F = 13; }
        else if (id == 0x61) { arg0->unk_61F = 6; }
        else if (id == 0x68) { arg0->unk_61F = 7; }
        else if (id == 0x6E && BattleScene_U16ArrayContains((u16) arg0->displayObject.modelId, sWithdrawBuiltInShellSpecies, 6) == 0) {
            arg0->unk_61F = 12;
        }
        else if (arg0->unk_618 == 0x7F) { arg0->unk_61F = 14; }
        else if (arg0->unk_618 == 0xB9) { arg0->unk_61F = 25; }
        else if (arg0->unk_618 == 0xE5) { arg0->unk_61F = 19; }
        else if (arg0->unk_618 == 0x6B) { arg0->unk_61F = 9; }
        else if (arg0->unk_618 == 0xBB) { arg0->unk_61F = 26; }
        else if (arg0->unk_618 == 0xC2) { arg0->unk_61F = 24; }
        else { arg0->unk_61F = 0xFF; }
        BattleAnim_ApplyAnimationRecord(arg0, arg0->unk_618 - 1);
    }
}

/* Starts standard move execution by storing moveId, clearing active VFX/fading audio, and requesting the move's resource list. */
void BattleAnim_StartMoveResourceLoad(ActivePokemon *arg0) {
    (arg0->unk_618) = (u8) (sActiveSnapshotPtr->moveId);
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_RequestMoveResourceList(arg0);
    (arg0->unk_7F6) = 5;
    (arg0->unk_7E8) = 0;
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Polls move resources, restores Substitute if needed, configures camera/move record, and initializes the move timeline. */
void BattleAnim_BeginMoveExecution(ActivePokemon *a) {
    s32 i;
    if (!BattleAnim_TryCommitLoadedResources(a))
        return;
    if (a->unk_618 == 164)
        BattleAnim_SyncActiveSubstituteModel(a);
    else
        BattleAnim_RestoreFromSubstitute(a);
    BattleAnim_ConfigureMoveTransform(a);
    BattleAnim_ResetOpponentToIdle(a);
    if (sMainCamController->unk_98 != 33) {
        if (a->unk_618 == 19) {
            sMainCamController->unk_98 = 14;
            BattleAnim_SetMainCameraStageSet(a, 5);
        } else if (a->unk_618 == 57)
            BattleAnim_SetMainCameraStageSet(a, 13);
        else if (a->unk_618 == 127)
            BattleAnim_SetMainCameraStageSet(a, 3);
        else if (a->unk_618 == 229)
            BattleAnim_SetMainCameraStageSet(a, 17);
        else
            BattleAnim_SetMainCameraStageSet(a, 0);
    }
    if (a->unk_618 == 19)
        a->unk_7F4 |= 8;
    a->unk_7E8 = 0;
    if (a->unk_619 < 0) {
        a->unk_7E8 = a->unk_619;
        BattleAnim_PlayRecordAlignedFrame(a, 251, -a->unk_7E8);
    }
    a->unk_7F6 = 0;
    a->unk_61A = a->unk_61A - a->unk_61B;
    a->unk_619 = a->unk_619 - a->unk_61B;
    BattleSnapshot_SetDuration(600);
    if (a->unk_618 == 156)
        BattleAnim_PlayRecordAlignedFrame(a, 251, (u8) a->unk_619);
    else if (a->unk_618 == 173) {
        i = BattleActor_GetSideIndex(a);
        if ((sActiveSnapshotPtr->sides[i].status & 7) != 0)
            BattleAnim_ApplySleepPose(a);
    }
    a->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

extern void BattleAnim_InitMovementByType(ActivePokemon *, s32);
extern void BattleAnim_UpdateMovementByType(ActivePokemon *, s32);
/* Advances a standard move's timeline: starts anim/announcer, triggers critical flash, VFX, camera shake, metallic env-map, movement transform, and completion. */
void BattleAnim_UpdateMoveTimeline(ActivePokemon *arg0) {
    if (arg0->unk_7E8 == 0) {
        Announcer_HandleMoveEvent((u8)BattleActor_GetSideIndex(arg0), arg0->unk_618, arg0->displayObject.modelId, 0);
        BattleAnim_SetActorAnimation(arg0, arg0->unk_616);
        BattleAnim_SetActorEventTrack(arg0, arg0->unk_617);
        BattleAnim_SetActorEventFrame(arg0, arg0->unk_61B);
        BattleAnim_SetActorFrameWithVoice(arg0, arg0->unk_61B);
        if (arg0->unk_618 == 185) BattleAnim_InitMovementByType(arg0, arg0->unk_61F);
        if (arg0->unk_618 == 173 && (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) != 0) BattleAnim_ApplySleepPose(arg0);
    }
    if (arg0->unk_620 == arg0->unk_7E8 && (sActiveSnapshotPtr->animFlags & 8) != 0) {
        Audio_PlayBattleSfx(15, 0, 0);
        BattleAnim_QueueEventAnim(252, arg0);
    }
    if (arg0->unk_7E8 == arg0->unk_619 + 1 && sMainCamController->unk_98 == 4) sMainCamController->unk_88 = 60.0f;
    if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) != 0 && arg0->unk_7E8 == arg0->unk_619 + 1 && arg0->unk_618 != 156) BattleAnim_HideOwnerStatusEffect(arg0, 2);
    if (arg0->unk_7E8 == arg0->unk_619) {
        if (arg0->unk_618 == 226 && (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) != 0) {
            BattleAnim_ResumeActorAnimation(arg0);
            BattleAnim_ReleaseOwnerPersistentEffects(arg0);
        }
        if (arg0->unk_618 != 185 && arg0->unk_618 != 187) BattleAnim_InitMovementByType(arg0, arg0->unk_61F);
        BattleCam_SetShakeAmplitude(0.0f);
        if (arg0->unk_618 == 89 || arg0->unk_618 == 90) BattleCam_SetShakeAmplitude(45.0f);
        if (arg0->unk_618 == 222 || arg0->unk_618 == 175 || arg0->unk_618 == 218 || arg0->unk_618 == 216) BattleCam_SetShakeAmplitude(55.0f);
        if (arg0->unk_618 == 106) Model_SetEnvMapMode(&arg0->displayObject, 1);
        if (BattleScene_U16ArrayContains(arg0->unk_618, sActorRenderFlag2Moves, 10) != 0) arg0->displayObject.unk_000.unk_02 |= 2;
        if (arg0->unk_618 == 110) {
            if (BattleScene_U16ArrayContains((u16) arg0->displayObject.modelId, sWithdrawBuiltInShellSpecies, 6) == 0) BattleAnim_TriggerMoveEffectAndSfx(arg0);
            else BattleAnim_PlayMoveSfxOnly(arg0);
        } else if (arg0->unk_618 == 122) {
            if (BattleScene_U16ArrayContains((u16) arg0->displayObject.modelId, sLickBuiltInTongueSpecies, 14) == 0) BattleAnim_TriggerMoveEffectAndSfx(arg0);
            else BattleAnim_PlayMoveSfxOnly(arg0);
        } else if (arg0->unk_618 == 205) {
            if (BattleScene_U16ArrayContains((u16) arg0->displayObject.modelId, sRolloutBuiltInBallSpecies, 6) == 0) BattleAnim_TriggerMoveEffectAndSfx(arg0);
            else BattleAnim_PlayMoveSfxOnly(arg0);
        } else if (arg0->unk_618 == 174) {
            if ((sActiveSnapshotPtr->animFlags & 128) != 0) BattleAnim_TriggerMoveEffectAndSfx(arg0);
        } else BattleAnim_TriggerMoveEffectAndSfx(arg0);
    }
    if (arg0->unk_7E8 == arg0->unk_619 + 15 && arg0->unk_618 == 243) Model_SetEnvMapMode(&arg0->displayObject, 2);
    if (arg0->unk_7E8 == arg0->unk_619 + 1 && (arg0->unk_618 == 232 || arg0->unk_618 == 231 || arg0->unk_618 == 211)) Model_SetEnvMapMode(&arg0->displayObject, 2);
    if (BattleScene_U16ArrayContains(arg0->unk_618, sDelayedEventSignalMoves, 14) == 0) {
        if (arg0->unk_61A - 30 >= arg0->unk_619) {
            if (arg0->unk_7E8 == arg0->unk_619) BattleAnim_SignalPrimaryEventFlag(arg0);
        } else {
            if (arg0->unk_7E8 == 0) BattleAnim_SignalPrimaryEventFlag(arg0);
        }
    } else {
        if (arg0->unk_618 == 153 || arg0->unk_618 == 120) {
            if (arg0->unk_61A < arg0->unk_619 + 30) {
                if (arg0->unk_7E8 == arg0->unk_619) BattleAnim_SignalPrimaryEventFlag(arg0);
            } else {
                if (arg0->unk_7E8 == arg0->unk_619 + 30) BattleAnim_SignalPrimaryEventFlag(arg0);
            }
        }
        if (arg0->unk_618 == 135) {
            if (arg0->unk_61A < arg0->unk_619 + 70) {
                if (arg0->unk_7E8 == arg0->unk_619) BattleAnim_SignalPrimaryEventFlag(arg0);
            } else {
                if (arg0->unk_7E8 == arg0->unk_619 + 70) BattleAnim_SignalPrimaryEventFlag(arg0);
            }
        }
        if (arg0->unk_618 == 208) {
            if (arg0->unk_61A < arg0->unk_619 + 54) {
                if (arg0->unk_7E8 == arg0->unk_619) BattleAnim_SignalPrimaryEventFlag(arg0);
            } else {
                if (arg0->unk_7E8 == arg0->unk_619 + 54) BattleAnim_SignalPrimaryEventFlag(arg0);
            }
        }
        if (arg0->unk_618 == 234 || arg0->unk_618 == 235 || arg0->unk_618 == 236) {
            if (arg0->unk_61A < arg0->unk_619 + 95) {
                if (arg0->unk_7E8 == arg0->unk_619) BattleAnim_SignalPrimaryEventFlag(arg0);
            } else {
                if (arg0->unk_7E8 == arg0->unk_619 + 95) BattleAnim_SignalPrimaryEventFlag(arg0);
            }
        }
    }
    if (arg0->unk_61A == 0) {
        if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
            arg0->unk_7F4 &= 0xFFF7;
            arg0->unk_7F4 &= 0xFFFE;
            arg0->unk_7F6 = 4;
            BattleAnim_FinishActorAction(arg0);
            if (arg0->unk_618 == 185 || arg0->unk_618 == 104) arg0->displayObject.materialAlpha = 255;
        }
    } else {
        if (arg0->unk_618 == 173 && (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) != 0) BattleAnim_LoopFullSleepAnim(arg0);
        else {
            if (ModelAnim_IsFinished(&arg0->displayObject) != 0) BattleAnim_PlayActorCueRecord(arg0, 251);
        }
        if (arg0->unk_7E8 == arg0->unk_61A) {
            arg0->unk_7F4 &= 0xFFF7;
            arg0->unk_7F4 &= 0xFFFE;
            arg0->unk_7F6 = 4;
            BattleAnim_FinishActorAction(arg0);
            if (arg0->unk_618 == 185 || arg0->unk_618 == 104) arg0->displayObject.materialAlpha = 255;
        }
    }
    if (arg0->unk_618 == 185) {
        if (arg0->unk_7E8 > 0) BattleAnim_UpdateMovementByType(arg0, arg0->unk_61F);
    } else if (arg0->unk_618 == 187) {
        if (arg0->unk_7E8 == arg0->unk_619 + 51) BattleAnim_InitMovementByType(arg0, arg0->unk_61F);
        if (arg0->unk_7E8 >= arg0->unk_619 + 51) BattleAnim_UpdateMovementByType(arg0, arg0->unk_61F);
    } else {
        if (arg0->unk_7E8 >= arg0->unk_619) BattleAnim_UpdateMovementByType(arg0, arg0->unk_61F);
    }
}

/* Advances Rest (move 0x9C): triggers healing/sleep VFX and SFX at unk_619, starts sleep animation, and completes at unk_61A. */
void BattleAnim_UpdateTimedFinishPhase(ActivePokemon *arg0) {
    if (arg0->unk_7E8 == (u8) arg0->unk_619) {
        BattleAnim_SignalPrimaryEventFlag(arg0);
        BattleAnim_SignalSecondaryEventFlag(arg0);
        if (sMainCamController->unk_98 == 4) sMainCamController->unk_88 = 60.0f;
        BattleAnim_QueueMoveAttack(arg0->unk_618, arg0, BattleActor_GetOpponent(arg0));
        Audio_PlayBattleSfx(12, arg0->displayObject.modelId, 0);
        BattleAnim_StartSleepAnimation(arg0);
        BattleAnim_QueueEventAnim(256, arg0);
        arg0->unk_7F4 |= 0x40;
    }
    BattleAnim_LoopFullSleepAnim(arg0);
    if (arg0->unk_61A == 0) {
        if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
            arg0->unk_7F4 &= ~1;
            arg0->unk_7F6 = 4;
            BattleAnim_FinishActorAction(arg0);
        }
    } else {
        if (arg0->unk_7E8 == arg0->unk_61A) {
            arg0->unk_7F4 &= ~1;
            arg0->unk_7F6 = 4;
            BattleAnim_FinishActorAction(arg0);
        }
    }
}

/* Per-frame move execution callback that dispatches Rest (0x9C) to BattleAnim_UpdateTimedFinishPhase and all other moves to BattleAnim_UpdateMoveTimeline. */
void BattleAnim_UpdateMoveExecution(ActivePokemon *arg0) {
    if ((BattleAnim_IsResourceLoadBusy(arg0) == 0) && ((arg0->unk_7F6) == 0)) {
        if ((arg0->unk_618) == 0x9C) {
            BattleAnim_UpdateTimedFinishPhase(arg0);
            return;
        }
        BattleAnim_UpdateMoveTimeline(arg0);
    }
}

/* Starts the Fly charge turn (move 0x13), stopping active VFX and requesting Fly's resource list. */
void BattleAnim_StartFlyCharge(ActivePokemon *arg0) {
    arg0->unk_618 = 0x13;
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_RequestMoveResourceList(arg0);
    (arg0->unk_7E8) = 0;
    (arg0->unk_7F6) = 5;
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Configures Fly ascent movement transform (type 3) and applies the Fly ascent cue record (index 0x100). */
void BattleAnim_ConfigureFlyAscentRecord(ActivePokemon *arg0) {
    if ((arg0->unk_7EC & 1) == 0) {
        arg0->unk_61F = 3;
        BattleAnim_ApplyAnimationRecord(arg0, 0x100);
    }
}

/* Polls Fly resources, sets up the Fly ascent camera (stage set 3) and animation, and notifies the announcer. */
void BattleAnim_BeginFlyAscent(ActivePokemon *arg0) {
    if (BattleAnim_TryCommitLoadedResources(arg0) == 0) return;
    BattleAnim_RestoreFromSubstitute(arg0);
    BattleAnim_ConfigureFlyAscentRecord(arg0);
    BattleAnim_ResetOpponentToIdle(arg0);
    arg0->unk_7E8 = 0;
    BattleSnapshot_SetDuration(0x258);
    if (sMainCamController->unk_98 != 0x21) {
        sMainCamController->unk_98 = 0;
        BattleAnim_SetMainCameraStageSet(arg0, 3);
    }
    BattleAnim_SetActorEventTrack(arg0, arg0->unk_617);
    BattleAnim_SetActorAnimation(arg0, arg0->unk_616);
    BattleAnim_SetActorEventFrame(arg0, 0);
    BattleAnim_SetActorFrameWithVoice(arg0, 0);
    Announcer_HandleMoveEvent(BattleActor_GetSideIndex(arg0) & 0xFF, 0x13, arg0->displayObject.modelId, 4);
    arg0->unk_7F6 = 0;
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Drives Fly's upward ascent, triggering charge VFX/SFX and sway lift until reaching +200.0 units above resting height. */
void BattleAnim_UpdateAscentPhase(ActivePokemon *arg0) {
    ActivePokemon *a = arg0;
    s32 trigger;
    s32 elapsed;
    if (ModelAnim_IsFinished(&a->displayObject) != 0) BattleAnim_PlayActorCueRecord(arg0, 262);
    trigger = (u8) a->unk_619;
    elapsed = a->unk_7E8;
    if (trigger == elapsed) {
        BattleAnim_SignalPrimaryEventFlag(arg0);
        BattleAnim_QueueMoveCharge(a->unk_618, a, BattleActor_GetOpponent(arg0));
        Audio_PlayMoveSound(sActiveSnapshotPtr->moveId, a->unk_658, 4);
        BattleAnim_InitMovementByType(a, a->unk_61F);
    }
    trigger = (u8) a->unk_619;
    elapsed = a->unk_7E8;
    if (elapsed >= trigger) BattleAnim_UpdateMovementByType(a, a->unk_61F);
    if (a->displayObject.unk_024.y - a->unk_650 >= 200.0f) {
        BattleAnim_SignalPrimaryEventFlag(arg0);
        a->displayObject.unk_024.y = a->unk_650 + 200.0f;
        BattleAnim_ClearActorTransformState(a);
        a->unk_7E8 = 0;
        a->unk_7F6 = 1;
        BattleAnim_PlayActorCueRecord(arg0, 262);
    }
}

/* Holds the airborne Fly pose after ascent, cutting to sky camera stage set 15 on frame 1 and releasing the snapshot hold on frame 30. */
void BattleAnim_UpdateFlyHoldPhase(ActivePokemon *arg0) {
    s16 var_v0;

    var_v0 = arg0->unk_7E8;
    if (var_v0 == 1) {
        sMainCamController->unk_98 = 8;
        BattleAnim_SetMainCameraStageSet(arg0, 0xF);
        var_v0 = arg0->unk_7E8;
    }
    if (var_v0 == 0x1E) {
        BattleSnapshot_SetDuration(0);
    }
    if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
        BattleAnim_PlayActorCueRecord(arg0, 0x106);
    }
}

/* Per-frame Fly charge state machine that updates the opponent's status pose and dispatches ascent (0) or sky-hold (1) phases. */
void BattleAnim_UpdateFlyCharge(ActivePokemon *arg0) {
    s8 temp_v0;

    if (BattleAnim_IsResourceLoadBusy(arg0) == 0) {
        if ((arg0->unk_618) == 0x13) {
            BattleAnim_ApplyStatusOrStatePose(BattleActor_GetOpponent(arg0));
        }
        temp_v0 = (arg0->unk_7F6);
        switch (temp_v0) {                          /* irregular */
        case 0:
            BattleAnim_UpdateAscentPhase(arg0);
            return;
        case 1:
            BattleAnim_UpdateFlyHoldPhase(arg0);
            break;
        }
    }
}

/* Starts the Dig burrow charge turn (move 0x5B), clearing active VFX and requesting Dig's resource list. */
void BattleAnim_StartDigCharge(ActivePokemon *arg0) {
    arg0->unk_618 = 0x5B;
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_RequestMoveResourceList(arg0);
    BattleSnapshot_SetDuration(0x258);
    (arg0->unk_7F6) = 5;
    (arg0->unk_7E8) = 0;
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Configures Dig burrow camera preset 16, movement transform type 5, and cue record 0x102. */
void BattleAnim_ConfigureDigBurrowRecord(ActivePokemon *arg0) {
    if (!((arg0->unk_7EC) & 1)) {
        (sMainCamController->unk_98) = 0x10;
        arg0->unk_61F = 5;
        BattleAnim_ApplyAnimationRecord(arg0, 0x102);
    }
}

/* Monitors standard species sinking underground during Dig until reaching -3.0x model height, then hides the actor and enters finish state 3. */
void BattleAnim_UpdateDigSinkDepth(ActivePokemon *arg0) {
    if (ModelAnim_IsFinished(&arg0->displayObject)) {
        BattleAnim_SetActorEventTrack(arg0, arg0->animationRecords[251].unk_01);
        BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[251].unk_00);
    }
    if (arg0->displayObject.unk_024.y <= -BattleActor_GetModelHeight(arg0) * 3.0f) {
        arg0->displayObject.unk_000.unk_02 &= ~2;
        BattleActor_HideAndPauseStatusVfx(arg0);
        arg0->unk_7F6 = 3;
        arg0->unk_7E8 = 0;
    }
}

/* Waits for Diglett or Dugtrio's built-in burrow animation to complete, then clears transform flag bit 1 and enters finish state 3. */
void BattleAnim_UpdateDiglettBurrowFinish(ActivePokemon *arg0)
{
  if (ModelAnim_IsFinished(&arg0->displayObject) != 0)
  {
    arg0->displayObject.unk_000.unk_02 = (u8) ((arg0->displayObject.unk_000.unk_02) & 0xFFFD);
    arg0->unk_7F6 = 3;
    arg0->unk_7E8 = 0;
  }
  if (arg0)
  {
  }
}

/* Polls Dig resources, starts the lead-in idle frames and burrow setup, and notifies the announcer for the Dig charge turn. */
void BattleAnim_BeginDigBurrow(ActivePokemon *arg0) {
    if (BattleAnim_TryCommitLoadedResources(arg0) == 0) return;
    BattleAnim_RestoreFromSubstitute(arg0);
    BattleAnim_ConfigureDigBurrowRecord(arg0);
    BattleAnim_ResetOpponentToIdle(arg0);
    arg0->unk_7E8 = 0;
    BattleSnapshot_SetDuration(0x258);
    arg0->unk_7F6 = 0;
    if (sMainCamController->unk_98 != 0x21) {
        sMainCamController->unk_98 = 0;
        BattleAnim_SetMainCameraStageSet(arg0, 0);
    }
    BattleAnim_PlayActorCueAtFrame(arg0, 0xFB, (u16) arg0->displayObject.unk_040.unk_04->unk_0A - 0xF);
    Announcer_HandleMoveEvent(BattleActor_GetSideIndex(arg0) & 0xFF, 0x5B, arg0->displayObject.modelId, 4);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Per-frame Dig burrow state machine: waits 25 frames, triggers burrow VFX/SFX and spin-sink or Diglett burrow, then finishes after 30 frames. */
void BattleAnim_UpdateBurrowTransition(ActivePokemon *arg0) {
    if (BattleAnim_IsResourceLoadBusy(arg0) != 0) return;
    switch (arg0->unk_7F6) {
    case 0:
        if (arg0->unk_7E8 == 25) arg0->unk_7F6 = 1;
        break;
    case 1:
        if (!(arg0->displayObject.modelId == 50 || arg0->displayObject.modelId == 51)) {
            BattleAnim_InitMovementByType(arg0, arg0->unk_61F);
            BattleAnim_QueueMoveCharge(arg0->unk_618, arg0, BattleActor_GetOpponent(arg0));
        }
        if (sMainCamController->unk_98 != 33) {
            sMainCamController->unk_98 = 16;
            BattleAnim_SetMainCameraStageSet(arg0, 2);
        }
        BattleAnim_SetActorEventTrack(arg0, arg0->unk_617);
        BattleAnim_SetActorAnimation(arg0, arg0->unk_616);
        BattleAnim_SetActorEventFrame(arg0, 0);
        BattleAnim_SetActorFrameWithVoice(arg0, 0);
        BattleAnim_SignalPrimaryEventFlag(arg0);
        Audio_PlayMoveSound(arg0->unk_618, arg0->unk_658, 4);
        arg0->unk_7F6 = 2;
        arg0->unk_7F4 |= 16;
        break;
    case 2:
        if (!(arg0->displayObject.modelId == 50 || arg0->displayObject.modelId == 51)) BattleAnim_UpdateMovementByType(arg0, arg0->unk_61F);
        if ((arg0->displayObject.modelId == 50 || arg0->displayObject.modelId == 51)) BattleAnim_UpdateDiglettBurrowFinish(arg0);
        else BattleAnim_UpdateDigSinkDepth(arg0);
        break;
    case 3:
        if (arg0->unk_7E8 == 30) {
            BattleAnim_FinishActorAction(arg0);
            arg0->displayObject.unk_01E.y = BattleActor_GetDefaultFacingAngle(arg0);
        }
        break;
    }
}

/* Starts the Dig emerge attack turn (move 0x5B), clearing active VFX and requesting Dig's resource list. */
void BattleAnim_StartDigEmerge(ActivePokemon *arg0) {
    (arg0->unk_7E8) = 0;
    (arg0->unk_7F6) = 5;
    arg0->unk_618 = 0x5B;
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_RequestMoveResourceList(arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Configures Dig emerge camera preset 14, clears movement transform type, and applies Dig's attack cue record. */
void BattleAnim_ConfigureDigEmergeRecord(ActivePokemon *arg0) {
    if ((arg0->unk_7EC & 1) == 0) {
        s32 index = arg0->unk_618 - 1;
        sMainCamController->unk_98 = 14;
        arg0->unk_61F = 255;
        BattleAnim_ApplyAnimationRecord(arg0, index);
    }
}

/* Ends the Dig emerge attack when Diglett/Dugtrio's animation finishes or on frame 25 for other species, clearing underground particles. */
void BattleAnim_UpdateDigEmergeFinish(ActivePokemon *arg0) {
    s16 temp_v0;

    temp_v0 = (arg0->displayObject.modelId);
    if ((temp_v0 == 0x32) || (temp_v0 == 0x33)) {
        if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
            BattleAnim_ReleaseOwnerPersistentEffects(arg0);
            BattleAnim_FinishActorAction(arg0);
            (arg0->unk_7F6) = 1;
        }
    } else if ((arg0->unk_7E8) == 0x19) {
        BattleAnim_ReleaseOwnerPersistentEffects(arg0);
        BattleAnim_FinishActorAction(arg0);
        (arg0->unk_7F6) = 1;
    }
}

/* Polls Dig resources, activates emerge camera stage set 6, starts Dig's attack animation, and notifies the announcer. */
void BattleAnim_BeginDigEmerge(ActivePokemon *arg0) {
    if (BattleAnim_TryCommitLoadedResources(arg0) == 0) {
        return;
    }
    BattleAnim_ConfigureDigEmergeRecord(arg0);
    BattleAnim_ResetOpponentToIdle(arg0);
    arg0->unk_7E8 = 0;
    BattleSnapshot_SetDuration(0x258);
    if (sMainCamController->unk_98 != 0x21) {
        BattleAnim_SetMainCameraStageSet(arg0, 6);
    }
    BattleAnim_SetActorEventTrack(arg0, (u8) arg0->unk_617);
    BattleAnim_SetActorAnimation(arg0, arg0->unk_616);
    BattleAnim_SetActorFrameWithVoice(arg0, arg0->unk_61B);
    BattleAnim_SetActorEventFrame(arg0, 0);
    Announcer_HandleMoveEvent(BattleActor_GetSideIndex(arg0) & 0xFF, 0x5B, arg0->displayObject.modelId, 0);
    arg0->unk_7F6 = 0;
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Per-frame Dig emerge callback that triggers emerge VFX and SFX on frame 2, clears underground flag 0x10, and checks completion. */
void BattleAnim_UpdateDigEmerge(ActivePokemon *arg0) {
    s32 result;
    if (BattleAnim_IsResourceLoadBusy(arg0) != 0) return;
    if (arg0->unk_7F6 != 0) return;
    if (arg0->unk_7E8 == 2) {
        if ((arg0->displayObject.modelId != 0x32) && (arg0->displayObject.modelId != 0x33)) {
            result = BattleActor_GetOpponent(arg0);
            BattleAnim_QueueMoveAttack(arg0->unk_618, arg0, result);
        }
        Audio_PlayMoveSound(arg0->unk_618, arg0->unk_658, 0);
        BattleAnim_SignalPrimaryEventFlag(arg0);
        arg0->unk_7F4 &= 0xFFEF;
    }
    BattleAnim_UpdateDigEmergeFinish(arg0);
}

/* Starts a two-turn charge move (Razor Wind, Solar Beam, Skull Bash, or Sky Attack) by requesting the move's resource list. */
void BattleAnim_StartChargeMove(ActivePokemon *arg0) {
    arg0->unk_618 = (u8) (sActiveSnapshotPtr->moveId);
    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 5;
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_RequestMoveResourceList(arg0);
    *(&arg0->unk_5C8[sActiveActorCallbackSlot]) = sActorCallbackNoop;
}

/* mkdraft:BattleAnim_ConfigureChargeMoveRecord begin */

/* Maps charge snapshot commands 0x16..0x19 (Razor Wind, Solar Beam, Skull Bash, Sky Attack) to their camera presets and cue records 0xFF..0x104. */
void BattleAnim_ConfigureChargeMoveRecord(ActivePokemon *arg0) {
    s32 index;

    if ((arg0->unk_7EC & 1) == 0) {
        if (sActiveSnapshotPtr->command == 0x16) {
            index = 0xFF;
        }
        if (sActiveSnapshotPtr->command == 0x17) {
            index = 0x101;
        }
        if (sActiveSnapshotPtr->command == 0x18) {
            index = 0x103;
        }
        if (sActiveSnapshotPtr->command == 0x19) {
            index = 0x104;
        }
        if (sActiveSnapshotPtr->command == 0x16) {
            BattleAnim_SelectCameraPreset(sMainCamController, sRazorWindChargeCamPreset);
        }
        if (sActiveSnapshotPtr->command == 0x17) {
            BattleAnim_SelectCameraPreset(sMainCamController, sSolarBeamChargeCamPreset);
        }
        if (sActiveSnapshotPtr->command == 0x18) {
            BattleAnim_SelectCameraPreset(sMainCamController, sSkullBashChargeCamPreset);
        }
        if (sActiveSnapshotPtr->command == 0x19) {
            BattleAnim_SelectCameraPreset(sMainCamController, sSkyAttackChargeCamPreset);
        }
        arg0->unk_61F = 0xFF;
        BattleAnim_ApplyAnimationRecord(arg0, index);
    }
}
/* mkdraft:BattleAnim_ConfigureChargeMoveRecord end */

/* Polls charge move resources, restores Substitute if needed, applies the charge cue/camera, and notifies the announcer. */
void BattleAnim_BeginChargeMove(ActivePokemon *arg0) {
    if (BattleAnim_TryCommitLoadedResources(arg0) == 0) return;
    BattleAnim_RestoreFromSubstitute(arg0);
    BattleAnim_ResetOpponentToIdle(arg0);
    BattleAnim_ConfigureChargeMoveRecord(arg0);
    if (sMainCamController->unk_98 != 0x21) BattleAnim_SetMainCameraStageSet(arg0, 0);
    BattleAnim_SetActorEventTrack(arg0, arg0->unk_617);
    BattleAnim_SetActorAnimation(arg0, arg0->unk_616);
    BattleAnim_SetActorFrameWithVoice(arg0, arg0->unk_61B);
    BattleAnim_SetActorEventFrame(arg0, 0);
    if (arg0->unk_61A == 0) {
        arg0->unk_7E8 = arg0->unk_61B - 1;
        BattleSnapshot_SetDuration(0x258);
    } else {
        arg0->unk_7E8 = arg0->unk_61B;
        BattleSnapshot_SetDuration(0x258);
    }
    Announcer_HandleMoveEvent(BattleActor_GetSideIndex(arg0) & 0xFF, arg0->unk_618, arg0->displayObject.modelId, 4);
    arg0->unk_7F6 = 0;
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Advances a two-turn charge move timeline: triggers charge VFX/SFX at unk_619, applies camera shake/env-map, and transitions to state 1 on completion. */
void BattleAnim_UpdateChargeTimeline(ActivePokemon *arg0) {
    ActivePokemon *a = arg0;
    if (a->unk_7E8 == (u8) a->unk_619) {
        BattleAnim_SignalPrimaryEventFlag(arg0);
        BattleAnim_QueueMoveCharge(a->unk_618, a, BattleActor_GetOpponent(arg0));
        if (sMainCamController->unk_98 == 4) {
            sMainCamController->unk_88 = 60.0f;
        }
        BattleCam_SetShakeAmplitude(0.0f);
        if (sActiveSnapshotPtr->moveId == 0x59) {
            BattleCam_SetShakeAmplitude(45.0f);
        }
        if (sActiveSnapshotPtr->moveId == 0x6A) {
            Model_SetEnvMapMode(&a->displayObject, 1);
        }
        Audio_PlayMoveSound(a->unk_618, a->unk_658, 4);
    }
    if (a->unk_61A == 0) {
        if (ModelAnim_IsFinished(&a->displayObject)) {
            BattleSnapshot_SetDuration(0);
            BattleAnim_ClearActorTransformState(a);
            a->unk_7E8 = 0;
            a->unk_7F6 = 1;
        }
    } else {
        if (ModelAnim_IsFinished(&a->displayObject)) {
            BattleAnim_PlayActorCueRecord(arg0, 0xFB);
        }
        if (a->unk_7E8 == a->unk_61A) {
            BattleSnapshot_SetDuration(0);
            BattleAnim_ClearActorTransformState(a);
            a->unk_7E8 = 0;
            a->unk_7F6 = 1;
        }
    }
}

/* Per-frame two-turn charge move callback that runs the charge timeline (state 0) then loops idle cue 251 (state 1). */
void BattleAnim_UpdateChargeMove(ActivePokemon *arg0) {

    if (BattleAnim_IsResourceLoadBusy(arg0) == 0) {
        s8 temp_v0 = arg0->unk_7F6;
        switch (temp_v0) {
        case 0:
            BattleAnim_UpdateChargeTimeline(arg0);
            return;
        case 1:
            if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
                BattleAnim_PlayActorCueRecord(arg0, 0xFB);
            }
            break;
        }
    }
}

/* Loads the move cue record for the current Beat Up ally strike onto actor arg0. */
void BattleAnim_ConfigureBeatUpRecord(ActivePokemon *arg0) {
    if ((arg0->unk_7EC & 1) == 0) {
        s32 index = arg0->unk_618 - 1;
        arg0->unk_616 = arg0->animationRecords[index].unk_00;
        BattleAnim_ApplyAnimationRecord(arg0, index);
    }
}

/* Starts a Beat Up ally strike (move 251) by asynchronously loading the striking party member's species model and clearing status VFX. */
void BattleAnim_StartBeatUpAllyLoad(ActivePokemon *arg0) {
    f64 reservation;
    u8 index;
    s32 value;

    arg0->unk_618 = sActiveSnapshotPtr->moveId;
    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 0;
    BattleSnapshot_SetDuration(0x258);
    arg0->unk_65C = sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].displaySpecies;
    index = BattleActor_GetSideIndex(arg0);
    value = Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].dvs);
    BattleAnim_RequestSpeciesModelLoad(arg0->unk_5C0, arg0->unk_65C, *(Func80041FA0State *)&sActiveSnapshotPtr->sides[index].color, value);
    BattleAnim_ReleaseOwnerPersistentEffects(arg0);
    BattleAnim_ResetOpponentToIdle(arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Polls the Beat Up ally model load and, once ready, swaps the actor to the ally species model and configures the strike camera. */
void BattleAnim_SwapBeatUpAllyModel(ActivePokemon *arg0) {
    BattleAnim_ApplyStatusOrStatePose(BattleActor_GetOpponent(arg0));
    if (SceneLoader_PollModelLoad(arg0->unk_5C0) != 0) {
        BattleAnim_ResetOpponentToIdle(arg0);
        BattleAnim_ClearEffectsAndFadeSfx();
        BattleAnim_RestoreFromSubstitute(arg0);
        BattleAnim_RebuildSpeciesModel(arg0);
        BattleAnim_ConfigureBeatUpRecord(arg0);
        arg0->unk_7F6 = 1;
        arg0->unk_7E8 = 0;
        BattleAnim_SelectCameraPreset(sMainCamController,
            (u16)sMoveCameraPresetTable[arg0->unk_618 - 1].unk_00);
        BattleAnim_SetMainCameraStageSet(arg0, 0);
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Waits for Beat Up resources, starts the ally strike animation from unk_61B, signals primary sync flag, and notifies the announcer. */
void BattleAnim_BeginBeatUpAllyAnim(ActivePokemon *arg0) {
    if (BattleAnim_TryCommitLoadedResources(arg0) != 0) {
        BattleAnim_SetActorEventTrack(arg0, arg0->unk_617);
        BattleAnim_SetActorAnimation(arg0, arg0->unk_616);
        BattleAnim_SetActorEventFrame(arg0, arg0->unk_61B);
        BattleAnim_SetActorFrameWithVoice(arg0, arg0->unk_61B);
        if (arg0->unk_61A == 0) {
            arg0->unk_7E8 = arg0->unk_61B - 1;
            BattleSnapshot_SetDuration(0x258);
        } else {
            arg0->unk_7E8 = arg0->unk_61B;
            BattleSnapshot_SetDuration(0x258);
        }
        BattleAnim_SignalPrimaryEventFlag(arg0);
        arg0->unk_7F6 = 3;
        Announcer_HandleMoveEvent(BattleActor_GetSideIndex(arg0) & 0xFF, arg0->unk_618, arg0->displayObject.modelId, 0);
    }
}

/* Triggers Beat Up strike VFX and SFX at unk_619 and transitions to state 4 once the strike animation or duration finishes. */
void BattleAnim_UpdateBeatUpAllyAttack(ActivePokemon *arg0) {
    if (arg0->unk_7E8 == (u8) arg0->unk_619) {
        BattleCameraController *state = sMainCamController;
        if (state->unk_98 == 4) state->unk_88 = 60.0f;
        BattleCam_SetShakeAmplitude(0.0f);
        if ((sActiveSnapshotPtr->animFlags & 7) == 1) Audio_PlayMoveSound(arg0->unk_618, arg0->unk_658, 2);
        else Audio_PlayMoveSound(arg0->unk_618, arg0->unk_658, 0);
        BattleAnim_QueueMoveAttack(arg0->unk_618, arg0, BattleActor_GetOpponent(arg0));
    }
    if (arg0->unk_61A == 0) {
        if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
            BattleAnim_ClearActorTransformState(arg0);
            arg0->unk_7E8 = 0;
            arg0->unk_7F6 = 4;
            BattleSnapshot_SetDuration(0);
        }
    } else {
        if (ModelAnim_IsFinished(&arg0->displayObject) != 0) BattleAnim_PlayActorCueRecord(arg0, 0xFB);
        if (arg0->unk_7E8 == arg0->unk_61A) {
            BattleAnim_ClearActorTransformState(arg0);
            arg0->unk_7E8 = 0;
            arg0->unk_7F6 = 4;
            BattleSnapshot_SetDuration(0);
        }
    }
}

/* Per-frame Beat Up state machine cycling through move init (1), resource/anim start (2), strike playback (3), and final-frame hold (4). */
void BattleAnim_UpdateBeatUpSequence(ActivePokemon *arg0) {
    switch (arg0->unk_7F6) {
        case 1:
            arg0->unk_618 = sActiveSnapshotPtr->moveId;
            arg0->unk_7EA = 0;
            arg0->unk_7F6 = 2;
            break;
        case 2:
            BattleAnim_BeginBeatUpAllyAnim(arg0);
            break;
        case 3:
            BattleAnim_UpdateBeatUpAllyAttack(arg0);
            break;
        case 4:
            BattleAnim_SetAnimationAndFrame(arg0, arg0->unk_616, arg0->unk_617, arg0->unk_61A);
            break;
    }
}

/* Selects a random attack camera preset from sCamPresetPoolStandard and loads the Pound (move 1) cue record for a confusion self-hit. */
void BattleAnim_ConfigureConfusionHitRecord(ActivePokemon *arg0) {
    s32 sp1C;

    if ((arg0->unk_7EC & 1) == 0) {
        sp1C = arg0->unk_618 - 1;
        sMainCamController->unk_98 =
            ((u16 *) &sCamPresetPoolStandard)[Math_NextLcg() % 6];
        arg0->unk_61F = 0xFF;
        BattleAnim_ApplyAnimationRecord(arg0, sp1C);
    }
}

/* Starts a confusion self-hit windup (cmd 1), using move ID 1, clearing stale status VFX, and requesting its resource list. */
void BattleAnim_StartConfusionSelfHit(ActivePokemon *arg0) {
    (arg0->unk_7E8) = 0;
    (arg0->unk_7F6) = 5;
    arg0->unk_618 = 1;
    BattleAnim_ClearStaleStatusEffects(arg0);
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_RequestMoveResourceList(arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Polls resources for a confusion self-hit windup, restores Substitute if needed, sets the camera, and starts the animation. */
void BattleAnim_BeginConfusionSelfHit(ActivePokemon *arg0) {
    if (BattleAnim_TryCommitLoadedResources(arg0) != 0) {
        BattleAnim_RestoreFromSubstitute(arg0);
        arg0->unk_7F6 = 0;
        BattleAnim_ConfigureConfusionHitRecord(arg0);
        BattleAnim_ResetOpponentToIdle(arg0);
        BattleAnim_SetMainCameraStageSet(arg0, 0);
        BattleAnim_SetActorEventTrack(arg0, arg0->unk_617);
        BattleAnim_SetActorAnimation(arg0, arg0->unk_616);
        BattleAnim_SetActorEventFrame(arg0, 0);
        BattleAnim_SetActorFrameWithVoice(arg0, arg0->unk_61B);
        arg0->unk_7E8 = arg0->unk_61B;
        BattleSnapshot_SetDuration(0x258);
        BattleAnim_SignalPrimaryEventFlag(arg0);
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Ends the confusion self-hit windup when the animation or duration unk_61A completes, clearing the transform and snapshot hold. */
void BattleAnim_UpdateConfusionHitFinish(ActivePokemon *arg0) {
    if (arg0->unk_61A == 0) {
        if (ModelAnim_IsFinished(&arg0->displayObject)) {
            BattleSnapshot_SetDuration(0);
            BattleAnim_ClearActorTransformState(arg0);
            arg0->unk_7E8 = 0;
            arg0->unk_7F6 = 1;
        }
    } else if (arg0->unk_7E8 == arg0->unk_61A) {
        BattleAnim_ClearActorTransformState(arg0);
        arg0->unk_7E8 = 0;
        arg0->unk_7F6 = 1;
        BattleSnapshot_SetDuration(0);
    }
}

/* Per-frame confusion self-hit callback that triggers impact VFX and SFX 0x12C at unk_619 and monitors completion. */
void BattleAnim_UpdateConfusionSelfHit(ActivePokemon *arg0)
{
  if ((BattleAnim_IsResourceLoadBusy(arg0) == 0) && ((arg0->unk_7F6) == 0))
  {
    if ((arg0->unk_7E8) == ((u8) arg0->unk_619))
    {
      BattleAnim_QueueMoveAttack(arg0->unk_618, arg0, BattleActor_GetOpponent(arg0));
      Audio_PlayMoveSound(0x12C, arg0->unk_658, 0);
    }
    BattleAnim_UpdateConfusionHitFinish(arg0);
  }
}


/* Sets hit-reaction duration unk_61A, extending it for critical-hit VFX (animFlags 0x10) and setting negative lead-in timing when unk_619 <= 0. */
void BattleAnim_SetHitReactionDuration(ActivePokemon *arg0, s16 arg1) {
    arg0->unk_61A = arg1;
    if (sActiveSnapshotPtr->animFlags & 0x10) {
        if (arg0->unk_61A - arg0->unk_620 < 40) {
            arg0->unk_61A += 40 - (arg0->unk_61A - arg0->unk_620);
        }
    }
    if (arg0->unk_619 <= 0) {
        arg0->unk_7E8 = arg0->unk_619 - 1;
    }
    BattleSnapshot_SetDuration(0x258);
    sHitKoShortenedFlag = 0;
}

/* Loads target hit-reaction timing/anchor fields, assigns target movement transform unk_61F, and selects the hit camera preset by command. */
void BattleAnim_ConfigureAnimationCamera(ActivePokemon *arg0) {
    if (arg0->unk_7EC & 1) return;
    arg0->unk_619 = arg0->animationRecords[arg0->unk_618 - 1].unk_07;
    arg0->unk_61A = arg0->animationRecords[arg0->unk_618 - 1].unk_0A;
    arg0->unk_620 = arg0->animationRecords[arg0->unk_618 - 1].unk_08;
    arg0->unk_61C = arg0->animationRecords[254].unk_02;
    arg0->unk_61D = arg0->animationRecords[254].unk_03;
    arg0->unk_628 = arg0->animationRecords[arg0->unk_618 - 1].unk_10;
    arg0->unk_62A = arg0->animationRecords[arg0->unk_618 - 1].unk_11;
    arg0->unk_62C = arg0->animationRecords[arg0->unk_618 - 1].unk_12;
    arg0->unk_661 = arg0->animationRecords[arg0->unk_618 - 1].unk_13;
    if (arg0->unk_618 == 23 || arg0->unk_618 == 34) arg0->unk_61F = 15;
    else if (arg0->unk_618 == 205) arg0->unk_61F = 18;
    else if (BattleScene_U16ArrayContains(arg0->unk_618, sLassoSqueezeHitMoves, 10) != 0) arg0->unk_61F = 16;
    else if (arg0->unk_618 == 18 || arg0->unk_618 == 46) arg0->unk_61F = 21;
    else arg0->unk_61F = 255;
    switch (sActiveSnapshotPtr->command) {
    case 16: case 20: case 75: BattleAnim_SelectCameraPreset(sMainCamController, 40); break;
    case 17: sMainCamController->unk_98 = sCamPresetPoolStandard[Math_NextLcg() % 6]; break;
    case 13: BattleAnim_SelectCameraPreset(sMainCamController, (u16)sMoveCameraPresetTable[arg0->unk_618 - 1].unk_04); break;
    case 15: BattleAnim_SelectCameraPreset(sMainCamController, (u16)sMoveCameraPresetTable[arg0->unk_618 - 1].unk_04); break;
    case 21: sMainCamController->unk_98 = 3; break;
    case 14: case 59: BattleAnim_SelectCameraPreset(sMainCamController, (u16)sMoveCameraPresetTable[arg0->unk_618 - 1].unk_04); break;
    case 18: sMainCamController->unk_98 = 3; break;
    case 11: BattleAnim_SelectCameraPreset(sMainCamController, (u16)sMoveCameraPresetTable[arg0->unk_618 - 1].unk_04); break;
    case 12: BattleAnim_SelectCameraPreset(sMainCamController, (u16)sMoveCameraPresetTable[arg0->unk_618 - 1].unk_04); break;
    case 19: sMainCamController->unk_98 = 22; break;
    default: BattleAnim_SelectCameraPreset(sMainCamController, (u16)sMoveCameraPresetTable[arg0->unk_618 - 1].unk_04); break;
    }
}

/* Computes a target's hit-reaction duration from hit cue 254 length (minimum 80 frames, or 60 on no-effect/protect) and aligns the idle lead-in. */
void BattleAnim_ComputeHitReactionDuration(ActivePokemon *arg0) {
    s16 height;
    s32 timer;
    if (arg0->unk_619 <= 0)
        timer = arg0->unk_619 - 1;
    BattleAnim_PlayActorCueRecord(arg0, 0xFE);
    height = (s16) (arg0->displayObject.unk_040.unk_04)->unk_0A;
    if (timer < 0)
        BattleAnim_PlayRecordAlignedFrame(arg0, 0xFB, -timer);
    else
        BattleAnim_PlayRecordAlignedFrame(arg0, 0xFB, arg0->unk_7E8);
    if (height < 0x50)
        height = 0x50;
    if ((sActiveSnapshotPtr->animFlags & 7) == 2 || (sActiveSnapshotPtr->animFlags & 7) == 5)
        height = (s16)0x3C;
    BattleAnim_SetHitReactionDuration(arg0, height);
}

/* Starts a target hit-reaction sequence (Row 4 slot 0), choosing moveId (or 1 for self/recoil cmds 16/20/75) and requesting hit resources. */
void BattleAnim_BeginMoveAnimation(ActivePokemon *arg0) {
    BattleSnapshot_SetDuration(300);
    if (sActiveSnapshotPtr->command == 16 || sActiveSnapshotPtr->command == 20 || sActiveSnapshotPtr->command == 75) {
        arg0->unk_618 = 1;
    } else {
        arg0->unk_618 = sActiveSnapshotPtr->moveId;
    }
    if (sActiveSnapshotPtr->command != 18 && sActiveSnapshotPtr->command != 19 && sActiveSnapshotPtr->command != 17) {
        if (sActiveSnapshotPtr->moveId == 18 || sActiveSnapshotPtr->moveId == 46) {
            BattleAnim_ReleaseOwnerPersistentEffects(arg0);
        }
    }
    BattleAnim_ClearTransientEffects();
    if (arg0->unk_7EC & 1) {
        BattleAnim_RequestMoveResourceList(arg0);
    } else {
        BattleAnim_RequestHitResourceList(arg0);
    }
    if (BattleScene_U16ArrayContains(arg0->unk_618, sActorRenderFlag2Moves, 10) != 0) {
        arg0->displayObject.unk_000.unk_02 |= 2;
    }
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

extern void BattleAnim_ConfigureAnimationCamera(ActivePokemon *);
/* Polls hit resources and initializes the target's hit-reaction animation, duration, camera, and announcer call based on snapshot command. */
void BattleAnim_InitializeCategoryAction(ActivePokemon *arg0) {
    s16 duration;
    if (BattleAnim_TryCommitLoadedResources(arg0) == 0) return;
    if (sActiveSnapshotPtr->command != 16 && sActiveSnapshotPtr->command != 20 && sActiveSnapshotPtr->command != 75) BattleAnim_SyncActiveSubstituteModel(arg0);
    BattleAnim_PlayActorCueRecord(BattleActor_GetOpponent(arg0), 251);
    BattleAnim_ConfigureAnimationCamera(arg0);
    arg0->unk_7F6 = 0;
    arg0->unk_7E8 = 0;
    switch (sActiveSnapshotPtr->command) {
    case 17:
        BattleAnim_PlayActorCueRecord(arg0, 251);
        BattleAnim_ApplyStatusOrStatePose(arg0);
        BattleAnim_SetHitReactionDuration(arg0, 60);
        BattleAnim_QueueMoveImpactChecked(arg0->unk_618, BattleActor_GetOpponent(arg0), arg0);
        Audio_PlayMoveSound(arg0->unk_618, arg0->unk_658, 5);
        break;
    case 13: case 15: case 21:
        BattleAnim_PlayActorCueRecord(arg0, 254);
        BattleAnim_ApplyFreezePose(arg0);
        BattleAnim_SetHitReactionDuration(arg0, 60);
        break;
    case 14: case 59:
        BattleAnim_PlayActorCueRecord(arg0, 254);
        duration = (arg0->displayObject.unk_040.unk_04)->unk_0A;
        if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & 4) != 0) BattleAnim_ApplyStatusOrStatePose(arg0);
        else BattleAnim_PlayActorCueRecord(arg0, 251);
        if (sActiveSnapshotPtr->command == 59) BattleAnim_SetHitReactionDuration(arg0, 60);
        else BattleAnim_SetHitReactionDuration(arg0, duration);
        break;
    case 18:
        BattleAnim_ApplyFreezePose(arg0);
        BattleAnim_SetHitReactionDuration(arg0, 60);
        BattleAnim_QueueMoveImpactChecked(arg0->unk_618, BattleActor_GetOpponent(arg0), arg0);
        Audio_PlayMoveSound(arg0->unk_618, arg0->unk_658, 5);
        break;
    case 12:
        BattleAnim_PlayActorCueRecord(arg0, 254);
        duration = (arg0->displayObject.unk_040.unk_04)->unk_0A;
        BattleAnim_PlayActorCueRecord(arg0, 251);
        BattleAnim_SetHitReactionDuration(arg0, duration);
        break;
    case 19:
        BattleAnim_ApplySleepPose(arg0);
        BattleAnim_SetHitReactionDuration(arg0, 60);
        BattleAnim_QueueMoveImpactChecked(arg0->unk_618, BattleActor_GetOpponent(arg0), arg0);
        Audio_PlayMoveSound(arg0->unk_618, arg0->unk_658, 5);
        break;
    case 11:
        BattleAnim_PlayActorCueRecord(arg0, 254);
        BattleAnim_PlayActorCueRecord(arg0, 251);
        BattleAnim_ApplySleepPose(arg0);
        BattleAnim_SetHitReactionDuration(arg0, 60);
        break;
    case 10:
        if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & 2) != 0) {
            BattleAnim_ApplyStatusOrStatePose(arg0);
            BattleAnim_SetHitReactionDuration(arg0, 60);
        } else if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & 4) != 0) {
            BattleAnim_ApplyStatusOrStatePose(arg0);
            BattleAnim_SetHitReactionDuration(arg0, 60);
        } else BattleAnim_ComputeHitReactionDuration(arg0);
        break;
    case 75:
    default:
        BattleAnim_ComputeHitReactionDuration(arg0);
        BattleAnim_SetHitReactionDuration(arg0, 70);
        break;
    }
    BattleAnim_ResetOpponentToIdle(arg0);
    if (sMainCamController->unk_98 != 33) BattleAnim_SetMainCameraStageSet(arg0, 1);
    if (Move_GetEffect(sActiveSnapshotPtr->moveId) == 77 || Move_GetEffect(sActiveSnapshotPtr->moveId) == 29 || sActiveSnapshotPtr->moveId == 251 || sActiveSnapshotPtr->moveId == 167) {
        if (sActiveSnapshotPtr->animParam0 != sActiveSnapshotPtr->animParam1) {
            if (sActiveSnapshotPtr->animParam0 != sActiveSnapshotPtr->animParam1) arg0->unk_61A = 40;
        }
    }
    if (arg0->unk_618 == 217 || arg0->unk_618 == 168) {
        if ((sActiveSnapshotPtr->animFlags & 64) != 0 || (sActiveSnapshotPtr->animFlags & 32) != 0) Announcer_HandleMoveEvent((u8)BattleActor_GetSideIndex(arg0), arg0->unk_618, arg0->displayObject.modelId, 11);
        else Announcer_HandleMoveEvent((u8)BattleActor_GetSideIndex(arg0), arg0->unk_618, arg0->displayObject.modelId, 1);
    } else if ((sActiveSnapshotPtr->animFlags & 7) == 1) Announcer_HandleMoveEvent((u8)BattleActor_GetSideIndex(arg0), arg0->unk_618, arg0->displayObject.modelId, 2);
    else Announcer_HandleMoveEvent((u8)BattleActor_GetSideIndex(arg0), arg0->unk_618, arg0->displayObject.modelId, 1);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    BattleAnim_HoldDiglettBurrowPose(arg0);
}

/* Shortens the remaining hit-reaction duration to 50 frames once the target's displayed HP bar reaches zero. */
void BattleAnim_ShortenDurationOnKo(ActivePokemon *arg0) {
    extern f32 BattleHud_GetDisplayedHp(s32);
    s32 temp_v0;

    if ((BattleHud_GetDisplayedHp(BattleActor_GetSideIndex(arg0) & 0xFF) == 0.0f) &&
        (sHitKoShortenedFlag == 0)) {
        temp_v0 = arg0->unk_7E8 + 0x32;
        if (temp_v0 < arg0->unk_61A) {
            arg0->unk_61A = (u8)temp_v0;
        }
        sHitKoShortenedFlag = 1;
    }
}

/* Checks KO shortening and ends the hit reaction when unk_7E8 reaches unk_61A, clearing freeze/sleep pose bits and resetting state. */
void BattleAnim_CheckHitReactionEnd(ActivePokemon *arg0) {
    s32 state;
    BattleAnim_ShortenDurationOnKo(arg0);
    state = arg0->unk_61A;
    if (state == 0xF) {
        if (arg0->unk_7E8 == state) {
            BattleAnim_FinishActorAction(arg0);
            arg0->unk_7E8 = 0x12C;
            arg0->unk_7F6 = 1;
        }
    } else if (arg0->unk_7E8 == state) {
        arg0->unk_7F4 &= 0xFFFE;
        arg0->unk_7F4 &= 0xFFFD;
        BattleAnim_FinishActorAction(arg0);
        arg0->unk_7E8 = 0x12C;
        arg0->unk_7F6 = 1;
    }
}

/* Plays critical-hit sound effect 16 and spawns critical-hit visual effect 0xFD when animFlags bit 0x10 is set at frame unk_619. */
void BattleAnim_TriggerCriticalHitVfx(ActivePokemon *arg0) {
    if ((((u8) arg0->unk_619) == (arg0->unk_7E8)) && ((sActiveSnapshotPtr->animFlags) & 0x10)) {
        Audio_PlayBattleSfx(0x10, 0, 0);
        BattleAnim_QueueEventAnim(0xFD, arg0);
    }
}

/* Applies fixed hit-reaction durations for Lock-On, Rollout, Whirlwind, Roar, Spite, and Foresight, cycling three camera cuts for Foresight. */
void BattleAnim_UpdateMoveFramesAndCamera(ActivePokemon *arg0) {
    if (arg0->unk_618 == 199) arg0->unk_61A = 120;
    if (arg0->unk_618 == 205) arg0->unk_61A = 90;
    if (arg0->unk_618 == 18) arg0->unk_61A = 50;
    if (arg0->unk_618 == 46) arg0->unk_61A = 50;
    if (arg0->unk_618 == 180) arg0->unk_61A = 120;
    if (arg0->unk_618 == 193) {
        arg0->unk_61A = 80;
        arg0->unk_619 = 0;
        if (arg0->unk_7E8 % 12 == 0) {
            if (arg0->unk_7E8 < 37) {
                sMainCamController->unk_98 = sForesightCamPresetSeq[arg0->unk_7E8 / 12];
                BattleAnim_SetMainCameraStageSet(arg0, 1);
            }
        }
    }
}

/* Triggers camera shake amplitude (10, 15, 20, or 25 units) on the frame after impact based on hit-effectiveness flags. */
void BattleAnim_ApplyHitCameraShake(ActivePokemon *arg0) {
    if (arg0->unk_7E8 != (s8)(u8) arg0->unk_619 + 1) return;
    if ((sActiveSnapshotPtr->animFlags & 7) == 2) BattleCam_SetShakeAmplitude(10.0f);
    if ((sActiveSnapshotPtr->animFlags & 7) == 0) BattleCam_SetShakeAmplitude(15.0f);
    if ((sActiveSnapshotPtr->animFlags & 7) == 3) BattleCam_SetShakeAmplitude(20.0f);
    if ((sActiveSnapshotPtr->animFlags & 7) == 4) BattleCam_SetShakeAmplitude(25.0f);
}

/* Plays the target's hit cue (record 254) on freeze hits (cmd 14) or damaging hits, skipping Mean Look (0xD4) and zero-damage flags. */
void BattleAnim_PlayTargetHitCue(ActivePokemon *arg0) {
    s32 temp_v0;

    if ((sActiveSnapshotPtr->command) == 0xE) {
        BattleAnim_PlayActorCueRecord(arg0, 0xFE);
        return;
    }
    temp_v0 = (sActiveSnapshotPtr->animFlags) & 7;
    if ((temp_v0 != 6) && ((arg0->unk_618) != 0xD4) && (temp_v0 != 2) && (temp_v0 != 5)) {
        BattleAnim_PlayActorCueRecord(arg0, 0xFE);
    }
}

/* Plays only the hit animation (record 254 without altering event track) from frame 0 when the hit deals damage. */
void BattleAnim_PlayTargetHitAnimOnly(ActivePokemon *arg0) {
    s32 temp_v0;

    temp_v0 = sActiveSnapshotPtr->animFlags & 7;
    if ((temp_v0 != 6) && (temp_v0 != 2) && (temp_v0 != 5)) {
        BattleAnim_SetActorAnimation(arg0,
            arg0->animationRecords[254].unk_00);
        BattleAnim_SetActorFrameWithVoice(arg0, 0);
    }
}

/* Cuts to camera stage set 25 on frame unk_619 + 2 when the target is hit by Lock-On (move 0xC7). */
void BattleAnim_TriggerLockOnHitCamera(ActivePokemon *arg0) {

    if ((arg0->unk_7E8 == (arg0->unk_619 + 2)) &&
        (arg0->unk_618 == 0xC7)) {
        BattleAnim_PrepareSoloActorForCamera(sMainCamController->camera, arg0);
        BattleCam_ApplyPresetWithFaintHeight(sMainCamController->camera, arg0,
            sMainCamController->unk_98);
        BattleAnim_SetMainCameraStageSet(arg0, 0x19);
    }
}

/* Plays target impact sound effects and the defender's hurt cry (if awake and unfrozen), with special handling for Supersonic, Present, and Thief. */
void BattleAnim_DispatchActionFeedback(ActivePokemon *arg0) {
    s32 selection;
    selection = arg0->unk_618;
    if (arg0->unk_618 == 48) {
        if ((sActiveSnapshotPtr->animFlags & 7) != 5) {
            Audio_PlayBattleSfx(8, 0, 0);
        }
        Audio_PlayMoveSound(arg0->unk_618, arg0->unk_658, 1);
    } else if (selection == 217 || selection == 168) {
        if ((sActiveSnapshotPtr->animFlags & 0x40) != 0 || (sActiveSnapshotPtr->animFlags & 0x20) != 0) {
            Audio_PlayMoveSound(arg0->unk_618, arg0->unk_658, 11);
        } else {
            Audio_PlayMoveSound(arg0->unk_618, arg0->unk_658, 1);
        }
    } else {
        Audio_PlayMoveSound(arg0->unk_618, arg0->unk_658, 1);
        if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status != 32 &&
            (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) == 0) {
            if ((sActiveSnapshotPtr->animFlags & 7) == 3 || (sActiveSnapshotPtr->animFlags & 7) == 4) Audio_PlayCry(arg0->displayObject.modelId, 6);
            else Audio_PlayCry(arg0->displayObject.modelId, 5);
        }
    }
}

/* Signals the primary event synchronization flag at impact frame unk_619, or delayed by +57 frames for Present and +19 for Rollout. */
void BattleAnim_SignalHitCompletionTiming(ActivePokemon *arg0)
{
  u8 temp_v0;
  if ((arg0->unk_618) == 0xD9)
  {
    if ((arg0->unk_7E8) == ((arg0->unk_619) + 0x39))
    {
      BattleAnim_SignalPrimaryEventFlag(arg0);
    }
  }
  else
    if ((arg0->unk_618) == 0xCD)
  {
    if ((arg0->unk_7E8) == ((arg0->unk_619) + 0x13))
    {
      BattleAnim_SignalPrimaryEventFlag(arg0);
    }
  }
  else
    if ((arg0->unk_7E8) == (arg0->unk_619))
  {
    BattleAnim_SignalPrimaryEventFlag(arg0);
  }
}

/* Returns 1 at impact frame unk_619 when the hit result is not suppressed (animFlags & 7 != 6). */
s32 BattleAnim_ShouldTriggerHitEffect(ActivePokemon *arg0) {
    if (((arg0->unk_7E8) == (arg0->unk_619)) && (((sActiveSnapshotPtr->animFlags) & 7) != 6)) {
        return 1;
    }
    return 0;
}

/* Updates a hit reaction on an underground target, triggering non-lasso hit VFX, movement transform, feedback, shake, and completion. */
void BattleAnim_UpdateUndergroundHitReaction(ActivePokemon *arg0) {
    BattleAnim_UpdateMoveFramesAndCamera(arg0);
    BattleAnim_ApplyStatusOrStatePose(arg0);
    if (BattleAnim_ShouldTriggerHitEffect(arg0)) {
        if (BattleScene_U16ArrayContains(arg0->unk_618, sLassoSqueezeHitMoves, 10) == 0) {
            BattleAnim_QueueMoveImpactChecked(arg0->unk_618, BattleActor_GetOpponent(arg0), arg0);
        }
        BattleAnim_InitMovementByType(arg0, arg0->unk_61F);
        BattleAnim_DispatchActionFeedback(arg0);
    }
    BattleAnim_ApplyHitCameraShake(arg0);
    BattleAnim_SignalHitCompletionTiming(arg0);
    BattleAnim_TriggerLockOnHitCamera(arg0);
    if (arg0->unk_7E8 == arg0->unk_619 + 10) {
        BattleAnim_SignalSecondaryEventFlag(arg0);
    }
    if (arg0->unk_7E8 == arg0->unk_61A) {
        BattleAnim_ClearActorTransformState(arg0);
        BattleSnapshot_SetDuration(0);
    }
}

/* Updates a hit reaction on a flying target, looping flying idle cue 262 while triggering hit VFX, movement transform, feedback, and shake. */
void BattleAnim_UpdateFlyingHitReaction(ActivePokemon *arg0) {
    BattleAnim_UpdateMoveFramesAndCamera(arg0);
    if (ModelAnim_IsFinished(&arg0->displayObject)) {
        BattleAnim_PlayActorCueRecord(arg0, 0x106);
    }
    if (BattleAnim_ShouldTriggerHitEffect(arg0)) {
        BattleAnim_QueueMoveImpactChecked(arg0->unk_618, BattleActor_GetOpponent(arg0), arg0);
        BattleAnim_InitMovementByType(arg0, arg0->unk_61F);
        BattleAnim_DispatchActionFeedback(arg0);
    }
    BattleAnim_ApplyHitCameraShake(arg0);
    BattleAnim_SignalHitCompletionTiming(arg0);
    BattleAnim_TriggerLockOnHitCamera(arg0);
    if (arg0->unk_7E8 == arg0->unk_619 + 10) {
        BattleAnim_SignalSecondaryEventFlag(arg0);
    }
    if (arg0->unk_7E8 == arg0->unk_61A) {
        BattleAnim_ClearActorTransformState(arg0);
        BattleSnapshot_SetDuration(0);
    }
}

/* Updates standard and sleeping target hit reactions: plays hit cue, critical/impact VFX, SFX, target movement transform (including Rollout pose), and end check. */
void BattleAnim_UpdateTimedMoveEvents(ActivePokemon *arg0) {
    BattleAnim_UpdateMoveFramesAndCamera(arg0);
    if (arg0->unk_7E8 == 0) {
        if (sActiveSnapshotPtr->command == 11) {
            if (BattleAnim_UsesFullSleepAnim(arg0) != 0) {
                if (arg0->displayObject.modelId == 252) {
                    if ((sActiveSnapshotPtr->animFlags & 7) != 2) BattleAnim_PlayTargetHitAnimOnly(arg0);
                } else {
                    if ((sActiveSnapshotPtr->animFlags & 7) != 2) BattleAnim_PlaySleepingHitAnim(arg0);
                }
            } else {
                BattleAnim_ApplySleepPose(arg0);
                BattleAnim_PlayTargetHitAnimOnly(arg0);
            }
        } else {
            BattleAnim_PlayTargetHitCue(arg0);
        }
    }
    BattleAnim_TriggerCriticalHitVfx(arg0);
    if (BattleAnim_ShouldTriggerHitEffect(arg0) != 0) {
        BattleAnim_QueueMoveImpactChecked(arg0->unk_618, BattleActor_GetOpponent(arg0), arg0);
        BattleAnim_InitMovementByType(arg0, arg0->unk_61F);
        switch (sActiveSnapshotPtr->command) {
        case 16: Audio_PlayBattleSfx(17, 0, 0); break;
        case 20: Audio_PlayBattleSfx(18, 0, 0); break;
        default: BattleAnim_DispatchActionFeedback(arg0); break;
        }
    }
    BattleAnim_SignalHitCompletionTiming(arg0);
    BattleAnim_TriggerLockOnHitCamera(arg0);
    BattleAnim_ApplyHitCameraShake(arg0);
    if (arg0->unk_7E8 >= arg0->unk_619 + 20 && arg0->unk_618 == 205) {
        if (arg0->unk_658 == 16 || arg0->unk_658 == 17 || arg0->unk_658 == 18) {
            BattleAnim_PlayActorCueAtFrame(arg0, 254, 1);
        } else if (arg0->displayObject.modelId == 101) {
            BattleAnim_SetActorAnimation(arg0, 8);
        } else {
            BattleAnim_PlayActorCueAtFrame(arg0, 251, 1);
        }
    }
    if (arg0->unk_7E8 >= arg0->unk_619) {
        BattleAnim_UpdateMovementByType(arg0, arg0->unk_61F);
    }
    if (arg0->unk_7E8 == arg0->unk_619 + 10) BattleAnim_SignalSecondaryEventFlag(arg0);
    if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
        BattleAnim_SetActorAnimation(arg0, (arg0->animationRecords)[251].unk_00);
        if (sActiveSnapshotPtr->command == 11) BattleAnim_ApplySleepPose(arg0);
    }
    BattleAnim_CheckHitReactionEnd(arg0);
}

/* Updates a newly frozen target hit reaction (cmd 14): plays hit cue, freeze SFX 9, locks freeze pose at frame 0/6, and spawns ice block VFX 0xFE. */
void BattleAnim_UpdateFreezeHitReaction(ActivePokemon *arg0) {
    BattleAnim_UpdateMoveFramesAndCamera(arg0);
    if (arg0->unk_7E8 == 0) {
        BattleAnim_PlayActorCueRecord(arg0, 0xFE);
    }
    if (BattleAnim_ShouldTriggerHitEffect(arg0) != 0) {
        BattleAnim_QueueMoveImpactChecked(arg0->unk_618, BattleActor_GetOpponent(arg0), arg0);
        BattleAnim_DispatchActionFeedback(arg0);
        Audio_PlayBattleSfx(9, 0, 0);
        arg0->unk_7F4 |= 0x20;
    }
    BattleAnim_ApplyHitCameraShake(arg0);
    BattleAnim_SignalHitCompletionTiming(arg0);
    BattleAnim_TriggerCriticalHitVfx(arg0);
    if (arg0->unk_7E8 == arg0->unk_619 + 10) {
        BattleAnim_SignalSecondaryEventFlag(arg0);
    }
    if (BattleScene_U16ArrayContains((u16) arg0->displayObject.modelId, sFreezeFrameZeroSpecies, 10)) {
        if ((arg0->displayObject.unk_040.unk_08 >> 16) == 0) BattleAnim_ApplyFreezePose(arg0);
    } else if ((arg0->displayObject.unk_040.unk_08 >> 16) == 6) BattleAnim_ApplyFreezePose(arg0);
    if (arg0->unk_7E8 == 8) BattleAnim_QueueEventAnim(0xFE, arg0);
    if (arg0->unk_7E8 == 9) {
        s32 i = BattleActor_GetSideIndex(arg0);
        if ((sActiveSnapshotPtr->sides[i].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) ||
            ((i = BattleActor_GetSideIndex(arg0)), (sActiveSnapshotPtr->sides[i].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND))) BattleAnim_HideOwnerStatusEffect(arg0, 1);
    }
    BattleAnim_ApplyStatusOrStatePose(arg0);
    BattleAnim_CheckHitReactionEnd(arg0);
}

/* Updates target freeze reaction when a move breaks Substitute and freezes the defender (command 59), playing hit feedback, SFX 9, frozen pose, and ice block VFX 0xFE. */
void BattleAnim_UpdateFreezeAfterSubBreak(ActivePokemon *a) {
    s32 i;
    if (a->unk_7E8 == 0)
        BattleAnim_PlayActorCueRecord(a, 0xFE);
    if (BattleAnim_ShouldTriggerHitEffect(a)) {
        BattleAnim_DispatchActionFeedback(a);
        Audio_PlayBattleSfx(9, 0, 0);
        a->unk_7F4 |= 0x20;
    }
    BattleAnim_SignalHitCompletionTiming(a);
    if (a->unk_7E8 == a->unk_619 + 10)
        BattleAnim_SignalSecondaryEventFlag(a);
    if (BattleScene_U16ArrayContains((u16) a->displayObject.modelId, sFreezeFrameZeroSpecies, 10)) {
        if ((a->displayObject.unk_040.unk_08 >> 16) == 0)
            BattleAnim_ApplyFreezePose(a);
    } else if ((a->displayObject.unk_040.unk_08 >> 16) == 6)
        BattleAnim_ApplyFreezePose(a);
    if (a->unk_7E8 == 8)
        BattleAnim_QueueEventAnim(0xFE, a);
    if (a->unk_7E8 == 9) {
        i = BattleActor_GetSideIndex(a);
        if ((sActiveSnapshotPtr->sides[i].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) ||
            (i = BattleActor_GetSideIndex(a), (sActiveSnapshotPtr->sides[i].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND)))
            BattleAnim_HideOwnerStatusEffect(a, 1);
    }
    BattleAnim_ApplyStatusOrStatePose(a);
    BattleAnim_CheckHitReactionEnd(a);
}

/* Updates move impact on an already-frozen target (command 13), spawning move VFX, camera shake, and hit-reaction transforms (skipped for Rollout 0xCD) without breaking the frozen pose. */
void BattleAnim_UpdateFrozenTargetHit(ActivePokemon *arg0) {
    BattleAnim_UpdateMoveFramesAndCamera(arg0);
    if (BattleAnim_ShouldTriggerHitEffect(arg0)) {
        BattleAnim_ApplyHitCameraShake(arg0);
        BattleAnim_QueueMoveImpactChecked(arg0->unk_618, BattleActor_GetOpponent(arg0), arg0);
        BattleAnim_DispatchActionFeedback(arg0);
        if (arg0->unk_618 != 0xCD) {
            BattleAnim_InitMovementByType(arg0, arg0->unk_61F);
        }
    }
    BattleAnim_ApplyHitCameraShake(arg0);
    BattleAnim_TriggerLockOnHitCamera(arg0);
    BattleAnim_SignalHitCompletionTiming(arg0);
    if ((arg0->unk_618 != 0xCD) && (arg0->unk_7E8 >= arg0->unk_619)) {
        BattleAnim_UpdateMovementByType(arg0, arg0->unk_61F);
    }
    if (arg0->unk_7E8 == arg0->unk_619 + 10) {
        BattleAnim_SignalSecondaryEventFlag(arg0);
    }
    BattleAnim_TriggerCriticalHitVfx(arg0);
    BattleAnim_CheckHitReactionEnd(arg0);
}

/* Updates a frozen target thawing from a fire move hit (commands 15 and 21), clearing freeze flags and ice VFX, resuming model playback, and returning to idle animation 251. */
void BattleAnim_UpdateThawOnHit(ActivePokemon *arg0) {
    if (BattleAnim_ShouldTriggerHitEffect(arg0) != 0) {
        BattleAnim_QueueMoveImpactChecked(arg0->unk_618, BattleActor_GetOpponent(arg0), arg0);
        BattleAnim_DispatchActionFeedback(arg0);
        arg0->unk_7F4 &= 0xFFFD;
        ModelAnim_ResumeEventTrack(&arg0->displayObject);
        arg0->displayObject.unk_000.unk_02 |= 0x20;
        BattleAnim_ReleaseOwnerPersistentEffects(arg0);
        arg0->unk_7F4 &= 0xFFDF;
    }
    BattleAnim_ApplyHitCameraShake(arg0);
    BattleAnim_SignalHitCompletionTiming(arg0);
    BattleAnim_TriggerCriticalHitVfx(arg0);
    if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
        BattleAnim_SetActorAnimation(arg0, (arg0->animationRecords)[251].unk_00);
    }
    if (arg0->unk_7E8 == arg0->unk_619 + 10) {
        BattleAnim_SignalSecondaryEventFlag(arg0);
    }
    BattleAnim_CheckHitReactionEnd(arg0);
}

/* Updates target reaction when put to sleep by a move (command 12), spawning move VFX, sleep animation 0x105, Zzz effect 0x100, and battle SFX 0xC. */
void BattleAnim_UpdateSleepInflictHit(ActivePokemon *arg0) {
    BattleAnim_UpdateMoveFramesAndCamera(arg0);
    if (BattleAnim_ShouldTriggerHitEffect(arg0) != 0) {
        BattleAnim_QueueMoveImpactChecked(arg0->unk_618, BattleActor_GetOpponent(arg0), arg0);
        BattleAnim_PlayActorCueRecord(arg0, 0x105);
        BattleAnim_QueueEventAnim(0x100, arg0);
        Audio_PlayBattleSfx(0xC, arg0->displayObject.modelId, 0);
        BattleAnim_DispatchActionFeedback(arg0);
        arg0->unk_7F4 |= 0x40;
    }
    BattleAnim_ApplyHitCameraShake(arg0);
    BattleAnim_SignalHitCompletionTiming(arg0);
    BattleAnim_LoopFullSleepAnim(arg0);
    BattleAnim_TriggerCriticalHitVfx(arg0);
    if (arg0->unk_7E8 == arg0->unk_619 + 10) {
        BattleAnim_SignalSecondaryEventFlag(arg0);
    }
    BattleAnim_HoldDiglettBurrowPose(arg0);
    BattleAnim_CheckHitReactionEnd(arg0);
}

/* Updates a healthy target during a missed move (command 17), signaling HUD text on frame 0 and maintaining flying or underground visibility until the action ends. */
void BattleAnim_UpdateMissedMoveTarget(ActivePokemon *arg0) {

    if (arg0->unk_7E8 == 0) {
        BattleAnim_SignalPrimaryEventFlag(arg0);
        BattleAnim_ApplyStatusOrStatePose(arg0);
    }
    BattleAnim_ApplyStatusOrStatePose(arg0);
    BattleAnim_CheckHitReactionEnd(arg0);
}

/* Updates a frozen target during a missed move (command 18), signaling HUD text and refreshing visibility once on frame 0 while preserving the frozen pose. */
void BattleAnim_UpdateMissedMoveFrozenTarget(ActivePokemon *arg0) {
    if ((arg0->unk_7E8) == 0) {
        BattleAnim_SignalPrimaryEventFlag(arg0);
        BattleAnim_ApplyStatusOrStatePose(arg0);
    }
    BattleAnim_CheckHitReactionEnd(arg0);
}

/* Updates a sleeping target during a missed move (command 19), signaling HUD text on frame 0 and looping the sleep animation until the action ends. */
void BattleAnim_UpdateMissedMoveSleepingTarget(ActivePokemon *arg0) {
    if ((arg0->unk_7E8) == 0) {
        BattleAnim_SignalPrimaryEventFlag(arg0);
        BattleAnim_ApplyStatusOrStatePose(arg0);
    }
    BattleAnim_LoopFullSleepAnim(arg0);
    BattleAnim_CheckHitReactionEnd(arg0);
}

/* Row 4 slot 2 callback that routes move-impact, miss, and status-infliction frame updates by snapshot command (10-15, 17-19, 21, 59, 75) and flying or underground flags. */
void BattleAnim_DispatchAnimationStart(ActivePokemon *arg0) {
    if (BattleAnim_IsResourceLoadBusy(arg0) == 0 && arg0->unk_7F6 == 0) {
        switch (sActiveSnapshotPtr->command) {
        case 17: BattleAnim_UpdateMissedMoveTarget(arg0); break;
        case 13: BattleAnim_UpdateFrozenTargetHit(arg0); break;
        case 14: BattleAnim_UpdateFreezeHitReaction(arg0); break;
        case 18: BattleAnim_UpdateMissedMoveFrozenTarget(arg0); break;
        case 12: BattleAnim_UpdateSleepInflictHit(arg0); break;
        case 19: BattleAnim_UpdateMissedMoveSleepingTarget(arg0); break;
        case 15:
        case 21: BattleAnim_UpdateThawOnHit(arg0); break;
        case 59: BattleAnim_UpdateFreezeAfterSubBreak(arg0); break;
        case 10:
            if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & 4) {
                BattleAnim_UpdateUndergroundHitReaction(arg0);
            } else if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & 2) {
                BattleAnim_UpdateFlyingHitReaction(arg0);
            } else {
                BattleAnim_UpdateTimedMoveEvents(arg0);
            }
            break;
        case 75:
        default: BattleAnim_UpdateTimedMoveEvents(arg0); break;
        }
    }
}

/* Row 9 slot 0 callback that initializes residual status, trapping, stat-change, held-item, and end-of-turn effect sequences by clearing split-screen, fading SFX, and setting an 80-frame duration. */
void BattleAnim_InitResidualEffectRow(ActivePokemon *arg0) {
    BattleCam_RestoreFullscreenViewport();
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleSnapshot_SetDuration(0x50);
    arg0->unk_7E8 = 0;
#ifndef VERSION_JP
    arg0->unk_7F6 = 1;
#endif
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 9 slot 1 callback that waits 2 frames and queues the effect resource list for residual status, trapping, stat-change, held-item, or Perish Song commands (6, 64-67, 70, 72-74, 76-89). */
void BattleAnim_DispatchCategoryRecord(ActivePokemon *arg0) {
    BattleSnapshot_SetDuration(80);
#ifndef VERSION_JP
    if (arg0->unk_7E8 < 2) return;
    arg0->unk_7F6 = 2;
#endif
    switch (sActiveSnapshotPtr->command) {
        case 65: BattleAnim_RequestResourceListById(252); break;
        case 78: BattleAnim_RequestResourceListById(272); break;
        case 79: BattleAnim_RequestResourceListById(273); break;
        case 66: BattleAnim_RequestResourceListById(253); break;
        case 76: BattleAnim_RequestResourceListById(255); break;
        case 6: BattleAnim_RequestResourceListById(264); break;
        case 70: BattleAnim_RequestResourceListById(267); break;
        case 64: BattleAnim_RequestResourceListById(266); break;
        case 67: BattleAnim_RequestResourceListById(265); break;
        case 73: BattleAnim_RequestResourceListById(271); break;
        case 87: BattleAnim_RequestResourceListById(296); break;
        case 74: BattleAnim_RequestResourceListById(269); break;
        case 77: BattleAnim_RequestResourceListById(270); break;
        case 80: BattleAnim_RequestResourceListById(280); break;
        case 81: BattleAnim_RequestResourceListById(279); break;
        case 82: BattleAnim_RequestResourceListById(277); break;
        case 83: BattleAnim_RequestResourceListById(278); break;
        case 84: BattleAnim_RequestResourceListById(276); break;
        case 85: BattleAnim_RequestResourceListById(291); break;
        case 72: BattleAnim_RequestResourceListById(293); break;
        case 86: BattleAnim_RequestResourceListById(295); break;
        case 88: BattleAnim_RequestResourceListById(297); break;
        case 89: BattleAnim_RequestMoveResources(sMoveResourceRequest, 195); break;
    }
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 9 slot 2 callback that waits for effect resources, selects either default camera 0 or a new preset from group 40, notifies the announcer for Curse (move 174), and reapplies freeze or sleep poses. */
void BattleAnim_RefreshCategoryCamera(ActivePokemon *arg0) {
    s16 previous;
    BattleCameraController *camera;
#ifndef VERSION_JP
    if (arg0->unk_7F6 == 1) return;
#endif
    if (BattleAnim_TryCommitLoadedResources(arg0) == 0) return;
    BattleAnim_RestoreFromSubstitute(arg0);
    arg0->unk_7E8 = 0;
    BattleSnapshot_SetDuration(80);
    BattleAnim_ResetOpponentToIdle(arg0);
    BattleAnim_ClearActiveEffects();
    switch (sActiveSnapshotPtr->command) {
    case 6:
    case 60:
    case 61:
    case 73:
    case 85:
    case 87:
    case 88:
    case 89:
        sMainCamController->unk_98 = 0;
        BattleAnim_ResetActorToIdlePose(arg0);
        break;
    case 79:
        if (sActiveSnapshotPtr->moveId == 174) Announcer_HandleMoveEvent((u8)BattleActor_GetSideIndex(arg0), sActiveSnapshotPtr->moveId, arg0->displayObject.modelId, 1);
        /* fall through */
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 72:
    case 74:
    case 76:
    case 77:
    case 78:
    case 80:
    case 81:
    case 82:
    case 83:
    case 84:
    case 86:
        BattleAnim_ResetActorToIdlePose(arg0);
        camera = sMainCamController;
        previous = camera->unk_98;
        do {
            BattleAnim_SelectCameraPreset(camera, 40);
            camera = sMainCamController;
        } while (previous == camera->unk_98);
        break;
    case 71:
    case 75:
    default:
        break;
    }
    if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status == 32) BattleAnim_ApplyFreezePose(arg0);
    else if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) != 0) BattleAnim_ApplySleepPose(arg0);
    BattleAnim_SetMainCameraStageSet(arg0, 0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 9 slot 3 callback that spawns command-specific residual/stat/trapping/item VFX and battle SFX on frame 2, ticks trapping transform for command 69, and cleans up at frame 71. */
void BattleAnim_UpdateCategoryActionTimeline(ActivePokemon *arg0) {
#ifndef VERSION_JP
    if (arg0->unk_7F6 == 1) return;
#endif
    if (BattleAnim_IsResourceLoadBusy(arg0) != 0) return;
    if (arg0->unk_7E8 == 2) {
        BattleAnim_SignalPrimaryEventFlag(arg0);
        BattleAnim_SignalSecondaryEventFlag(arg0);
        switch (sActiveSnapshotPtr->command) {
        case 69:
            if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & 4) == 0) {
                BattleAnim_QueueEventAnim(261, arg0);
                Audio_PlayBattleSfx(30, 0, 0);
                BattleAnim_InitMovementByType(arg0, 16);
            }
            break;
        case 72:
            BattleAnim_QueueEventAnim(293, arg0);
            Audio_PlayBattleSfx(21, 0, 0);
            break;
        case 60:
        case 61:
        case 68:
            BattleAnim_QueueEventAnim(257, arg0);
            Audio_PlayBattleSfx(11, 0, 0);
            break;
        case 62:
            BattleAnim_QueueEventAnim(258, arg0);
            Audio_PlayBattleSfx(13, 0, 0);
            break;
        case 63:
            BattleAnim_QueueEventAnim(259, arg0);
            Audio_PlayBattleSfx(14, 0, 0);
            break;
        case 65:
            Audio_PlayBattleSfx(15, 0, 0);
            BattleAnim_QueueEventAnim(252, arg0);
            break;
        case 78:
            Audio_PlayBattleSfx(31, 0, 0);
            BattleAnim_QueueEventAnim(272, arg0);
            break;
        case 66:
            Audio_PlayBattleSfx(16, 0, 0);
            BattleAnim_QueueEventAnim(253, arg0);
            break;
        case 76:
            BattleAnim_QueueEventAnim(255, arg0);
            Audio_PlayBattleSfx(34, 0, 0);
            break;
        case 6:
            BattleAnim_QueueEventAnim(264, arg0);
            Audio_PlayBattleSfx(24, 0, 0);
            break;
        case 70:
            BattleAnim_QueueEventAnim(267, arg0);
            Audio_PlayBattleSfx(22, 0, 0);
            break;
        case 64:
            BattleAnim_QueueEventAnim(266, arg0);
            Audio_PlayBattleSfx(20, 0, 0);
            break;
        case 67:
            BattleAnim_QueueEventAnim(265, arg0);
            Audio_PlayBattleSfx(19, 0, 0);
            break;
        case 73:
            Audio_PlayBattleSfx(25, 0, 0);
            BattleAnim_QueueEventAnim(271, arg0);
            break;
        case 74:
            BattleAnim_QueueEventAnim(269, arg0);
            Audio_PlayBattleSfx(29, 0, 0);
            break;
        case 87:
            Audio_PlayBattleSfx(46, 0, 0);
            BattleAnim_QueueEventAnim(296, arg0);
            break;
        case 77:
            BattleAnim_QueueEventAnim(270, arg0);
            Audio_PlayBattleSfx(29, 0, 0);
            break;
        case 79:
            Audio_PlayBattleSfx(15, 0, 0);
            BattleAnim_QueueEventAnim(273, arg0);
            break;
        case 80:
            BattleAnim_QueueEventAnim(280, arg0);
            Audio_PlayBattleSfx(35, 0, 0);
            break;
        case 81:
            BattleAnim_QueueEventAnim(279, arg0);
            Audio_PlayBattleSfx(33, 0, 0);
            break;
        case 82:
            BattleAnim_QueueEventAnim(277, arg0);
            Audio_PlayBattleSfx(33, 0, 0);
            break;
        case 83:
            BattleAnim_QueueEventAnim(278, arg0);
            Audio_PlayBattleSfx(33, 0, 0);
            break;
        case 84:
            BattleAnim_QueueEventAnim(276, arg0);
            Audio_PlayBattleSfx(33, 0, 0);
            break;
        case 85:
            BattleAnim_QueueEventAnim(291, arg0);
            Audio_PlayBattleSfx(37, 0, 0);
            break;
        case 86:
            BattleAnim_QueueEventAnim(269, arg0);
            Audio_PlayBattleSfx(295, 0, 0);
            break;
        case 88:
            BattleAnim_QueueEventAnim(297, arg0);
            Audio_PlayBattleSfx(36, 0, 0);
            break;
        case 89:
            BattleAnim_QueueMoveAttack(195, arg0, BattleActor_GetOpponent(arg0));
            Audio_PlayBattleSfx(47, 0, 0);
            break;
        }
    }
    if (sActiveSnapshotPtr->command == 69 && arg0->unk_7E8 >= 2) BattleAnim_UpdateMovementByType(arg0, 16);
    BattleAnim_ResetActorToIdlePose(arg0);
    if ((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) != 0) BattleAnim_LoopFullSleepAnim(arg0);
    if (arg0->unk_7E8 == 71) {
        BattleAnim_ClearActiveEffects();
        arg0->unk_7F4 &= 0xFFFE;
        arg0->unk_7F4 &= 0xFFFD;
        BattleAnim_ClearActorTransformState(arg0);
        BattleSnapshot_SetDuration(0);
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
        if (sActiveSnapshotPtr->command == 69) Audio_StopBattleSfx(30, 0);
        if (sActiveSnapshotPtr->command == 80) Audio_StopBattleSfx(35, 0);
    }
}

#ifndef VERSION_JP
/* Row 28 slot 0 callback that initializes weather-tick/subside (commands 48-53) and full-paralysis (command 54) sequences by fading SFX, setting an 80-frame duration, and marking phase 1. */
void BattleAnim_InitWeatherOrParalysisRow(ActivePokemon *arg0) {
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleSnapshot_SetDuration(0x50);
    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 1;
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}
#endif

/* Row 28 slot 1 callback that waits 2 frames, queues the weather (48-53) or full-paralysis (54) effect resource list, and sets arena camera mode 29 for weather commands. */
void BattleAnim_DispatchDelayedCategory(ActivePokemon *arg0) {
#ifdef VERSION_JP
    BattleAnim_ClearEffectsAndFadeSfx();
#else
    if (arg0->unk_7E8 < 2) return;
    arg0->unk_7F6 = 2;
#endif
    BattleSnapshot_SetDuration(80);
    switch (sActiveSnapshotPtr->command) {
    case 49: BattleAnim_RequestResourceListById(262); break;
    case 52: BattleAnim_RequestResourceListById(289); break;
    case 50: BattleAnim_RequestResourceListById(263); break;
    case 53: BattleAnim_RequestResourceListById(287); break;
    case 54: BattleAnim_RequestResourceListById(268); break;
    case 48: BattleAnim_RequestMoveResources(sMoveResourceRequest, 275); break;
    case 51: BattleAnim_RequestResourceListById(288); break;
    }
    switch (sActiveSnapshotPtr->command) {
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
        BattleAnim_ResetActorToIdlePose(sSide0BattleActor);
        BattleAnim_ResetActorToIdlePose(sSide1BattleActor);
        if (sMainCamController->unk_98 != 33) {
            BattleAnim_SetMainCameraStageSet(arg0, 29);
        }
        break;
    }
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 28 slot 2 callback that waits for weather or paralysis resources to finish loading, sets a 100-frame duration, and for full paralysis (command 54) focuses camera 0 and starts jolt transform 0x17. */
void BattleAnim_WaitWeatherOrParalysisLoad(ActivePokemon *arg0) {
#ifndef VERSION_JP
    if (arg0->unk_7F6 != 1) {
#endif
        if (BattleAnim_TryCommitLoadedResources(arg0) != 0) {
            arg0->unk_7E8 = 0;
            BattleSnapshot_SetDuration(0x64);
            if (sActiveSnapshotPtr->command == 0x36) {
                BattleAnim_RestoreFromSubstitute(arg0);
                BattleAnim_ResetActorToIdlePose(arg0);
                sMainCamController->unk_98 = 0;
                BattleAnim_SetMainCameraStageSet(arg0, 0);
                BattleAnim_InitMovementByType(arg0, 0x17);
            }
            arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
        }
#ifndef VERSION_JP
    }
#endif
}

/* mkdraft:BattleAnim_UpdateWeatherOrParalysis begin */

/* Row 28 slot 3 callback that spawns weather (48-53) or full-paralysis (54) VFX and SFX on frame 2, ticks actors and paralysis jolt transform, and stops looping weather SFX at frame 51. */
void BattleAnim_UpdateWeatherOrParalysis(ActivePokemon *arg0) {
#ifndef VERSION_JP
    if (arg0->unk_7F6 == 1) {
        return;
    }
#endif
    if (BattleAnim_IsResourceLoadBusy(arg0) != 0) {
        return;
    }
    if (arg0->unk_7E8 == 2) {
        BattleAnim_SignalPrimaryEventFlag(arg0);
        BattleAnim_SignalSecondaryEventFlag(arg0);
        switch (sActiveSnapshotPtr->command) {
            case 0x31:
                BattleAnim_QueueEventAnim(0x106, arg0);
                Audio_PlayBattleSfx(0x1A, 0, 0);
                break;
            case 0x34:
                BattleAnim_QueueEventAnim(0x121, arg0);
                Audio_PlayBattleSfx(0x1A, 0, 0);
                break;
            case 0x32:
                BattleAnim_QueueEventAnim(0x107, arg0);
                Audio_PlayBattleSfx(0x1B, 0, 0);
                break;
            case 0x35:
                BattleAnim_QueueEventAnim(0x11F, arg0);
                Audio_PlayBattleSfx(0x29, 0, 0);
                break;
            case 0x30:
                BattleAnim_QueueEventAnim(0x113, arg0);
                Audio_PlayBattleSfx(0x1C, 0, 0);
                break;
            case 0x33:
                BattleAnim_QueueEventAnim(0x120, arg0);
                Audio_PlayBattleSfx(0x2A, 0, 0);
                break;
            case 0x36:
                Audio_PlayBattleSfx(0x17, 0, 0);
                BattleAnim_QueueEventAnim(0x10C, arg0);
                break;
        }
    }
    if (sActiveSnapshotPtr->command == 0x36) {
        BattleAnim_UpdateMovementByType(arg0, 0x17);
    }
    switch (sActiveSnapshotPtr->command) {
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35:
            BattleAnim_UpdateIdleLoop(sSide0BattleActor);
            BattleAnim_UpdateIdleLoop(sSide1BattleActor);
            break;
        case 0x36:
            BattleAnim_UpdateIdleLoop(arg0);
            break;
    }
    if (arg0->unk_7E8 == 0x33) {
        if (sActiveSnapshotPtr->command == 0x36) {
            BattleAnim_ClearActiveEffects();
        }
        arg0->unk_7F4 &= ~1;
        arg0->unk_7F4 &= ~2;
        BattleAnim_ClearActorTransformState(arg0);
        BattleSnapshot_SetDuration(0);
        switch (sActiveSnapshotPtr->command) {
            case 0x31:
            case 0x34:
                Audio_StopBattleSfx(0x1A, 0);
                break;
            case 0x32:
            case 0x35:
                Audio_StopBattleSfx(0x1B, 0);
                break;
            case 0x30:
            case 0x33:
                Audio_StopBattleSfx(0x1C, 0);
                break;
        }
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}
/* mkdraft:BattleAnim_UpdateWeatherOrParalysis end */

/* Row 19 slot 0 callback that starts the wake-up-from-sleep sequence (command 29), either resuming immediately if underground or focusing camera mode 7 and staging wake-up animation entry 271. */
void BattleAnim_InitWakeUpSequence(ActivePokemon *arg0) {
    struct {
        u8 *saved;
        s32 unused;
    } local;
    unk_func_800384C0 *table;
    s32 index;

    table = arg0->displayObject.unk_000.unk_0C;
    local.saved = table->unk_2C(0, 0);
    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 0;
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_ResetOpponentToIdle(arg0);
    BattleSnapshot_SetDuration(0x258);
    index = BattleActor_GetSideIndex(arg0);

    if (sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) {
        BattleAnim_ApplyStatusOrStatePose(arg0);
        sMainCamController->unk_98 = 0;
        BattleAnim_SetMainCameraStageSet(arg0, 0);
        BattleAnim_ReleaseOwnerEffectsExceptDig(arg0);
        arg0->unk_7F4 &= ~1;
        ModelAnim_ResumeEventTrack(&arg0->displayObject);
        arg0->unk_7F4 &= ~0x40;
        arg0->unk_7F6 = 4;
        BattleAnim_SignalPrimaryEventFlag(arg0);
        BattleAnim_SignalSecondaryEventFlag(arg0);
    } else {
        BattleAnim_SetMainCameraStageSet(arg0, 7);
        BattleAnim_PlayActorCueRecord(arg0, 0xFB);
        if (BattleAnim_UsesFullSleepAnim(arg0)) {
            BattleAnim_PlayRecordAlignedFrame(arg0, 0x105, 0x14);
        } else {
            BattleAnim_SetActorEventTrack(arg0, (u8)arg0->animationRecords[271].unk_01);
            if (arg0->animationRecords[271].unk_01 < 0 || local.saved[5] <= 0) {
                BattleAnim_PlayRecordAlignedFrame(arg0, 0x105, 0x14);
            } else {
                BattleAnim_PlayRecordAlignedFrame(arg0, 0xFB, (arg0->displayObject.unk_054.unk_04)->unk_0A + 0x36);
            }
        }
        BattleAnim_ApplySleepPose(arg0);
    }
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 19 slot 1 callback that drives the multi-phase wake-up sequence, clearing sleep flags and Zzz VFX at frame 20, playing wake-up track 271, transitioning to idle 251, and finishing after 30 frames. */
void BattleAnim_UpdateModelEventSequence(ActivePokemon *arg0) {
    switch (arg0->unk_7F6) {
    case 0:
        if (arg0->unk_7E8 == 20) {
            arg0->unk_7F4 &= ~1;
            ModelAnim_ResumeEventTrack(&arg0->displayObject);
            arg0->unk_7F4 &= ~0x40;
            BattleAnim_ReleaseOwnerEffectsExceptDig(arg0);
            if (BattleAnim_UsesFullSleepAnim(arg0)) {
                BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[271].unk_00);
                BattleAnim_SetActorFrameWithVoice(arg0, 0);
                arg0->unk_7F6 = 1;
            } else {
                BattleAnim_SetActorEventTrack(arg0, (u8)arg0->animationRecords[271].unk_01);
                BattleAnim_SetActorEventFrame(arg0, 0);
                arg0->unk_7F6 = 1;
            }
        }
        break;
    case 1:
        if (BattleAnim_UsesFullSleepAnim(arg0)) {
            if (ModelAnim_IsFinished(&arg0->displayObject)) {
                BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[251].unk_00);
                BattleAnim_SetActorFrameWithVoice(arg0, 0);
                arg0->unk_7E8 = 0;
                arg0->unk_7F6 = 2;
                BattleAnim_SignalPrimaryEventFlag(arg0);
                BattleAnim_SignalSecondaryEventFlag(arg0);
            }
        } else {
            if (BattleAnim_IsEventTrackComplete(arg0)) {
                BattleAnim_SetActorEventTrack(arg0, (u8)arg0->animationRecords[251].unk_01);
                BattleAnim_SetActorEventFrame(arg0, 0);
                arg0->unk_7E8 = 0;
                arg0->unk_7F6 = 2;
                BattleAnim_SignalPrimaryEventFlag(arg0);
                BattleAnim_SignalSecondaryEventFlag(arg0);
            }
        }
        break;
    case 2:
        if (arg0->unk_7E8 == 30) {
            BattleAnim_FinishActorAction(arg0);
            arg0->unk_7F6 = 3;
        }
        break;
    case 4:
        BattleAnim_ApplyStatusOrStatePose(arg0);
        if (arg0->unk_7E8 == 60) {
            BattleAnim_FinishActorAction(arg0);
            arg0->unk_7F6 = 5;
        }
        break;
    }
}

/* Row 17 slot 0 callback that initializes status-check, thaw-out, and turn-idle sequences (commands 2-5, 7-9, 44) by setting a 62-frame duration, fading SFX, and resetting split-screen. */
void BattleAnim_InitStatusCheckRow(ActivePokemon *arg0) {
    BattleSnapshot_SetDuration(0x3E);
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleCam_RestoreFullscreenViewport();
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 17 slot 1 callback that configures camera preset, duration (60 or 35 frames), and actor pose for frozen (2, 9), thaw-out (44), sleeping (4, 8), or healthy (3, 5, 7) status-check commands. */
void BattleAnim_InitializeCategorySequence(ActivePokemon *arg0) {
    if (BattleAnim_TryCommitLoadedResources(arg0) == 0) return;
    BattleAnim_ResetOpponentToIdle(arg0);
    BattleAnim_SyncActiveSubstituteModel(arg0);
    arg0->unk_7E8 = 0;
    BattleSnapshot_SetDuration(62);
    arg0->unk_61A = 60;
    sMainCamController->unk_98 = 0;
    BattleAnim_SetMainCameraStageSet(arg0, 0);
    arg0->unk_61F = 255;
    switch (sActiveSnapshotPtr->command) {
    case 44:
        arg0->unk_7F6 = 0;
        if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & 4) {
            BattleAnim_ApplyStatusOrStatePose(arg0);
        } else {
            BattleAnim_ApplyFreezePose(arg0);
        }
        break;
    case 2:
        arg0->unk_7F6 = 0;
        BattleAnim_ApplyFreezePose(arg0);
        break;
    case 3:
    case 5:
        BattleAnim_ResetActorToIdlePose(arg0);
        break;
    case 4:
        BattleAnim_ApplySleepPose(arg0);
        break;
    case 7:
        BattleAnim_PlayActorCueRecord(arg0, 251);
        if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & 2) {
            sMainCamController->unk_98 = 37;
        } else {
            sMainCamController->unk_98 = 36;
        }
        arg0->unk_61A = 35;
        BattleSnapshot_SetDuration(37);
        BattleAnim_ResetActorToIdlePose(arg0);
        break;
    case 8:
        arg0->unk_61A = 35;
        sMainCamController->unk_98 = 36;
        BattleAnim_ApplySleepPose(arg0);
        BattleSnapshot_SetDuration(37);
        break;
    case 9:
        sMainCamController->unk_98 = 38;
        arg0->unk_61A = 35;
        BattleAnim_ApplyFreezePose(arg0);
        BattleSnapshot_SetDuration(37);
        break;
    }
    BattleAnim_SignalPrimaryEventFlag(arg0);
    BattleAnim_SignalSecondaryEventFlag(arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* mkdraft:BattleAnim_UpdateStatusCheckSequence begin */
void BattleAnim_UpdateStatusCheckSequence(ActivePokemon *arg0) {
    s16 val;
    s32 index;

    if (BattleAnim_IsResourceLoadBusy(arg0) != 0) {
        return;
    }
    switch (sActiveSnapshotPtr->command) {
        case 0x2C:
            index = BattleActor_GetSideIndex(arg0);
            if (sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) {
                BattleAnim_ApplyStatusOrStatePose(arg0);
                arg0->unk_7F4 &= ~2;
                BattleAnim_ResumeActorAnimation(arg0);
                BattleAnim_ReleaseOwnerEffectsExceptDig(arg0);
                arg0->unk_7F4 &= ~0x20;
            } else {
                switch (arg0->unk_7F6) {
                    case 0:
                        if (arg0->unk_7E8 == 0x23) {
                            arg0->unk_7F6 = 1;
                            arg0->unk_7F4 &= ~2;
                            ModelAnim_ResumeEventTrack(&arg0->displayObject);
                            arg0->displayObject.unk_000.unk_02 |= 0x20;
                            BattleAnim_ReleaseOwnerEffectsExceptDig(arg0);
                            arg0->unk_7F4 &= ~0x20;
                        }
                        break;
                    case 1:
                        val = (arg0->displayObject.unk_040.unk_08 >> 16) - 1;
                        if (val < 0) {
                            arg0->unk_7F6 = 2;
                            BattleAnim_PlayActorCueRecord(arg0, 0xFB);
                        }
                        BattleAnim_SetActorEventFrame(arg0, val);
                        BattleAnim_SetActorFrameWithVoice(arg0, val);
                        break;
                }
            }
            break;
        case 3:
        case 5:
            BattleAnim_UpdateIdleLoop(arg0);
            break;
        case 7:
            if (arg0->unk_7E8 >= 0x23) {
                BattleActor_ShowModel(BattleActor_GetOpponent(arg0));
            }
            BattleAnim_UpdateIdleLoop(arg0);
            break;
        case 4:
        case 8:
            BattleAnim_LoopFullSleepAnim(arg0);
            break;
    }
    if (arg0->unk_7E8 == arg0->unk_61A) {
        BattleAnim_FinishActorAction(arg0);
        arg0->unk_7F4 &= ~1;
        arg0->unk_7F4 &= ~2;
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}
/* mkdraft:BattleAnim_UpdateStatusCheckSequence end */

/* Row 20 slot 0 callback that starts the pre-move confusion check sequence (command 38) by setting a 31-frame duration and preparing the actor state. */
void BattleAnim_InitConfusionCheckRow(ActivePokemon *arg0) {
    BattleSnapshot_SetDuration(0x1F);
    BattleAnim_SyncActiveSubstituteModel(arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 20 slot 1 callback that waits for resources, resets opponent animation, selects aerial camera 0x24 if flying or camera 0 otherwise, and restores idle pose for the confusion check. */
void BattleAnim_SetupConfusionCheckCamera(ActivePokemon *arg0) {
    s32 index;

    if (BattleAnim_TryCommitLoadedResources(arg0) != 0) {
        BattleAnim_ResetOpponentToIdle(arg0);
        arg0->unk_7E8 = 0;
        BattleSnapshot_SetDuration(0x1F);
        index = BattleActor_GetSideIndex(arg0);
        if (((sActiveSnapshotPtr->sides[index].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0) {
            sMainCamController->unk_98 = 0x24;
        } else {
            sMainCamController->unk_98 = 0;
        }
        BattleAnim_SetMainCameraStageSet(arg0, 0);
        BattleAnim_ResetActorToIdlePose(arg0);
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Row 20 slot 2 callback that ticks idle motion during the confusion check, spawns confusion VFX 0x104 and SFX 8 with HUD signal at frame 2, and cleans up at frame 30. */
void BattleAnim_UpdateConfusionCheck(ActivePokemon *arg0) {
    if (BattleAnim_IsResourceLoadBusy(arg0) != 0) return;

    BattleAnim_UpdateIdleLoop(arg0);
    if (arg0->unk_7E8 == 2) {
        BattleAnim_SignalPrimaryEventFlag(arg0);
        BattleAnim_QueueEventAnim(0x104, arg0);
        Audio_PlayBattleSfx(8, 0, 0);
    }
    if (arg0->unk_7E8 == 0x1E) {
        arg0->unk_7F4 &= 0xFFFE;
        arg0->unk_7F4 &= 0xFFFD;
        BattleAnim_ClearActorTransformState(arg0);
        arg0->unk_7E8 = 0;
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Clamps the faint facial/event animation track (entry 253) to its final frame or unk_61A once the faint sequence reaches or passes unk_61A. */
void BattleAnim_ClampFaintFinalFrame(ActivePokemon *arg0) {
    unk_func_800384C0 *temp_v0;
    u8 *temp_v1;
    s32 temp_a3;
    temp_v0 = arg0->displayObject.unk_000.unk_0C;
    temp_v1 = temp_v0->unk_2C(0, 0);
    if (arg0->unk_7E8 >= arg0->unk_61A) {
        BattleAnim_SetActorEventTrack(arg0, arg0->animationRecords[253].unk_01);
        if (arg0->animationRecords[253].unk_01 >= 0) {
            if (temp_v1[5] > 0) {
                temp_a3 = (arg0->displayObject.unk_054.unk_04)->unk_0A - 1;
                if (temp_a3 < arg0->unk_61A) {
                    BattleAnim_SetActorEventFrame(arg0, temp_a3);
                } else {
                    BattleAnim_SetActorEventFrame(arg0, arg0->unk_61A);
                }
            }
        }
    }
}

/* Selects one of three faint camera presets from sFaintCamPresetPool and loads faint thud/recall cue frames (unk_619, unk_61A, unk_620) from unk_2D4[253] when not in debug step mode. */
void BattleAnim_InitFaintTimingAndCamera(ActivePokemon *arg0) {
    extern u8 sFaintCamPresetPool;
    unk_D_84191210 *temp_v1;

    if ((arg0->unk_7EC & 1) == 0) {
        sMainCamController->unk_98 =
            ((u16 *) &sFaintCamPresetPool)[Math_NextLcg() % 3];
        temp_v1 = arg0->animationRecords;
        arg0->unk_619 = temp_v1[253].unk_0B[0];
        arg0->unk_61A = temp_v1[253].unk_0A;
        arg0->unk_620 = temp_v1[253].unk_09;
    }
}

#ifdef VERSION_JP
/* Row 5 slot 0 callback that starts the fainting sequence (command 28) by setting a 600-frame duration, fading SFX, clearing attached actor effects, and marking phase 3. */
void BattleAnim_InitFaintRow(ActivePokemon *arg0) {
    BattleSnapshot_SetDuration(0x258);
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_ReleaseOwnerPersistentEffects(arg0);
    if (BattleScene_U16ArrayContains((u16) arg0->displayObject.modelId, sFaintFloatingSpecies, 0x32)) {
        BattleAnim_RequestResourceListById(0x11A);
    } else {
        BattleAnim_RequestResourceListById(0x11A);
    }
    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 5;
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}
#else
/* Row 5 slot 0 callback that starts the fainting sequence (command 28) by setting a 600-frame duration, fading SFX, clearing attached actor effects, and marking phase 3. */
void BattleAnim_InitFaintRow(ActivePokemon *arg0) {

    BattleSnapshot_SetDuration(0x258);
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_ReleaseOwnerPersistentEffects(arg0);
    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 3;
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 5 slot 1 callback that waits 2 frames, checks the 50-species table sFaintFloatingSpecies, queues faint Poké Ball recall effect list 0x11A, and advances to phase 5. */
void BattleAnim_LoadFaintEffectResources(ActivePokemon *arg0) {
    if (arg0->unk_7E8 >= 2) {
        arg0->unk_7F6 = 5;
        BattleSnapshot_SetDuration(0x258);
        if (BattleScene_U16ArrayContains((u16) arg0->displayObject.modelId, sFaintFloatingSpecies, 0x32)) {
            BattleAnim_RequestResourceListById(0x11A);
            arg0->unk_7E8 = 0;
        } else {
            BattleAnim_RequestResourceListById(0x11A);
            arg0->unk_7E8 = 0;
        }
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}
#endif

/* Row 5 slot 2 callback that waits for faint resources, clears status flags and effects, plays the faint cry (variant 1), sets faint camera mode 0xB, starts faint track 0xFD, and signals HUD. */
void BattleAnim_StartFaintAnimation(ActivePokemon *arg0) {
#ifndef VERSION_JP
    if (arg0->unk_7F6 == 3) return;
#endif
    if (BattleAnim_TryCommitLoadedResources(arg0) == 0) return;
    BattleAnim_ResetOpponentToIdle(arg0);
    arg0->unk_7F4 = 0;
    BattleAnim_ResumeActorAnimation(arg0);
    BattleAnim_ReleaseOwnerPersistentEffects(arg0);
    Audio_PlayCry(arg0->unk_658, 1);
    BattleAnim_InitFaintTimingAndCamera(arg0);
    arg0->unk_7E8 = 0;
    BattleSnapshot_SetDuration(0x258);
    if (sMainCamController->unk_98 != 0x21) BattleAnim_SetMainCameraStageSet(arg0, 0xB);
    arg0->unk_7EA = 0;
    BattleAnim_PlayActorCueRecord(arg0, 0xFD);
    arg0->unk_7F6 = 0;
    BattleAnim_SignalPrimaryEventFlag(arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 5 slot 3 callback that triggers the ground-thud VFX 0x119 and SFX 7 at unk_619, triggers faint recall beam 0x11A and SFX 6 at unk_61A, hides the actor in debug step mode, and clamps faint face frames. */
void BattleAnim_UpdateFaintSequence(ActivePokemon *arg0) {
#ifdef VERSION_JP
    if (BattleAnim_IsResourceLoadBusy(arg0) == 0) {
#else
    if ((arg0->unk_7F6 != 3) && (BattleAnim_IsResourceLoadBusy(arg0) == 0)) {
#endif
        if (arg0->unk_7F6 == 0) {
            if (arg0->unk_7E8 == (u8)arg0->unk_619) {
                if (BattleActor_GetSpecialCueBoneId(arg0, 0x119) != 0xFF) {
                    BattleAnim_QueueEventAnim(0x119, arg0);
                    Audio_PlayBattleSfx(7, arg0->displayObject.modelId, 0);
                }
                BattleAnim_SignalSecondaryEventFlag(arg0);
            }
            if (arg0->unk_7E8 == arg0->unk_61A) {
                Audio_PlayBattleSfx(6, 0, 0);
                BattleAnim_QueueEventAnim(0x11A, arg0);
                BattleSnapshot_SetDuration(0);
                arg0->unk_7F6 = 2;
            }
        }
        if ((arg0->unk_7EC & 1) && (arg0->unk_7E8 == arg0->unk_61A + 0x19)) {
            BattleActor_HideAndPauseStatusVfx(arg0);
        }
        BattleAnim_ClampFaintFinalFrame(arg0);
    }
}

/* Row 32 slot 0 callback that initializes the fainted Pokémon recall transition (command 55) by setting an 80-frame snapshot duration. */
void BattleAnim_InitFaintedRecallRow(ActivePokemon *arg0) {
    BattleSnapshot_SetDuration(0x50);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 32 slot 1 callback that signals HUD/damage at remaining duration 0x4D, hides the fainted actor model at duration 0x37, and keeps faint face frames clamped. */
void BattleAnim_UpdateFaintedRecall(ActivePokemon *arg0) {
    s32 temp_v0;

    temp_v0 = sActiveSnapshotPtr->duration;
    if (temp_v0 == 0x4D) {
        BattleAnim_SignalSecondaryEventFlag(arg0);
        BattleAnim_SignalPrimaryEventFlag(arg0);
        temp_v0 = sActiveSnapshotPtr->duration;
    }
    if (temp_v0 == 0x37) {
        BattleActor_HideAndPauseStatusVfx(arg0);
    }
    BattleAnim_ClampFaintFinalFrame(arg0);
}

/* Row 3 slot 0 callback (command 37) that resets counters, sets a 300-frame duration, and starts an asynchronous species model reload with the side's color adjustment and shiny DVs. */
void BattleAnim_ResetPackedModelState(ActivePokemon *arg0) {
    s32 variant;
    struct {
        u16 format_input;
        u8 side;
    } model;
    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 0;
    BattleSnapshot_SetDuration(300);
    model.side = BattleActor_GetSideIndex(arg0);
    model.format_input = sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].dvs;
    variant = Pokemon_IsShinyDvs(model.format_input);
    BattleAnim_RequestSpeciesModelLoad(arg0->unk_5C0, arg0->unk_65C,
        *(Func80041FA0State *)&sActiveSnapshotPtr->sides[model.side].color, variant);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 3 slot 1 callback that polls SceneLoader_PollModelLoad, binds the newly loaded species model via BattleAnim_RebuildSpeciesModel, resets camera 0, and advances to phase 1. */
void BattleAnim_PollModelReload(ActivePokemon *arg0) {

    if (SceneLoader_PollModelLoad(arg0->unk_5C0) != 0) {
        BattleAnim_RebuildSpeciesModel(arg0);
        arg0->unk_7E8 = 0;
        arg0->unk_7F6 = 1;
        sMainCamController->unk_98 = 0;
        BattleAnim_SetMainCameraStageSet(arg0, 0);
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Row 3 slot 2 callback that clears actor transform state and ends the model reload command 4 frames after binding completes. */
void BattleAnim_FinishModelReload(ActivePokemon *arg0) {
    if (((arg0->unk_7F6) != 0) && ((arg0->unk_7E8) == 4)) {
        BattleAnim_ClearActorTransformState(arg0);
        BattleSnapshot_SetDuration(0);
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Row 23 slot 0 callback that starts restoring the active Pokémon's original species model after Beat Up (command 40) by clearing effects and requesting an async model load from snapshot displaySpecies. */
void BattleAnim_InitBeatUpModelRestore(ActivePokemon *arg0) {
    s32 first;
    s32 second;
    u8 saved;
    s32 result;

    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 0;
    BattleSnapshot_SetDuration(0x12C);
    first = BattleActor_GetSideIndex(arg0);
    arg0->unk_65C = sActiveSnapshotPtr->sides[first].displaySpecies;
    BattleAnim_ReleaseOwnerPersistentEffects(arg0);
    saved = (u8)BattleActor_GetSideIndex(arg0);
    second = BattleActor_GetSideIndex(arg0);
    result = Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[second].dvs);
    BattleAnim_RequestSpeciesModelLoad(arg0->unk_5C0, arg0->unk_65C, *(Func80041FA0State *)&sActiveSnapshotPtr->sides[saved].color, result);
    BattleAnim_ResetOpponentToIdle(arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 23 slot 1 callback that keeps opponent visibility synced, polls for the restored Beat Up species model, binds it via BattleAnim_RebuildSpeciesModel, and re-spawns sleep Zzz VFX 0x100 if sleeping. */
void BattleAnim_PollBeatUpModelRestore(ActivePokemon *arg0) {
    s32 index;

    BattleAnim_ApplyStatusOrStatePose(BattleActor_GetOpponent(arg0));
    if (SceneLoader_PollModelLoad(arg0->unk_5C0) != 0) {
        BattleAnim_RebuildSpeciesModel(arg0);
        arg0->unk_7E8 = 0;
        arg0->unk_7F6 = 1;
        index = BattleActor_GetSideIndex(arg0);
        if ((sActiveSnapshotPtr->sides[index].status & 7) != 0) {
            BattleAnim_QueueEventAnim(0x100, arg0);
        }
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Row 23 slot 2 callback that keeps opponent visibility synced and finishes the Beat Up model restore 4 frames after the model binds. */
void BattleAnim_FinishBeatUpModelRestore(ActivePokemon *arg0) {
    if (arg0->unk_7F6 != 0) {
        BattleAnim_ApplyStatusOrStatePose(BattleActor_GetOpponent(arg0));
        if (arg0->unk_7E8 == 4) {
            BattleAnim_ClearActorTransformState(arg0);
            BattleSnapshot_SetDuration(0);
            arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
        }
    }
}

/* Row 18 slot 0 callback that initializes a voluntary Poké Ball recall sequence (commands 30-32) by fading SFX and queueing recall effect list 0x126. */
void BattleAnim_InitSwitchOutRecallRow(ActivePokemon *arg0) {
    arg0->unk_618 = 1;
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_RequestResourceListById(0x126);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 18 slot 1 callback that selects a recall camera preset (random from sRecallSwitchOutCamPresetPool or 0x11 if frozen), plays SFX 6, sets normal/sleep/freeze pose (commands 30-32), signals HUD, and spawns recall beam 0x126. */
void BattleAnim_StartSwitchOutRecall(ActivePokemon *arg0) {
    if (BattleAnim_TryCommitLoadedResources(arg0) == 0)
        return;
    BattleAnim_ResetOpponentToIdle(arg0);
    arg0->unk_7E8 = 0;
    BattleSnapshot_SetDuration(0x258);
    sMainCamController->unk_98 = ((u16 *) &sRecallSwitchOutCamPresetPool)[Math_NextLcg() & 3];
    BattleAnim_SetMainCameraStageSet(arg0, 0x1B);
    Audio_PlayBattleSfx(6, 0, 0);
    switch (sActiveSnapshotPtr->command) {
        case 0x20:
            sMainCamController->unk_98 = 0x11;
            BattleAnim_ReleaseOwnerPersistentEffects(arg0);
            BattleAnim_ApplyFreezePose(arg0);
            break;
        case 0x1E:
            BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[251].unk_00);
            break;
        case 0x1F:
            BattleAnim_ReleaseOwnerPersistentEffects(arg0);
            BattleAnim_SetActorAnimation(arg0, arg0->animationRecords[251].unk_00);
            BattleAnim_ApplySleepPose(arg0);
            break;
        default:
            break;
    }
    BattleAnim_SignalPrimaryEventFlag(arg0);
    BattleAnim_QueueEventAnim(0x126, arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 18 slot 2 callback that clears sleep/freeze pose flags, resets actor transforms, and ends the voluntary Poké Ball recall sequence at frame 70. */
void BattleAnim_FinishSwitchOutRecall(ActivePokemon *arg0) {
    if (BattleAnim_IsResourceLoadBusy(arg0) == 0) {
        if (arg0->unk_7E8 == 0x46) {
            arg0->unk_7F4 = arg0->unk_7F4 & 0xFFFE;
            arg0->unk_7F4 = arg0->unk_7F4 & 0xFFFD;
            BattleAnim_ClearActorTransformState(arg0);
            arg0->unk_7E8 = 0;
            BattleSnapshot_SetDuration(0);
            arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
        }
    }
}

/* Row 14 slot 2 callback that steps through unk_7F6 phases 1-3, plays entry/roar track 0xFC, and returns to idle 0xFB while clearing snapshot duration once finished. */
void BattleAnim_UpdateModelSwapRoar(ActivePokemon *arg0) {
    s8 temp_v0;

    temp_v0 = (arg0->unk_7F6);
    switch (temp_v0) {                              /* irregular */
    case 1:
        (arg0->unk_7F6) = 2;
        return;
    case 2:
        BattleAnim_PlayActorCueRecord(arg0, 0xFC);
        (arg0->unk_7F6) = 3;
        return;
    case 3:
        if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
            BattleAnim_ClearActorTransformState(arg0);
            BattleAnim_PlayActorCueRecord(arg0, 0xFB);
            BattleSnapshot_SetDuration(0);
        }
        return;
    }
}

/* Requests an asynchronous model load of the target's displaySpecies with color and shiny DVs during Transform (and row 14 slot 0), advancing phase to 3. */
void BattleAnim_RequestTransformModelLoad(ActivePokemon *arg0) {
    s32 first;
    s32 second;
    u8 saved;
    s32 result;
    first = BattleActor_GetSideIndex(arg0);
    arg0->unk_65C = sActiveSnapshotPtr->sides[first].displaySpecies;
    saved = (u8)BattleActor_GetSideIndex(arg0);
    second = BattleActor_GetSideIndex(arg0);
    result = Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[second].dvs);
    BattleAnim_RequestSpeciesModelLoad(arg0->unk_5C0, arg0->unk_65C,
                  *(Func80041FA0State *)&sActiveSnapshotPtr->sides[saved].color, result);
    arg0->unk_7F6 = 3;
}

/* Polls for the Transform target species model, plays Transform move sound and VFX, binds the new species model, refreshes timing anchors from unk_2D4, resets camera 0, and advances phase to 4. */
void BattleAnim_PollTransformModelLoad(ActivePokemon *arg0) {
    unk_D_84191210 *entry;
    if (SceneLoader_PollModelLoad(arg0->unk_5C0)) {
        Audio_PlayMoveSound(arg0->unk_618, arg0->unk_658, 0);
        BattleAnim_QueueMoveAttack(arg0->unk_618, arg0, BattleActor_GetOpponent(arg0));
        BattleAnim_ResetOpponentToIdle(arg0);
        BattleAnim_RebuildSpeciesModel(arg0);
        entry = &(arg0->animationRecords)[arg0->unk_618];
        arg0->unk_628 = entry[-1].unk_0B[1];
        arg0->unk_62A = entry[-1].unk_0B[2];
        arg0->unk_62C = entry[-1].unk_0B[3];
        arg0->unk_661 = entry[-1].unk_0F;
        arg0->unk_7E8 = 0;
        sMainCamController->unk_98 = 0;
        BattleAnim_SetMainCameraStageSet(arg0, 0);
        arg0->unk_7F6 = 4;
    }
}

/* Populates animation track IDs, cue frames, and anchor offsets from unk_2D4[unk_618 - 1] for Transform (move 144) when not in debug step mode. */
void BattleAnim_LoadTransformMoveParams(ActivePokemon *arg0) {
    unk_D_84191210 *entry;
    s32 index;
    if ((arg0->unk_7EC & 1) == 0) {
        sMainCamController->unk_98 = 0;
        index = arg0->unk_618 - 1;
        entry = &arg0->animationRecords[index];
        arg0->unk_616 = entry->unk_00;
        arg0->unk_61F = 0xFF;
        arg0->unk_617 = *(u8 *)&entry->unk_01;
        arg0->unk_619 = entry->unk_0B[0];
        arg0->unk_61A = entry->unk_0A;
        arg0->unk_61B = entry->unk_04[2];
        arg0->unk_620 = entry->unk_09;
        arg0->unk_61C = entry->unk_02;
        arg0->unk_61D = entry->unk_03;
        arg0->unk_628 = entry->unk_0B[1];
        arg0->unk_62A = entry->unk_0B[2];
        arg0->unk_62C = entry->unk_0B[3];
        arg0->unk_661 = entry->unk_0F;
    }
}

/* Row 13 slot 0 callback that initializes Transform (command 0, moveId 144) by fading SFX, recording moveId in unk_618, and queueing move resources. */
void BattleAnim_InitTransformMoveRow(ActivePokemon *arg0) {
    BattleAnim_ClearEffectsAndFadeSfx();
    (arg0->unk_7F6) = 0;
    (arg0->unk_618) = (u8) (sActiveSnapshotPtr->moveId);
    BattleAnim_RequestMoveResourceList(arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 13 slot 1 callback that waits for Transform resources, loads move params, selects the move camera preset from sMoveCameraPresetTable, starts the cast animation at frame unk_61B, and enters phase 1. */
void BattleAnim_StartTransformMove(ActivePokemon *arg0) {
    if (BattleAnim_TryCommitLoadedResources(arg0)) {
        arg0->unk_7E8 = 0;
        BattleAnim_LoadTransformMoveParams(arg0);
        BattleAnim_SelectCameraPreset(sMainCamController, (u16)sMoveCameraPresetTable[arg0->unk_618 - 1].unk_00);
        BattleAnim_SetMainCameraStageSet(arg0, 0);
        BattleAnim_SetActorEventTrack(arg0, arg0->unk_617);
        BattleAnim_SetActorAnimation(arg0, arg0->unk_616);
        BattleAnim_SetActorFrameWithVoice(arg0, arg0->unk_61B);
        BattleAnim_SetActorEventFrame(arg0, arg0->unk_61B);
        if (arg0->unk_61A == 0) {
            arg0->unk_7E8 = arg0->unk_61B - 1;
            BattleSnapshot_SetDuration(500);
        } else {
            arg0->unk_7E8 = arg0->unk_61B;
            BattleSnapshot_SetDuration(500);
        }
        arg0->unk_7F6 = 1;
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Phase 1 Transform helper that advances to model-load phase 2 at cue frame unk_619, widens camera distance on preset 4, signals HUD, and returns to idle 251 if the cast animation ends. */
void BattleAnim_UpdateTransformCast(ActivePokemon *arg0) {
    if (arg0->unk_7E8 == arg0->unk_619) {
        arg0->unk_7F6 = 2;
        if (sMainCamController->unk_98 == 4)
            sMainCamController->unk_88 = 60.0f;
        BattleAnim_SignalPrimaryEventFlag(arg0);
    }
    if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
        BattleAnim_SetActorEventTrack(arg0, (u8)arg0->animationRecords[251].unk_01);
        BattleAnim_SetActorAnimation(arg0, (arg0->animationRecords)[251].unk_00);
    }
}

/* Row 13 slot 2 callback driving Transform across four phases: cast animation, async target-species load, model swap plus VFX, and a 40-frame hold before cleanup. */
void BattleAnim_UpdateTransformSequence(ActivePokemon *arg0) {
    s8 status;
    status = arg0->unk_7F6;
    switch (status) {
    case 1:
        BattleAnim_UpdateTransformCast(arg0);
        break;
    case 2:
        BattleAnim_RequestTransformModelLoad(arg0);
        break;
    case 3:
        BattleAnim_PollTransformModelLoad(arg0);
        break;
    case 4:
        if (arg0->unk_7E8 == 0x28) {
            BattleAnim_ClearActorTransformState(arg0);
            BattleSnapshot_SetDuration(0);
            arg0->unk_7F6 = 5;
        }
        break;
    }
}

/* Row 11 slot 0 callback that initializes Substitute creation (command 0, moveId 164 = 0xA4) by setting a 100-frame duration, fading SFX, and queueing move resources. */
void BattleAnim_InitSubstituteCreateRow(ActivePokemon *arg0)
{
  int new_var;
  new_var = 0xA4;
  arg0->unk_7E8 = 0;
  arg0->unk_7F6 = 0;
  BattleSnapshot_SetDuration(0x64);
  *((s8 *) (&arg0->unk_618)) = new_var;
  BattleAnim_ClearEffectsAndFadeSfx();
  BattleAnim_RequestMoveResourceList(arg0);
  *(&arg0->unk_5C8[sActiveActorCallbackSlot]) = sActorCallbackNoop;
}

/* Row 11 slot 1 callback that waits for Substitute resources, resets opponent animation, selects Substitute's camera preset from sMoveCameraPresetTable, notifies the announcer, and enters phase 1. */
void BattleAnim_StartSubstituteCreate(ActivePokemon *arg0) {
    if (BattleAnim_TryCommitLoadedResources(arg0) == 0) {
        return;
    }
    BattleAnim_ResetOpponentToIdle(arg0);
    arg0->unk_7E8 = 0;
    BattleAnim_PlayActorCueRecord(arg0, 0xFB);
    BattleAnim_SelectCameraPreset(sMainCamController,
        (u16)sMoveCameraPresetTable[arg0->unk_618 - 1].unk_00);
    BattleAnim_SetMainCameraStageSet(arg0, 0);
    arg0->unk_7F6 = 1;
    Announcer_HandleMoveEvent(BattleActor_GetSideIndex(arg0) & 0xFF,
        arg0->unk_618, arg0->displayObject.modelId, 0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 11 slot 2 callback that spawns Substitute VFX/SFX at frame 30, swaps the actor to the Substitute doll model (252) on the next frame with HUD signal, and finishes after 40 frames. */
void BattleAnim_UpdateSubstituteCreate(ActivePokemon *arg0) {
    switch (arg0->unk_7F6) {
    case 1:
        if (arg0->unk_7E8 != 30) break;
        arg0->unk_7F6 = 2;
        BattleAnim_TriggerMoveEffectAndSfx(arg0);
        break;
    case 2:
        arg0->unk_7E8 = 0;
        BattleAnim_LoadSpecialModel(arg0);
        BattleActor_ResetStagePosition(arg0);
        sMainCamController->unk_98 = 0;
        BattleAnim_SetMainCameraStageSet(arg0, 0);
        arg0->unk_7EA = 0;
        arg0->unk_7F6 = 3;
        BattleAnim_SignalPrimaryEventFlag(arg0);
        break;
    case 3:
        if (arg0->unk_7E8 == 40) {
            BattleSnapshot_SetDuration(0);
            arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
        }
        break;
    }
}

/* Row 21 slot 0 callback that initializes Substitute breaking (command 39) by ensuring the doll model is active, setting poof move ID 0x90, clearing effects, and queueing resources. */
void BattleAnim_InitSubstituteBreakRow(ActivePokemon *arg0) {

    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 0;
    BattleSnapshot_SetDuration(0x3E8);
    BattleAnim_LoadSpecialModel(arg0);
    arg0->unk_618 = 0x90;
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_PruneOwnerPersistentEffects(arg0);
    BattleAnim_RequestMoveResourceList(arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 21 slot 1 callback that maintains flying/underground visibility while waiting for Substitute-break resources, then sets idle 0xFB, resets camera 0, and enters phase 1. */
void BattleAnim_StartSubstituteBreak(ActivePokemon *arg0) {
    BattleAnim_ApplyStatusOrStatePose(arg0);
    BattleAnim_HoldDiglettBurrowPose(arg0);
    if (BattleAnim_TryCommitLoadedResources(arg0) != 0) {
        BattleAnim_ResetOpponentToIdle(arg0);
        BattleAnim_PlayActorCueRecord(arg0, 0xFB);
        (sMainCamController->unk_98) = 0;
        BattleAnim_SetMainCameraStageSet(arg0, 0);
        (arg0->unk_7F6) = 1;
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Row 21 slot 2 callback that plays the Substitute-break poof VFX 0x90 and SFX 0x2D at frame 30, restores the real species model and status pose on the next frame, and finishes after 50 frames. */
void BattleAnim_UpdateSubstituteBreak(ActivePokemon *arg0) {
    switch (arg0->unk_7F6) {
    case 1:
        if (arg0->unk_7E8 == 30) {
            arg0->unk_7F6 = 2;
            BattleAnim_QueueMoveAttack(0x90, arg0, BattleActor_GetOpponent(arg0));
            Audio_PlayBattleSfx(0x2D, 0, 0);
        }
        break;
    case 2:
        arg0->unk_7E8 = 0;
        BattleAnim_RefreshSpeciesModel(arg0);
        sMainCamController->unk_98 = 0;
        BattleAnim_SetMainCameraStageSet(arg0, 0);
        arg0->unk_7EA = 0;
        arg0->unk_7F6 = 3;
        BattleAnim_SignalPrimaryEventFlag(arg0);
        BattleAnim_SignalSecondaryEventFlag(arg0);
        if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status == 0x20) {
            BattleAnim_ApplyFreezePose(arg0);
        } else if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) {
            BattleAnim_ApplySleepPose(arg0);
        }
        break;
    case 3:
        if (arg0->unk_7E8 == 50) {
            BattleSnapshot_SetDuration(0);
            arg0->unk_7F6 = 4;
        }
        break;
    }
    BattleAnim_HoldDiglettBurrowPose(arg0);
}

/* Copies the side's incoming displaySpecies from the battle snapshot into arg0->unk_65C for a forced switch-in when not in debug step mode. */
void BattleAnim_SyncForcedSwitchSpecies(ActivePokemon *arg0) {
    s32 index;
    if ((arg0->unk_7EC & 1) == 0) {
        index = BattleActor_GetSideIndex(arg0);
        arg0->unk_65C = sActiveSnapshotPtr->sides[index].displaySpecies;
    }
}

/* Row 25 slot 0 callback that starts a forced switch-in (commands 45-47 from Roar/Whirlwind) by syncing the incoming species and requesting an async model load with color and shiny DVs. */
void BattleAnim_InitForcedSwitchInRow(ActivePokemon *arg0) {
    s32 reservation;
    u8 padding;
    u8 index;
    s32 value;
    BattleAnim_SyncForcedSwitchSpecies((arg0->unk_7F6 = 0, arg0));
    BattleSnapshot_SetDuration(0x12C);
    arg0->unk_7E8 = 0;
    index = BattleActor_GetSideIndex(arg0);
    value = Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].dvs);
    BattleAnim_RequestSpeciesModelLoad(arg0->unk_5C0, arg0->unk_65C, *(Func80041FA0State *)&sActiveSnapshotPtr->sides[index].color, value);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 25 slot 1 callback that polls for the forced switch-in species model, binds it with alpha 0, spawns forced-entry effect 0x12C, and enters phase 1. */
void BattleAnim_PollForcedSwitchInLoad(ActivePokemon *arg0) {
    if (SceneLoader_PollModelLoad((arg0->unk_5C0)) != 0) {
        BattleAnim_ResetOpponentToIdle(arg0);
        BattleAnim_ClearStaleStatusEffects(arg0);
        BattleAnim_RebuildSpeciesModel(arg0);
        BattleSnapshot_SetDuration(0x384);
        (arg0->unk_7EA) = 0;
        (arg0->unk_7E8) = 0;
        (arg0->unk_7F6) = 1;
        arg0->displayObject.materialAlpha = 0;
        BattleAnim_QueueEventAnim(0x12C, arg0);
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Row 25 slot 2 callback that resets camera 0, applies normal (45), frozen (46), or sleeping (47) pose at frame 5, spawns ice 0xFE or Zzz 0x100 at frame 6, and finishes at frame 60. */
void BattleAnim_UpdateForcedSwitchIn(ActivePokemon *arg0) {
    s8 temp_v0;
    u16 temp_v0_2;
    u16 temp_v0_3;

    temp_v0 = arg0->unk_7F6;
    switch (temp_v0) {                              /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        arg0->unk_7E8 = 0;
        arg0->unk_7F6 = 2;
        if (sMainCamController->unk_98 != 0x21) {
            arg0->unk_7EA = 0;
            sMainCamController->unk_98 = 0;
            BattleAnim_SetMainCameraStageSet(arg0, 0);
            return;
        }
        return;
    case 2:                                         /* switch 1 */
        if (arg0->unk_7E8 == 5) {
            temp_v0_2 = sActiveSnapshotPtr->command;
            switch (temp_v0_2) {                    /* switch 2; irregular */
            case 45:                                /* switch 2 */
                BattleAnim_PlayActorCueRecord(arg0, 0xFB);
                break;
            case 46:                                /* switch 2 */
                BattleAnim_ApplyFreezePose(arg0);
                break;
            case 47:                                /* switch 2 */
                BattleAnim_ApplySleepPose(arg0);
                break;
            }
            arg0->unk_7E8 = 0;
            arg0->unk_7F6 = 3;
            BattleAnim_SignalPrimaryEventFlag(arg0);
            return;
        }
        break;
    case 3:                                         /* switch 1 */
        temp_v0_3 = sActiveSnapshotPtr->command;
        switch (temp_v0_3) {                        /* switch 3; irregular */
        case 45:                                    /* switch 3 */
            if (arg0->unk_7E8 == 0x3C) {
                BattleAnim_ClearActorTransformState(arg0);
                BattleSnapshot_SetDuration(0);
                arg0->unk_7F6 = 6;
                return;
            }
            break;
        case 47:                                    /* switch 3 */
            if (arg0->unk_7E8 == 6) {
                BattleAnim_QueueEventAnim(0x100, arg0);
            }
            BattleAnim_LoopFullSleepAnim(arg0);
            if (arg0->unk_7E8 == 0x3C) {
                arg0->unk_7F4 = (u16) (arg0->unk_7F4 & 0xFFFE);
                BattleAnim_ClearActorTransformState(arg0);
                BattleSnapshot_SetDuration(0);
                arg0->unk_7F6 = 6;
                return;
            }
            break;
        case 46:                                    /* switch 3 */
            if (arg0->unk_7E8 == 6) {
                BattleAnim_QueueEventAnim(0xFE, arg0);
            }
            if (arg0->unk_7E8 == 0x3C) {
                arg0->unk_7F4 = (u16) (arg0->unk_7F4 & 0xFFFD);
                BattleAnim_ClearActorTransformState(arg0);
                BattleSnapshot_SetDuration(0);
                arg0->unk_7F6 = 6;
            }
            break;
        }
        break;
    }
}

/* Copies the side's incoming displaySpecies from the battle snapshot into arg0->unk_65C for a Poké Ball send-out when not in debug step mode. */
void BattleAnim_SyncSendOutSpecies(ActivePokemon *arg0) {
    s32 index;
    if ((arg0->unk_7EC & 1) == 0) {
        index = BattleActor_GetSideIndex(arg0);
        arg0->unk_65C = sActiveSnapshotPtr->sides[index].displaySpecies;
    }
}

/* Row 12 slot 0 callback that initializes a mid-battle Poké Ball send-out (commands 33, 35, 36, 41-43, 56-58), hides the actor, picks a send-out camera preset from sSendOutCamPresetPool, and starts async model load. */
void BattleAnim_InitializePackedModelState(ActivePokemon *arg0) {
    extern u8 sSendOutCamPresetPool[];
    s32 variant;
    struct {
        u16 format_input;
        u8 side;
    } model;
    BattleAnim_ClearActiveEffects();
    BattleAnim_ResetOpponentToIdle(arg0);
    BattleActor_HideAndPauseStatusVfx(arg0);
    arg0->unk_7F6 = 0;
    BattleAnim_SyncSendOutSpecies(arg0);
    BattleSnapshot_SetDuration(300);
    arg0->unk_7E8 = 0;
    if (sMainCamController->unk_98 != 33) {
        BattleAnim_ResetMainCameraStages();
        sMainCamController->unk_98 = ((u16 *) sSendOutCamPresetPool)[Math_NextLcg() & 1];
        BattleCam_InitSideOriginPreset(sMainCamController->camera, arg0, sMainCamController->unk_98);
    }
    model.side = BattleActor_GetSideIndex(arg0);
    model.format_input = sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].dvs;
    variant = Pokemon_IsShinyDvs(model.format_input);
    BattleAnim_RequestSpeciesModelLoad(arg0->unk_5C0, arg0->unk_65C,
        *(Func80041FA0State *)&sActiveSnapshotPtr->sides[model.side].color, variant);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 12 slot 1 callback that keeps the actor hidden while polling for the incoming species model, binds it with alpha 0, and queues Poké Ball send-out effect list 0x122. */
void BattleAnim_PollSendOutModelLoad(ActivePokemon *arg0) {
    BattleActor_HideAndPauseStatusVfx(arg0);
    if (SceneLoader_PollModelLoad((arg0->unk_5C0)) != 0) {
        BattleAnim_ResetOpponentToIdle(arg0);
        BattleAnim_ClearStaleStatusEffects(arg0);
        BattleAnim_RebuildSpeciesModel(arg0);
        BattleSnapshot_SetDuration(0x384);
        (arg0->unk_7EA) = 0;
        (arg0->unk_7E8) = 0;
        (arg0->unk_7F6) = 1;
        BattleAnim_ResetOpponentToIdle(arg0);
        arg0->displayObject.materialAlpha = 0;
        BattleAnim_RequestResourceListById(0x122);
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
        BattleActor_HideAndPauseStatusVfx(arg0);
    }
}

/* Row 12 slot 2 callback driving the mid-battle Poké Ball send-out sequence: Poké Ball burst 290/SFX 5, camera zoom, normal (60) or shiny (61) SFX, send-out animation 252 + cry, or sleep/freeze overlay. */
void BattleAnim_UpdateCategoryCameraSequence(ActivePokemon *arg0) {
    s16 saved_camera;
    switch (arg0->unk_7F6) {
    case 1:
        arg0->displayObject.materialAlpha = 0;
        BattleActor_HideAndPauseStatusVfx(arg0);
        if (BattleAnim_TryCommitLoadedResources(arg0) != 0) {
            arg0->displayObject.materialAlpha = 0;
            BattleActor_ShowModel(arg0);
            BattleAnim_QueueEventAnim(290, arg0);
            Audio_PlayBattleSfx(5, 0, 0);
            arg0->unk_7E8 = 0;
            arg0->unk_7F6 = 2;
            sMainCamController->unk_44 = 0.0f;
            switch (sActiveSnapshotPtr->command) {
            case 33: case 34: case 41: case 56:
                BattleAnim_PlayActorCueRecord(arg0, 251);
                break;
            case 36: case 43: case 58:
                BattleAnim_ApplyFreezePose(arg0);
                break;
            case 35: case 42: case 57:
#ifndef VERSION_JP
                ModelAnim_ResumeEventTrack(&arg0->displayObject);
#endif
                BattleAnim_ApplySleepPose(arg0);
                break;
            }
        }
        break;
    case 2:
        saved_camera = sMainCamController->unk_98;
        if (sMainCamController->unk_98 == 0) sMainCamController->unk_98 = 6;
        else sMainCamController->unk_98 = 0;
        if (arg0->unk_7E8 == 1) {
            BattleCam_LoadOrbitPreset(sMainCamController->camera, arg0, sMainCamController, arg0->displayObject.unk_01E.y);
            sMainCamController->unk_3C = 0;
        }
        if (arg0->unk_7E8 == 49) {
            if (Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].dvs) == 1) Audio_PlayBattleSfx(61, 0, 0);
            else Audio_PlayBattleSfx(60, 0, 0);
        }
        if (arg0->unk_7E8 == 62) sMainCamController->unk_44 = 0.0f;
        if (arg0->unk_7E8 < 62) BattleCam_ApproachSwitchInOrbit(sMainCamController->camera, arg0, 50.0f, 70.0f, 0.0f, 0);
        else BattleCam_ApproachSwitchInOrbit(sMainCamController->camera, arg0, 75.0f, 30.0f, 0.5f, 7281);
        sMainCamController->unk_98 = saved_camera;
        if (arg0->unk_7E8 >= 97) {
            if (sMainCamController->unk_98 != 33) {
                arg0->unk_7EA = 0;
                if (sMainCamController->unk_98 == 0) sMainCamController->unk_98 = 6;
                else sMainCamController->unk_98 = 0;
                BattleAnim_SetMainCameraStageSet(arg0, 26);
            }
            arg0->unk_7F4 = 0;
            arg0->unk_7F6 = 3;
        }
        break;
    case 3:
        if (sActiveSnapshotPtr->command == 33 || sActiveSnapshotPtr->command == 34 || sActiveSnapshotPtr->command == 41 || sActiveSnapshotPtr->command == 56) {
            BattleAnim_PlayActorCueRecord(arg0, 252);
            Audio_PlayCry(arg0->unk_658, 4);
        }
        arg0->unk_7E8 = 0;
        arg0->unk_7F6 = 4;
        BattleAnim_SignalPrimaryEventFlag(arg0);
        break;
    case 4:
        if (arg0->unk_7E8 == 5) arg0->unk_7F6 = 5;
        break;
    case 5:
        switch (sActiveSnapshotPtr->command) {
        case 33: case 34: case 41: case 56:
            if (ModelAnim_IsFinished(&arg0->displayObject)) {
                BattleAnim_ClearActorTransformState(arg0);
                BattleSnapshot_SetDuration(0);
                BattleAnim_PlayActorCueRecord(arg0, 251);
                arg0->unk_7F6 = 6;
            }
            break;
        case 35: case 42: case 57:
            if (Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].dvs) == 1) {
                if (arg0->unk_7E8 == 16) BattleAnim_QueueEventAnim(256, arg0);
            } else {
                if (arg0->unk_7E8 == 6) BattleAnim_QueueEventAnim(256, arg0);
            }
            BattleAnim_LoopFullSleepAnim(arg0);
            if (arg0->unk_7E8 == 80) {
                arg0->unk_7F4 &= 0xFFFE;
                BattleAnim_ClearActorTransformState(arg0);
                BattleSnapshot_SetDuration(0);
                arg0->unk_7F6 = 6;
            }
            break;
        case 36: case 43: case 58:
            if (Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].dvs) == 1) {
                if (arg0->unk_7E8 == 16) BattleAnim_QueueEventAnim(254, arg0);
            } else {
                if (arg0->unk_7E8 == 6) BattleAnim_QueueEventAnim(254, arg0);
            }
            if (arg0->unk_7E8 == 80) {
                arg0->unk_7F4 &= 0xFFFD;
                BattleAnim_ClearActorTransformState(arg0);
                BattleSnapshot_SetDuration(0);
                arg0->unk_7F6 = 6;
            }
            break;
        }
        break;
    }
}

/* mkdraft:BattleAnim_UpdateIntroRevealCamera begin */

/* Updates the battle intro reveal camera controller, initializing target tracking on frame 1 and switching BattleCam_ApproachSwitchInOrbit from zoom-in to reveal orbit at arg2 - 35 frames. */
void BattleAnim_UpdateIntroRevealCamera(ActivePokemon *arg0, BattleCameraController *arg1, s32 arg2) {
    arg1->unk_98 = 0;
    if (sSide0BattleActor->unk_7E8 == 1) {
        BattleCam_LoadOrbitPreset(arg1->camera, arg0, arg1, arg0->displayObject.unk_01E.y);
    }
    if (sSide0BattleActor->unk_7E8 == arg2 - 0x23) {
        arg1->unk_44 = 0.0f;
    }
    if (sSide0BattleActor->unk_7E8 < arg2 - 0x23) {
        BattleCam_ApproachSwitchInOrbit(arg1->camera, arg0, 50.0f, 70.0f, 0.0f, 0);
    } else {
        BattleCam_ApproachSwitchInOrbit(arg1->camera, arg0, 75.0f, 30.0f, 0.5f, 0x1C71);
    }
}
/* mkdraft:BattleAnim_UpdateIntroRevealCamera end */

/* Row 24 slot 0 callback that initializes the opening-turn lead Pokémon send-out sequence (command 34 on standard camera tracks) by clearing side 1 callbacks and setting an 800-frame duration. */
void BattleAnim_InitIntroSendOutRow(ActivePokemon *arg0) {
    BattleAnim_ResetActorCallbacks(sSide1BattleActor);
    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 0;
    BattleSnapshot_SetDuration(0x320);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 24 slot 1 callback that reveals side 0's lead Pokémon with send-out animation 0xFC and cry while keeping side 1 hidden on camera 1, configures camera mode 0x1A, and signals HUD. */
void BattleAnim_StartIntroFirstMonReveal(ActivePokemon *arg0) {
    BattleAnim_PlayActorCueRecord(sSide0BattleActor, 0xFC);
    Audio_PlayCry(sSide0BattleActor->displayObject.modelId, 4);
    BattleAnim_PlayActorCueRecord(sSide1BattleActor, 0xFB);
    sSide0BattleActor->unk_7EA = 0;
    sSide1BattleActor->unk_7EA = 0;
    sSide0BattleActor->unk_7F6 = 1;
    sMainCamController->unk_98 = 0;
    BattleAnim_SetMainCameraStageSet(arg0, 0x1A);
    sSubCamController->unk_98 = 0;
    BattleCam_InitSideOriginPreset((s32)(sSubCamController->camera), sSide1BattleActor, sSubCamController->unk_98);
    BattleActor_ShowModel(arg0);
    arg0->displayObject.materialAlpha = 0;
    BattleActor_SetSplitAnimType(sSide1BattleActor);
    BattleActor_HideAndPauseStatusVfx(sSide1BattleActor);
    BattleAnim_SignalPrimaryEventFlag(arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 24 slot 2 callback that wipes a 320px split-screen transition from side 0 to side 1 after side 0 finishes its intro animation, spawns side 1 Poké Ball burst 292 and normal/shiny SFX, and plays side 1's reveal animation and cry. */
void BattleAnim_UpdateSideTrackViewportTransition(ActivePokemon *arg0) {
    switch (arg0->unk_7F6) {
    case 1:
        if (ModelAnim_IsFinished(&sSide0BattleActor->displayObject)) {
            BattleAnim_PlayActorCueRecord(sSide0BattleActor, 251);
            BattleAnim_PlayRecordAlignedFrame(sSide1BattleActor, 251, 31);
            BattleCam_SetViewportRect(sMainCamController, 0, 0, 320, 240);
            BattleCam_SetViewportRect(sSubCamController, 320, 0, 0, 240);
            arg0->unk_7F6 = 2;
            BattleAnim_ClearActiveEffects();
            BattleAnim_SetMainCameraStageSet(sSide0BattleActor, 21);
            BattleAnim_SetSubCameraStageSet(sSide1BattleActor, 22);
        }
        break;
    case 2:
        sSubCamController->unk_9E = Math_StepToS32(sSubCamController->unk_9E, 320, 30, 30);
        sSubCamController->unk_9A = 320 - sSubCamController->unk_9E;
        sMainCamController->unk_9E = 320 - sSubCamController->unk_9E;
        if (sSubCamController->unk_9E == 30) {
            BattleAnim_QueueEventAnim(292, sSide1BattleActor);
            if (Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[1].dvs) == 1) Audio_PlayBattleSfx(61, 0, 0);
            else Audio_PlayBattleSfx(60, 0, 0);
        }
        if (sSubCamController->unk_9E == 320) {
            BattleAnim_ResetSubCameraStages();
            BattleAnim_ResetMainCameraStages();
            sSubCamController->unk_98 = 0;
            BattleCam_InitSideOriginPreset(sSubCamController->camera, sSide1BattleActor, sSubCamController->unk_98);
            BattleActor_HideAndPauseStatusVfx(sSide1BattleActor);
            BattleCam_ActivateSecondaryCamera();
            BattleActor_HideAndPauseStatusVfx(sSide0BattleActor);
            BattleActor_ShowModel(sSide1BattleActor);
            sSide1BattleActor->displayObject.materialAlpha = 0;
            arg0->unk_7E8 = 0;
            arg0->unk_7F6 = 3;
            BattleSnapshot_SetDuration(0);
        } else {
            BattleCam_RefreshSplitViewports();
        }
        break;
    case 3:
        BattleSnapshot_SetDuration(800);
        arg0->unk_7E8 = 0;
        BattleAnim_UpdateIntroRevealCamera(sSide1BattleActor, sSubCamController, 40);
        arg0->unk_7F6 = 4;
        break;
    case 4:
        BattleAnim_UpdateIntroRevealCamera(sSide1BattleActor, sSubCamController, 40);
        if (arg0->unk_7E8 == 40) {
            BattleAnim_SetSubCameraStageSet(sSide1BattleActor, 26);
            sMainCamController->unk_98 = 0;
            BattleAnim_SetMainCameraStageSet(sSide1BattleActor, 26);
            BattleAnim_PlayActorCueRecord(sSide1BattleActor, 252);
            Audio_PlayCry(sSide1BattleActor->unk_658, 4);
            BattleAnim_SignalPrimaryEventFlag(sSide1BattleActor);
            BattleSnapshot_SetDuration(800);
            arg0->unk_7F6 = 5;
        }
        break;
    case 5:
        if (ModelAnim_IsFinished(&sSide1BattleActor->displayObject)) {
            BattleAnim_ReleaseOwnerPersistentEffects(sSide0BattleActor);
            BattleAnim_ReleaseOwnerPersistentEffects(sSide1BattleActor);
            arg0->unk_7E8 = 0;
            BattleSnapshot_SetDuration(0);
            arg0->unk_7F6 = 6;
            BattleAnim_PlayActorCueRecord(sSide1BattleActor, 251);
        }
        break;
    }
}

/* Updates an intro camera controller's orbit via BattleCam_StepOrBlendSendOutTrack, initializing tracking on frame 1 and widening the orbit with angle step 0x1C71 once sSide0BattleActor->unk_7E8 reaches arg2. */
void BattleAnim_UpdateIntroOrbitCamera(ActivePokemon *arg0, BattleCameraController *arg1, s32 arg2) {
    arg1->unk_98 = 0;
    if (sSide0BattleActor->unk_7E8 == 1) {
        BattleCam_LoadOrbitPreset(arg1->camera, arg0, arg1, arg0->displayObject.unk_01E.y);
        arg1->unk_3C = 0;
    }
    if (arg2 == sSide0BattleActor->unk_7E8) {
        arg1->unk_44 = 0.0f;
    }
    if (sSide0BattleActor->unk_7E8 < arg2) {
        BattleCam_StepOrBlendSendOutTrack(arg1->camera, arg0, 50.0f, 30.0f, 0.0f, 0);
    } else {
        BattleCam_StepOrBlendSendOutTrack(arg1->camera, arg0, 80.0f, 30.0f, 0.5f, 0x1C71);
    }
}

/* Row 26 slot 0 callback that initializes the opening battle intro dual Poké Ball throw (command 101 on standard camera tracks), enabling split-screen, binding both intro cameras, hiding both Pokémon, and queueing effect list 0x112. */
void BattleAnim_InitIntroDualBallRow(ActivePokemon *arg0) {
    BattleAnim_ResetActorCallbacks(sSide1BattleActor);
    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 0;
    BattleSnapshot_SetDuration(0x320);
    BattleAnim_RequestResourceListById(0x112);
    BattleCam_EnableHorizontalSplit();
    BattleAnim_ResetMainCameraStages();
    BattleCam_InitSendOutTrack(sMainCamController->camera, sSide0BattleActor, sMainCamController->unk_98);
    BattleAnim_ResetSubCameraStages();
    BattleCam_InitSendOutTrack(sSubCamController->camera, sSide1BattleActor, sSubCamController->unk_98);
    sSide0BattleActor->displayObject.unk_000.unk_01 &= 0xFFFE;
    sSide1BattleActor->displayObject.unk_000.unk_01 &= 0xFFFE;
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 26 slot 1 callback that waits for dual Poké Ball intro resources to load, spawns effect 0x112, and enters phase 1. */
void BattleAnim_StartIntroDualBallThrow(ActivePokemon *arg0) {
    if (BattleAnim_TryCommitLoadedResources(arg0) != 0) {
        BattleAnim_QueueEventAnim(0x112, arg0);
        (arg0->unk_7E8) = 0;
        (arg0->unk_7F6) = 1;
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Row 26 slot 2 callback that plays Poké Ball throw SFX 4 for both sides, orbits both cameras, expands camera 0's viewport to full 240px from frame 60, plays side 0 normal/shiny SFX at frame 107, and finishes at frame 160. */
void BattleAnim_UpdateIntroDualBallThrow(ActivePokemon *arg0) {
    switch (arg0->unk_7F6) {
        case 1:
            BattleAnim_UpdateIntroOrbitCamera(sSide0BattleActor, sMainCamController, 0x78);
            BattleAnim_UpdateIntroOrbitCamera(sSide1BattleActor, sSubCamController, 0x78);
            if (arg0->unk_7E8 >= 0x3C) {
                s32 value = Math_StepToS32(sMainCamController->unk_A0, 0xF0, 4, 4);
                sMainCamController->unk_A0 = value;
                sSubCamController->unk_9C = sMainCamController->unk_A0;
                sSubCamController->unk_A0 = 0xF0 - sMainCamController->unk_A0;
                if (sMainCamController->unk_A0 == 0xF0) {
                    BattleCam_ActivatePrimaryCamera();
                    arg0->unk_7F6 = 2;
                } else
                    BattleCam_RefreshSplitViewports();
            }
            if (arg0->unk_7E8 == 0) {
                Audio_PlayBattleSfx(4, 0, 0);
                Audio_PlayBattleSfx(4, 1, 0);
            }
            break;
        case 2:
            if (arg0->unk_7E8 == 0x6B) {
                s32 i = BattleActor_GetSideIndex(arg0);
                if (Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[i].dvs) == 1)
                    Audio_PlayBattleSfx(0x3D, 0, 0);
                else
                    Audio_PlayBattleSfx(0x3C, 0, 0);
            }
            BattleAnim_UpdateIntroOrbitCamera(sSide0BattleActor, sMainCamController, 0x78);
            BattleAnim_UpdateIntroOrbitCamera(sSide1BattleActor, sSubCamController, 0x78);
            if (arg0->unk_7E8 == 0xA0) {
                BattleCam_RestoreFullscreenViewport();
                BattleSnapshot_SetDuration(0);
                arg0->unk_7F6 = 3;
            }
            break;
    }
}

/* Row 34 slot 0 callback that initializes the opening-turn lead Pokémon send-out on single-camera intro track 5 (command 34 when sSendOutCamTrackId == 5) by clearing side 1 callbacks and setting an 800-frame duration. */
void BattleAnim_InitTrack5SendOutRow(ActivePokemon *arg0) {
    BattleAnim_ResetActorCallbacks(sSide1BattleActor);
    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 0;
    BattleSnapshot_SetDuration(0x320);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 34 slot 1 callback that reveals side 0's lead Pokémon with animation 0xFC and cry on track 5, loads camera track resource 4 for side 1's camera, hides side 1, and signals HUD. */
void BattleAnim_StartTrack5FirstMonReveal(ActivePokemon *arg0) {
    BattleAnim_PlayActorCueRecord(sSide0BattleActor, 0xFC);
    Audio_PlayCry(sSide0BattleActor->displayObject.modelId, 4);
    BattleAnim_PlayActorCueRecord(sSide1BattleActor, 0xFB);
    sSide0BattleActor->unk_7EA = 0;
    sSide1BattleActor->unk_7EA = 0;
    sSide0BattleActor->unk_7F6 = 1;
    sMainCamController->unk_98 = 0;
    BattleAnim_SetMainCameraStageSet(arg0, 0x1A);
    BattleAnim_ResetSubCameraStages();
    BattleAnim_LoadCameraTrackResource(4);
    BattleCam_InitSendOutTrack((sSubCamController->camera), sSide1BattleActor, sSubCamController->unk_98);
    BattleActor_ShowModel(arg0);
    arg0->displayObject.materialAlpha = 0;
    BattleActor_SetSplitAnimType(sSide1BattleActor);
    BattleActor_HideAndPauseStatusVfx(sSide1BattleActor);
    BattleAnim_SignalPrimaryEventFlag(arg0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 34 slot 2 callback that wipes horizontally to side 1 on track 5, spawns side 1 Poké Ball throw 299 and SFX 4, orbits camera 1, plays normal/shiny SFX at frame 107, and reveals side 1 with anim 252 and cry at frame 160. */
void BattleAnim_UpdateSideViewportTransition(ActivePokemon *arg0) {
    switch (arg0->unk_7F6) {
    case 1:
        if (ModelAnim_IsFinished(&sSide0BattleActor->displayObject)) {
            BattleAnim_PlayActorCueRecord(sSide0BattleActor, 251);
            BattleAnim_PlayRecordAlignedFrame(sSide1BattleActor, 251, 31);
            BattleCam_SetViewportRect(sMainCamController, 0, 0, 320, 240);
            BattleCam_SetViewportRect(sSubCamController, 320, 0, 0, 240);
            arg0->unk_7F6 = 2;
            BattleAnim_ClearActiveEffects();
        }
        break;
    case 2:
        sSubCamController->unk_9E = Math_StepToS32(sSubCamController->unk_9E, 320, 30, 30);
        sSubCamController->unk_9A = 320 - sSubCamController->unk_9E;
        sMainCamController->unk_9E = 320 - sSubCamController->unk_9E;
        if (sSubCamController->unk_9E == 320) {
            BattleAnim_ResetSubCameraStages();
            BattleAnim_ResetMainCameraStages();
            BattleActor_HideAndPauseStatusVfx(sSide1BattleActor);
            BattleCam_ActivateSecondaryCamera();
            BattleActor_HideAndPauseStatusVfx(sSide0BattleActor);
            BattleActor_HideAndPauseStatusVfx(sSide1BattleActor);
            arg0->unk_7E8 = 0;
            arg0->unk_7F6 = 3;
            BattleSnapshot_SetDuration(0);
            BattleAnim_UpdateIntroOrbitCamera(sSide1BattleActor, sSubCamController, 120);
            BattleAnim_QueueEventAnim(299, sSide1BattleActor);
            Audio_PlayBattleSfx(4, 1, 0);
        } else {
            BattleCam_RefreshSplitViewports();
        }
        break;
    case 3:
        BattleSnapshot_SetDuration(180);
        BattleAnim_UpdateIntroOrbitCamera(sSide1BattleActor, sSubCamController, 120);
        arg0->unk_7F6 = 4;
        break;
    case 4:
        if (arg0->unk_7E8 == 107) {
            if (Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(sSide1BattleActor)].dvs) == 1) {
                Audio_PlayBattleSfx(61, 0, 0);
            } else {
                Audio_PlayBattleSfx(60, 0, 0);
            }
        }
        BattleAnim_UpdateIntroOrbitCamera(sSide1BattleActor, sSubCamController, 120);
        if (arg0->unk_7E8 == 160) {
            BattleActor_ShowModel(sSide1BattleActor);
            sSide1BattleActor->displayObject.materialAlpha = 0;
            BattleAnim_SetSubCameraStageSet(sSide1BattleActor, 26);
            BattleAnim_PlayActorCueRecord(sSide1BattleActor, 252);
            Audio_PlayCry(sSide1BattleActor->unk_658, 4);
            BattleAnim_SignalPrimaryEventFlag(sSide1BattleActor);
            BattleSnapshot_SetDuration(800);
            arg0->unk_7F6 = 5;
        }
        break;
    case 5:
        if (ModelAnim_IsFinished(&sSide1BattleActor->displayObject)) {
            BattleAnim_ReleaseOwnerPersistentEffects(sSide0BattleActor);
            BattleAnim_ReleaseOwnerPersistentEffects(sSide1BattleActor);
            arg0->unk_7E8 = 0;
            BattleSnapshot_SetDuration(0);
            arg0->unk_7F6 = 6;
            BattleAnim_PlayActorCueRecord(sSide1BattleActor, 251);
        }
        break;
    }
}

/* Row 33 slot 0 callback that initializes the track-5 opening battle intro (command 101 when sSendOutCamTrackId == 5), clearing side 1 callbacks, queueing Poké Ball effect list 0x12A, binding camera 0, and hiding both Pokémon. */
void BattleAnim_InitTrack5IntroBallRow(ActivePokemon *arg0) {
    BattleAnim_ResetActorCallbacks(sSide1BattleActor);
    BattleAnim_ResetSubCameraStages();
    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 0;
    BattleSnapshot_SetDuration(0x320);
    BattleAnim_RequestResourceListById(0x12A);
    BattleAnim_ResetMainCameraStages();
    BattleCam_InitSendOutTrack(sMainCamController->camera, sSide0BattleActor, sMainCamController->unk_98);
    sSide0BattleActor->displayObject.unk_000.unk_01 &= 0xFFFE;
    sSide1BattleActor->displayObject.unk_000.unk_01 &= 0xFFFE;
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 33 slot 1 callback that waits for track-5 intro Poké Ball resources to finish loading, resets the timer, and enters phase 1. */
void BattleAnim_WaitTrack5IntroBallLoad(ActivePokemon *arg0) {
    if (BattleAnim_TryCommitLoadedResources(arg0) != 0) {
        (arg0->unk_7E8) = 0;
        (arg0->unk_7F6) = 1;
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Row 33 slot 2 callback that orbits camera 0 on track 5, spawns side 0's Poké Ball throw VFX 298 and SFX 4 at frame 100, plays normal/shiny SFX at frame 207, and finishes at frame 260. */
void BattleAnim_UpdateTimedEffectSequence(ActivePokemon *arg0) {
    switch (arg0->unk_7F6) {
    case 1:
        BattleAnim_UpdateIntroOrbitCamera(sSide0BattleActor, sMainCamController, 220);
        if (arg0->unk_7E8 == 100) {
            BattleAnim_QueueEventAnim(298, arg0);
            Audio_PlayBattleSfx(4, 0, 0);
            arg0->unk_7F6 = 2;
        }
        break;
    case 2:
        if (arg0->unk_7E8 == 207) {
            if (Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].dvs) == 1) {
                Audio_PlayBattleSfx(61, 0, 0);
            } else {
                Audio_PlayBattleSfx(60, 0, 0);
            }
        }
        BattleAnim_UpdateIntroOrbitCamera(sSide0BattleActor, sMainCamController, 220);
        if (arg0->unk_7E8 == 260) {
            BattleSnapshot_SetDuration(0);
            arg0->unk_7F6 = 3;
        }
        break;
    }
}

/* Empty no-op stub in sActorCallbackSetTable row 29 slot 0 (dispatched for command 102). */
void BattleAnim_Dispatch_204(ActivePokemon *arg0) {}

/* Empty no-op stub in sActorCallbackSetTable row 29 slot 1 (dispatched for command 102). */
void BattleAnim_Dispatch_205(ActivePokemon *arg0) {}

void BattleAnim_Dispatch_211(ActivePokemon *arg0) {
    ActivePokemon *result;
    arg0->unk_7E8 = 0;
    arg0->unk_7F6 = 0;
    BattleSnapshot_SetDuration(0x154);
    BattleAnim_ResetOpponentToIdle(arg0);
    arg0->displayObject.unk_000.unk_01 |= 1;
    result = BattleActor_GetOpponent(arg0);
    result->displayObject.unk_000.unk_01 &= 0xFFFE;
    BattleAnim_ClearEffectsAndFadeSfx();
    BattleAnim_ResumeActorAnimation(arg0);
    BattleAnim_ReleaseOwnerPersistentEffects(arg0);
    arg0->unk_7EA = 0;
    BattleAnim_SetMainCameraStageSet(arg0, 0x18);
    Announcer_CommentOnBattleEnd();
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 30 slot 1 callback that monitors victory camera convergence to within 1.75 units after frame 6, then switches to close hold camera mode 7 for 50 frames before ending the sequence. */
void BattleAnim_UpdateVictoryCamera(ActivePokemon *arg0) {
    f32 position[3];
    f32 distance;
    s16 angleY;
    s16 angleX;

    switch (arg0->unk_7F6) {
    case 0:
        Camera_ComputeEyeFromAngles(sMainBattleCameraAt, (u8 *)position, sMainCamController->unk_40, sMainCamController->unk_3C, sMainCamController->unk_3E);
        Vec3f_CalculateDistanceAngles(sMainBattleCameraEye, (s32)position, &distance, &angleY, &angleX);
        if ((distance <= 1.75f) && (arg0->unk_7E8 >= 6)) {
            arg0->unk_7E8 = 0;
            arg0->unk_7F6 = 1;
            BattleAnim_SetMainCameraStageSet(arg0, 7);
        }
        break;
    case 1:
        if (arg0->unk_7E8 == 50) {
            arg0->unk_7F6 = 2;
            BattleSnapshot_SetDuration(0);
        }
        break;
    }
}

/* Row 1 slot 0 callback that starts an idle-camera roar/taunt animation (0xFC) and cry variant 2 when the actor is visible (neither flying nor underground) and sets a 300-frame duration. */
void BattleAnim_InitIdleRoarRow(ActivePokemon *arg0) {
    (arg0->unk_7E8) = 0;
    if (BattleAnim_ApplyStatusOrStatePose(arg0) == 0) {
        BattleAnim_PlayActorCueRecord(arg0, 0xFC);
        Audio_PlayCry((arg0->unk_658), 2);
    }
    BattleSnapshot_SetDuration(0x12C);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 1 slot 1 callback that maintains flying/underground visibility and ends the idle roar after 60 frames for a Substitute doll (0xFC) or upon animation completion (120-frame cap) for regular species. */
void BattleAnim_UpdateIdleRoar(ActivePokemon *arg0) {
    BattleAnim_ApplyStatusOrStatePose(arg0);
    if ((arg0->displayObject.modelId) == 0xFC) {
        if ((arg0->unk_7E8) == 0x3C) {
            BattleSnapshot_SetDuration(0);
            arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
        }
    } else if ((ModelAnim_IsFinished(&arg0->displayObject) != 0) || ((arg0->unk_7E8) == 0x78)) {
        BattleSnapshot_SetDuration(0);
        arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
    }
}

/* Row 35 slot 0 callback that starts direct playback of the debug-selected animation track sBattleSceneDebugState->unk_7C from frame 0 with facial animation disabled. */
void BattleAnim_InitDebugAnimPlaybackRow(ActivePokemon *arg0) {
    arg0->unk_7E8 = 0;
    BattleAnim_SetActorEventTrack(arg0, -1);
    BattleAnim_SetActorAnimation(arg0, sBattleSceneDebugState->unk_7C);
    BattleAnim_SetActorEventFrame(arg0, 0);
    BattleAnim_SetActorFrameWithVoice(arg0, 0);
    arg0->unk_5C8[sActiveActorCallbackSlot] = sActorCallbackNoop;
}

/* Row 35 slot 1 callback that restores idle animation 0xFB, resets actor transform state, and returns the actor to idle row 0 once debug animation playback finishes. */
void BattleAnim_UpdateDebugAnimPlayback(ActivePokemon *arg0) {
    if (ModelAnim_IsFinished(&arg0->displayObject) != 0) {
        BattleAnim_PlayActorCueRecord(arg0, 0xFB);
        BattleAnim_ClearActorTransformState(arg0);
        BattleAnim_SetActorCallbackSet(arg0, 0);
        arg0->unk_7E8 = 0;
    }
}

s32 BattleSetup_GetModeCode();                                /* extern */
s32 BattleSetup_GetBattleIndex();                                /* extern */

/* Selects and DMA-loads the battle intro camera track resource (fixed track 5 for Gym Leader Castle, Stadium battle 0, and special mode/arena combinations, or random track 0-4 otherwise). */
void BattleAnim_SelectIntroCameraTrack(void) {
    s32 temp_v1;

    temp_v1 = BattleSetup_GetModeCode() & 0xFF00;
    switch (temp_v1) {                              /* irregular */
    case 0x300:
        if ((sBattleArenaId >= 9) && (sBattleArenaId < 0xD)) {
            BattleAnim_LoadCameraTrackResource(5);
            return;
        }
        if (BattleSetup_GetBattleIndex() == 0) {
            BattleAnim_LoadCameraTrackResource(5);
            return;
        }
        BattleAnim_LoadCameraTrackResource((Math_NextLcg() % 5U) & 0xFF);
        return;
    case 0x0:
        BattleAnim_LoadCameraTrackResource((Math_NextLcg() % 5U) & 0xFF);
        return;
    case 0x400:
        BattleAnim_LoadCameraTrackResource((Math_NextLcg() % 5U) & 0xFF);
        return;
    case 0x200:
        if ((sBattleArenaId >= 0x17) && (sBattleArenaId < 0x1D)) {
            BattleAnim_LoadCameraTrackResource((Math_NextLcg() % 5U) & 0xFF);
            return;
        }
        BattleAnim_LoadCameraTrackResource(5);
        return;
    case 0x600:
        BattleAnim_LoadCameraTrackResource(5);
        return;
    default:
        BattleAnim_LoadCameraTrackResource((Math_NextLcg() % 5U) & 0xFF);
        return;
    }
}

/* Synchronously loads and initializes one ActivePokemon actor from sActiveSnapshotPtr->sides[side] at battle start, including species model, color/shiny DVs, Diglett/Dugtrio flags, home position, and sBattleSceneDebugState side state. */
void BattleAnim_InitializeActorFromSide(ActivePokemon *arg0) {
    u16 *requested_species;
    s32 variant;
    u8 side;
    arg0->unk_5BC.word = 0;
    requested_species = (u16 *) &arg0->unk_65C;
    arg0->unk_65C = arg0->unk_658 = (s16) sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].displaySpecies;
    side = BattleActor_GetSideIndex(arg0);
    variant = Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].dvs);
    BattleAnim_RequestSpeciesModelLoad(arg0->unk_5C0, *requested_species, *(Func80041FA0State *)&sActiveSnapshotPtr->sides[side].color, variant);
    SceneLoader_WaitModelLoad(arg0->unk_5C0);
    BattleAnim_LoadInitialCueTable(arg0);
    BattleAnim_LoadSpeciesTableRecords(arg0);
    BattleAnim_AttachActorModel(arg0, arg0, 0);
    if (arg0 == sSide0BattleActor) sBattleSceneDebugState->unk_74 = arg0->unk_658;
    sBattleSceneDebugState->unk_76 = arg0->unk_658;
    BattleAnim_CopySpeciesMetrics(arg0);
    func_841242C0();
    if (arg0->unk_658 == 50 || arg0->unk_658 == 51) arg0->displayObject.unk_000.unk_02 &= ~0x40;
    if (arg0 == sSide0BattleActor) BattleAnim_ResetActorCallbacks(arg0);
    SceneLoader_InitResourceListRequest(sMoveResourceRequest, sMoveVfxLoadContext);
    BattleActor_ResetStagePosition(arg0);
    BattleAnim_ResetActorCallbacks(arg0);
    BattleAnim_InitActorAfterimages(arg0);
    arg0->unk_7EA = 0;
    arg0->unk_61F = 255;
    arg0->unk_7EC &= ~1;
    if (arg0 == sSide0BattleActor) sBattleSceneDebugState->unk_34 = 1;
    else sBattleSceneDebugState->unk_41 = 1;
}

/* Lifecycle stage 3 handler that resets both sides' state flags, initializes both ActivePokemon actors from snapshot data, clears debug pause flags, and selects the battle intro camera track. */
void BattleAnim_InitializeBattleActors(void) {

    sSide0BattleActor->unk_7EC = 0;
    sSide1BattleActor->unk_7EC = 0;
    sSide0BattleActor->unk_7F4 = 0;
    sSide1BattleActor->unk_7F4 = 0;
    BattleAnim_InitializeActorFromSide(sSide0BattleActor);
    BattleAnim_InitializeActorFromSide(sSide1BattleActor);
    sBattleDebugPaused = 0;
    sBattleDebugStepFrame = 0;
    sIdleWeatherSpawned = 0;
    BattleAnim_SelectIntroCameraTrack();
}

/* Thin wrapper that runs an ActivePokemon actor's 7-slot callback array via BattleAnim_RunObjectCallbacks. */
void BattleAnim_StepActorCallbacks(ActivePokemon *arg0) {
    BattleAnim_RunObjectCallbacks(arg0);
}

/* mkdraft:BattleAnim_UpdateActorsNormal begin */

/* Lifecycle stages 1 and 2 handler for normal per-frame battle animation updates: clears debug-step bit, dispatches snapshot commands, steps both sides' callbacks and animations, decrements duration, and clears finished event tracks. */
void BattleAnim_UpdateActorsNormal(void) {
    sSide0BattleActor->unk_7EC &= ~1;
    sSide1BattleActor->unk_7EC &= ~1;
    BattleDispatch_ProcessSnapshotCommand();
    BattleAnim_StepActorCallbacks(sSide0BattleActor);
    BattleAnim_StepActorCallbacks(sSide1BattleActor);
    func_841120A4(sSide0BattleActor);
    func_841120A4(sSide1BattleActor);
    BattleSnapshot_TickDuration();
    BattleAnim_ClearFinishedEventTrack(sSide0BattleActor);
    BattleAnim_ClearFinishedEventTrack(sSide1BattleActor);
}
/* mkdraft:BattleAnim_UpdateActorsNormal end */

/* Lifecycle stage 30 handler for debug/step-frame updates: sets debug-step bit unk_7EC */
void BattleAnim_UpdateBothSideCallbacks(void) {
    sSide0BattleActor->unk_7EC |= 1;
    sSide1BattleActor->unk_7EC |= 1;
    if (sBattleDebugPaused == 0) {
        BattleDebug_DispatchActorMode();
        BattleDispatch_ProcessSnapshotCommand();
        BattleAnim_StepActorCallbacks(sSide0BattleActor);
        BattleAnim_StepActorCallbacks(sSide1BattleActor);
        BattleSnapshot_TickDuration();
    } else {
        BattleDebug_DispatchActorMode();
        BattleDispatch_ProcessSnapshotCommand();
        if (sBattleDebugStepFrame != 0) BattleAnim_StepActorCallbacks(sSide0BattleActor);
        if (sBattleDebugStepFrame != 0) BattleAnim_StepActorCallbacks(sSide1BattleActor);
        func_841120A4(sSide0BattleActor);
        func_841120A4(sSide1BattleActor);
        if (sBattleDebugStepFrame != 0) BattleSnapshot_TickDuration();
    }
    BattleAnim_ClearFinishedEventTrack(sSide0BattleActor);
    BattleAnim_ClearFinishedEventTrack(sSide1BattleActor);
}

/* Top-level battle animation lifecycle dispatcher routing stage 0 to allocation, 1/2 to normal frame updates, 30 to debug-step updates, 3 to actor initialization, and 5 to teardown stub BattleAnim_DispatchDebugDraw. */
s32 BattleAnim_DispatchLifecycle(s32 arg0) {
    /* Case bodies are emitted in *source* order, not case-value order --
     * recovered from jtbl_841893D4's actual call targets: retail's switch
     * declares case 30 before case 3 and case 5. */
    switch (arg0) {
    case 0: BattleAnim_AllocateSideObjects(); break;
    case 1:
    case 2: BattleAnim_UpdateActorsNormal(); break;
    case 30: BattleAnim_UpdateBothSideCallbacks(); break;
    case 3: BattleAnim_InitializeBattleActors(); break;
    case 5: BattleAnim_DispatchDebugDraw(); break;
    }
    return 0;
}
