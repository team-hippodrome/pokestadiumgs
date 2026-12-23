#include "global.h"
#include "fragment79.h"
#include "23DA0.h"
#include "36300.h"

/* Returns the ActivePokemon pointer for side index arg0 (0 -> sSide0BattleActor, nonzero -> sSide1BattleActor). */
ActivePokemon *BattleDispatch_GetActorBySide(s32 arg0) {
    if (arg0 == 0) {
        return sSide0BattleActor;
    }
    return sSide1BattleActor;
}

/* Returns the side index (0 or 1) corresponding to an ActivePokemon pointer. */
s32 BattleDispatch_GetSideByActor(ActivePokemon *arg0) { if (arg0 == sSide0BattleActor) return 0; return 1; }

/* Returns 1 and clears snapshot duration if side arg0 has BATTLE_SNAPSHOT_SIDE_FLAG_FLYING set; otherwise returns 0. */
s32 BattleDispatch_IsSideFlying(s32 arg0) {
    if (((sActiveSnapshotPtr->sides[arg0].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0) {
        BattleSnapshot_SetDuration(0);
        return 1;
    }
    return 0;
}

/* Returns 1 and clears snapshot duration if side arg0 has BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND set; otherwise returns 0. */
s32 BattleDispatch_IsSideUnderground(s32 arg0) {
    if (((sActiveSnapshotPtr->sides[arg0].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
        BattleSnapshot_SetDuration(0);
        return 1;
    }
    return 0;
}

/* Returns 1 and clears snapshot duration if side arg0's snapshot status equals 0x20 (frozen); otherwise returns 0. */
s32 BattleDispatch_IsSideFrozen(s32 arg0) {
    if (sActiveSnapshotPtr->sides[arg0].status == 0x20) {
        BattleSnapshot_SetDuration(0);
        return 1;
    }
    return 0;
}

/* Returns 1 and clears snapshot duration if side arg0's snapshot status equals 7 (the 3-bit sleep mask value); otherwise returns 0. */
s32 BattleDispatch_IsSideSleeping(s32 arg0) {
    if (sActiveSnapshotPtr->sides[arg0].status == 7) {
        BattleSnapshot_SetDuration(0);
        return 1;
    }
    return 0;
}

/* Returns 1 and clears snapshot duration if side arg0's snapshot HP is 0; otherwise returns 0. */
s32 BattleDispatch_IsSideFainted(s32 arg0) {
    if ((sActiveSnapshotPtr->sides[arg0].hp) == 0) {
        BattleSnapshot_SetDuration(0);
        return 1;
    }
    return 0;
}

/* Restores fullscreen viewport, fades out audio player 1, and starts actor sequence 0x1F (guarded idle/end camera selection) for side arg0. */
void BattleDispatch_StartIdleCameraShot(s32 arg0, s32 arg1) {
    BattleCam_RestoreFullscreenViewport();
    Audio_FadeOutPlayer1Slow();
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0x1F);
}

/* Sets duration to 100, resets both actors to idle sequence 0, picks a random overview preset from sArenaOverviewPresetPool[0..4], and starts camera sequence 10. */
void BattleDispatch_StartArenaOverview(s32 arg0, s32 arg1) {
    u32 v0;

    BattleSnapshot_SetDuration(0x64);
    BattleAnim_SetActorCallbackSet(sSide0BattleActor, 0);
    BattleAnim_SetActorCallbackSet(sSide1BattleActor, 0);
    v0 = Math_NextLcg();
    (sMainCamController->unk_98) = sArenaOverviewPresetPool[v0 % 5];
    BattleAnim_SetMainCameraStageSet(BattleDispatch_GetActorBySide(arg0), 0xA);
}

/* Sets duration to 300, assigns sequence 0x1B to both actors, flags the snapshot, resets camera preset to 0, and starts turn-start focus camera sequence 0x12. */
void BattleDispatch_StartTurnFocus(s32 arg0, s32 arg1) {
    BattleSnapshot_SetDuration(0x12C);
    BattleAnim_SetActorCallbackSet(sSide0BattleActor, 0x1B);
    BattleAnim_SetActorCallbackSet(sSide1BattleActor, 0x1B);
    BattleAnim_SignalPrimaryEventFlag(BattleDispatch_GetActorBySide(arg0));
    sMainCamController->unk_98 = 0;
    BattleAnim_SetMainCameraStageSet(BattleDispatch_GetActorBySide(arg0), 0x12);
}

/* Returns the ActivePokemon pointer for side index arg0 (0 -> sSide0BattleActor, nonzero -> sSide1BattleActor). */
void BattleDispatch_StartBeatUpMove(s32 arg0, s32 arg1) { BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0x16); }

/* Returns the ActivePokemon pointer for side index arg0 (0 -> sSide0BattleActor, nonzero -> sSide1BattleActor). */
void BattleDispatch_StartStandardMove(s32 arg0, s32 arg1) { BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 2); }

/* Returns the ActivePokemon pointer for side index arg0 (0 -> sSide0BattleActor, nonzero -> sSide1BattleActor). */
void BattleDispatch_StartChargeMove(s32 arg0, s32 arg1) { BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 8); }

