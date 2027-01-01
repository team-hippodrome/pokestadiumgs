#include "global.h"
#include "fragment79.h"
#include "moves.h"

// Queues animation ID arg0 (a MoveAnimRecord index) for BattleAnim_ProcessPrimaryQueue and stores the
// two participants it is played between in sBattleAnimSecondaryOwner and sBattleAnimTertiaryOwner.
// BattleAnim_QueueMoveCharge (mode 1) is called as (move, attacker, opponent) and BattleAnim_QueueMoveImpactChecked
// (mode 2) as (move, opponent, attacker), so sBattleAnimSecondaryOwner and sBattleAnimTertiaryOwner swap roles
// between the modes; sBattleAnimCurrentOwner ends up as the attacker in both, the participant
// whose byte at 0x618 holds the move ID.
//@src/fragments/battle_engine/fragment79_381170.c
void BattleAnim_QueueMoveBase(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2) {
    sPrimaryAnimQueuedId = arg0;
    sPrimaryAnimPending = 1;
    sBattleAnimCurrentOwner = arg1;
    sBattleAnimSecondaryOwner = arg1;
    sBattleAnimTertiaryOwner = arg2;
    sBattleAnimImpactPhaseFlag = 0;
}

extern u32 sPrimaryAnimPhaseMode;
/* Queues a primary attack-phase move animation (mode 0) for move ID arg0 between attacker arg1 and defender arg2. */
void BattleAnim_QueueMoveAttack(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2) {
    BattleAnim_QueueMoveBase(arg0, arg1, arg2);
    sPrimaryAnimPhaseMode = 0;
}

extern u32 sPrimaryAnimPhaseMode;

/* Queues an impact-phase move animation (mode 2) for move ID arg0, setting current owner to arg2 and raising impact flag sBattleAnimImpactPhaseFlag. */
void BattleAnim_QueueMoveImpact(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2) {
    BattleAnim_QueueMoveBase(arg0, arg1, arg2);
    sBattleAnimCurrentOwner = arg2;
    sPrimaryAnimPhaseMode = 2;
    sBattleAnimImpactPhaseFlag = 1;
}
/* Switches current owner to arg2, mode to 2, and raises impact flag sBattleAnimImpactPhaseFlag without queuing a new animation word. */
void BattleAnim_SetImpactPhaseOnly(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2) {
    sBattleAnimCurrentOwner = arg2;
    sPrimaryAnimPhaseMode = 2;
    sBattleAnimImpactPhaseFlag = 1;
}
void BattleAnim_StopAllEffects(s32 arg0);
/* Queues a move impact animation, filtering missed/blocked hits ((animFlags & 7) == 1) to allow sound moves, finish Surf, or stop other effects. */
void BattleAnim_QueueMoveImpactChecked(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2) {
    if ((sActiveSnapshotPtr->animFlags & 7) == 1) {
        switch (arg0) { /* irregular */
        case GROWL:
            BattleAnim_QueueMoveImpact(arg0, arg1, arg2);
            return;
        case SING:
            BattleAnim_QueueMoveImpact(arg0, arg1, arg2);
            return;
        case SUPERSONIC:
            BattleAnim_QueueMoveImpact(arg0, arg1, arg2);
            return;
        case HYPNOSIS:
            BattleAnim_QueueMoveImpact(arg0, arg1, arg2);
            return;
        case SCREECH:
            BattleAnim_QueueMoveImpact(arg0, arg1, arg2);
            return;
        case SNORE:
            BattleAnim_QueueMoveImpact(arg0, arg1, arg2);
            return;
        case SURF:
            BattleAnim_SetImpactPhaseOnly(arg0, arg1, arg2);
            return;
        case PERISH_SONG:
            BattleAnim_QueueMoveImpact(arg0, arg1, arg2);
            return;
        default:
            BattleAnim_StopAllEffects(1);
            return;
        }
    } else {
        BattleAnim_QueueMoveImpact(arg0, arg1, arg2);
    }
}

extern u32 sPrimaryAnimPhaseMode;
extern u32 sDigMoundEventPending;
/* Queues a charge-phase move animation (mode 1) for move ID arg0 and sets the Dig mound trigger flag sDigMoundEventPending when arg0 is DIG. */
void BattleAnim_QueueMoveCharge(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2) {
    BattleAnim_QueueMoveBase(arg0, arg1, arg2);
    sPrimaryAnimPhaseMode = 1;
    if (arg0 == DIG) {
        sDigMoundEventPending = 1;
    }
}

// Second queue: animation ID arg0 for participant arg1, run by BattleAnim_ProcessSecondaryQueue. Its IDs
// are the non-move records (252 and up).
void BattleAnim_QueueEventAnim(s32 arg0, ActivePokemon *arg1) {
    sSecondaryAnimQueuedId = arg0;
    sSecondaryAnimPending = 1;
    sBattleAnimCurrentOwner = arg1;
    if (arg0 == 0x12C) {
        sForcedSwitchFadeTrigger = 1;
    }
}

/* Copies the recorded world position from shared particle anchor slot sParticleSharedAnchors[arg1] into *arg0. */
void BattleAnim_GetSharedAnchorPosition(Vec3f *arg0, s32 arg1) {
    Vec3f *p = &sParticleSharedAnchors[arg1];
    arg0->x = p->x;
    arg0->y = p->y;
    arg0->z = p->z;
}

/* Queues the persistent Dig dirt-mound event (0x12D) when a Dig charge animation ends with full cleanup (arg0 == 1). */
void BattleAnim_TriggerDigMoundEvent(s32 arg0) {
    s32 one = 1;
    if ((sDigMoundEventPending != 0) && (arg0 == one) && (one == sPrimaryAnimPhaseMode) && (sPrimaryAnimQueuedId == DIG)) {
        BattleAnim_QueueEventAnim(0x12D, sBattleAnimCurrentOwner);
        sDigMoundEventPending = 0;
    }
}
/* Stops active move animations by clearing emitters, active particles, and procedural effect callbacks, and triggering the Dig mound event if pending. */
void BattleAnim_StopAllEffects(s32 arg0) {
    ParticleEmitter_ClearAll(arg0);
    Particle_ClearActiveForMoveEnd(arg0);
    BattleAnim_CleanupEffectCallbacks(arg0);
    BattleAnim_TriggerDigMoundEvent(arg0);
}

/* mkdraft:BattleAnim_ReleaseOwnerPersistentEffects begin */

/* Releases all persistent particles (flag 0x10000) owned by arg0, clearing their hold bits and hiding/deactivating any marked with flag 0x8000. */
void BattleAnim_ReleaseOwnerPersistentEffects(ActivePokemon *arg0) {
    s32 i;
    Particle *record;
    S1_unk_D_86002F58_004_000 *obj;

    record = sParticlePool;
    for (i = 0; i < PARTICLE_COUNT; i++) {
        if ((record->inUse != 0) && (Particle_HasFlags(record, 0x10000) != 0) && (arg0 == record->owner)) {
            Particle_ClearFlags(record, 0x10080U);
            if (Particle_HasFlags(record, 0x8000) != 0) {
                Particle_Deactivate(record);
                obj = record->model;
                if (obj != NULL) {
                    obj->unk_000.unk_01 &= ~1;
                }
            }
        }
        record++;
    }
}
/* mkdraft:BattleAnim_ReleaseOwnerPersistentEffects end */

/* mkdraft:BattleAnim_PruneOwnerPersistentEffects begin */

/* Releases persistent particles owned by arg0 while retaining active Sleep (asset 18), Freeze (asset 317), and Dig underground (asset 211) visuals that still match battle state. */
void BattleAnim_PruneOwnerPersistentEffects(ActivePokemon *arg0) {
    s32 index;
    Particle *entry;
    BattleEffectEmitter *child;
    BattleEffectEmitter *object;
    u8 result;

    entry = sParticlePool;
    for (index = 0; index < PARTICLE_COUNT; index++, entry++) {
        if ((entry->inUse != 0) && (Particle_HasFlags(entry, 0x10000) != 0) && (entry->owner == arg0)) {
            result = 0;
            // IDO folds the second read of unk_10 into a copy of the first, which keeps
            // the pointer live in a second callee-saved register across the
            // BattleActor_GetSideIndex calls.
            object = entry->descriptor;
            child = entry->descriptor;
            if (((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status & 7) != 0) &&
                (child != NULL) && (child->look != NULL)) {
                if (child->look->modelId == 18) {
                    result = 1;
                }
            }
            if (((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].status == 0x20) &&
                 (object != NULL) && (object->look != NULL)) &&
                (object->look->modelId == 317)) {
                result = 1;
            }
            if (((sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) &&
                (object != NULL) && (object->look != NULL)) {
                if (object->look->modelId == 211) {
                    result = 1;
                }
            }
            if (result == 0) {
                Particle_ClearFlags(entry, 0x10080);
                if (Particle_HasFlags(entry, 0x8000) != 0) {
                    Particle_Deactivate(entry);
                    if (entry->model != NULL) {
                        entry->model->unk_000.unk_01 &= ~1;
                    }
                }
            }
        }
    }
}
/* mkdraft:BattleAnim_PruneOwnerPersistentEffects end */