/* Returns the ActivePokemon pointer for side index arg0 (0 -> sSide0BattleActor, nonzero -> sSide1BattleActor). */
void BattleDispatch_StartFlyAscent(s32 arg0, s32 arg1) { BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 6); }

/* Returns the ActivePokemon pointer for side index arg0 (0 -> sSide0BattleActor, nonzero -> sSide1BattleActor). */
void BattleDispatch_StartDigBurrow(s32 arg0, s32 arg1) { BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 7); }

/* Starts actor animation sequence 0xF (Dig turn-2 underground emergence and attack) for side arg0. */
void BattleDispatch_StartDigEmerge(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0xF);
}
/* Empty retail padding stub immediately following BattleDispatch_StartDigEmerge. */
void func_8411FB2C_padding(void) {}

/* Starts actor animation sequence 0x10 (hurt itself in confusion self-hit) for side arg0. */
void BattleDispatch_StartConfusionHit(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0x10);
}

/* Starts actor animation sequence 0x11 (status/unable-to-act/thaw/turn-focus presentation) for side arg0. */
void BattleDispatch_StartStatusFocus(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0x11);
}

/* Starts actor animation sequence 4 (move hit/miss/recoil target reaction) for side arg0. */
void BattleDispatch_StartHitReaction(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 4);
}

/* Starts actor animation sequence 5 (Pokémon faint cry, collapse, and Poké Ball return) for side arg0. */
void BattleDispatch_StartFaintSequence(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 5);
}

/* Starts actor animation sequence 0x13 (wake-up / status cure presentation) for side arg0. */
void BattleDispatch_StartWakeUpSequence(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0x13);
}

/* Starts actor animation sequence 0x17 (reload side's active display species model after Beat Up) for side arg0. */
void BattleDispatch_StartModelRestore(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0x17);
}

/* Starts actor animation sequence 3 (BattleAnim_ResetPackedModelState model reload) for side arg0. */
void BattleDispatch_StartModelReload(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 3);
}

/* Starts side 0 opening send-out sequence 0x22 when camera track sSendOutCamTrackId == 5 or sequence 0x18 otherwise. */
void BattleDispatch_StartDualSendOut(s32 arg0, s32 arg1) {
    if (sSendOutCamTrackId == 5) {
        BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(0), 0x22);
    } else {
        BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(0), 0x18);
    }
}

/* Starts actor animation sequence 0xC (Poké Ball send-out switch-in) for side arg0. */
void BattleDispatch_StartSwitchIn(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0xC);
}

/* Starts actor animation sequence 0x19 (forced switch-in from Whirlwind/Roar) for side arg0. */
void BattleDispatch_StartForcedSwitchIn(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0x19);
}

/* Starts actor animation sequence 0x12 (Poké Ball recall switch-out) for side arg0. */
void BattleDispatch_StartRecallSwitchOut(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0x12);
}

/* Starts actor animation sequence 0x14 (confusion animation prior to self-hit check) for side arg0. */
void BattleDispatch_StartConfusionAnim(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0x14);
}

/* Starts actor animation sequence 9 (residual status, trapping, infatuation, and held-item effect presentation) for side arg0. */
void BattleDispatch_StartResidualEffect(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 9);
}

/* Starts actor animation sequence 0xB (Substitute doll deployment) for side arg0. */
void BattleDispatch_StartSubstituteMove(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0xB);
}

/* Starts actor animation sequence 0xD (Transform species copy animation) for side arg0. */
void BattleDispatch_StartTransformMove(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0xD);
}

/* Starts actor animation sequence 0x15 (Substitute doll fading/breaking) for side arg0. */
void BattleDispatch_StartSubstituteBreak(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0x15);
}

/* Starts actor animation sequence 0x1C (field weather continuation/end or full-paralysis presentation) for side arg0. */
void BattleDispatch_StartWeatherOrParalysis(s32 arg0, s32 arg1) {
    BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(arg0), 0x1C);
}

/* Checks and clears sActiveSnapshotPtr->enabled, returning 0 if a new snapshot command was pending or 1 if idle. */
s32 BattleSnapshot_ConsumeTrigger(void) {
    if ((sActiveSnapshotPtr->enabled) == 0) {
        return 1;
    }
    (sActiveSnapshotPtr->enabled) = 0U;
    return 0;
}

/* Populates sActiveSnapshotPtr actorSide, command, moveId, and sets enabled = 1 to trigger presentation dispatch. */
void BattleSnapshot_SetCommand(u8 arg0, u16 arg1, u8 arg2) {
    sActiveSnapshotPtr->actorSide = arg0;
    sActiveSnapshotPtr->command = arg1;
    sActiveSnapshotPtr->enabled = 1;
    sActiveSnapshotPtr->moveId = arg2;
}