/* mkdraft:BattleAnim_ReleaseOwnerEffectsExceptDig begin */

/* Releases all persistent particles owned by arg0 except the Dig underground dirt-mound model (asset 0xD3). */
void BattleAnim_ReleaseOwnerEffectsExceptDig(ActivePokemon *arg0) {
    BattleEffectLook *temp_v1;
    s32 var_s1;
    Particle *var_s0;
    BattleEffectEmitter *temp_v0;
    S1_unk_D_86002F58_004_000 *temp_v0_2;

    var_s0 = sParticlePool;
    for (var_s1 = 0; var_s1 != PARTICLE_COUNT; var_s0++) {
        if ((var_s0->inUse != 0) && (Particle_HasFlags(var_s0, 0x10000) != 0) && (arg0 == var_s0->owner) &&
            ((temp_v0 = var_s0->descriptor, (temp_v0 == NULL)) || (temp_v1 = temp_v0->look, (temp_v1 == NULL)) ||
             (temp_v1->modelId != 0xD3))) {
            Particle_ClearFlags(var_s0, 0x10080);
            if (Particle_HasFlags(var_s0, 0x8000) != 0) {
                Particle_Deactivate(var_s0);
                if (0) {
                } // karodo: empty block after the call; without it IDO colors the 0xC pointer v1 instead of v0
                temp_v0_2 = var_s0->model;
                if (temp_v0_2 != NULL) {
                    temp_v0_2->unk_000.unk_01 &= ~1;
                }
            }
        }
        var_s1 += 1;
    }
}
/* mkdraft:BattleAnim_ReleaseOwnerEffectsExceptDig end */

/* Hides a specific persistent status or underground visual owned by arg0: kind 0 = Dig mound (0xD3), 1 = Freeze ice block (0x13D), 2 = Sleep Zzz (0x12). */
void BattleAnim_HideOwnerStatusEffect(ActivePokemon *arg0, s32 arg1) {
    BattleEffectLook *temp_v1;
    s32 var_s1;
    BattleEffectEmitter *temp_v0;
    S1_unk_D_86002F58_004_000 *temp_v0_2;
    Particle *var_s0;

    var_s0 = sParticlePool;
    var_s1 = 0;
    do {
        if ((var_s0->inUse != 0) && (arg0 == var_s0->owner)) {
            switch (arg1) {
            case 0:
                temp_v0 = var_s0->descriptor;
                if (temp_v0 != NULL) {
                    temp_v1 = temp_v0->look;
                    if ((temp_v1 != NULL) && (temp_v1->modelId == 0xD3)) {
                        temp_v0_2 = var_s0->model;
                        if (temp_v0_2 != NULL) {
                            temp_v0_2->unk_000.unk_01 &= ~1;
                        }
                    }
                }
                break;
            case 1:
                temp_v0 = var_s0->descriptor;
                if (temp_v0 != NULL) {
                    temp_v1 = temp_v0->look;
                    if ((temp_v1 != NULL) && (temp_v1->modelId == 0x13D)) {
                        temp_v0_2 = var_s0->model;
                        if (temp_v0_2 != NULL) {
                            temp_v0_2->unk_000.unk_01 &= ~1;
                        }
                    }
                }
                break;
            case 2:
                temp_v0 = var_s0->descriptor;
                if (temp_v0 != NULL) {
                    temp_v1 = temp_v0->look;
                    if ((temp_v1 != NULL) && (temp_v1->modelId == 0x12)) {
                        Particle_SetFlags(var_s0, 0x100000);
                    }
                }
                break;
            }
        }
        var_s1 += 1;
        var_s0++;
    } while (var_s1 != PARTICLE_COUNT);
}
/* Shows a specific persistent status or underground visual owned by arg0: kind 0 = Dig mound (211), 1 = Freeze ice block (317), 2 = Sleep Zzz (18). */
void BattleAnim_ShowOwnerStatusEffect(ActivePokemon *arg0, s32 arg1) {
    Particle *record;
    BattleEffectEmitter *temp;
    S1_unk_D_86002F58_004_000 *obj;
    BattleEffectLook *id;
    s32 found;
    s32 i;

    record = sParticlePool;
    found = 0;
    i = 0;
    do {
        if ((record->inUse != 0) && (record->owner == arg0)) {
            switch (arg1) {
            case 0:
                temp = record->descriptor;
                if (temp != NULL) {
                    id = temp->look;
                    if ((id != NULL) && (id->modelId == 211)) {
                        obj = record->model;
                        if (obj != NULL) {
                            obj->unk_000.unk_01 |= 1;
                            found = 1;
                        }
                    }
                }
                break;
            case 1:
                temp = record->descriptor;
                if (temp != NULL) {
                    id = temp->look;
                    if ((id != NULL) && (id->modelId == 317)) {
                        obj = record->model;
                        if (obj != NULL) {
                            obj->unk_000.unk_01 |= 1;
                            found = 1;
                        }
                    }
                }
                break;
            case 2:
                temp = record->descriptor;
                if (temp != NULL) {
                    id = temp->look;
                    if ((id != NULL) && (id->modelId == 18)) {
                        Particle_ClearFlags(record, 0x100000);
                        found = 1;
                    }
                }
                break;
            }
        }
        i++;
        if (found) {
            return;
        }
        record++;
    } while (i != PARTICLE_COUNT);
}

/* Ends active weather visuals: for rain (arg0 == 1) clears emitters and queues rain-end event 287; for sun (0) or sandstorm (2) releases hold bits 0x40080 on weather particles. */
void BattleAnim_StopWeatherEffect(s32 arg0) {
    Particle *record;
    s32 i;
    s32 flag;

    record = sParticlePool;
    if (arg0 == 1) {
        ParticleEmitter_ClearAll();
        BattleAnim_QueueEventAnim(287, sBattleAnimCurrentOwner);
        return;
    }
    flag = 0x40080;
    for (i = 0; i != PARTICLE_COUNT; i++) {
        if (record->inUse != 0) {
            if (Particle_HasFlags(record, 0x40000) != 0) {
                Particle_ClearFlags(record, flag);
            }
        }
        record++;
    }
}

/* Initializes the 8 procedural effect update/draw callback slots and resets the slot cursor, persist flag, and effect state flag. */
void BattleAnim_InitEffectCallbackSlots(void) {
    s32 index;

    sEffectCallbackSlotCursor = 0;
    for (index = 0; index < 8; index++) {
        sEffectUpdateCallbacks[index] = NULL;
        sEffectDrawCallbacks[index] = NULL;
    }
    sProceduralEffectPersist = 0;
    sProceduralEffectStateFlag = 0;
}
/* mkdraft:BattleAnim_StartProceduralEffect begin */

/* Starts procedural effect arg0 by calling its init callback sProceduralEffectStartTable[arg0] and registering its update/draw callbacks into the 8-slot ring buffer. */
void BattleAnim_StartProceduralEffect(s32 arg0) {
    sProceduralEffectStartTable[arg0](arg0);
    if (sEffectCallbackSlotCursor >= 8) {
        sEffectCallbackSlotCursor = 0;
    }
    // FAKE: dead address comparison forces IDO to materialize the destination base with `la`
    // (lui+addiu+addu) while the source load stays folded (lui %hi + addu + lw %lo); without
    // this line the store folds too and the function is 34 instructions (score 955).
    if (&sEffectUpdateCallbacks[sEffectCallbackSlotCursor] == NULL) {
    }
    sEffectUpdateCallbacks[sEffectCallbackSlotCursor] = sProceduralEffectUpdateTable[arg0];
    sEffectDrawCallbacks[sEffectCallbackSlotCursor] = sProceduralEffectDrawTable[arg0];
    sEffectCallbackSlotCursor += 1;
}
/* mkdraft:BattleAnim_StartProceduralEffect end */