/* Sets the remaining presentation timer (sActiveSnapshotPtr->duration) in frames (0 signals completion to the snapshot pump). */
void BattleSnapshot_SetDuration(u16 arg0) {
    sActiveSnapshotPtr->duration = arg0;
}

/* Decrements sActiveSnapshotPtr->duration by 1 each frame while nonzero. */
void BattleSnapshot_TickDuration(void) {
    if (sActiveSnapshotPtr->duration != 0) {
        sActiveSnapshotPtr->duration -= 1;
    }
}

// Record that sActiveSnapshotPtr points to (see unk_D_84193DD0 in fragment79.h).
void BattleDispatch_ProcessSnapshotCommand(void) {
    s32 flags;
    s32 cmd;

    if (BattleSnapshot_ConsumeTrigger() != 0) {
        return;
    }
    BattleCam_SetShakeAmplitude(0.0f);
    BattleSnapshot_SetDuration(100);
    switch (sActiveSnapshotPtr->command) {
    case 92:
    case 93:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
    case 100:
    case 104:
    case 105:
        BattleAnim_SyncBothSubstituteModels();
        BattleDispatch_StartIdleCameraShot(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 90:
        sIdleWeatherSpawned = 0;
        BattleAnim_SyncBothSubstituteModels();
        BattleDispatch_StartArenaOverview(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 91:
        flags = sActiveSnapshotPtr->sides[sActiveSnapshotPtr->actorSide].flags;
        if (flags & BATTLE_SNAPSHOT_SIDE_FLAG_RAIN) {
            BattleAnim_StopWeatherEffect(1);
        } else if (flags & BATTLE_SNAPSHOT_SIDE_FLAG_SUN) {
            BattleAnim_StopWeatherEffect(0);
        } else if (flags & BATTLE_SNAPSHOT_SIDE_FLAG_SANDSTORM) {
            BattleAnim_StopWeatherEffect(2);
        }
        BattleAnim_SyncBothSubstituteModels();
        BattleDispatch_StartTurnFocus(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 0:
        cmd = sActiveSnapshotPtr->moveId;
        if (cmd == 91) {
            BattleDispatch_StartDigEmerge(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        } else if (cmd == 164) {
            BattleDispatch_StartSubstituteMove(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        } else if (cmd == 144) {
            BattleDispatch_StartTransformMove(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        } else if (cmd == 251) {
            BattleDispatch_StartBeatUpMove(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        } else if (cmd > 0 && cmd < 251) {
            BattleDispatch_StartStandardMove(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        }
        break;
    case 26:
        BattleDispatch_StartFlyAscent(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 27:
        BattleDispatch_StartDigBurrow(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 22:
    case 23:
    case 24:
    case 25:
        BattleDispatch_StartChargeMove(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 1:
        BattleDispatch_StartConfusionHit(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 6:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 76:
    case 77:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 83:
    case 84:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
        BattleDispatch_StartResidualEffect(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
    case 44:
        BattleDispatch_StartStatusFocus(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 59:
    case 75:
        BattleDispatch_StartHitReaction(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 55:
        BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(sActiveSnapshotPtr->actorSide), 32);
        break;
    case 28:
        BattleDispatch_StartFaintSequence(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 29:
        BattleDispatch_StartWakeUpSequence(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 38:
        BattleDispatch_StartConfusionAnim(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 34:
        BattleDispatch_StartDualSendOut(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 45:
    case 46:
    case 47:
        BattleDispatch_StartForcedSwitchIn(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 33:
    case 35:
    case 36:
        BattleDispatch_StartSwitchIn(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 41:
    case 42:
    case 43:
    case 56:
    case 57:
    case 58:
        sIdleWeatherSpawned = 0;
        BattleAnim_ClearActiveEffects();
        BattleDispatch_StartSwitchIn(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 30:
    case 31:
    case 32:
        BattleDispatch_StartRecallSwitchOut(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
        BattleAnim_SyncBothSubstituteModels();
    case 54:
        BattleDispatch_StartWeatherOrParalysis(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 39:
        BattleDispatch_StartSubstituteBreak(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 37:
        BattleDispatch_StartModelReload(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 40:
        BattleDispatch_StartModelRestore(sActiveSnapshotPtr->actorSide, sActiveSnapshotPtr->command);
        break;
    case 101:
        if (sSendOutCamTrackId == 5) {
            BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(0), 33);
        } else {
            BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(0), 26);
        }
        break;
    case 102:
        BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(0), 29);
        break;
    case 103:
        BattleAnim_SetActorCallbackSet(BattleDispatch_GetActorBySide(sActiveSnapshotPtr->actorSide), 30);
        break;
    }
}