/* mkdraft:BattleAnim_UpdateEffectCallbacks begin */
void BattleAnim_UpdateEffectCallbacks(S1_unk_D_86002F34_00C *arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if ((sEffectUpdateCallbacks[i] != NULL) && (sEffectUpdateCallbacks[i]() != 0)) {
            sEffectUpdateCallbacks[i] = NULL;
            sEffectDrawCallbacks[i] = NULL;
        }
    }
}
/* mkdraft:BattleAnim_UpdateEffectCallbacks end */

/* mkdraft:BattleAnim_DrawEffectCallbacks begin */
void BattleAnim_DrawEffectCallbacks(S1_unk_D_86002F34_00C *arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (sEffectDrawCallbacks[i] != NULL) {
            sEffectDrawCallbacks[i]();
        }
    }
}
/* mkdraft:BattleAnim_DrawEffectCallbacks end */

/* Clears all 8 procedural effect update/draw callback slots and resets the slot cursor sEffectCallbackSlotCursor to 0. */
void BattleAnim_ClearEffectCallbackSlots(void) {
    s32 i;

    sEffectCallbackSlotCursor = 0;
    for (i = 0; i < 8; i++) {
        sEffectUpdateCallbacks[i] = NULL;
        sEffectDrawCallbacks[i] = NULL;
    }
}

/* Clears all 8 procedural effect slots, resets persist/state flags, and resets shared procedural effect pools via BattleAnim_ResetAuxAndTrailEffects. */
void BattleAnim_ResetAllProceduralEffects(void) {
    s32 var_v0;

    sEffectCallbackSlotCursor = 0;
    for (var_v0 = 0; var_v0 < 8; var_v0++) {
        sEffectUpdateCallbacks[var_v0] = NULL;
        sEffectDrawCallbacks[var_v0] = NULL;
    }
    sProceduralEffectPersist = 0;
    sProceduralEffectStateFlag = 0;
    BattleAnim_ResetAuxAndTrailEffects();
}

/* Cleans up procedural effect slots on move end: arg0 == 0 clears slots unless persist flag sProceduralEffectPersist is set; nonzero arg0 performs a full reset. */
void BattleAnim_CleanupEffectCallbacks(s32 arg0) {
    if (arg0 == 0) {
        if (sProceduralEffectPersist == 0) {
            BattleAnim_ClearEffectCallbackSlots();
        }
    } else {
        BattleAnim_ResetAllProceduralEffects();
    }
}
/* Returns the active battle animation camera context pointer sBattleAnimCameraContext. */
S1_unk_D_86002F34_00C *BattleAnim_GetCameraContext(void) { return sBattleAnimCameraContext; }
/* Returns the species/model ID of the secondary animation owner sBattleAnimSecondaryOwner. */
s32 BattleAnim_GetSecondaryOwnerSpecies(void) { return BattleActor_GetSpecies(sBattleAnimSecondaryOwner); }
/* Sets the shared procedural effect state flag sProceduralEffectStateFlag. */
void BattleAnim_SetEffectStateFlag(u32 arg0) { sProceduralEffectStateFlag = arg0; }
/* Returns the shared procedural effect state flag sProceduralEffectStateFlag. */
u32 BattleAnim_GetEffectStateFlag(void) { return sProceduralEffectStateFlag; }
/* Returns the impact-phase flag sBattleAnimImpactPhaseFlag (0 during attack/charge, 1 once impact begins). */
u32 BattleAnim_GetImpactPhaseFlag(void) { return sBattleAnimImpactPhaseFlag; }
/* Returns the current animation owner sBattleAnimCurrentOwner's species effect scale as a floating-point multiplier. */
f32 BattleAnim_GetCurrentOwnerScale(void) {
    f32 var_ft1;
    u32 temp_v0;

    temp_v0 = BattleActor_GetEffectScale(sBattleAnimCurrentOwner);
    var_ft1 = (f32)temp_v0;
    return var_ft1 * D_84188E20;
}
/* Returns the secondary animation owner sBattleAnimSecondaryOwner's species effect scale as a floating-point multiplier. */
f32 BattleAnim_GetSecondaryOwnerScale(void) {
    f32 var_ft1;
    u32 temp_v0;

    temp_v0 = BattleActor_GetEffectScale(sBattleAnimSecondaryOwner);
    var_ft1 = (f32)temp_v0;
    return var_ft1 * D_84188E24;
}
/* Returns the tertiary animation owner sBattleAnimTertiaryOwner's species effect scale as a floating-point multiplier. */
f32 BattleAnim_GetTertiaryOwnerScale(void) {
    f32 var_ft1;
    u32 temp_v0;

    temp_v0 = BattleActor_GetEffectScale(sBattleAnimTertiaryOwner);
    var_ft1 = (f32)temp_v0;
    return var_ft1 * D_84188E28;
}
/* Returns the current owner sBattleAnimCurrentOwner's per-event effect scale multiplier for secondary-queue event ID sSecondaryAnimQueuedId. */
f32 BattleAnim_GetCurrentOwnerEventScale(void) {
    f32 var_ft1;
    u32 temp_v0;

    temp_v0 = BattleActor_GetSpecialCueScale(sBattleAnimCurrentOwner, sSecondaryAnimQueuedId);
    var_ft1 = (f32)temp_v0;
    return var_ft1 * D_84188E2C;
}

extern Vec3f *ParticleMath_RotateVec3fY(Vec3f *, Vec3f, Vec3s);
/* Adds a Pokemon's signed move-anchor local offset (rotated by its rotationY) to world position *pos. */
void BattleAnim_AddOwnerMoveAnchorOffset(ActivePokemon *arg0, Vec3f *pos) {
    Vec3f offset;
    Vec3f rotated;

    offset.x = (s8)BattleActor_GetEffectOffsetX(arg0);
    offset.y = (s8)BattleActor_GetEffectOffsetY(arg0);
    offset.z = (s8)BattleActor_GetEffectOffsetZ(arg0);
    ParticleMath_RotateVec3fY(&rotated, offset, arg0->displayObject.unk_01E);
    pos->x += rotated.x;
    pos->y += rotated.y;
    pos->z += rotated.z;
}
/* Computes the current owner sBattleAnimCurrentOwner's primary move anchor world position with its rotated move offset applied. */
void BattleAnim_GetCurrentOwnerAnchorPos(Vec3f *arg0) {
    if (GeoRender_FindAnchorPosition(&sBattleAnimCurrentOwner->displayObject, BattleActor_GetMoveAnchorBoneId(sBattleAnimCurrentOwner), arg0) == NULL) {
        BattleActor_GetDefaultAnchorPosition(sBattleAnimCurrentOwner, arg0);
    }
    BattleAnim_AddOwnerMoveAnchorOffset(sBattleAnimCurrentOwner, arg0);
}
/* Computes the secondary owner sBattleAnimSecondaryOwner's primary move anchor world position with its rotated move offset applied. */
void BattleAnim_GetSecondaryOwnerAnchorPos(Vec3f *arg0) {
    if (GeoRender_FindAnchorPosition(&sBattleAnimSecondaryOwner->displayObject, BattleActor_GetMoveAnchorBoneId(sBattleAnimSecondaryOwner), arg0) == NULL) {
        BattleActor_GetDefaultAnchorPosition(sBattleAnimSecondaryOwner, arg0);
    }
    BattleAnim_AddOwnerMoveAnchorOffset(sBattleAnimSecondaryOwner, arg0);
}
/* Computes the tertiary owner sBattleAnimTertiaryOwner's hit anchor world position with its rotated move offset applied. */
s32 BattleAnim_GetTertiaryOwnerHitAnchorPos(Vec3f *arg0) {
    if (GeoRender_FindAnchorPosition(&sBattleAnimTertiaryOwner->displayObject, BattleActor_GetHitAnchorBoneId(sBattleAnimTertiaryOwner), arg0) == NULL) {
        BattleActor_GetDefaultAnchorPosition(sBattleAnimTertiaryOwner, arg0);
    }
    BattleAnim_AddOwnerMoveAnchorOffset(sBattleAnimTertiaryOwner, arg0);
}

/* Computes the current owner sBattleAnimCurrentOwner's center world position with its rotated move anchor offset applied. */
void BattleAnim_GetCurrentOwnerCenterPos(Vec3f *arg0) {
    BattleActor_GetDefaultAnchorPosition(sBattleAnimCurrentOwner, arg0);
    BattleAnim_AddOwnerMoveAnchorOffset(sBattleAnimCurrentOwner, arg0);
}

/* Computes the secondary owner sBattleAnimSecondaryOwner's center world position with its rotated move anchor offset applied. */
void BattleAnim_GetSecondaryOwnerCenterPos(Vec3f *arg0) {
    BattleActor_GetDefaultAnchorPosition(sBattleAnimSecondaryOwner, arg0);
    BattleAnim_AddOwnerMoveAnchorOffset(sBattleAnimSecondaryOwner, arg0);
}

/* Computes the tertiary owner sBattleAnimTertiaryOwner's center world position with its rotated move anchor offset applied. */
void BattleAnim_GetTertiaryOwnerCenterPos(Vec3f *arg0) {
    BattleActor_GetDefaultAnchorPosition(sBattleAnimTertiaryOwner, arg0);
    BattleAnim_AddOwnerMoveAnchorOffset(sBattleAnimTertiaryOwner, arg0);
}
/* mkdraft:BattleAnim_GetTertiaryOwnerTargetPos begin */

/* Computes a clamped target world position for tertiary owner sBattleAnimTertiaryOwner using its hit anchor XZ, mid-height Y, underground clamp (Z=0, Y<=30), and [0, 200] Y bounds. */
void BattleAnim_GetTertiaryOwnerTargetPos(Vec3f *arg0) {
    if (GeoRender_FindAnchorPosition(&sBattleAnimTertiaryOwner->displayObject, BattleActor_GetHitAnchorBoneId(sBattleAnimTertiaryOwner), arg0) == 0) {
        arg0->x = sBattleAnimTertiaryOwner->displayObject.unk_024.x;
        arg0->z = sBattleAnimTertiaryOwner->displayObject.unk_024.z;
    }
    arg0->y = sBattleAnimTertiaryOwner->displayObject.unk_024.y + BattleActor_GetHeightAboveBase(sBattleAnimTertiaryOwner);
    BattleAnim_AddOwnerMoveAnchorOffset(sBattleAnimTertiaryOwner, arg0);
    if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(sBattleAnimTertiaryOwner)].flags & 4) {
        arg0->z = 0.0f;
        if (arg0->y >= 30.0f) {
            arg0->y = 30.0f;
        }
    }
    if (arg0->y < 0.0f) {
        arg0->y = 0.0f;
    } else if (arg0->y > 200.0f) {
        arg0->y = 200.0f;
    }
}
/* mkdraft:BattleAnim_GetTertiaryOwnerTargetPos end */

/* Adds a Pokemon's signed per-event local anchor offset for event ID sSecondaryAnimQueuedId (rotated by its rotationY) to world position *pos. */
void BattleAnim_AddOwnerEventAnchorOffset(ActivePokemon *arg0, Vec3f *pos) {
    Vec3f offset;
    Vec3f rotated;

    offset.x = (s8)BattleActor_GetSpecialCueOffsetX(arg0, sSecondaryAnimQueuedId);
    offset.y = (s8)BattleActor_GetSpecialCueOffsetY(arg0, sSecondaryAnimQueuedId);
    offset.z = (s8)BattleActor_GetSpecialCueOffsetZ(arg0, sSecondaryAnimQueuedId);
    ParticleMath_RotateVec3fY(&rotated, offset, arg0->displayObject.unk_01E);
    pos->x += rotated.x;
    pos->y += rotated.y;
    pos->z += rotated.z;
}

/* Computes the current owner sBattleAnimCurrentOwner's per-event anchor world position for event ID sSecondaryAnimQueuedId with its rotated event offset applied. */
void BattleAnim_GetCurrentOwnerEventAnchorPos(Vec3f *arg0) {
    if (GeoRender_FindAnchorPosition(&sBattleAnimCurrentOwner->displayObject, BattleActor_GetSpecialCueBoneId(sBattleAnimCurrentOwner, sSecondaryAnimQueuedId), arg0) == NULL) {
        BattleActor_GetDefaultAnchorPosition(sBattleAnimCurrentOwner, arg0);
    }
    BattleAnim_AddOwnerEventAnchorOffset(sBattleAnimCurrentOwner, arg0);
}
// OwnerLinkedFourStream_Start passes position by value and consumes a particle handle.
//@src/fragments/79/fragment79_3D4060.c
//! bug Retail stub falls through without defining its return value.
u8 *func_84109B88(Vec3f position, u8 kind) {}
/* Empty stripped stub taking a particle handle pointer. */
void func_84109B9C(u8 *arg0) {}

/* Empty stripped stub taking a particle handle pointer and world position. */
void func_84109BA4(u8 *particle, Vec3f position) {}
