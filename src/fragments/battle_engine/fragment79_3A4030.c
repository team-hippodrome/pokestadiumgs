#include "global.h"
#include "fragment79.h"

/* Exact declarations visible before this split in the original translation unit. */
extern void BattleSnapshot_InitCurrentHeader(u8, u8);
extern void BattleSnapshot_SetCurrentSideFlags(u8, u8);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void BattleSnapshot_SetCurrentHitTier(s32 arg0);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleDialogue_ArmEvent(u8, u8);
extern s32 BattleSnapshot_TryQueueCurrentDialogue(u8, s16, u16, u8, u8);
extern void BattleSnapshot_BookmarkWriteSlot(u8);
extern void func_84136CA8(void);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void *sBattleTeams[];
extern void BattleSnapshot_SetCurrentSideStatus(u8, s16, u16);
extern void BattleSnapshot_SetPrevSideStatus(u8, u16, u16);
extern void BattleSnapshot_AppendPrevText(u16 arg0);
extern s32 BattleSnapshot_TryQueuePrevDialogue(u8 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4);
extern void BattleSnapshot_SetPrevTextMeta(u8 arg0, s16 arg1);
extern u8 D_8418548C[];
extern void BattleSnapshot_SetPrevSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void BattleSnapshot_OrCurrentAnimFlags(u8 arg0);
extern void BattleSnapshot_SetCurrentPartyMember(u8, u8);
extern void (*D_84185EB0[])(void);
extern void *Text_GetString(s32, s32);
extern void BattleThread_RequestTurnChoices(u8, u8, u8);

extern void BattleThread_RequestTurnChoices(u8, u8, u8);
extern void func_84126CD0(void);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void func_84136CA8(void);
extern void *sBattleTeams[];
/* Battle simulation thread entry point: runs initial send-out, then loops turn selection, execution, and end-of-turn resolution. */
void BattleThread_MainLoop(void *arg0) {
    u8 v;
    func_8413425C();
    BattleSnapshot_FlushAndWait();
    sBattleContext->isIntroTurn = (u8)0;
    do {
        ((u8 *)sBattleActiveMons[0])[0x28] = (u8)0;
        ((u8 *)sBattleActiveMons[1])[0x28] = (u8)0;
        ((u8 *)sBattleTeams[0])[0x10] = (u8)0;
        ((u8 *)sBattleTeams[1])[0x10] = (u8)0;
        sBattleCurrentDamage = 0;
        BattleDialogue_ClearArmedEvents((u8)0);
        BattleDialogue_ClearArmedEvents((u8)1);
        func_84131760();
        BattleSnapshot_FlushAndWait();
        v = (u8)func_84134098((u8)0);
        BattleThread_RequestTurnChoices((u8)v, (u8)func_84134098((u8)1), (u8)0);
        func_84126CD0();
        BattleSnapshot_InitCurrentHeader((u8)0, (u8)0x5A);
        func_84136CA8();
        func_841343FC();
        func_84133440();
        BattleSnapshot_FlushAndWait();
    } while (sBattleThreadStopRequested == 0);
}

/* Creates the 1-slot battle sync message queue and initializes the battle simulation OSThread (ID 0xC, priority 0x19). */
void BattleThread_Create(void) {
    osCreateMesgQueue(&sBattleThreadSyncQueue, &sBattleThreadSyncMesg, 1);
    osCreateThread(&sBattleThread, 0xC, BattleThread_MainLoop, NULL, &sBattleThreadSyncMesg, 0x19);
}

/* Starts the battle simulation OSThread. */
void BattleThread_Start(void) { extern OSThread sBattleThread; osStartThread(&sBattleThread); }

/* Destroys the battle simulation OSThread during battle teardown. */
void BattleThread_Destroy(void) { extern OSThread sBattleThread; osDestroyThread(&sBattleThread); }

/* Blocks the battle simulation thread until the render thread sends a sync message ('MVED' or 'KIPT'). */
s32 BattleThread_WaitSyncMessage(void) { extern OSMesgQueue sBattleThreadSyncQueue; return osRecvMesg(&sBattleThreadSyncQueue, NULL, 1); }

/* Sends a non-blocking sync message ('MVED' or 'KIPT') to wake the battle simulation thread. */
void BattleThread_SendSyncMessage(OSMesg arg0) {
    osSendMesg(&sBattleThreadSyncQueue, arg0, 0);
}
/* Rounds a non-negative f32 value to the nearest integer (half-up) for HUD HP snapping. */
s32 Battle_RoundFloatHalfUp(f32 float_value) {
    s32 value = (s32)float_value;
    f64 fraction = (f64)(float_value - (f32)value);
    return fraction >= 0.5 ? value + 1 : value;
}

/* Steps a delayed event timer: counts start delay down to 0, then decrements duration and returns 1. */
s32 BattleSnapshot_StepDelayTimer(u16 duration, s16 *start, u16 *timer) {
    if (duration == 0xFFFF) {
        return 0;
    }
    if (*timer > 0) {
        if (*start == 0) {
            *timer = *timer - 1;
            return 1;
        }
        if (*start > 0) {
            *start = *start - 1;
        }
    }
    return 0;
}
#include "color_adjustment.h"
#include "controller.h"

/* The prefix used here; the full snapshot occupies 640 bytes. */

/* Populates a 0x280-byte BattleSnapshot header with both sides' current visual state (species, pre-change HP, status, DVs, color, flags); called for every battle event and idle camera cut. */
void BattleSnapshot_BuildHeader(BattleSnapshot *data, u8 arg1, u8 command) {
    s32 side;
    BattleMonRuntime **display;
    BattleMon **party;
    BattleSnapshot *change_base;
    BattleMon **end;
    BattleSnapshot *snapshot = data; // FAKE: local alias preserves IDO register allocation
    snapshot->kind = arg1;
    snapshot->enabled = 1;
    snapshot->command = command;
    /* IDO schedules this prologue from the shared initializer/loop-entry line. */
    /* clang-format off */
    side = 0; display = (BattleMonRuntime **)sBattleActiveMons; change_base = data; party = (BattleMon **)sBattleActivePartyMons; do {
        /* clang-format on */
        snapshot->sides[side].displaySpecies = (*display)->displaySpecies;
        if (change_base->changes[0].kind > 0 && change_base->changes[0].kind < 4)
            snapshot->sides[side].hp = (u16)((*party)->hp - change_base->changes[0].delta);
        else
            snapshot->sides[side].hp = (*party)->hp;
        snapshot->sides[side].status = (*party)->statusCondition;
        snapshot->sides[side].dvs = (*party)->dvs;
        snapshot->sides[side].color = (*display)->colorAdjustment;
        snapshot->sides[side].flags = 0;
        if ((*display)->unk_0F & 0x40)
            snapshot->sides[side].flags |= BATTLE_SNAPSHOT_SIDE_FLAG_FLYING;
        if ((*display)->unk_0F & 0x20)
            snapshot->sides[side].flags |= BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND;
        if ((*display)->unk_10 & 0x10)
            snapshot->sides[side].flags |= BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE;
        if ((*display)->minimized)
            snapshot->sides[side].flags |= BATTLE_SNAPSHOT_SIDE_FLAG_MINIMIZED;
        if (sBattleContext->weather == 1)
            snapshot->sides[side].flags |= BATTLE_SNAPSHOT_SIDE_FLAG_RAIN;
        else if (sBattleContext->weather == 2)
            snapshot->sides[side].flags |= BATTLE_SNAPSHOT_SIDE_FLAG_SUN;
        else if (sBattleContext->weather == 3)
            snapshot->sides[side].flags |= BATTLE_SNAPSHOT_SIDE_FLAG_SANDSTORM;
        change_base = (BattleSnapshot *)((u8 *)change_base + sizeof(struct BattleSnapshotSideChange));
        party++;
        side++;
        display++;
        end = (BattleMon **)sBattleActivePartyMons + 2;
    } while (party != end);
}

extern void BattleSnapshot_SetPartyMember(u8 *, u8, u8);
/* Initializes the header of the current write slot in the 30-slot battle snapshot ring buffer. */
void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 command) {
    BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex], arg0, command);
}
/* Returns the 16-bit animation/camera command ID of the current snapshot write slot. */
s32 BattleSnapshot_GetCurrentCommand(void) { return sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex].command; }

/* Initializes the header of the previous write slot ((writeIndex - 1 + 30) % 30) in the snapshot ring. */
void BattleSnapshot_InitPrevHeader(u8 arg0, u8 arg1) {
    s32 idx = sBattleSnapshotQueue.writeIndex - 1;
    if (idx < 0) {
        idx = 0x1D;
    }
    BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.records[idx], arg0, arg1);
}

extern u8 *sBattleSnapshotBookmarks[];
/* Initializes the header of a bookmarked snapshot slot (0..3) if non-NULL. */
void BattleSnapshot_InitBookmarkedHeader(u8 arg0, u8 arg1, u8 arg2) {
    if (arg0 < 4) {
        BattleSnapshot *ptr = (BattleSnapshot *)sBattleSnapshotBookmarks[arg0];
        if (ptr != NULL) {
            BattleSnapshot_BuildHeader(ptr, arg1, arg2);
        }
    }
}
/* Sets the move ID / sub-command byte (+0x08) on the current snapshot write slot. */
void BattleSnapshot_SetCurrentMoveId(u8 arg0) { sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex].moveId = arg0; }
/* ORs animation flag bits into byte +0x09 of the current snapshot write slot. */
void BattleSnapshot_OrCurrentAnimFlags(u8 arg0) { sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex].animFlags |= arg0; }

/* Replaces the low 3 bits (hit/effectiveness tier 0..5) of byte +0x09 on the current snapshot write slot. */
void BattleSnapshot_SetCurrentHitTier(s32 arg0) {
    s32 *home;
    home = &arg0;
    sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex].animFlags &= 0xFFF8;
    sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex].animFlags |= arg0;
}
extern u8 *sBattleSnapshotBookmarks[];
/* Replaces the low 3 bits (hit/effectiveness tier) of byte +0x09 on a bookmarked snapshot slot (0..3). */
void BattleSnapshot_SetBookmarkedHitTier(u8 arg0, u8 arg1) {
    if (arg0 < 4) {
        u8 *ptr = sBattleSnapshotBookmarks[arg0];
        u8 *field = ptr + 8;
        if (ptr) {
            field[1] &= 0xFFF8;
            field[1] |= arg1;
        }
    }
}

/* ORs animation flag bits into byte +0x09 of the previous snapshot write slot. */
void BattleSnapshot_OrPrevAnimFlags(u8 arg0) {
    s32 index;
    u8 *record;
    index = sBattleSnapshotQueue.writeIndex - 1;
    if (index < 0) {
        index = 0x1D;
    }
    record = (u8 *)&sBattleSnapshotQueue.records[index];
    record[9] |= arg0;
}
extern u8 *sBattleSnapshotBookmarks[];
/* ORs animation flag bits into byte +0x09 of a bookmarked snapshot slot (0..3). */
void BattleSnapshot_OrBookmarkedAnimFlags(u8 arg0, u8 arg1) {
    if (arg0 < 4) {
        u8 *ptr = sBattleSnapshotBookmarks[arg0];
        u8 *base = ptr + 8;
        if (ptr != NULL)
            base[1] |= arg1;
    }
}

/* ORs flag bits into sides[arg1].flags (+0x12 / +0x22) of a given BattleSnapshot. */
void BattleSnapshot_SetSideFlags(u8 *arg0, u8 arg1, u8 arg2) {
    *(u16 *)((u8 *)arg0 + ((u32)arg1 << 4) + 0x12) |= (u16)(u8)arg2;
}

/* ORs visual state flag bits into sides[arg0].flags of the current snapshot write slot. */
void BattleSnapshot_SetCurrentSideFlags(u8 arg0, u8 arg1) {
    BattleSnapshot_SetSideFlags((u8 *)&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex], arg0, arg1);
}

/* Clears flag bits from sides[arg1].flags (+0x12 / +0x22) of a given BattleSnapshot. */
void BattleSnapshot_ClearSideFlags(u8 *arg0, u8 arg1, u8 arg2) {
    *(u16 *)((u8 *)arg0 + (arg1 << 4) + 0x12) = *(u16 *)((u8 *)arg0 + (arg1 << 4) + 0x12) & ~(u16)(u8)arg2;
}

/* Clears visual state flag bits from sides[arg0].flags of the current snapshot write slot. */
void BattleSnapshot_ClearCurrentSideFlags(u8 arg0, u8 arg1) {
    BattleSnapshot_ClearSideFlags((u8 *)&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex], arg0, arg1);
}

/* Sets the two auxiliary animation parameter bytes (+0x0A, +0x0B) on the current snapshot write slot. */
void BattleSnapshot_SetCurrentAnimParams(u8 arg0, u8 arg1) {
    u8 *ptr = (u8 *)&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex];
    ptr += 8;
    ptr[2] = arg0;
    ptr[3] = arg1;
}

/* Sets the two auxiliary animation parameter bytes (+0x0A, +0x0B) on the previous snapshot write slot. */
void BattleSnapshot_SetPrevAnimParams(u8 arg0, u8 arg1) {
    s32 idx = sBattleSnapshotQueue.writeIndex - 1;
    if (idx < 0) {
        idx = 0x1D;
    }
    sBattleSnapshotQueue.records[idx].animParam0 = arg0;
    sBattleSnapshotQueue.records[idx].animParam1 = arg1;
}

/* Sets the two auxiliary animation parameter bytes (+0x0A, +0x0B) on a bookmarked snapshot slot (0..3). */
void BattleSnapshot_SetBookmarkedAnimParams(u8 arg0, u8 arg1, u8 arg2) {
    if (arg0 < 4) {
        u8 *ptr = sBattleSnapshotBookmarks[arg0];
        u8 *base = ptr + 8;
        if (ptr != NULL) {
            base[2] = arg1;
            base[3] = arg2;
        }
    }
}
#include "color_adjustment.h"
extern ColorAdjustment Model_ComputeNicknameColorVariant(u8 *);
extern void *sBattleTeams[];
/* Copies a specific party member's appearance, HP, and status into snapshot->sides[side] (used for Beat Up). */
void BattleSnapshot_SetPartyMember(u8 *snapshot, u8 side, u8 index) {
    u8 *party;
    u8 *dst = (u8 *)&((u8(*)[16])snapshot)[side];
    party = (u8 *)sBattleTeams[side] + index * 88 + 24;
    if (index == ((u8 *)sBattleTeams[side])[10]) {
        *(u16 *)(dst + 12) = ((BattleMonRuntime *)sBattleActiveMons[side])->displaySpecies;
        *(u16 *)(dst + 20) = ((unk_D_84195200 *)sBattleActivePartyMons[side])->unk_16;
        *(ColorAdjustment *)(dst + 24) = ((BattleMonRuntime *)sBattleActiveMons[side])->colorAdjustment;
    } else {
        *(u16 *)(dst + 12) = Pokemon_GetDisplaySpecies(party);
        *(u16 *)(dst + 20) = *(u16 *)(party + 22);
        *(ColorAdjustment *)(dst + 24) = Model_ComputeNicknameColorVariant(party);
    }
    *(u16 *)(dst + 14) = *(u16 *)(party + 38);
    *(u16 *)(dst + 16) = party[36];
}
/* Updates only display species, DVs, and ColorAdjustment in snapshot->sides[arg1] from the active battler. */
void BattleSnapshot_SetSideAppearance(void *arg0, u8 arg1) {
    struct WordCopy {
        s32 value;
    };
    u8 *dst;

    dst = (u8 *)arg0 + arg1 * 0x10;
    *(u16 *)(dst + 0xC) = ((BattleMonRuntime *)sBattleActiveMons[arg1])->displaySpecies;
    *(u16 *)(dst + 0x14) = ((unk_D_84195200 *)sBattleActivePartyMons[arg1])->unk_16;
    *(struct WordCopy *)(dst + 0x18) = *(struct WordCopy *)(sBattleActiveMons[arg1] + 0x50);
}

/* Writes party slot arg1's appearance, HP, and status into the current snapshot write slot. */
void BattleSnapshot_SetCurrentPartyMember(u8 arg0, u8 arg1) {
    BattleSnapshot_SetPartyMember((u8 *)&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex], arg0, arg1);
}

extern void BattleSnapshot_SetPartyMember(u8 *, u8, u8);
/* Writes party slot arg1's appearance, HP, and status into the previous snapshot write slot. */
void BattleSnapshot_SetPrevPartyMember(u8 arg0, u8 arg1) {
    s32 idx = sBattleSnapshotQueue.writeIndex - 1;
    if (idx < 0) {
        idx = 0x1D;
    }
    BattleSnapshot_SetPartyMember((u8 *)&sBattleSnapshotQueue.records[idx], arg0, arg1);
}

extern void BattleSnapshot_SetSideAppearance(void *, u8);
/* Updates sides[arg0] display species, DVs, and ColorAdjustment on the previous snapshot write slot. */
void BattleSnapshot_SetPrevSideAppearance(u8 arg0) {
    s32 idx = sBattleSnapshotQueue.writeIndex - 1;
    if (idx < 0) {
        idx = 0x1D;
    }
    BattleSnapshot_SetSideAppearance((u8 *)&sBattleSnapshotQueue.records[idx], arg0);
}
/* Empty 8-byte retail stub (`jr $ra; nop`) preserved per style guide. */
void func_841352DC_padding1(void) {}
/* Empty 8-byte retail stub (`jr $ra; nop`) preserved per style guide. */
void func_841352DC_padding2(void) {}

extern void func_84147228(u8, u8, u8, u8, s32);
/* Slides out HUD widgets 0..3 (nameplate, HP box, 3D portrait, Poké Balls) for one side with staggered delays. */
void BattleHud_SlideOutSidePanels(u8 arg0) {
    func_84147228(0, arg0, 0, 0xB, 3);
    func_84147228(1, arg0, 0, 0xB, 2);
    func_84147228(2, arg0, 0, 0xB, 1);
    func_84147228(3, arg0, 0, 0xB, 0);
    func_84147228(0, arg0, 0, 4, 4);
    func_84147228(1, arg0, 0, 4, 4);
    func_84147228(2, arg0, 0, 4, 4);
    func_84147228(3, arg0, 0, 4, 4);
}
extern u16 sActiveSnapshotDuration;
extern u8 sBattleMidTurnSwitchFlag, sIdleCameraStep, sIdleCameraUseEntryShot, sActiveSnapshotEnabled;
extern void _bzero(void *, s32);
/* Queues the next idle camera/pose snapshot during command selection when the active snapshot timer expires. */
void BattleSnapshot_QueueIdleCamera(void) {
    if (sActiveSnapshotDuration == 0 && sBattleMidTurnSwitchFlag == 0) {
        _bzero(&sBattleSnapshotQueue.active, sizeof(BattleSnapshot));
        if (sIdleCameraStep == 0 && (sBattleActivePartyMons[0][0x24] & 0x27))
            sIdleCameraStep++;
        if (sIdleCameraStep == 1 && (*(u8 *)((u8 *)sBattleActivePartyMon1 + 0x24) & 0x27))
            sIdleCameraStep++;
        switch (sIdleCameraStep) {
        case 0:
            BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.active, 0, 0x62);
            break;
        case 1:
            BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.active, 1, 0x62);
            break;
        case 2:
            BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.active, 0, 0x5C);
            break;
        case 3:
            BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.active, 0, 0x5D);
            break;
        case 4:
            BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.active, 0, 0x60);
            break;
        case 5:
            BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.active, 0, 0x61);
            break;
        case 6:
            BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.active, 1, 0x60);
            break;
        case 7:
            BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.active, 1, 0x61);
            break;
        case 8:
            BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.active, 0, 0x5E);
            break;
        case 9:
            BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.active, 0, 0x64);
            break;
        case 10:
            BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.active, 0, sIdleCameraUseEntryShot ? 0x63 : 0x5F);
            break;
        case 11:
            BattleSnapshot_BuildHeader(&sBattleSnapshotQueue.active, 1, sIdleCameraUseEntryShot ? 0x63 : 0x5F);
            break;
        }
        sIdleCameraStep++;
        if (sIdleCameraStep >= 0xC) {
            sIdleCameraUseEntryShot = 0;
            sIdleCameraStep = 2;
        }
        sActiveSnapshotEnabled = 1;
    }
    sIdleCameraActive = 1;
}

/* Returns 1 when both sides' active snapshot HP/switch change timers have reached 0. */
s32 BattleSnapshot_AreSideChangesDone(void) {
    if (sBattleSnapshotQueue.active.changes[0].timer != 0) {
        return 0;
    }
    if (sBattleSnapshotQueue.active.changes[1].timer != 0) {
        return 0;
    }
    return 1;
}
/* Returns 1 when any deferred post-text trainer dialogue has finished playing. */
s32 BattleSnapshot_IsDialogueWaitDone(void) {
    if (sWaitTrainerDialogueAfterText != 0) {
        if (sActiveDialogueDuration != 0)
            return 0;
        sWaitTrainerDialogueAfterText = 0;
    }
    return 1;
}

/* Returns 1 when the active snapshot is finished (or was an idle camera shot) and the next record can dequeue. */
s32 BattleSnapshot_IsReadyToDequeue(void) {
    if ((u8)sIdleCameraActive != 0) {
        return 1;
    }
    if (sBattleSnapshotQueue.active.duration != 0) {
        return 0;
    }
    if (sBattleSnapshotQueue.active.enabled != 0) {
        return 0;
    }
    if (BattleSnapshot_AreSideChangesDone() == 0) {
        return 0;
    }
    if (BattleSnapshot_IsDialogueWaitDone() == 0) {
        return 0;
    }
    return 1;
}
/* Resets the idle camera cycle to step 0 whenever a switch-in/send-out snapshot is dequeued. */
void BattleSnapshot_CheckSwitchInReset(u8 *arg0) {
    if (arg0[2] != 0) {
        switch (*(u16 *)(arg0 + 4)) {
        case 0x21:
        case 0x23:
        case 0x24:
        case 0x29:
        case 0x2A:
        case 0x2B:
        case 0x2D:
        case 0x2E:
        case 0x2F:
            sIdleCameraStep = 0;
            break;
        }
    }
}

extern void StageFade_StartFromTransparent(u8);
extern void func_84147228(u8, u8, u8, u8, s32);
/* Starts the battle exit fade-out over arg0 frames and enters battle phase 7. */
void Battle_StartExitFadeOut(u8 arg0) {
    StageFade_StartFromTransparent(arg0);
    func_84147228(0x1D, 0U, 0, 0xA, (s32)arg0);
    func_84147228(0x1D, 0U, 0, 4, 4);
    sBattlePhase = 7;
}

extern s32 sBattleHudRenderEnabled;

// sBattleSnapshotQueue starts with 0x280-byte records. BattleSnapshot_InitCurrentHeader and its siblings fill the record at
// byte 0x4D81's index; this copies the record at byte 0x4D80's index to sActiveSnapshot and advances
// that index, wrapping at 30. When the two indexes are equal there is nothing to copy.
/* Dequeues the next BattleSnapshot into the active slot, or wakes the battle thread ('MVED') / fades out when empty. */
void BattleSnapshot_DequeueNext(void) {
    if (sBattleSnapshotQueue.readIndex == sBattleSnapshotQueue.writeIndex) {
        if (sBattlePhase != 6) {
            BattleThread_SendSyncMessage((OSMesg)0x4D564544);
        } else {
            sBattleHudRenderEnabled = 0;
            Battle_StartExitFadeOut(20);
        }
    } else {
        *(BattleSnapshotCopy *)sActiveSnapshot = ((BattleSnapshotCopy *)sBattleSnapshotQueue.records)[sBattleSnapshotQueue.readIndex];
        BattleSnapshot_CheckSwitchInReset(sActiveSnapshot);
        sBattleSnapshotQueue.readIndex++;
        if (sBattleSnapshotQueue.readIndex >= 30) {
            sBattleSnapshotQueue.readIndex = 0;
        }
        sWaitTrainerDialogueAfterText = 0;
    }
}

s32 BattleSnapshot_IsReadyToDequeue();
extern void BattleSnapshot_DequeueNext();

/* Dequeues the next battle snapshot if ready and clears the idle-camera active flag. */
void BattleSnapshot_TryDequeueNext(void) {
    if (BattleSnapshot_IsReadyToDequeue() != 0) {
        BattleSnapshot_DequeueNext();
        sIdleCameraActive = 0;
    }
}
extern void BattleSnapshot_QueueIdleCamera();
/* Per-frame snapshot dispatcher: pumps idle camera in phase 1 or dequeues battle snapshots in phases 2 and 6. */
void BattleSnapshot_UpdatePump(void) {
    switch (sBattlePhase) { /* irregular */
    case 1:
        BattleSnapshot_QueueIdleCamera();
        return;
    case 2:
    case 6:
        BattleSnapshot_TryDequeueNext();
        return;
    }
}
extern s32 Text_CountLines(u8 *);
extern void *Text_FormatString(void *, s32, s32, s32);
/* Appends a formatted message from text bank 0x10 to a BattleSnapshot's 3-line battle text block. */
void BattleSnapshot_AppendText(u8 *snapshot, u16 text_id) {
    u8 *part;
    s32 lines;
    u8 *text;
    part = snapshot + 0x68;
    if (snapshot[0x1EA] + 1 < 4) {
        text = Text_GetString(0x10, text_id);

        if (part[0x183] + (lines = Text_CountLines(text)) < 4) {
            *(u16 *)(part + 0x184 + part[0x182] * 2) = text_id;
            Text_FormatString(((u8(*)[0x80])part)[part[0x182]], 0x80, 0x10, text_id);
            part[0x182]++;
            part[0x183] += lines;
            *(s16 *)(part + 0x18C) = 30 + 10 * part[0x183];
        }
    }
}

extern void BattleSnapshot_AppendText(u8 *, u16);
/* Appends a battle narration text ID (bank 0x10) to the current snapshot write slot. */
void BattleSnapshot_AppendCurrentText(u16 arg0) {
    BattleSnapshot_AppendText((u8 *)&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex], arg0);
}

/* Appends a battle narration text ID (bank 0x10) to the previous snapshot write slot. */
void BattleSnapshot_AppendPrevText(u16 arg0) {
    s32 index = sBattleSnapshotQueue.writeIndex - 1;
    if (index < 0) {
        index = 0x1D;
    }
    BattleSnapshot_AppendText((u8 *)&sBattleSnapshotQueue.records[index], arg0);
}

extern u8 *sBattleSnapshotBookmarks[];
extern void BattleSnapshot_AppendText(u8 *, u16);
/* Appends a battle narration text ID (bank 0x10) to a bookmarked snapshot slot (0..3). */
void BattleSnapshot_AppendBookmarkedText(u8 arg0, u16 arg1) {
    if (arg0 < 4) {
        u8 *ptr = sBattleSnapshotBookmarks[arg0];
        if (ptr != NULL) {
            BattleSnapshot_AppendText(ptr, arg1);
        }
    }
}
extern void *sBattleTeams[];
/* Populates a BattleSnapshot's trainer dialogue block (+0x1F6) and parses its <FACE,id,expr> portrait tag. */
void BattleSnapshot_SetTrainerDialogue(void *arg0, u8 arg1, s16 arg2, u16 arg3, u16 arg4) {
    s32 sp2C;
    s32 sp28;
    u8 *s0 = (u8 *)arg0 + 0x1F6;

    Text_FormatString(s0, 0x80, ((u8 *)sBattleTeams[arg1])[0x49B] + 0x4C, arg4);
    Text_GetFaceTagArgs(&sp2C, &sp28, s0);
    s0[0x80] = arg1;
    s0[0x81] = arg1;
    s0[0x82] = sp2C;
    s0[0x83] = sp28;
    *(s16 *)&s0[0x84] = arg2;
    *(u16 *)&s0[0x86] = arg3;
}

extern void BattleSnapshot_SetTrainerDialogue(void *, u8, s16, u16, u16);
/* Writes a direct trainer dialogue entry ID into the current snapshot write slot. */
void BattleSnapshot_SetCurrentDialogue(u8 arg0, s16 arg1, u16 arg2, u16 arg3) {
    BattleSnapshot_SetTrainerDialogue(&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex], arg0, arg1, arg2, arg3);
}
extern void BattleSnapshot_SetTrainerDialogue(void *, u8, s16, u16, u16);
/* Writes a direct trainer dialogue entry ID into the previous snapshot write slot. */
void BattleSnapshot_SetPrevDialogue(u8 arg0, s16 arg1, u16 arg2, u16 arg3) {
    s32 var_v0;

    var_v0 = sBattleSnapshotQueue.writeIndex - 1;
    if (var_v0 < 0) {
        var_v0 = 0x1D;
    }
    BattleSnapshot_SetTrainerDialogue(&sBattleSnapshotQueue.records[var_v0], arg0, arg1, arg2, (s32)arg3);
}

extern u32 Math_NextLcg(void);
/* Compares two 4-byte trainer dialogue rules: prefers specific sub-param, then higher mode, then random tie-break. */
s32 BattleDialogue_CompareEntries(u8 *arg0, u8 *arg1) {
    if ((arg0[2] == 0) && (arg1[2] != 0)) {
        return 1;
    }
    if ((arg0[2] != 0) && (arg1[2] == 0)) {
        return -1;
    }
    if (arg0[1] < arg1[1]) {
        return 1;
    }
    if (arg1[1] < arg0[1]) {
        return -1;
    }
    return 1 - ((Math_NextLcg() & 1) * 2);
}
/* Matches a dialogue rule's sub-parameter against a runtime event parameter (excluding weather from status wildcards). */
s32 BattleDialogue_MatchSubParam(u8 arg0, u8 arg1, u8 arg2) {
    u8 *p = &arg0;
    s32 result = 0;
    if (arg0 == 6) {
        if (arg1 == 0) {
            if (arg2 != 0xE && arg2 != 0xF && arg2 != 0x10)
                result = 1;
        } else if (arg1 == arg2)
            result = 1;
    } else if (arg1 == arg2)
        result = 1;
    return result;
}

/* Selects and consumes the highest-priority armed trainer dialogue entry for (side, eventCode, subParam). */
u8 *BattleDialogue_SelectEntry(u8 arg0, u8 arg1, u8 arg2) {
    s32 i = 0;
    u8 *best = 0;
    u8 *entry;

    if (((BattleTrainerDialogueState *)sBattleTrainerDialogue)[arg0].armedMask & (1 << arg1)) {
        for (; i < 13 && i < ((BattleTrainerDialogueState *)sBattleTrainerDialogue)[arg0].count; i++) {
            entry = ((BattleTrainerDialogueState *)sBattleTrainerDialogue)[arg0].entries[i];
            if (entry[0] == arg1 && entry[1] != 0 && BattleDialogue_MatchSubParam(arg1, entry[2], arg2)) {
                if (best == 0) {
                    best = entry;
                } else if (BattleDialogue_CompareEntries(best, entry) > 0) {
                    best = entry;
                }
            }
        }
        ((BattleTrainerDialogueState *)sBattleTrainerDialogue)[arg0].armedMask &= ~(1 << arg1);
    }
    return best;
}

extern u32 Math_NextLcg(void);
/* Evaluates and updates a dialogue entry's frequency mode (1=always, 2=once, 3=first-then-50%, 4=50%). */
s32 BattleDialogue_RollFrequency(u8 *arg0) {
    s32 result;

    result = 0;
    switch (arg0[1]) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 1;
        arg0[1] = 0;
        break;
    case 4:
        result = Math_NextLcg() & 1;
        break;
    case 3:
        result = 1;
        arg0[1] = 4;
        break;
    }
    return result;
}
extern void BattleSnapshot_SetTrainerDialogue(void *arg0, u8 arg1, s16 arg2, u16 arg3, u16 arg4);
extern void *sBattleTeams[];
/* Attempts to select, roll, and queue a conditional COM trainer quote into a BattleSnapshot. */
s32 BattleSnapshot_TryQueueDialogue(void *arg0, u8 arg1, s16 arg2, u16 arg3, s32 arg4, s32 arg5) {
    s32 result = 0;
    u8 *ptr;

    if (((u8 *)sBattleTeams[arg1])[0x49A] == 0) {
        return result;
    }
    ptr = BattleDialogue_SelectEntry(arg1, (u8)arg4, (u8)arg5);
    if (ptr != NULL) {
        if (BattleDialogue_RollFrequency(ptr) != 0) {
            BattleSnapshot_SetTrainerDialogue(arg0, arg1, arg2, arg3, ptr[3]);
            result = 1;
        }
    }
    return result;
}

extern s32 BattleSnapshot_TryQueueDialogue(void *, u8, s16, u16, s32, s32);
/* Attempts to queue a conditional COM trainer quote on the current snapshot write slot. */
s32 BattleSnapshot_TryQueueCurrentDialogue(u8 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4) {
    return BattleSnapshot_TryQueueDialogue(&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex], arg0, arg1, arg2, arg3, arg4);
}
extern s32 BattleSnapshot_TryQueueDialogue(void *, u8, s16, u16, s32, s32);
/* Attempts to queue a conditional COM trainer quote on the previous snapshot write slot. */
s32 BattleSnapshot_TryQueuePrevDialogue(u8 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4) {
    s32 var_v0;

    var_v0 = sBattleSnapshotQueue.writeIndex - 1;
    if (var_v0 < 0) {
        var_v0 = 0x1D;
    }
    return BattleSnapshot_TryQueueDialogue(&sBattleSnapshotQueue.records[var_v0], arg0, arg1, arg2, (s32)arg3, (s32)arg4);
}
extern s32 BattleSnapshot_TryQueueDialogue(void *, u8, s16, u16, s32, s32);
extern u8 *sBattleSnapshotBookmarks[];
/* Attempts to queue a conditional COM trainer quote on a bookmarked snapshot slot (0..3). */
s32 BattleSnapshot_TryQueueBookmarkedDialogue(u8 arg0, u8 arg1, s16 arg2, u16 arg3, u8 arg4, u8 arg5) {
    u8 *ptr;
    if (arg0 >= 4)
        return 0;
    ptr = sBattleSnapshotBookmarks[arg0];
    if (ptr == 0)
        return 0;
    //!bug Missing return statement; return value is undefined when the bookmark is valid.
    BattleSnapshot_TryQueueDialogue(ptr, arg1, arg2, arg3, arg4, arg5);
}
extern void *sBattleTeams[];
/* Arms event code arg1 in side arg0's trainer dialogue armedMask if that COM trainer has a matching rule. */
void BattleDialogue_ArmEvent(u8 arg0, u8 arg1) {
    u8 *ptr = (u8 *)sBattleTeams[arg0];
    u32 *base = sBattleTrainerDialogue + arg0 * 0x10;
    u32 mask = 1 << arg1;
    if (ptr[0x49A] != 0 && ptr[0x49A] != 0xFF && ptr[0x11] == 0 && (base[0] & mask) != 0) {
        base[1] |= mask;
    }
}

/* Returns non-zero if side arg0 has any registered trainer dialogue rule for event code arg1. */
s32 BattleDialogue_HasEventRule(u8 arg0, u8 arg1) {
    u8 *p = (u8 *)(u32)sBattleTrainerDialogue + (arg0 << 6);
    return (*(u32 *)p & (1 << arg1)) != 0;
}
/* Clears side arg0's armed trainer dialogue event bitmask at the start of each turn. */
void BattleDialogue_ClearArmedEvents(u8 arg0) { *(u32 *)(sSide0DialogueArmedMask + ((u32)arg0 << 6)) = 0; }

/* Appends a 4-byte dialogue trigger rule to side arg0 and sets its bit in availableMask. */
void BattleDialogue_AddEntry(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4) {
    u8 *p = (u8 *)sBattleTrainerDialogue + (arg0 << 6);
    u8 *entry = p;
    entry += p[8] << 2;
    *(u32 *)p |= 1 << arg1;
    entry[9] = arg1;
    entry[10] = arg2;
    entry[11] = arg3;
    entry += 9;
    entry[3] = ((u8 *)&arg4)[3];
    p[8] = p[8] + 1;
}

extern void BattleDialogue_AddEntry(u8, u8, u8, u8, s32);
/* Registers the 7 standard COM trainer battle-event dialogue entries (codes 1..7 -> text IDs 0xC..0x12). */
void BattleDialogue_RegisterDefaultEntries(u8 arg0) {
    BattleDialogue_AddEntry(arg0, 1, 1, 0, 0xC);
    BattleDialogue_AddEntry(arg0, 2, 1, 0, 0xD);
    BattleDialogue_AddEntry(arg0, 3, 3, 0, 0xE);
    BattleDialogue_AddEntry(arg0, 4, 3, 0, 0xF);
    BattleDialogue_AddEntry(arg0, 5, 4, 0, 0x10);
    BattleDialogue_AddEntry(arg0, 6, 4, 0, 0x11);
    BattleDialogue_AddEntry(arg0, 7, 3, 0, 0x12);
}

extern void Text_GetBattleTriggerTagArgs(u8 *, u8 *, u8 *, u8 *);
/* Scans trainer speech archive entries 21..24 for optional <WAZA>/<KOKA>/status tags and registers them. */
void BattleText_CollectEntriesForSide(u8 side) {
    s32 text_id;
    u8 code;
    u8 parameter0;
    u8 parameter1;
    u8 *entry;

    for (text_id = 21; text_id != 25; text_id++) {
        parameter1 = 0;
        parameter0 = 0;
        code = 0;
        Text_GetBattleTriggerTagArgs(&code, &parameter0, &parameter1, Text_GetString(((u8 *)sBattleTeams[side])[1179] + 76, text_id));
        if (code > 0) {
            ((BattleTrainerDialogueState *)sBattleTrainerDialogue)[side].availableMask |= 1 << code;
            entry = ((BattleTrainerDialogueState *)sBattleTrainerDialogue)[side].entries[((BattleTrainerDialogueState *)sBattleTrainerDialogue)[side].count];
            entry[0] = code;
            entry[1] = parameter0;
            entry[2] = parameter1;
            entry[3] = text_id;
            ((BattleTrainerDialogueState *)sBattleTrainerDialogue)[side].count++;
        }
    }
}
extern void BattleText_CollectEntriesForSide(u8);
extern void *sBattleTeams[];
/* Initializes conditional trainer dialogue rule tables for both battle sides if COM-controlled. */
void BattleDialogue_InitAllSides(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (((u8 *)sBattleTeams[i])[0x49A] != 0) {
            ((BattleTrainerDialogueState *)sBattleTrainerDialogue)[i].availableMask = 0;
            BattleDialogue_RegisterDefaultEntries((u8)i);
            BattleText_CollectEntriesForSide((u8)i);
        }
    }
}

/* Sets subject side, controller-colored textbox palette slot, and start delay on a BattleSnapshot's text block. */
void BattleSnapshot_SetTextMetadata(u8 *arg0, u8 arg1, s16 arg2) {
    u8 *base;
    base = arg0 + 0x68;
    arg0[0x1E8] = arg1;
    if (*(u8 *)((u8 *)sBattleTeams[arg1] + 0xA) < *(u8 *)((u8 *)sBattleTeams[arg1] + 3)) {
        base[0x181] = sSide0ControllerPort0[arg1 * 0x18];
    } else {
        base[0x181] = sSide0ControllerPort1[arg1 * 0x18];
    }
    *(s16 *)(base + 0x18A) = arg2;
}


extern void BattleSnapshot_SetTextMetadata(u8 *, u8, s16);
/* Sets battle text box side, color slot, and start delay on the current snapshot write slot. */
void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1) {
    BattleSnapshot_SetTextMetadata((u8 *)&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex], arg0, arg1);
}

/* Sets battle text box side, color slot, and start delay on the previous snapshot write slot. */
void BattleSnapshot_SetPrevTextMeta(u8 arg0, s16 arg1) {
    s32 var_v0;

    var_v0 = sBattleSnapshotQueue.writeIndex - 1;
    if (var_v0 < 0) {
        var_v0 = 29;
    }
    BattleSnapshot_SetTextMetadata((u8 *)&sBattleSnapshotQueue.records[var_v0], arg0, arg1);
}
extern void BattleSnapshot_SetTextMetadata(u8 *, u8, s16);
extern u8 *sBattleSnapshotBookmarks[];
/* Sets battle text box side, color slot, and start delay on a bookmarked snapshot slot (0..3). */
void BattleSnapshot_SetBookmarkedTextMeta(u8 arg0, u8 arg1, s16 arg2) {
    if (arg0 < 4) {
        u8 *ptr = sBattleSnapshotBookmarks[arg0];
        if (ptr != NULL) {
            BattleSnapshot_SetTextMetadata(ptr, arg1, arg2);
        }
    }
}
extern f32 func_8000B770(f32);
/* Stages an HP drain/heal, HUD shake, switch-in swap, recall hide, or attacker highlight change on a snapshot. */
void BattleSnapshot_SetSideChange(void *arg0, u8 arg1, s16 arg2, s16 arg3, u8 arg4) {
    struct BattleSnapshotChangeArg *change;
    ((struct BattleSnapshotChangeView *)arg0)->changes[arg1].kindValue = arg2;
    ((struct BattleSnapshotChangeView *)arg0)->changes[arg1].kind = (u8)arg4;
    change = &((struct BattleSnapshotChangeView *)arg0)->changes[arg1];
    switch (arg4) {
    case 0:
        ((struct BattleSnapshotChangeView *)arg0)->changes[arg1].timer = 0;
        break;

    case 1:

    case 2:
        change->delta = (f32)arg3;
        change->timer = (u16)((90.0f * func_8000B770((f32)arg3)) / (f32)(*(u16 *)(sBattleActivePartyMons[arg1] + 40)));
        if (arg3 && (change->timer == 0)) {
            change->timer++;
        }
        break;

    case 3:
        change->delta = (f32)arg3;
        change->timer = (u16)((20.0f * func_8000B770((f32)arg3)) / (f32)(*(u16 *)(sBattleActivePartyMons[arg1] + 40)));
        if (arg3 && (change->timer == 0)) {
            change->timer++;
        }
        break;

    case 4:
        change->delta = (f32)arg3;
        change->value = *(u16 *)(sBattleActivePartyMons[arg1] + 38);
        change->maximum = *(u16 *)(sBattleActivePartyMons[arg1] + 40);
        change->status = *(u8 *)(sBattleActivePartyMons[arg1] + 36);
        change->name = sBattleActivePartyMons[arg1] + 52;
        change->dvs = *(u16 *)(sBattleActivePartyMons[arg1] + 22);
        change->species = *(u8 *)sBattleActivePartyMons[arg1];
        change->level = *(u8 *)(sBattleActivePartyMons[arg1] + 29);
        change->timer = 1;
        break;

    case 5:

    case 6:
        ((struct BattleSnapshotChangeView *)arg0)->changes[arg1].timer = 1;
        break;
    }
}

extern void BattleSnapshot_SetSideChange(void *, u8, s16, s16, u8);
/* Stages a side HP/HUD change event on the current snapshot write slot. */
void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3) {
    BattleSnapshot_SetSideChange(&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex], arg0, arg1, arg2, arg3);
}
extern void BattleSnapshot_SetSideChange(void *, u8, s16, s16, u8);
/* Stages a side HP/HUD change event on the previous snapshot write slot. */
void BattleSnapshot_SetPrevSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3) {
    s32 var_v0;

    var_v0 = sBattleSnapshotQueue.writeIndex - 1;
    if (var_v0 < 0) {
        var_v0 = 0x1D;
    }
    BattleSnapshot_SetSideChange(&sBattleSnapshotQueue.records[var_v0], arg0, arg1, arg2, (s32)arg3);
}

/* Stages a delayed HUD status-ailment update on a BattleSnapshot (statuses[arg1] at +0x5C/+0x62). */
void BattleSnapshot_SetSideStatus(void *arg0, u8 arg1, s16 arg2, u16 arg3) {
    u8 *ptr = (u8 *)arg0 + arg1 * 6;
    *(s16 *)(ptr + 0x5C) = arg2;
    *(u16 *)(ptr + 0x60) = arg3;
    *(u16 *)(ptr + 0x5E) = 1;
}

extern void BattleSnapshot_SetSideStatus(void *, u8, s16, u16);
/* Stages a delayed HUD status-ailment update on the current snapshot write slot. */
void BattleSnapshot_SetCurrentSideStatus(u8 arg0, s16 arg1, u16 arg2) {
    BattleSnapshot_SetSideStatus((u8 *)&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex], arg0, arg1, arg2);
}

extern void BattleSnapshot_SetSideStatus(void *, u8, s16, u16);
/* Stages a delayed HUD status-ailment update on the previous snapshot write slot. */
void BattleSnapshot_SetPrevSideStatus(u8 arg0, u16 arg1, u16 arg2) {
    s32 idx = sBattleSnapshotQueue.writeIndex - 1;
    if (idx < 0) {
        idx = 0x1D;
    }
    BattleSnapshot_SetSideStatus((u8 *)&sBattleSnapshotQueue.records[idx], arg0, arg1, arg2);
}
extern void BattleSnapshot_SetSideStatus(void *, u8, s16, u16);
extern u8 *sBattleSnapshotBookmarks[];
/* Stages a delayed HUD status-ailment update on a bookmarked snapshot slot (0..3). */
void BattleSnapshot_SetBookmarkedSideStatus(u8 arg0, u8 arg1, s32 arg2, u16 arg3) {
    u8 *ptr;

    if (arg0 >= 4) {
        return;
    }
    ptr = sBattleSnapshotBookmarks[arg0];
    if (ptr != NULL) {
        BattleSnapshot_SetSideStatus(ptr, arg1, arg2, arg3);
    }
}

/* Commits the current snapshot write slot, advances writeIndex mod 30, and zeroes the next slot. */
void BattleRecord_AdvanceWriteSlot(void) {
    sBattleSnapshotQueue.writeIndex += 1;
    if (sBattleSnapshotQueue.writeIndex >= 30) {
        sBattleSnapshotQueue.writeIndex = 0;
    }
    _bzero(&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex], sizeof(BattleSnapshot));
}
/* Returns a pointer to the current read slot in the 30-slot snapshot ring buffer. */
u8 *BattleSnapshot_GetReadSlot(void) { return (u8 *)&sBattleSnapshotQueue.records[sBattleSnapshotQueue.readIndex]; }

/* Returns a pointer to the current write slot in the 30-slot snapshot ring buffer. */
u8 *BattleSnapshot_GetWriteSlot(void) { return (u8 *)&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex]; }

/* Saves a pointer to the current snapshot write slot into bookmark slot arg0 (0..3). */
void BattleSnapshot_BookmarkWriteSlot(u8 arg0) {
    extern u8 *sBattleSnapshotBookmarks[];
    if (arg0 < 4) {
        sBattleSnapshotBookmarks[arg0] = (u8 *)&sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex];
    }
}
extern u8 *sBattleSnapshotBookmark1, *sBattleSnapshotBookmark2, *sBattleSnapshotBookmark3;
extern u8 *sBattleSnapshotBookmarks[];
// Snapshot destinations selected by BattleSnapshot_BookmarkWriteSlot and read by the per-side writers.
static u8 *sBattleSnapshotBookmarksStorage[4] = {0};

/* Clears all four saved snapshot bookmark pointers (0..3) to NULL. */
void BattleSnapshot_ClearBookmarks(void) {
    s32 index;

    index = 0;
    do {
        sBattleSnapshotBookmarksStorage[index] = 0;
        index++;
    } while (index < 4);
}
extern BattleSideSelectionState sSideSelectionStates[2];

extern void func_84147228(u8, u8, u8, u8, s32);
extern void *sBattleTeams[];
/* Per-frame animator for active snapshot HP interpolation, status updates, switch-in HUD swaps, and HP box shake/flash. */
void BattleSnapshot_AdvanceSideChanges(void) {

    struct BattleSnapshotState *snapshot = (struct BattleSnapshotState *)sActiveSnapshot;
    BattleSideSelectionState *effects;
    u8 i;
    u16 duration = sActiveSnapshotDuration;
    u8 *party;
    f32 step;
    s32 divisor;
    u16 remaining;
    for (i = 0; i < 2; i++) {
        if ((snapshot->flags & 4) && snapshot->statuses[i].start == -1)
            snapshot->statuses[i].start = 0;
        if (BattleSnapshot_StepDelayTimer(duration, &snapshot->statuses[i].start, &snapshot->statuses[i].timer))
            ((BattleSnapshotDisplayState *)sSideDisplayStates)[i].status = snapshot->statuses[i].value;
        if ((snapshot->flags & 1) && snapshot->changes[i].start == -1)
            snapshot->changes[i].start = 0;
        switch (snapshot->changes[i].kind) {
        case 1:
        case 2:
        case 3:
            if (BattleSnapshot_StepDelayTimer(duration, &snapshot->changes[i].start, &snapshot->changes[i].timer)) {
                if (snapshot->changes[i].kind == 2) {
                    func_84147228(1, i, 0, 16, snapshot->changes[i].timer);
                    snapshot->changes[i].kind = 1;
                }
                remaining = snapshot->changes[i].timer;
                divisor = remaining ? remaining : 1;
                step = snapshot->changes[i].delta / divisor;
                snapshot->changes[i].delta -= step;
                ((BattleSnapshotDisplayState *)sSideDisplayStates)[i].displayedHp += step;
                if (snapshot->changes[i].delta == 0.0)
                    ((BattleSnapshotDisplayState *)sSideDisplayStates)[i].displayedHp =
                        (f32)Battle_RoundFloatHalfUp(((BattleSnapshotDisplayState *)sSideDisplayStates)[i].displayedHp);
            }
            break;
        case 4:
            if (BattleSnapshot_StepDelayTimer(duration, &snapshot->changes[i].start, &snapshot->changes[i].timer)) {
                party = (u8 *)sBattleTeams[i];
                sBattleActivePartyMons[i] = (u8 *)&((struct BattleSnapshotParty *)party)->members[(u16)snapshot->changes[i].delta];
                ((BattleSnapshotDisplayState *)sSideDisplayStates)[i].name = snapshot->changes[i].name;
                ((BattleSnapshotDisplayState *)sSideDisplayStates)[i].displayedHp = (f32)snapshot->changes[i].value;
                ((BattleSnapshotDisplayState *)sSideDisplayStates)[i].maxHp = snapshot->changes[i].maximum;
                ((BattleSnapshotDisplayState *)sSideDisplayStates)[i].status = snapshot->changes[i].status;
                ((BattleSnapshotDisplayState *)sSideDisplayStates)[i].dvs = snapshot->changes[i].dvs;
                ((BattleSnapshotDisplayState *)sSideDisplayStates)[i].species = snapshot->changes[i].species;
                ((BattleSnapshotDisplayState *)sSideDisplayStates)[i].level = snapshot->changes[i].level;
                if (party[2] == 2) {
                    if ((u16)snapshot->changes[i].delta < party[3])
                        sSideSelectionStates[i].activeTrainer = 0;
                    else
                        sSideSelectionStates[i].activeTrainer = 1;
                }
                effects = &sSideSelectionStates[i];
                func_84147228(1, i, 0, 5, 16);
                func_84147228(2, i, 0, 5, 16);
                func_84147228(1, i, 0, 8, effects->activeTrainer);
                func_84147228(1, i, 0, 3, 0);
                func_84147228(1, i, 0, 2, 0);
                func_84147228(1, i, 0, 15, 0);
                func_84147228(1, i, 0, 10, 0);
                func_84147228(0, i, 0, 8, effects->activeTrainer);
                func_84147228(0, i, 0, 3, 0);
                func_84147228(2, i, 0, 8, effects->activeTrainer);
                func_84147228(2, i, 0, 3, 0);
                func_84147228(10, i, 0, 8, effects->activeTrainer);
                func_84147228(10, i, 0, 3, 0);
                func_84147228(14, i, 0, 8, effects->activeTrainer);
                func_84147228(14, i, 0, 3, 0);
                func_84147228(15, i, 0, 8, effects->activeTrainer);
                func_84147228(15, i, 0, 3, 0);
                func_84147228(28, i, 0, 8, effects->activeTrainer);
                func_84147228(28, i, 0, 3, 0);
            }
            break;
        case 5:
            if (BattleSnapshot_StepDelayTimer(duration, &snapshot->changes[i].start, &snapshot->changes[i].timer))
                func_84147228(1, i, 0, 11, 0);
            break;
        case 6:
            if (BattleSnapshot_StepDelayTimer(duration, &snapshot->changes[i].start, &snapshot->changes[i].timer))
                func_84147228(1, i, 0, 17, 0);
            break;
        }
    }
}
extern void Announcer_CommentOnSendOut(u8, u32);
extern void func_8002B490(u8);
extern void Announcer_CommentOnFaint(u8);
extern void Announcer_QueueTurnEvent(u16);

/* Routes a bank 0x10 battle text ID to the announcer commentary subsystem (switch-in, recall, KO, or event queue). */
void BattleAnnouncer_DispatchTextId(u8 arg0, u16 arg1) {
    switch (arg1) {
    case 0:
        break;
    case 16:
    case 18:
    case 22:
    case 39:
    case 69:
        Announcer_CommentOnSendOut(arg0, sBattleActiveMons[arg0][0]);
        break;
    case 17:
    case 19:
    case 20:
    case 21:
        func_8002B490(arg0);
        break;
    case 111:
        Announcer_CommentOnFaint(arg0);
        break;
    default:
        Announcer_QueueTurnEvent(arg1);
        break;
    }
}
extern void BattleAnnouncer_DispatchTextId(u8, u16);
extern void Announcer_CommentOnTurnResult(u8);
/* Dispatches all queued text IDs in a snapshot text block to the announcer and flushes commentary. */
void BattleAnnouncer_FlushTextBlock(void *arg0) {
    s32 i;

    for (i = 0; i < *(u8 *)((u8 *)arg0 + 0x182); i++) {
        BattleAnnouncer_DispatchTextId(*(u8 *)((u8 *)arg0 + 0x180), *(u16 *)((u8 *)arg0 + 0x184 + i * 2));
    }
    Announcer_CommentOnTurnResult(*(u8 *)((u8 *)arg0 + 0x180));
}
/* Opens the trainer dialogue text box (widget 17) and trainer portrait box (widget 18) for the speaking side. */
void BattleHud_ShowTrainerDialogue(void *arg0) {
    func_84147228(0x11, 0U, 0, 6, (s32)(*(u8 *)((u8 *)(arg0) + (0x80))));
    func_84147228(0x11, 0U, 0, 8, (s32)(*(u8 *)((u8 *)(arg0) + (0x81))));
    func_84147228(0x11, 0U, 0, 3, 0);
    func_84147228(0x11, 0U, 0, 0xA, 0);
    func_84147228(0x12, 0U, 0, 6, (s32)(*(u8 *)((u8 *)(arg0) + (0x80))));
    func_84147228(0x12, 0U, 0, 3, 0);
    func_84147228(0x12, 0U, 0, 1, 0);
    func_84147228(0x12, 0U, 0, 0xF, 0);
    func_84147228(0x12, 0U, 0, 0xA, 0);
}

extern s32 func_841484CC(u8, u8, u8, u8);
/* Hides the trainer dialogue box (widget 17) and portrait (widget 18) if currently visible. */
void BattleHud_HideTrainerDialogue(void) {
    if (func_841484CC(0x11, 0, 0, 1) == 0) {
        func_84147228(0x11, 0U, 0, 4, 3);
        func_84147228(0x12, 0U, 0, 4, 3);
    }
}
/* Opens the main battle narration text box (widget 16) tinted to the acting trainer's color slot. */
void BattleHud_ShowBattleText(void *arg0) {
    func_84147228(0x10, 0U, 0, 8, (s32)(*(u8 *)((u8 *)(arg0) + (0x181))));
    func_84147228(0x10, 0U, 0, 3, 0);
    func_84147228(0x10, 0U, 0, 0xA, 0);
}

extern void func_84147228(u8, u8, u8, u8, s32);
/* Hides the main battle narration text box (widget 16) if currently visible, returning 1 if it just closed. */
s32 BattleHud_HideBattleText(void) {
    s32 result = 0;
    if (func_841484CC(0x10, 0, 0, 1) == 0) {
        func_84147228(0x10, 0U, 0, 4, 3);
        result = 1;
    }
    return result;
}

/* Per-frame state machine driving the battle text box (widget 16), trainer dialogue (17/18), and announcer triggers. */
void BattleSnapshot_UpdateDisplay(void) {
    if (sActiveSnapshotFlags & 1) {
        if (sActiveTextStartDelay == -1)
            *(s16 *)(sActiveSnapshot + 498) = 0;
        if (sActiveDialogueStartDelay == -1)
            *(s16 *)(sActiveSnapshot + 634) = 0;
    }
    if (sActiveDialogueDuration != 0 && sActiveTextLineCount < 2 && sActiveDialogueStartDelay != -2) {
        if (BattleSnapshot_StepDelayTimer(sActiveSnapshotDuration, (s16 *)(sActiveSnapshot + 634), (u16 *)(sActiveSnapshot + 636))) {
            if (func_841484CC(17, 0, 0, 1)) {
                BattleHud_ShowTrainerDialogue(sActiveTextDurationAndDialogue + 2);
                BattleAnnouncer_FlushTextBlock(sActiveSnapshotTextBlock);
                *(u16 *)sActiveTextDurationAndDialogue = 0;
            }
        } else {
            BattleHud_HideTrainerDialogue();
        }
        BattleHud_HideBattleText();
        return;
    }
    if (*(u16 *)sActiveTextDurationAndDialogue) {
        if (BattleSnapshot_StepDelayTimer(sActiveSnapshotDuration, (s16 *)(sActiveSnapshotTextBlock + 394), (u16 *)(sActiveSnapshot + 500))) {
            if (func_841484CC(16, 0, 0, 1)) {
                BattleHud_ShowBattleText(sActiveSnapshotTextBlock);
                BattleAnnouncer_FlushTextBlock(sActiveSnapshotTextBlock);
                if (sActiveDialogueStartDelay >= -1)
                    sActiveDialogueDuration = 0;
                else
                    sWaitTrainerDialogueAfterText = 1;
            }
        } else {
            BattleHud_HideBattleText();
        }
        BattleHud_HideTrainerDialogue();
        return;
    }
    if (BattleHud_HideBattleText() && sActiveDialogueStartDelay == -2) {
        *(s16 *)(sActiveSnapshot + 634) = 0;
        sActiveTextLineCount = 0;
    }
    BattleHud_HideTrainerDialogue();
}
/* Instantaneously commits one BattleSnapshot's HP deltas, switch-in display fields, status updates, and announcer cues. */
void BattleSnapshot_ApplySideChanges(u8 *arg0) {
    struct Change {
        u16 unk00, value, maximum, status, dvs, active;
        f32 delta;
        void *name;
        u8 unk14, unk15, kind, unk17;
    };
    struct State {
        void *name;
        f32 value;
        u16 maximum, status, dvs;
        u8 unk0E, species;
        u8 unk10[8];
    };
    u8 i;
    struct Change *change;
    struct State *state;
    u8 *status;
    u8 *events = arg0 + 104;

    for (i = 0; i < 2; i++) {
        change = (struct Change *)(arg0 + 44 + (u32)i * 24);
        if (change->active != 0) {
            state = (struct State *)(sSideDisplayStates + (u32)i * 24);
            switch (change->kind) {
            case 1:
            case 2:
            case 3:
                state->value += change->delta;
                change->delta = 0.0f;
                if (change->delta == 0.0) {
                    state->value = (f32)Battle_RoundFloatHalfUp(state->value);
                }
                break;
            case 4:
                sBattleActivePartyMons[i] = (u8 *)sBattleTeams[i] + (u16)change->delta * 88 + 24;
                state->name = change->name;
                state->value = change->value;
                state->dvs = change->dvs;
                state->species = change->unk14;
                state->maximum = change->maximum;
                state->status = change->status;
                break;
            }
            change->active = 0;
        }
        status = arg0 + 92;
        status += (u32)i * 6;
        if (*(u16 *)(status + 2) != 0) {
            ((struct State *)(sSideDisplayStates + (u32)i * 24))->status = *(u16 *)(status + 4);
        }
    }
    if (*(u16 *)(events + 396) > 0) {
        BattleAnnouncer_FlushTextBlock(events);
    }
    *(u16 *)(arg0 + 6) = 0;
}

/* Drains the entire snapshot ring buffer instantaneously via BattleSnapshot_ApplySideChanges. */
void BattleSnapshot_FlushAllImmediate(void) {
    u8 *destination = sActiveSnapshot;
    while (sBattleSnapshotQueue.readIndex != sBattleSnapshotQueue.writeIndex) {
        BattleSnapshot_ApplySideChanges(destination);
        sBattleSnapshotQueue.readIndex++;
        if (sBattleSnapshotQueue.readIndex >= 0x1E) {
            sBattleSnapshotQueue.readIndex = 0;
        }
        *(BattleSnapshotCopy *)destination = *(BattleSnapshotCopy *)&sBattleSnapshotQueue.records[sBattleSnapshotQueue.readIndex];
    }
    BattleSnapshot_ApplySideChanges(destination);
}
extern void BattleSnapshot_SetCurrentHitTier(s32);
extern u8 sActiveSnapshotFlags;
extern u8 D_8418548C[];
/* Clears one-frame animation pulse bits (0x01, 0x02, 0x04) from sActiveSnapshotFlags at end of frame. */
void BattleSnapshot_ClearFrameFlags(void) {
    u8 *addr = &sActiveSnapshotFlags;
    u8 flags;

    flags = *addr;
    if (flags & 1) {
        flags = *addr;
        flags &= 0xFFFE;
        *addr = flags;
    }
    flags = *addr;
    if (flags & 2) {
        flags &= 0xFFFD;
    }
    *addr = flags;
    if (flags & 4) {
        flags &= 0xFFFB;
        *addr = flags;
    }
}

extern void func_84147228(u8, u8, u8, u8, s32);
/* Repositions and slides in side arg0's battle-mode HP box (widget 1) when leaving command selection. */
void BattleHud_RestoreBattleHpBox(u8 arg0) {
    if (*(f32 *)(sSide0DisplayedHp + arg0 * 24) > 0.0f) {
        func_84147228(1, arg0, 0, 2, 0);
        func_84147228(1, arg0, 0, 0xF, 0);
        if (sBattleMidTurnSwitchFlag == 0 || sSide0RootMenuKind[arg0 * 24] != 5) {
            func_84147228(1, arg0, 0, 0xA, 0);
        }
    }
}
void Audio_PlayBattleSfx(s32, s32, s32);
extern BattleSideSelectionState sSideSelectionStates[2];
#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

/* Flushes queued snapshots to the render thread (opening the screen wipe if leaving selection) and blocks until drained. */
void BattleSnapshot_FlushAndWait(void) {
    if (sBattleSnapshotQueue.writeIndex != sBattleSnapshotQueue.readIndex) {
        if (sBattlePhase == 3) {
            BattleHud_RestoreBattleHpBox(0U);
            BattleHud_RestoreBattleHpBox(1U);
            if ((sSideSelectionStates[0].rootMenuKind == 5) || (sSideSelectionStates[1].rootMenuKind == 5)) {
                func_84147228(0x17, 0U, 0, 7, 1);
                func_84147228(0x17, 0U, 0, 0xB, 4);
            } else {
                func_84147228(0x17, 0U, 0, 7, 0);
                func_84147228(0x17, 0U, 0, 0xB, 2);
            }
            func_84147228(0x17, 0U, 0, 4, 4);
            Audio_PlayBattleSfx(0x27, 0, 0);
        }
        sBattlePhase = 2;
        BattleThread_WaitSyncMessage();
    }
}

extern void func_84147228(u8, u8, u8, u8, s32);
extern BattleSideSelectionState sSideSelectionStates[2];
/* Slides in all command-selection HUD panels and action buttons (widgets 0..8) for side arg0. */
void BattleHud_ShowSelectionMenu(u8 arg0) {
    func_84147228(0, arg0, 0, 1, 0);
    func_84147228(1, arg0, 0, 1, 0);
    func_84147228(2, arg0, 0, 1, 0);
    func_84147228(3, arg0, 0, 1, 0);
    func_84147228(4, arg0, 0, 1, 0);
    func_84147228(5, arg0, 0, 1, 0);
    func_84147228(6, arg0, 0, 1, 0);
    func_84147228(7, arg0, 0, 1, 0);
    func_84147228(8, arg0, 0, 1, ((u8 *)sSideSelectionStates)[(arg0 * 24) + 0xE] != 1);
    func_84147228(0, arg0, 0, 0xF, 0);
    func_84147228(1, arg0, 0, 0xF, 0);
    func_84147228(2, arg0, 0, 0xF, 0);
    func_84147228(3, arg0, 0, 0xF, 0);
    func_84147228(4, arg0, 0, 0xF, 0);
    func_84147228(5, arg0, 0, 0xF, 0);
    func_84147228(6, arg0, 0, 0xF, 0);
    func_84147228(7, arg0, 0, 0xF, 0);
    func_84147228(8, arg0, 0, 0xF, 0);
    func_84147228(0, arg0, 0, 0xA, 0);
    func_84147228(1, arg0, 0, 0xA, 1);
    func_84147228(2, arg0, 0, 0xA, 2);
    func_84147228(3, arg0, 0, 0xA, 3);
    func_84147228(0, arg0, 0, 4, 4);
    func_84147228(1, arg0, 0, 4, 4);
    func_84147228(2, arg0, 0, 4, 4);
    func_84147228(3, arg0, 0, 4, 4);
    switch (((u8 *)sSideSelectionStates)[(arg0 * 24) + 0xE]) {
    case 1:
        func_84147228(4, arg0, 0, 0xA, 0);
        func_84147228(5, arg0, 0, 0xA, 0);
        func_84147228(6, arg0, 0, 0xA, 0);
        func_84147228(4, arg0, 0, 4, 4);
        func_84147228(5, arg0, 0, 4, 4);
        func_84147228(6, arg0, 0, 4, 4);
        break;
    case 2:
    case 5:
        func_84147228(7, arg0, 0, 0xB, 0);
        func_84147228(8, arg0, 0, 0xA, 0);
        func_84147228(8, arg0, 0, 4, 4);
        break;
    }
    if (*(f32 *)(sSide0DisplayedHp + (arg0 * 24)) > 0.0f) {
        func_84147228(1, arg0, 0, 5, 0x10);
        func_84147228(2, arg0, 0, 5, 0x10);
    } else {
        func_84147228(1, arg0, 0, 4, 0x10);
        func_84147228(2, arg0, 0, 4, 0x10);
    }
}

/* Slides out side arg0's battle-phase HP box (widget 1) before entering command selection. */
void BattleHud_SlideOutBattleHpBox(u8 arg0) {
    func_84147228(1, arg0, 0, 0xB, 0);
    func_84147228(1, arg0, 0, 4, 4);
}
extern s32 sBattleSceneRenderEnabled;
extern void Announcer_SetBattleTimerProgress(u16, u16);
extern void Announcer_UpdateBattleState(s32);
extern void Audio_PlayBattleSfx(s32, s32, s32);
extern void func_84147228(u8, u8, u8, u8, s32);
extern BattleSideSelectionState sSideSelectionStates[2];
/* Transitions to command selection (phase 4), starts wipe/audio, and blocks the battle thread until choices are confirmed. */
void BattleThread_RequestTurnChoices(u8 arg0, u8 arg1, u8 arg2) {
    s32 i;
    sSideSelectionStates[0].menuPhase = arg0;
    sSideSelectionStates[0].rootMenuKind = arg0;
    sSideSelectionStates[1].menuPhase = arg1;
    sSideSelectionStates[1].rootMenuKind = arg1;
    sBattleMidTurnSwitchFlag = arg2;
    sBattlePhase = 4;
    Announcer_SetBattleTimerProgress((u16)sBattleTimerState[0].elapsedSeconds, (u16)sBattleTimerState[0].totalTimeLimitSeconds);
    if (sBattleSceneRenderEnabled != 0)
        Announcer_UpdateBattleState(1);
    i = 0;
    do {
        BattleHud_SlideOutBattleHpBox((u8)i);
        i++;
    } while (i != 2);
    if ((sBattleDemoMode[0] == 0 || sBattleCompletedTurns != 0) && arg2 == 0) {
        if (sSideSelectionStates[0].rootMenuKind == 5 || sSideSelectionStates[1].rootMenuKind == 5)
            func_84147228(0x17, 0, 0, 7, 2);
        else
            func_84147228(0x17, 0, 0, 7, 0);
        func_84147228(0x17, 0, 0, 10, 0);
        func_84147228(0x17, 0, 0, 4, 4);
        Audio_PlayBattleSfx(0x26, 0, 0);
    }
    BattleThread_WaitSyncMessage();
}
/* Copies a party Pokémon's name pointer, HP, max HP, status, DVs, species, and level into sSideDisplayStates[arg0]. */
void BattleHud_InitSideDisplayState(u8 arg0, u8 *arg1) {
    struct Record {
        void *ptr;
        f32 value;
        u16 field8;
        u16 fieldA;
        u16 fieldC;
        u8 fieldE;
        u8 fieldF;
        u8 pad[8];
    };
    struct Record *record = (struct Record *)sSideDisplayStates + arg0;
    record->ptr = arg1 + 0x34;
    record->value = *(u16 *)(arg1 + 0x26);
    record->field8 = *(u16 *)(arg1 + 0x28);
    record->fieldA = arg1[0x24];
    record->fieldC = *(u16 *)(arg1 + 0x16);
    record->fieldF = arg1[0];
    record->fieldE = arg1[0x1D];
}

/* Packs side arg0's chosen action (0..15) into the current turn's nibble in the battle replay buffer. */
void BattleReplay_RecordChoice(u8 arg0, u8 arg1) {
    if (sBattleTurnNumber < 0x67) {
        u8 field = ((u8 *)sBattleContext->replayBuffer + sBattleTurnNumber)[4];
        u8 high = arg1 << 4;
        ((u8 *)sBattleContext->replayBuffer + sBattleTurnNumber)[4] =
            arg0 ? ((field & 0xF0) | (arg1 & 0xF)) : ((field & 0xF) | high);
    }
}
/* Unpacks side arg0's recorded action nibble for the current turn from the battle replay buffer. */
s32 BattleReplay_ReadChoice(u8 arg0) {
    s32 selected;
    s32 result;
    u8 packed;
    result = sBattleTurnNumber;
    //!bug Falls off the end without returning when turn index >= 0x67.
    if (result < 0x67) {
        packed = ((u8 *)sBattleContext->replayBuffer)[result + 4];
        if (arg0) {
            selected = (unsigned int)(packed & 0xF);
        } else {
            selected = (packed & 0xF0) >> 4;
        }
        result = selected & 0xFF;
        return result;
    }
}


/* Scans both parties with Pokemon_IsMoveLegal to flag illegal moves and trigger purple trainer/move text. */
void Battle_ScanIllegalPartyMoves(void) {
    extern void *sBattleTeams[];
    extern s32 Pokemon_IsMoveLegal(s32, s32, s32);
    s32 side;
    s32 i;
    s32 j;
    u8 half;
    u8 bit;
    u8 *mask_byte;

    for (side = 0; side < 2; side = (side + 1) & 0xFF) {
        u8 *flag = sSideDisplayStates + side * 24;
        // FAKE: `side | 0` blocks common-subexpression merging with `flag`,
        // whose address arithmetic is identical. Without it the function
        // scores 2939.
        u8 *mask = sSideDisplayStates + (side | 0) * 24;

        flag[16] = 0;
        for (i = 0; i < 6; i = (i + 1) & 0xFF) {
            mask_byte = mask + i;
            mask_byte[17] = 0;
        }
        for (i = 0; i < ((u8 *)sBattleTeams[side])[7]; i = (i + 1) & 0xFF) {
            for (j = 0; j < 4; j = (j + 1) & 0xFF) {
                u8 *row = (u8 *)sBattleTeams[side] + i * 88 + 24;
                if (*(row + j + 2) == 0)
                    break;
                if (Pokemon_IsMoveLegal(row[0], *(row + j + 2), row[29]) == 0) {
                    // FAKE: `i << 0` is an arithmetic nop that keeps a separate
                    // copy of i for the divide and modulo pair. Without it the
                    // function scores 148.
                    s32 k = i << 0;
                    half = k / 2;
                    bit = (k % 2) * 4;
                    *(mask + 17 + half) |= 1 << (bit + j);
                }
            }
        }
        for (i = 0; i < 6; i = (i + 1) & 0xFF) {
            mask_byte = mask + i;
            if (mask_byte[17] != 0)
                flag[16] = 1;
        }
    }
}
extern void *sBattleTeams[];
/* Checks whether switching to party slot arg1 obeys the 2-player tag-team alternating-partner rule. */
s32 BattleSelection_IsAllowedPartnerSlot(u8 arg0, u8 arg1) {
    u8 *ptr = sBattleTeams[arg0];

    if (ptr[0x12] != 0) {
        if (ptr[0xA] < ptr[3]) {
            return arg1 >= ptr[3];
        }
        return arg1 < ptr[3];
    }
    return 1;
}

/* Returns 1 if side arg0's active Pokémon has any move with remaining PP > 0 (ignoring Disable). */
s32 Battle_HasMoveWithPp(u8 arg0) {
    u8 *ptr = sBattleActiveMons[arg0];

    if (ptr[5] == 0) {
        return 0;
    }
    if ((ptr[9] & 0x3F) > 0) {
        return 1;
    }
    if (ptr[6] == 0) {
        return 0;
    }
    if ((ptr[0xA] & 0x3F) > 0) {
        return 1;
    }
    if (ptr[7] == 0) {
        return 0;
    }
    if ((ptr[0xB] & 0x3F) > 0) {
        return 1;
    }
    if (ptr[8] == 0) {
        return 0;
    }
    if ((ptr[0xC] & 0x3F) > 0) {
        return 1;
    }
    return 0;
}
/* Returns 1 if side arg0's active Pokémon has at least one non-disabled move with PP > 0. */
s32 Battle_HasUsableMove(u8 arg0) {
    s32 result = 0;
    u8 *base = sBattleActiveMons[arg0];
    u8 *ptr = base;
    while (result != 4) {
        if (ptr[5] == 0)
            return 0;
        if ((ptr[9] & 0x3F) > 0 && ptr[5] != base[0x25])
            return 1;
        result += 2;
        if (ptr[6] == 0)
            return 0;
        if ((ptr[0xA] & 0x3F) > 0 && ptr[6] != base[0x25])
            return 1;
        ptr += 2;
    }
    return 0;
}
extern void BattleSelection_ShowChoiceError(u8, u8);
extern void Audio_PlayCue(s32);
extern void *sBattleTeams[];
extern BattleSideSelectionState sSideSelectionStates[2];
/* Closes active submenu widgets, displays choice error code arg1 in widget 15 with buzzer SFX, and enters phase 9. */
void BattleSelection_ShowChoiceError(u8 arg0, u8 arg1) {
    switch (sSideSelectionStates[arg0].menuPhase) {
    case 2:
    case 5:
        func_84147228(7, arg0, 0, 11, 0);
        func_84147228(8, arg0, 0, 11, 0);
        func_84147228(7, arg0, 0, 4, 4);
        func_84147228(8, arg0, 0, 4, 4);
        break;
    case 3:
        func_84147228(9, arg0, 0, 11, 0);
        func_84147228(19, arg0, 0, 11, 0);
        func_84147228(9, arg0, 0, 4, 4);
        func_84147228(19, arg0, 0, 4, 4);
        break;
    case 4:
        func_84147228(10, arg0, 0, 11, 0);
        func_84147228(10, arg0, 0, 4, 4);
        break;
    case 6:
        if (((u8 *)sBattleTeams[arg0])[2] == 1) {
            if (((u8 *)sBattleTeams[arg0])[8] >= 4) {
                func_84147228(12, arg0, 0, 11, 0);
                func_84147228(12, arg0, 0, 4, 4);
            } else {
                func_84147228(11, arg0, 0, 11, 0);
                func_84147228(11, arg0, 0, 4, 4);
            }
        } else {
            func_84147228(11, arg0, 0, 11, 0);
            func_84147228(11, arg0, 0, 4, 4);
            func_84147228(11, arg0, 1, 11, 0);
            func_84147228(11, arg0, 1, 4, 4);
        }
        func_84147228(20, arg0, 0, 11, 0);
        func_84147228(20, arg0, 0, 4, 4);
        break;
    case 7:
        func_84147228(13, arg0, 0, 11, 0);
        func_84147228(13, arg0, 0, 4, 4);
        break;
    }
    func_84147228(15, arg0, 0, 7, arg1);
    func_84147228(15, arg0, 0, 10, 0);
    func_84147228(15, arg0, 0, 4, 4);
    Audio_PlayCue(5);
    sSideSelectionStates[arg0].menuPhase = 9;
}

extern s32 func_84148494(u8, u8, u8);
extern void func_84147228(u8, u8, u8, u8, s32);
/* Closes the choice error dialog (widget 15), restores CANCEL/CHECK buttons, and returns to phase 2 or 5. */
void BattleSelection_DismissChoiceError(u8 arg0) {
    func_84147228(7, arg0, 0, 10, 0);
    func_84147228(8, arg0, 0, 10, 0);
    func_84147228(7, arg0, 0, 4, 4);
    func_84147228(8, arg0, 0, 4, 4);
    func_84147228(0xF, arg0, 0, 0xB, 0);
    func_84147228(0xF, arg0, 0, 4, 4);
    switch (func_84148494(0xF, arg0, 0)) {
    case 0:
    case 1:
        sSide0MenuPhase[(arg0 * 3) * 8] = 2;
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        sSide0MenuPhase[(arg0 * 3) * 8] = 5;
        break;
    }
}

/* Hides active selection submenus, stores chosen action (0..3 move, 4..9 switch), and locks side into phase 11. */
void BattleSelection_ConfirmChoice(u8 side, u8 selection) {
    switch (sSideSelectionStates[side].menuPhase) {
    case 2:
    case 5:
        func_84147228(7, side, 0, 11, 0);
        func_84147228(8, side, 0, 11, 0);
        func_84147228(7, side, 0, 4, 4);
        func_84147228(8, side, 0, 4, 4);
        break;
    case 3:
        func_84147228(9, side, 0, 11, 0);
        func_84147228(19, side, 0, 11, 0);
        func_84147228(9, side, 0, 4, 4);
        func_84147228(19, side, 0, 4, 4);
        break;
    case 4:
        func_84147228(10, side, 0, 11, 0);
        func_84147228(10, side, 0, 4, 4);
        break;
    case 6:
        if (((u8 *)sBattleTeams[side])[2] == 1) {
            if (((u8 *)sBattleTeams[side])[8] >= 4) {
                func_84147228(12, side, 0, 11, 0);
                func_84147228(12, side, 0, 4, 4);
            } else {
                func_84147228(11, side, 0, 11, 0);
                func_84147228(11, side, 0, 4, 4);
            }
        } else {
            func_84147228(11, side, 0, 11, 0);
            func_84147228(11, side, 0, 4, 4);
            func_84147228(11, side, 1, 11, 0);
            func_84147228(11, side, 1, 4, 4);
        }
        func_84147228(20, side, 0, 11, 0);
        func_84147228(20, side, 0, 4, 4);
        break;
    case 7:
        func_84147228(13, side, 0, 11, 0);
        func_84147228(13, side, 0, 4, 4);
        break;
    }
    if (func_841484CC(22, side, 0, 1) == 0) {
        func_84147228(22, side, 0, 11, 0);
        func_84147228(22, side, 0, 4, 4);
    }
    if (sBattleDemoMode[0] == 0) {
        Audio_PlayCue(2);
    }
    ((u8 *)sBattleTeams[side])[0] = selection;
    sSideSelectionStates[side].menuPhase = 11;
    sSideSelectionStates[side].uiReady = 0;
}

extern void BattleSelection_ConfirmChoice(u8, u8);
/* Fallback when no usable moves remain: confirms a 0-PP move slot (or slot 0) so the engine executes Struggle. */
void BattleSelection_ConfirmStruggle(u8 arg0) {
    s32 i;
    u8 *p;

    for (i = 0; i != 4; i++) {
        p = sBattleActiveMons[arg0] + i;
        if ((p[5] != 0) && ((p[9] & 0x3F) == 0)) {
            BattleSelection_ConfirmChoice(arg0, i);
        }
    }
    BattleSelection_ConfirmChoice(arg0, 0);
}

extern void BattleSelection_ConfirmChoice(u8, u8);
/* Auto-selects the first non-empty, non-disabled move with PP > 0 when the turn timer expires. */
void BattleSelection_ConfirmFirstUsableMove(u8 arg0) {
    u8 index = arg0;
    u8 *base = sBattleActiveMons[index];
    s32 i;
    for (i = 0; i < 4; i++) {
        u8 *ptr = base + i;
        if (ptr[5] != 0 && ptr[5] != base[0x25] && (ptr[9] & 0x3F) > 0) {
            BattleSelection_ConfirmChoice(index, i);
            return;
        }
    }
}
extern void Audio_PlayCue(s32);

/* Cancels a locked-in choice (phase 11) on L press before the opponent locks in, restoring rootMenuKind. */
void BattleSelection_CancelConfirmedChoice(u8 arg0) {
    switch (sSideSelectionStates[arg0].rootMenuKind) {
    case 1:
        func_84147228(4, arg0, 0, 13, 0);
        func_84147228(5, arg0, 0, 13, 0);
        func_84147228(6, arg0, 0, 13, 0);
        func_84147228(4, arg0, 0, 4, 4);
        func_84147228(5, arg0, 0, 4, 4);
        func_84147228(6, arg0, 0, 4, 4);
        func_84147228(7, arg0, 0, 1, 0);
        func_84147228(8, arg0, 0, 1, 0);
        func_84147228(7, arg0, 0, 15, 0);
        func_84147228(8, arg0, 0, 15, 0);
        break;
    default:
        func_84147228(8, arg0, 0, 10, 0);
        break;
    }
    if (sBattleTimerFlags & 2) {
        func_84147228(22, arg0, 0, 10, 0);
        func_84147228(22, arg0, 0, 4, 4);
    }
    sSideSelectionStates[arg0].menuPhase = sSideSelectionStates[arg0].rootMenuKind;
    Audio_PlayCue(3);
}

extern void BattleSelection_ShowChoiceError(u8, u8);
extern void Audio_PlayCue(s32);
extern s32 Battle_HasUsableMove(u8 arg0);
extern void BattleSelection_ConfirmChoice(u8, u8);
extern void BattleSelection_ConfirmStruggle(u8);
/* Validates move slot arg1 (0..3): emits SFX 5 / error 0 (no PP) / error 1 (disabled), confirms move, or triggers Struggle. */
void BattleSelection_HandleMoveChoice(u8 arg0, u8 arg1) {
    if (Battle_HasUsableMove(arg0) != 0) {
        if (sBattleActiveMons[arg0][arg1 + 5] == 0) {
            Audio_PlayCue(5);
        } else if ((sBattleActiveMons[arg0][arg1 + 9] & 0x3F) == 0) {
            BattleSelection_ShowChoiceError(arg0, 0);
        } else if (sBattleActiveMons[arg0][arg1 + 5] == sBattleActiveMons[arg0][0x25]) {
            BattleSelection_ShowChoiceError(arg0, 1);
        } else {
            BattleSelection_ConfirmChoice(arg0, arg1);
        }
    } else {
        if (sBattleActiveMons[arg0][arg1 + 5] == 0) {
            Audio_PlayCue(5);
        } else {
            BattleSelection_ConfirmStruggle(arg0);
        }
    }
}
/* Validates party switch slot arg1 (0..5): checks bounds, HP, active slot, trapping, and 2P tag-team partner rule. */
void BattleSelection_HandlePartyChoice(u8 arg0, u8 arg1) {
    if (arg1 >= ((u8 *)sBattleTeams[arg0])[8]) {
        Audio_PlayCue(5);
        return;
    }
    if (*(u16 *)((u8 *)sBattleTeams[arg0] + (u32)arg1 * 88 + 62) == 0) {
        BattleSelection_ShowChoiceError(arg0, 2);
        return;
    }
    if (arg1 == ((u8 *)sBattleTeams[arg0])[10]) {
        BattleSelection_ShowChoiceError(arg0, 5);
        return;
    }
    /* sBattleActiveMon1 names slot 1 of the two-pointer record table. */
    if (sSide0RootMenuKind[(u32)arg0 * 24] != 5 &&
        ((*(u8 **)((u8 *)sBattleActiveMon1 + -((s32)arg0 * (s32)sizeof(sBattleActiveMon1[0]))))[17] & 0x80) != 0) {
        BattleSelection_ShowChoiceError(arg0, 4);
        return;
    }
    if (sSide0RootMenuKind[(u32)arg0 * 24] != 5 && sBattleActiveMons[arg0][27] > 0) {
        BattleSelection_ShowChoiceError(arg0, 4);
        return;
    }
    if (BattleSelection_IsAllowedPartnerSlot(arg0, arg1) == 0) {
        BattleSelection_ShowChoiceError(arg0, 6);
    } else {
        BattleSelection_ConfirmChoice(arg0, arg1 + 4);
    }
}
extern void *sBattleTeams[];
/* Auto-selects the first healthy, non-active party Pokémon on turn timeout during a forced switch. */
void BattleSelection_ConfirmFirstHealthyMon(u8 arg0) {
    u8 *base = sBattleTeams[arg0];
    s32 i;
    for (i = 0; i < base[8]; i++) {
        u8 *ptr = base + i * 0x58;
        if (ptr[0x18] != 0 && *(u16 *)(ptr + 0x3E) > 0 && i != base[0xA]) {
            BattleSelection_ConfirmChoice(arg0, (u8)(i + 4));
            return;
        }
    }
}

extern void Audio_PlayCue(s32);
extern void func_84147228(u8, u8, u8, u8, s32);
/* Transitions from the top-level menu (phase 1) into Fight (arg1=2) or Pokémon (arg1=5). */
void BattleSelection_EnterSubMenu(u8 arg0, u8 arg1) {
    u8 index = arg0;
    Audio_PlayCue(2);
    sSide0MenuPhase[index * 24] = arg1;
    func_84147228(4, index, 0, 0xC, 0);
    func_84147228(5, index, 0, 0xC, 0);
    func_84147228(6, index, 0, 0xC, 0);
    func_84147228(7, index, 0, 0xA, 2);
    func_84147228(8, index, 0, 0xA, 2);
    func_84147228(4, index, 0, 4, 4);
    func_84147228(5, index, 0, 4, 4);
    func_84147228(6, index, 0, 4, 4);
    func_84147228(7, index, 0, 4, 4);
    func_84147228(8, index, 0, 4, 4);
}
/* Closes the active Fight/Pokémon submenu (phases 2..7) and slides the main A/B/Start buttons back in. */
void BattleSelection_ReturnToMainMenu(u8 arg0, u8 arg1) {
    switch (sSideSelectionStates[arg0].menuPhase) {
    case 2:
    case 5:
        func_84147228(7, arg0, 0, 11, 0);
        func_84147228(8, arg0, 0, 11, 0);
        func_84147228(7, arg0, 0, 4, 4);
        func_84147228(8, arg0, 0, 4, 4);
        break;
    case 3:
        func_84147228(9, arg0, 0, 11, 0);
        func_84147228(9, arg0, 0, 4, 4);
        func_84147228(19, arg0, 0, 11, 0);
        break;
    case 4:
        func_84147228(10, arg0, 0, 11, 0);
        func_84147228(10, arg0, 0, 4, 4);
        break;
    case 6:
        if (((u8 *)sBattleTeams[arg0])[2] == 1) {
            if (((u8 *)sBattleTeams[arg0])[8] >= 4) {
                func_84147228(12, arg0, 0, 11, 0);
            } else {
                func_84147228(11, arg0, 0, 11, 0);
            }
        } else {
            func_84147228(11, arg0, 0, 11, 0);
            func_84147228(11, arg0, 1, 11, 0);
        }
        func_84147228(20, arg0, 0, 11, 0);
        break;
    case 7:
        func_84147228(13, arg0, 0, 11, 0);
        break;
    }
    func_84147228(4, arg0, 0, 13, 2);
    func_84147228(5, arg0, 0, 13, 2);
    func_84147228(6, arg0, 0, 13, 2);
    func_84147228(4, arg0, 0, 4, 4);
    func_84147228(5, arg0, 0, 4, 4);
    func_84147228(6, arg0, 0, 4, 4);
    Audio_PlayCue(3);
    sSideSelectionStates[arg0].menuPhase = arg1;
}

extern void Audio_PlayCue(s32);
extern void func_84147228(u8, u8, u8, u8, s32);
/* Opens the QUIT? NO/YES confirmation dialog (widget 14, phase 8) if the opponent is not already quitting. */
void BattleSelection_OpenQuitDialog(u8 arg0) {
    if (*(&sSide1MenuPhase + -(arg0 * 24)) != 8) {
        sSide0MenuPhase[(u32)arg0 * 24] = 8;
        Audio_PlayCue(2);
        func_84147228(4, arg0, 0, 0xB, 0);
        func_84147228(5, arg0, 0, 0xB, 0);
        func_84147228(6, arg0, 0, 0xB, 0);
        func_84147228(4, arg0, 0, 4, 4);
        func_84147228(5, arg0, 0, 4, 4);
        func_84147228(6, arg0, 0, 4, 4);
        func_84147228(0xE, arg0, 0, 0xA, 0);
        func_84147228(0xE, arg0, 0, 4, 4);
    }
}

extern void Audio_PlayCue(s32);
extern void func_84147228(u8, u8, u8, u8, s32);
/* Closes the QUIT? dialog (widget 14) and restores the top-level BATTLE/POKéMON/RUN buttons (phase 1). */
void BattleSelection_CloseQuitDialog(u8 arg0) {
    u8 index = arg0;
    sSide0MenuPhase[index * 24] = 1;
    Audio_PlayCue(3);
    func_84147228(4, index, 0, 0xA, 0);
    func_84147228(5, index, 0, 0xA, 0);
    func_84147228(6, index, 0, 0xA, 0);
    func_84147228(4, index, 0, 4, 4);
    func_84147228(5, index, 0, 4, 4);
    func_84147228(6, index, 0, 4, 4);
    func_84147228(0xE, index, 0, 0xB, 0);
    func_84147228(0xE, index, 0, 4, 4);
}
extern void BattleSelection_OpenQuitDialog(u8);
extern void BattleSelection_EnterSubMenu(u8, u8);
extern BattleSideSelectionState sSideSelectionStates[2];
/* Handles top-level command menu input (phase 1): A -> Fight, B -> Pokémon, Start -> Quit. */
void BattleSelection_HandleMainMenuInput(s32 arg0) {
    u8 *record;
    u8 *data;
    s32 flags;
    record = (u8 *)sSideSelectionStates + arg0 * 24;
    data = ((u8 **)record)[record[9]];
    flags = *(u16 *)(data + 8);
    if (flags & 0x8000)
        BattleSelection_EnterSubMenu(arg0, 2);
    else if (flags & 0x4000)
        BattleSelection_EnterSubMenu(arg0, 5);
    else if (flags & 0x1000)
        BattleSelection_OpenQuitDialog(arg0);
}
extern void Audio_PlayCue(s32);
extern void func_84147228(u8, u8, u8, u8, s32);
extern BattleSideSelectionState sSideSelectionStates[2];
/* Opens the 4-move overview panel (widget 9) and control hint box (widget 19) while R is held (phase 3). */
void BattleSelection_ShowMoveOverlay(u8 arg0) {
    switch (sSideSelectionStates[arg0].menuPhase) {
    case 2:
        func_84147228(7, arg0, 0, 11, 0);
        func_84147228(8, arg0, 0, 11, 0);
        func_84147228(7, arg0, 0, 5, 4);
        func_84147228(8, arg0, 0, 5, 4);
        func_84147228(9, arg0, 0, 10, 0);
        func_84147228(9, arg0, 0, 5, 6);
        func_84147228(19, arg0, 0, 10, 0);
        func_84147228(19, arg0, 0, 5, 6);
        Audio_PlayCue(8);
        break;
    case 4:
        func_84147228(10, arg0, 0, 4, 1);
        func_84147228(9, arg0, 0, 1, 0);
        func_84147228(9, arg0, 0, 3, 0);
        func_84147228(9, arg0, 0, 5, 3);
        func_84147228(19, arg0, 0, 3, 0);
        func_84147228(19, arg0, 0, 5, 3);
        break;
    }
    sSideSelectionStates[arg0].menuPhase = 3;
}
/* Opens the single-move detail popup (widget 10, phase 4) for move slot arg1 while D-pad is held. */
void BattleSelection_ShowMoveDetail(u8 arg0, u8 arg1) {
    if (((u8 *)sBattleActiveMons[(u32)arg0])[(u32)arg1 + 5] == 0) {
        return;
    }
    switch (sSideSelectionStates[arg0].menuPhase) {
    case 2:
        func_84147228(7, arg0, 0, 11, 0);
        func_84147228(8, arg0, 0, 11, 0);
        func_84147228(7, arg0, 0, 4, 4);
        func_84147228(8, arg0, 0, 4, 4);
        func_84147228(10, arg0, 0, 10, 0);
        func_84147228(10, arg0, 0, 4, 6);
        Audio_PlayCue(8);
        break;
    case 3:
        func_84147228(9, arg0, 0, 4, 3);
        func_84147228(9, arg0, 0, 9, 0);
        func_84147228(19, arg0, 0, 4, 3);
        func_84147228(19, arg0, 0, 9, 0);
        func_84147228(10, arg0, 0, 1, 0);
        func_84147228(10, arg0, 0, 3, 0);
        func_84147228(10, arg0, 0, 5, 3);
        Audio_PlayCue(8);
        break;
    }
    sSideSelectionStates[arg0].menuPhase = 4;
    func_84147228(10, arg0, 0, 7, arg1);
}
extern BattleSideSelectionState sSideSelectionStates[2];
/* Closes the 4-move overview (phase 3) or move detail popup (phase 4) and returns to bare Fight prompt (phase 2). */
void BattleSelection_CloseMoveInspect(u8 arg0) {
    switch (sSideSelectionStates[arg0].menuPhase) {
    case 3:
        func_84147228(7, arg0, 0, 10, 0);
        func_84147228(8, arg0, 0, 10, 0);
        func_84147228(7, arg0, 0, 5, 4);
        func_84147228(8, arg0, 0, 5, 4);
        func_84147228(9, arg0, 0, 11, 0);
        func_84147228(9, arg0, 0, 5, 4);
        func_84147228(9, arg0, 0, 4, 2);
        func_84147228(19, arg0, 0, 11, 0);
        func_84147228(19, arg0, 0, 5, 4);
        break;
    case 4:
        func_84147228(7, arg0, 0, 10, 0);
        func_84147228(8, arg0, 0, 10, 0);
        func_84147228(7, arg0, 0, 4, 4);
        func_84147228(8, arg0, 0, 4, 4);
        func_84147228(10, arg0, 0, 11, 0);
        func_84147228(10, arg0, 0, 4, 4);
        break;
    }
    sSideSelectionStates[arg0].menuPhase = 2;
}
extern void BattleSelection_ShowMoveDetail(u8, u8);
extern void BattleSelection_ShowMoveOverlay(u8);
extern void BattleSelection_HandleMoveChoice(u8 arg0, u8 arg1);
extern void BattleSelection_ReturnToMainMenu(u8, u8);
extern BattleSideSelectionState sSideSelectionStates[2];
/* Handles Fight menu input (phases 2, 3, 4): D-pad inspects move detail, R shows all moves, L cancels, C-buttons pick moves. */
void BattleSelection_HandleMoveInput(u8 arg0) {
    u8 *data = ((u8 **)((u8 *)sSideSelectionStates + arg0 * 24))[((u8 *)sSideSelectionStates + arg0 * 24)[9]];
    if (*(u16 *)(data + 6) & 0x800)
        BattleSelection_ShowMoveDetail(arg0, 0);
    else if (*(u16 *)(data + 6) & 0x100)
        BattleSelection_ShowMoveDetail(arg0, 1);
    else if (*(u16 *)(data + 6) & 0x400)
        BattleSelection_ShowMoveDetail(arg0, 2);
    else if (*(u16 *)(data + 6) & 0x200)
        BattleSelection_ShowMoveDetail(arg0, 3);
    else if (*(u16 *)(data + 6) & 0x10)
        BattleSelection_ShowMoveOverlay(arg0);
    else
        BattleSelection_CloseMoveInspect(arg0);
    if (*(u16 *)(data + 8) & 0x20) {
        if (((u8 *)sSideSelectionStates + arg0 * 24)[0xE] < 2)
            BattleSelection_ReturnToMainMenu(arg0, 1);
    } else if (*(u16 *)(data + 8) & 8)
        BattleSelection_HandleMoveChoice(arg0, 0);
    else if (*(u16 *)(data + 8) & 1)
        BattleSelection_HandleMoveChoice(arg0, 1);
    else if (*(u16 *)(data + 8) & 4)
        BattleSelection_HandleMoveChoice(arg0, 2);
    else if (*(u16 *)(data + 8) & 2)
        BattleSelection_HandleMoveChoice(arg0, 3);
}

/* Opens the single-controller party roster panel (widget 11 for <=3 mons or 12 for 4-6 mons) + hint box 20 (phase 6). */
void BattleSelection_EnterRosterSelection(u8 side, u8 partition, u8 element) {
    switch (sSideSelectionStates[side].menuPhase) {
    case 5:
        func_84147228(7, side, 0, 11, 0);
        func_84147228(8, side, 0, 11, 0);
        func_84147228(7, side, 0, 5, 4);
        func_84147228(8, side, 0, 5, 4);
        func_84147228(element, side, partition, 10, 0);
        func_84147228(element, side, partition, 5, 6);
        func_84147228(20, side, 0, 10, 0);
        func_84147228(20, side, 0, 5, 6);
        Audio_PlayCue(8);
        break;
    case 7:
        func_84147228(13, side, partition, 4, 1);
        func_84147228(element, side, partition, 1, 0);
        func_84147228(element, side, partition, 3, 0);
        func_84147228(element, side, partition, 5, 3);
        func_84147228(20, side, 0, 5, 3);
        func_84147228(20, side, 0, 3, 0);
        break;
    }
    sSideSelectionStates[side].menuPhase = 6;
}
/* Opens both co-op trainer party roster rows (widget 11 sub 0 & 1) and hint box 20 while R is held (phase 6). */
void BattleSelection_EnterDualRoster(u8 arg0) {
    switch (sSideSelectionStates[arg0].menuPhase) {
    case 5:
        func_84147228(7, arg0, 0, 11, 0);
        func_84147228(8, arg0, 0, 11, 0);
        func_84147228(7, arg0, 0, 5, 4);
        func_84147228(8, arg0, 0, 5, 4);
        func_84147228(11, arg0, 0, 10, 0);
        func_84147228(11, arg0, 0, 5, 6);
        func_84147228(11, arg0, 1, 10, 0);
        func_84147228(11, arg0, 1, 5, 6);
        func_84147228(20, arg0, 0, 10, 0);
        func_84147228(20, arg0, 0, 5, 6);
        Audio_PlayCue(8);
        break;
    case 7:
        func_84147228(13, arg0, 0, 4, 1);
        func_84147228(11, arg0, 0, 1, 0);
        func_84147228(11, arg0, 0, 3, 0);
        func_84147228(11, arg0, 0, 5, 3);
        func_84147228(11, arg0, 1, 1, 0);
        func_84147228(11, arg0, 1, 3, 0);
        func_84147228(11, arg0, 1, 5, 3);
        func_84147228(20, arg0, 0, 5, 3);
        func_84147228(20, arg0, 0, 3, 0);
        break;
    }
    sSideSelectionStates[arg0].menuPhase = 6;
}
extern void Audio_PlayCue(s32);
extern void func_84147228(u8, u8, u8, u8, s32);
extern void *sBattleTeams[];
extern BattleSideSelectionState sSideSelectionStates[2];
// Close to BattleSelection_ShowCoopMonDetail; gated on arg2 being below byte 8 of sBattleTeams[arg0] instead of a
// per-slot flag, has no case 7, and case 6 starts with two calls whose first argument is arg3.
/* Opens the single party Pokémon detail card (widget 13, phase 7) for a single-controller side when slot < battleCount. */
void BattleSelection_ShowPartyMonDetail(arg0, arg1, arg2, arg3)
    u8 arg0;
    u8 arg1;
    s8 arg2;
    u8 arg3;
{
    if ((u8)arg2 < ((u8 *)sBattleTeams[arg0])[8]) {
        switch (sSideSelectionStates[arg0].menuPhase) {
        case 5:
            func_84147228(7, arg0, 0, 11, 0);
            func_84147228(8, arg0, 0, 11, 0);
            func_84147228(7, arg0, 0, 4, 4);
            func_84147228(8, arg0, 0, 4, 4);
            func_84147228(13, arg0, 0, 8, arg1);
            func_84147228(13, arg0, 0, 3, 0);
            func_84147228(13, arg0, 0, 10, 0);
            func_84147228(13, arg0, 0, 4, 6);
            Audio_PlayCue(8);
            break;
        case 6:
            func_84147228(arg3, arg0, 0, 4, 1);
            func_84147228(arg3, arg0, 0, 9, 0);
            func_84147228(20, arg0, 0, 4, 3);
            func_84147228(20, arg0, 0, 9, 0);
            func_84147228(13, arg0, 0, 8, arg1);
            func_84147228(13, arg0, 0, 1, 0);
            func_84147228(13, arg0, 0, 3, 0);
            func_84147228(13, arg0, 0, 5, 3);
            Audio_PlayCue(8);
            break;
        }
        sSideSelectionStates[arg0].menuPhase = 7;
        func_84147228(13, arg0, 0, 7, *(u8 *)&arg2);
    }
}
extern void Audio_PlayCue(s32);
extern void func_84147228(u8, u8, u8, u8, s32);
extern void *sBattleTeams[];
extern BattleSideSelectionState sSideSelectionStates[2];
/* Opens or updates the party Pokémon detail card (widget 13, phase 7) for a 2-player co-op partition. */
void BattleSelection_ShowCoopMonDetail(u8 arg0, u8 arg1, u8 arg2) {
    /* Party records use an unsigned byte index and an 88-byte stride. */
    if (((u8 *)sBattleTeams[arg0])[(u32)arg2 * 88 + 24] != 0) {
        switch (sSideSelectionStates[arg0].menuPhase) {
        case 5:
            func_84147228(7, arg0, 0, 11, 0);
            func_84147228(8, arg0, 0, 11, 0);
            func_84147228(7, arg0, 0, 4, 4);
            func_84147228(8, arg0, 0, 4, 4);
            func_84147228(13, arg0, 0, 8, arg1);
            func_84147228(13, arg0, 0, 3, 0);
            func_84147228(13, arg0, 0, 10, 0);
            func_84147228(13, arg0, 0, 4, 6);
            Audio_PlayCue(8);
            break;
        case 6:
            func_84147228(11, arg0, 0, 4, 1);
            func_84147228(11, arg0, 1, 4, 1);
            func_84147228(11, arg0, 0, 9, 0);
            func_84147228(11, arg0, 1, 9, 0);
            func_84147228(20, arg0, 0, 4, 3);
            func_84147228(20, arg0, 0, 9, 0);
            func_84147228(13, arg0, 0, 8, arg1);
            func_84147228(13, arg0, 0, 1, 0);
            func_84147228(13, arg0, 0, 3, 0);
            func_84147228(13, arg0, 0, 5, 3);
            Audio_PlayCue(8);
            break;
        case 7:
            func_84147228(13, arg0, 0, 8, arg1);
            func_84147228(13, arg0, 0, 3, 0);
            break;
        }
        sSideSelectionStates[arg0].menuPhase = 7;
        func_84147228(13, arg0, 0, 7, arg2);
    }
}
/* Closes the single-controller roster panel (widget 11/12) or detail card (widget 13) and returns to phase 5. */
void BattleSelection_CloseRosterInspect(arg0, arg1)
    u8 arg0;
    u8 arg1;
{
    switch (sSideSelectionStates[arg0].menuPhase) {
    case 6:
        func_84147228(7, arg0, 0, 10, 0);
        func_84147228(8, arg0, 0, 10, 0);
        func_84147228(7, arg0, 0, 5, 4);
        func_84147228(8, arg0, 0, 5, 4);
        func_84147228(arg1, arg0, 0, 11, 0);
        func_84147228(arg1, arg0, 0, 5, 4);
        func_84147228(arg1, arg0, 0, 4, 2);
        func_84147228(20, arg0, 0, 11, 0);
        func_84147228(20, arg0, 0, 5, 4);
        func_84147228(20, arg0, 0, 4, 2);
        break;
    case 7:
        func_84147228(7, arg0, 0, 10, 0);
        func_84147228(8, arg0, 0, 10, 0);
        func_84147228(13, arg0, 0, 11, 0);
        break;
    }
    sSideSelectionStates[arg0].menuPhase = 5;
}

extern void func_84147228(u8, u8, u8, u8, s32);
extern BattleSideSelectionState sSideSelectionStates[2];
/* Closes both co-op roster partitions (widget 11 sub 0 & 1) or detail card (widget 13) and returns to phase 5. */
void BattleSelection_CloseDualRosterInspect(u8 arg0) {
    switch (sSideSelectionStates[arg0].menuPhase) {
    case 6:
        func_84147228(7, arg0, 0, 0xA, 0);
        func_84147228(8, arg0, 0, 0xA, 0);
        func_84147228(7, arg0, 0, 5, 4);
        func_84147228(8, arg0, 0, 5, 4);
        func_84147228(0xB, arg0, 0, 0xB, 0);
        func_84147228(0xB, arg0, 0, 5, 4);
        func_84147228(0xB, arg0, 0, 4, 2);
        func_84147228(0xB, arg0, 1, 0xB, 0);
        func_84147228(0xB, arg0, 1, 5, 4);
        func_84147228(0xB, arg0, 1, 4, 2);
        func_84147228(0x14, arg0, 0, 0xB, 0);
        func_84147228(0x14, arg0, 0, 5, 4);
        func_84147228(0x14, arg0, 0, 4, 2);
        break;
    case 7:
        func_84147228(7, arg0, 0, 0xA, 0);
        func_84147228(8, arg0, 0, 0xA, 0);
        func_84147228(0xD, arg0, 0, 0xB, 0);
        break;
    }
    sSideSelectionStates[arg0].menuPhase = 5;
}

extern void BattleSelection_EnterRosterSelection(u8, u8, u8);
/* Handles 1-player Pokémon menu input for parties of <=3 Pokémon (widget 11). */
void BattleSelection_HandleSmallRosterInput(u8 side) {
    u8 *record;
    record = sSideSelectionStates[side].inputs[0];
    if (*(u16 *)(record + 6) & 0x200)
        BattleSelection_ShowPartyMonDetail(side, 0, 0, 11);
    else if (*(u16 *)(record + 6) & 0x100)
        BattleSelection_ShowPartyMonDetail(side, 0, 2, 11);
    else if (*(u16 *)(record + 6) & 0x800)
        BattleSelection_ShowPartyMonDetail(side, 0, 1, 11);
    else if (*(u16 *)(record + 6) & 0x10)
        BattleSelection_EnterRosterSelection(side, 0, 11);
    else
        BattleSelection_CloseRosterInspect(side, 11);
    if (*(u16 *)(record + 8) & 0x20) {
        if (sSideSelectionStates[side].rootMenuKind < 2)
            BattleSelection_ReturnToMainMenu(side, 1);
    } else if (*(u16 *)(record + 8) & 2)
        BattleSelection_HandlePartyChoice(side, 0);
    else if (*(u16 *)(record + 8) & 8)
        BattleSelection_HandlePartyChoice(side, 1);
    else if (*(u16 *)(record + 8) & 1)
        BattleSelection_HandlePartyChoice(side, 2);
}

/* Handles 1-player Pokémon menu input for 4-6 Pokémon parties (widget 12) with D-Up/Down row latching. */
void BattleSelection_HandleLargeRosterInput(u8 side) {
    u8 *record = sSideSelectionStates[side].inputs[0];
    if (*(u16 *)(record + 6) & 0x800) {
        sSideSelectionStates[side].rosterRowLatch = 1;
    } else if (*(u16 *)(record + 6) & 0x400) {
        sSideSelectionStates[side].rosterRowLatch = 2;
    } else if (!(*(u16 *)(record + 6) & 0x300)) {
        sSideSelectionStates[side].rosterRowLatch = 0;
    }
    if (sSideSelectionStates[side].rosterRowLatch == 1) {
        if (*(u16 *)(record + 6) & 0x200)
            BattleSelection_ShowPartyMonDetail(side, 0, 0, 12);
        else if (*(u16 *)(record + 6) & 0x100)
            BattleSelection_ShowPartyMonDetail(side, 0, 2, 12);
        else if (*(u16 *)(record + 6) & 0x800)
            BattleSelection_ShowPartyMonDetail(side, 0, 1, 12);
    } else if (sSideSelectionStates[side].rosterRowLatch == 2) {
        if (*(u16 *)(record + 6) & 0x200)
            BattleSelection_ShowPartyMonDetail(side, 0, 3, 12);
        else if (*(u16 *)(record + 6) & 0x100)
            BattleSelection_ShowPartyMonDetail(side, 0, 5, 12);
        else if (*(u16 *)(record + 6) & 0x400)
            BattleSelection_ShowPartyMonDetail(side, 0, 4, 12);
    } else if (*(u16 *)(record + 6) & 0x10)
        BattleSelection_EnterRosterSelection(side, 0, 12);
    else
        BattleSelection_CloseRosterInspect(side, 12);
    if (*(u16 *)(record + 8) & 0x20) {
        if (sSideSelectionStates[side].rootMenuKind < 2)
            BattleSelection_ReturnToMainMenu(side, 1);
    } else if (*(u16 *)(record + 8) & 0x4000)
        BattleSelection_HandlePartyChoice(side, 0);
    else if (*(u16 *)(record + 8) & 2)
        BattleSelection_HandlePartyChoice(side, 1);
    else if (*(u16 *)(record + 8) & 8)
        BattleSelection_HandlePartyChoice(side, 2);
    else if (*(u16 *)(record + 8) & 0x8000)
        BattleSelection_HandlePartyChoice(side, 3);
    else if (*(u16 *)(record + 8) & 4)
        BattleSelection_HandlePartyChoice(side, 4);
    else if (*(u16 *)(record + 8) & 1)
        BattleSelection_HandlePartyChoice(side, 5);
}
extern u8 func_84148470(u8);
/* Handles 2-player co-op Pokémon menu input across two controller partitions (widget 11 sub 0 & 1). */
void BattleSelection_ProcessControllerPartitions(u8 arg0) {
    /* The 24-byte state stores controller pointers at offsets 0 and 4. */
    struct BattleSelectionInputState {
        u8 *primary;
        u8 *secondary;
        u8 unk08, unk09, unk0A, unk0B, unk0C, mode, activity;
        u8 unk0F, unk10, unk11, unk12, unk13, unk14, unk15, unk16, unk17;
    };
    u8 *records[2];
    u8 counts[2];
    u8 offsets[2];
    u8 index;

    index = func_84148470(arg0);
    records[index] = ((struct BattleSelectionInputState *)((u8 *)sSideSelectionStates))[arg0].primary;
    records[(1 - index)] = ((struct BattleSelectionInputState *)((u8 *)sSideSelectionStates))[arg0].secondary;
    offsets[index] = 0;
    offsets[(1 - index)] = ((u8 *)sBattleTeams[arg0])[3];
    counts[index] = ((u8 *)sBattleTeams[arg0])[3];
    counts[(1 - index)] = ((u8 *)sBattleTeams[arg0])[8] - ((u8 *)sBattleTeams[arg0])[3];
    if ((*(u16 *)(records[0] + 6) & 0x200) != 0 && counts[0] > 0) {
        BattleSelection_ShowCoopMonDetail(arg0, index, offsets[0]);
    } else if ((*(u16 *)(records[0] + 6) & 0x100) != 0 && counts[0] >= 3) {
        BattleSelection_ShowCoopMonDetail(arg0, index, offsets[0] + 2);
    } else if ((*(u16 *)(records[0] + 6) & 0x800) != 0 && counts[0] >= 2) {
        BattleSelection_ShowCoopMonDetail(arg0, index, offsets[0] + 1);
    } else if ((*(u16 *)(records[1] + 6) & 0x200) != 0 && counts[1] > 0) {
        BattleSelection_ShowCoopMonDetail(arg0, (1 - index), offsets[1]);
    } else if ((*(u16 *)(records[1] + 6) & 0x100) != 0 && counts[1] >= 3) {
        BattleSelection_ShowCoopMonDetail(arg0, (1 - index), offsets[1] + 2);
    } else if ((*(u16 *)(records[1] + 6) & 0x800) != 0 && counts[1] >= 2) {
        BattleSelection_ShowCoopMonDetail(arg0, (1 - index), offsets[1] + 1);
    } else if ((*(u16 *)(records[0] + 6) | *(u16 *)(records[1] + 6)) & 0x10) {
        BattleSelection_EnterDualRoster(arg0);
    } else {
        BattleSelection_CloseDualRosterInspect(arg0);
    }
    if ((*(u16 *)(records[0] + 8) | *(u16 *)(records[1] + 8)) & 0x20) {
        if (((struct BattleSelectionInputState *)((u8 *)sSideSelectionStates))[arg0].activity < 2) {
            Audio_PlayCue(3);
            BattleSelection_ReturnToMainMenu(arg0, 1);
        }
    } else if ((*(u16 *)(records[0] + 8) & 0x2) != 0 && counts[0] > 0) {
        BattleSelection_HandlePartyChoice(arg0, offsets[0]);
    } else if ((*(u16 *)(records[0] + 8) & 0x8) != 0 && counts[0] >= 2) {
        BattleSelection_HandlePartyChoice(arg0, offsets[0] + 1);
    } else if ((*(u16 *)(records[0] + 8) & 0x1) != 0 && counts[0] >= 3) {
        BattleSelection_HandlePartyChoice(arg0, offsets[0] + 2);
    } else if ((*(u16 *)(records[1] + 8) & 0x2) != 0 && counts[1] > 0) {
        BattleSelection_HandlePartyChoice(arg0, offsets[1]);
    } else if ((*(u16 *)(records[1] + 8) & 0x8) != 0 && counts[1] >= 2) {
        BattleSelection_HandlePartyChoice(arg0, offsets[1] + 1);
    } else if ((*(u16 *)(records[1] + 8) & 0x1) != 0 && counts[1] >= 3) {
        BattleSelection_HandlePartyChoice(arg0, offsets[1] + 2);
    }
}
extern void BattleSelection_HandleSmallRosterInput(u8);
extern void BattleSelection_HandleLargeRosterInput(u8);
extern void BattleSelection_ProcessControllerPartitions(u8);
extern void *sBattleTeams[];
/* Routes Pokémon switch menu input (phases 5, 6, 7) to Small, Large, or 2P Partitioned roster handlers. */
void BattleSelection_HandleRosterInput(s32 arg0) {
    s32 *home = &arg0;
    u8 index = (u8)(*home & 0xFF);
    u8 *ptr = (u8 *)sBattleTeams[index];
    if (ptr[2] == 1) {
        if (ptr[8] >= 4)
            BattleSelection_HandleLargeRosterInput(index);
        else
            BattleSelection_HandleSmallRosterInput(index);
    } else {
        BattleSelection_ProcessControllerPartitions(index);
    }
}
/* Handles QUIT? NO/YES confirmation input (phase 8): D-Left/Right toggles cursor, A confirms forfeit or cancels. */
void Battle_HandleConfirmChoiceInput(u8 arg0) {
    u8 *controller;
    u8 current;
    controller = ((u8 **)(((u8(*)[24])((u8 *)sSideSelectionStates))[arg0]))[((u8(*)[24])((u8 *)sSideSelectionStates))[arg0][9]];
    current = func_84148494(14, arg0, 0);
    if (*(u16 *)(controller + 8) & 0x8000) {
        if (current != 0) {
            Audio_PlayCue(9);
            sBattleContext->winnerSide = arg0 + 3;
            if (sBattleContext->replayMode == 1 && sBattleTurnNumber < 104) {
                ((u8 *)sBattleContext->replayBuffer)[107] = sBattleTurnNumber;
            }
            Battle_StartExitFadeOut(20);
        } else {
            BattleSelection_CloseQuitDialog(arg0);
        }
    } else if (*(u16 *)(controller + 8) & 0x300) {
        Audio_PlayCue(1);
        current = (current + 1) & 0x1;
        func_84147228(14, arg0, 0, 7, current);
    }
}
extern BattleSideSelectionState sSideSelectionStates[2];
extern void *sBattleTeams[];
extern void BattleSelection_CancelConfirmedChoice(u8);
/* Allows a side in confirmed-waiting state (phase 11) to press L to undo its locked choice. */
void BattleSelection_HandleConfirmedInput(u8 arg0) {
    u8 **entry = (u8 **)((u8 *)((u8 *)sSideSelectionStates) + arg0 * 24);
    if (((*(u16 *)(entry[0] + 8) & 0x20) != 0) ||
        (((u8 *)sBattleTeams[arg0])[2] == 2 && ((*(u16 *)(entry[1] + 8) & 0x20) != 0))) {
        BattleSelection_CancelConfirmedChoice(arg0);
    }
}
extern void BattleSelection_DismissChoiceError(u8 arg0);
extern BattleSideSelectionState sSideSelectionStates[2];
/* Dismisses an active choice error dialog (phase 9) when any button is pressed on the side's controller(s). */
void BattleSelection_HandleErrorInput(u8 arg0) {
    u8 **entry = (u8 **)((u8 *)sSideSelectionStates + arg0 * 24);
    if (*(u16 *)(entry[0] + 8) != 0 || (entry[1] != NULL && *(u16 *)(entry[1] + 8) != 0)) {
        BattleSelection_DismissChoiceError(arg0);
    }
}

extern void BattleSelection_HandleMainMenuInput(s32);
extern void BattleSelection_HandleMoveInput(u8);
extern void Battle_HandleConfirmChoiceInput(u8);
extern void BattleSelection_HandleErrorInput(u8);
extern u8 func_84148510(u8);
/* Per-side human input state machine dispatching menuPhase 1..11 to the corresponding input handler. */
void BattleSelection_UpdateHumanInput(s32 arg0) {
    switch (sSide0MenuPhase[arg0 * 24] - 1) {
    case 0:
        BattleSelection_HandleMainMenuInput(arg0);
        break;
    case 1:
    case 2:
    case 3:
        BattleSelection_HandleMoveInput((u8)arg0);
        break;
    case 4:
    case 5:
    case 6:
        BattleSelection_HandleRosterInput((u8)arg0);
        break;
    case 7:
        Battle_HandleConfirmChoiceInput((u8)arg0);
        break;
    case 8:
        BattleSelection_HandleErrorInput((u8)arg0);
        break;
    case 10:
        BattleSelection_HandleConfirmedInput((u8)arg0);
        break;
    case 9:
        sBattleComControlEnabled[arg0] = func_84148510((u8)arg0);
        break;
    }
}
extern void BattleSelection_EnterSubMenu(u8, u8);
extern void BattleSelection_HandleMoveChoice(u8, u8);
extern void BattleSelection_HandlePartyChoice(u8, u8);
extern BattleSideSelectionState sSideSelectionStates[2];
/* Drives a COM trainer's menu selections using the packed step-1/step-2 commands written by the COM planner. */
void BattleSelection_UpdateComDriver(s32 arg0) {
    BattleSideSelectionState *state = &sSideSelectionStates[arg0];
    switch (state->menuPhase) {
    case 1:
        if (state->comDelayTimer == 0)
            state->comDelayTimer = (state->comStep1Cmd & 0xF) * 3 + 3;
        else if (--state->comDelayTimer == 0)
            BattleSelection_EnterSubMenu(arg0, (state->comStep1Cmd & 0xF0) >> 4);
        break;
    case 2:
        if (state->comDelayTimer == 0)
            state->comDelayTimer = (state->comStep2Cmd & 0xF) * 3 + 3;
        else if (--state->comDelayTimer == 0)
            BattleSelection_HandleMoveChoice(arg0, (state->comStep2Cmd & 0xF0) >> 4);
        break;
    case 5:
        if (state->comDelayTimer == 0)
            state->comDelayTimer = (state->comStep2Cmd & 0xF) * 4 + 4;
        else if (--state->comDelayTimer == 0)
            BattleSelection_HandlePartyChoice(arg0, (state->comStep2Cmd & 0xF0) >> 4);
        break;
    }
}

extern s32 Battle_HasUsableMove(u8);
extern void BattleSelection_ConfirmFirstUsableMove(u8);
extern void BattleSelection_ConfirmStruggle(u8);
extern void BattleSelection_ReturnToMainMenu(u8, u8);
extern void BattleSelection_ConfirmFirstHealthyMon(u8);
extern void BattleSelection_CloseQuitDialog(u8);
extern void BattleSelection_DismissChoiceError(u8);
/* Automatically resolves a side's menu state when the per-turn countdown timer expires. */
void BattleSelection_AutoResolveTimeout(u8 arg0) {
    switch (sSideSelectionStates[arg0].menuPhase - 1) {
    case 0:
        BattleSelection_EnterSubMenu(arg0, 2);
        break;
    case 1:
    case 2:
    case 3:
        if (Battle_HasUsableMove(arg0))
            BattleSelection_ConfirmFirstUsableMove(arg0);
        else
            BattleSelection_ConfirmStruggle(arg0);
        break;
    case 4:
    case 5:
    case 6:
        if (sSideSelectionStates[arg0].rootMenuKind < 5)
            BattleSelection_ReturnToMainMenu(arg0, 1);
        else
            BattleSelection_ConfirmFirstHealthyMon(arg0);
        break;
    case 7:
        BattleSelection_CloseQuitDialog(arg0);
        break;
    case 8:
        BattleSelection_DismissChoiceError(arg0);
        break;
    }
}
extern s32 BattleReplay_ReadChoice(u8);
extern BattleSideSelectionState sSideSelectionStates[2];
/* Drives menu transitions during battle replay playback (replayMode == 2) using recorded choice nibbles. */
void BattleSelection_UpdateReplayDriver(u8 arg0) {
    BattleSideSelectionState *state = &sSideSelectionStates[arg0];
    switch (state->menuPhase) {
    case 1:
        if (state->comDelayTimer == 0)
            state->comDelayTimer = (Math_NextLcg() & 0xF) * 3 + 3;
        else if (--state->comDelayTimer == 0) {
            if (BattleReplay_ReadChoice(arg0) < 4)
                BattleSelection_EnterSubMenu(arg0, 2);
            else if (BattleReplay_ReadChoice(arg0) < 10)
                BattleSelection_EnterSubMenu(arg0, 5);
        }
        break;
    case 2:
    case 5:
        if (state->comDelayTimer == 0)
            state->comDelayTimer = (Math_NextLcg() & 0xF) * 3 + 3;
        else if (--state->comDelayTimer == 0)
            BattleSelection_ConfirmChoice(arg0, (u8)BattleReplay_ReadChoice(arg0));
        break;
    }
}

extern void BattleSelection_ConfirmChoice(u8, u8);
extern s32 sBattleTurnTimerExpired;
/* Drives scripted 2-turn attract-mode demo battles and triggers fade-out after turn 2. */
void BattleSelection_UpdateDemoDriver(u8 arg0) {
    s32 index = sBattleCompletedTurns & 0xFF;

    if (sBattleTurnTimerExpired != 0) {
        if (sBattleCompletedTurns < 2) {
            if (sSide0MenuPhase[arg0 * 24] < 11) {
                if (((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_26 > 0) {
                    if (sBattleActiveMons[arg0][0x11] & 8) {
                        index = (u8)(index + 1);
                    }
                    if (sBattleActiveMons[arg0][index + 5] == 0) {
                        index = 0;
                    }
                    BattleSelection_ConfirmChoice(arg0, index);
                } else {
                    BattleSelection_ConfirmChoice(arg0, index + 4);
                }
            }
        } else {
            Battle_StartExitFadeOut(20);
        }
    }
}
extern s32 sBattleTurnTimerExpired;
extern void BattleSelection_UpdateDemoDriver(u8);
extern void *sBattleTeams[];
extern BattleSideSelectionState sSideSelectionStates[2];
/* Master per-frame command-selection dispatcher choosing Replay, Demo, Timeout, COM, or Human driver for each side. */
void BattleSelection_UpdateAllSides(void) {
    s32 mode;
    s32 i;
    s32 active;
    mode = sBattleContext->replayMode == 2;
    if (sBattlePhase == 1) {
        for (i = 0; i < 2; i++) {
            if (sSideSelectionStates[i].uiReady != 0) {
                active = sBattleComControlEnabled[i] != 0;
                if (active)
                    active = ((u8 **)sBattleTeams)[i][0x49A] != 0;
                if (mode)
                    BattleSelection_UpdateReplayDriver((u8)i);
                else if (sBattleDemoMode[0] != 0)
                    BattleSelection_UpdateDemoDriver((u8)i);
                else if (sBattleTurnTimerExpired != 0)
                    BattleSelection_AutoResolveTimeout((u8)i);
                else if (active)
                    BattleSelection_UpdateComDriver(i);
                else
                    BattleSelection_UpdateHumanInput(i);
            }
        }
    }
}
/* Determines the battle winner on time-up by living Pokémon count, then average HP percentage, else draw. */
void Battle_JudgeTimeUpWinner(void) {
    u8 cnt[2];
    f32 sum[2];
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        cnt[i] = 0;
        sum[i] = 0.0f;
        if (((u8 *)sBattleTeams[i])[8] > 0) {
            for (j = 0; j < ((u8 *)sBattleTeams[i])[8]; j++) {
                u8 *r = (u8 *)sBattleTeams[i] + 0x18 + j * 0x58;
                if (r[0] != 0) {
                    if (*(u16 *)(r + 0x26) > 0) {
                        cnt[i]++;
                    }
                    sum[i] += (f32)(u32) * (u16 *)(r + 0x26) / (f32)(u32) * (u16 *)(r + 0x28);
                }
            }
            sum[i] /= (f32)(u32)((u8 *)sBattleTeams[i])[8];
        }
    }
    if (cnt[1] < cnt[0]) {
        sBattleContext->winnerSide = 0;
    } else if (cnt[0] < cnt[1]) {
        sBattleContext->winnerSide = 1;
    } else if (sum[1] < sum[0]) {
        sBattleContext->winnerSide = 0;
    } else if (sum[0] < sum[1]) {
        sBattleContext->winnerSide = 1;
    } else {
        sBattleContext->winnerSide = 2;
    }
}
/* Starts battle-end presentation (phase 6): frees HUD textures, queues end snapshot, and launches the END BATTLE banner. */
void Battle_StartEndSequence(u8 arg0, u16 arg1) {
    func_84148410();
    switch (arg0) {
    case 0:
        BattleSnapshot_InitCurrentHeader(0, arg1);
        break;
    case 1:
        BattleSnapshot_InitCurrentHeader(1, arg1);
        break;
    case 2:
        BattleSnapshot_InitCurrentHeader(0, arg1);
        break;
    }
    BattleRecord_AdvanceWriteSlot();
    func_84147228(1, 0, 0, 4, 1);
    func_84147228(1, 1, 0, 4, 1);
    sBattlePhase = 6;
    if ((sBattleContext->replayMode == 1) && (sBattleTurnNumber < 104)) {
        ((u8 *)sBattleContext->replayBuffer)[0x6B] = sBattleTurnNumber;
    }
    func_84147228(24, 0, 0, 10, 0);
}
extern void GfxImage_FillCurrent(s32 *, s32);
/* Clears the framebuffer to black and fakes a 45-frame snapshot timer when 3D scene rendering is disabled. */
void Battle_RenderBlankFallback(void) {
    GfxImage_FillCurrent(&D_800D0510, 1);
    if (sBattleSnapshotQueue.active.enabled != 0) {
        sBattleSnapshotQueue.active.duration = 0x2DU;
        sBattleSnapshotQueue.active.enabled = 0U;
        sBattleSnapshotQueue.active.flags = 5;
    }
    if ((s32)sBattleSnapshotQueue.active.duration > 0) {
        sBattleSnapshotQueue.active.duration = (u16)(sBattleSnapshotQueue.active.duration - 1);
    }
}
extern s32 sBattleLoopRunning, sBattleTurnTimerExpired, sBattleTimeLimitReached;
extern void func_84148650(u8);
extern s32 Display_GetRefreshRate(void);
extern BattleSideSelectionState sSideSelectionStates[2];
/* Core battle phase state machine driving transitions across phases 1, 3, 4, 5, 7, and 8. */
void Battle_UpdatePhase(void) {
    s32 i;

    switch (sBattlePhase) {
    case 1:
        if (sSideSelectionStates[0].menuPhase >= 11 && sSideSelectionStates[1].menuPhase >= 11) {
            if (sSideSelectionStates[0].uiReady == 0 || sSideSelectionStates[1].uiReady == 0)
                break;
            BattleHud_SlideOutSidePanels(0);
            BattleHud_SlideOutSidePanels(1);
            if (sBattleTimerState[0].flags & 1) {
                func_84147228(21, 0, 0, 11, 0);
                func_84147228(21, 0, 0, 4, 4);
            }
            if (sBattleContext->replayMode == 1) {
                if (sSideSelectionStates[0].rootMenuKind != 12)
                    BattleReplay_RecordChoice(0, ((u8 *)sBattleTeams[0])[0]);
                if (sSideSelectionStates[1].rootMenuKind != 12)
                    BattleReplay_RecordChoice(1, ((u8 *)sBattleTeams[1])[0]);
            }
            if (sBattleTurnNumber + 1 >= 256)
                sBattleTurnNumber = 254;
            sBattleTurnNumber++;
            if (sBattleContext->replayMode == 2 && sBattleTurnNumber >= ((u8 *)sBattleContext->replayBuffer)[107]) {
                sBattleTimeLimitReached = 1;
            }
            if (sSideSelectionStates[0].rootMenuKind == 5 || sSideSelectionStates[1].rootMenuKind == 5) {
                func_84147228(23, 0, 0, 7, 2);
            } else {
                func_84147228(23, 0, 0, 7, 0);
            }
            func_84147228(23, 0, 0, 10, 0);
            func_84147228(23, 0, 0, 4, 4);
            Audio_PlayBattleSfx(38, 0, 0);
            sBattlePhase = 3;
        } else {
            if ((sBattleTimerState[0].flags & 3) && (sBattleTimerState[0].flags & 4)) {
                sBattleTimerState[0].flags = sBattleTimerState[0].flags & ~4;
                sBattleTimerState[0].elapsed = 0;
            }
            BattleSelection_UpdateAllSides();
        }
        break;
    case 4:
        if (sSideSelectionStates[0].uiReady == 0 || sSideSelectionStates[1].uiReady == 0)
            break;
        BattleHud_ShowSelectionMenu(0);
        BattleHud_ShowSelectionMenu(1);
        sIdleCameraUseEntryShot = 1;
        if (func_841484CC(23, 0, 0, 1) == 0) {
            if (sSideSelectionStates[0].rootMenuKind == 5 || sSideSelectionStates[1].rootMenuKind == 5) {
                func_84147228(23, 0, 0, 7, 1);
                func_84147228(23, 0, 0, 11, 4);
            } else {
                func_84147228(23, 0, 0, 7, 0);
                func_84147228(23, 0, 0, 11, 2);
            }
            func_84147228(23, 0, 0, 4, 4);
        }
        if (sBattleTimeLimitReached != 0) {
            Announcer_UpdateBattleState(0);
            Battle_JudgeTimeUpWinner();
            Audio_PlayBattleSfx(52, 0, 0);
            Battle_StartEndSequence(sBattleContext->winnerSide, 104);
        } else {
            if (sSideSelectionStates[0].menuPhase == 12 && sSideSelectionStates[1].menuPhase == 12) {
                func_84147228(29, 0, 0, 10, 120);
                func_84147228(29, 0, 0, 4, 4);
            }
            sBattlePhase = 5;
        }
        break;
    case 3:
        if (sSideSelectionStates[0].uiReady == 0 || sSideSelectionStates[1].uiReady == 0)
            break;
        sBattleCompletedTurns++;
        Announcer_UpdateBattleState(0);
        sBattleSnapshotQueue.active.duration = 0;
        sBattleSnapshotQueue.active.enabled = 0;
        if (sIdleCameraStep < 2)
            sIdleCameraStep = 2;
        BattleThread_SendSyncMessage((OSMesg)0x4B495054);
        break;
    case 5:
        if (sSideSelectionStates[0].menuPhase < 11 && ((u8 *)sBattleTeams[0])[1178] != 0 && sBattleComControlEnabled[0] != 0)
            func_84148650(0);
        if (sSideSelectionStates[1].menuPhase < 11 && ((u8 *)sBattleTeams[1])[1178] != 0 && sBattleComControlEnabled[1] != 0)
            func_84148650(1);
        if (sBattleTimerState[0].flags & 2) {
            sBattleTurnTimerExpired = 0;
            sBattleTimerState[0].turnElapsed = sBattleTimerState[0].elapsed % Display_GetRefreshRate();
            for (i = 0; i != 2; i++) {
                if (sSideSelectionStates[i].menuPhase < 11) {
                    func_84147228(22, (u8)i, 0, 10, 0);
                    func_84147228(22, (u8)i, 0, 4, 4);
                }
            }
        }
        if (sBattleTimerState[0].flags & 1) {
            func_84147228(21, 0, 0, 10, 0);
            func_84147228(21, 0, 0, 4, 4);
        }
        Audio_PlayBattleSfx(39, 0, 0);
        sBattlePhase = 1;
        break;
    case 7:
        if (sSideSelectionStates[0].uiReady != 0 && sSideSelectionStates[1].uiReady != 0)
            sBattleLoopRunning = 0;
        break;
    case 8:
        func_8410A6A4();
        break;
    }
}
extern s32 Display_GetRefreshRate(void);
extern u8 func_80002014(void);
extern s32 sBattleTimeLimitReached;

/* Updates match and turn countdown timers, sets warning colors (green/yellow/red), plays tick cues, and flags expiry. */
s32 Battle_UpdateTimers(void) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;

    if ((sBattleTimerFlags & 3) && !(sBattleTimerFlags & 4)) {
        sBattleTimerState[0].elapsed = func_80002014() + sBattleTimerState[0].elapsed;
        sBattleTimerState[0].turnElapsed = func_80002014() + sBattleTimerState[0].turnElapsed;
        sp2C = sBattleTimerState[0].totalTimeLimit - (s32)sBattleTimerState[0].elapsed;
        sp28 = sBattleTimerState[0].turnTimeLimit - sBattleTimerState[0].turnElapsed;
        if (sp2C < 0) {
            sp2C = 0;
            sBattleTimeLimitReached = 1;
        }
        if ((Display_GetRefreshRate() * 0xA) < sp28) {
            func_84147228(0x16, 0U, 0, 3, 0);
            func_84147228(0x16, 1U, 0, 3, 0);
        } else if ((Display_GetRefreshRate() * 3) < sp28) {
            func_84147228(0x16, 0U, 0, 3, 1);
            func_84147228(0x16, 1U, 0, 3, 1);
        } else {
            func_84147228(0x16, 0U, 0, 3, 2);
            func_84147228(0x16, 1U, 0, 3, 2);
        }
        if (sp28 < 0) {
            sp28 = 0;
            sBattleTurnTimerExpired = 1;
        }
        if ((u32)sBattleTurnTimeLimit < (u32)sp28) {
            sp28 = sBattleTurnTimeLimit;
        }
        sp24 = ((s32)(sp2C * 0x64) / Display_GetRefreshRate()) + 0x63;
        sp20 = ((s32)(sp28 * 0x64) / Display_GetRefreshRate()) + 0x63;
        if (*sBattleDemoMode == 0) {
            if ((func_841484CC(0x15, 0, 0, 1) == 0) && ((sp24 / 100) != (func_84148494(0x15, 0, 0) / 100U))) {
                Audio_PlayBattleSfx(0x32, 0, 0);
            }
            if (((func_841484CC(0x16, 0, 0, 1) == 0) || (func_841484CC(0x16, 1, 0, 1) == 0)) &&
                (func_84148494(0x16, 0, 0) != 0)) {
                if ((sp20 / 100) != (func_84148494(0x16, 0, 0) / 100U)) {
                    Audio_PlayBattleSfx(0x33, sp20 / 100, 0);
                }
            }
        }
        sBattleElapsedSeconds = (s16)((u32)sBattleElapsedFrames / Display_GetRefreshRate());
        func_84147228(0x15, 0U, 0, 7, sp24);
        func_84147228(0x16, 0U, 0, 7, sp20);
        func_84147228(0x16, 1U, 0, 7, sp20);
    }
}
/* Returns a pointer to the active BattleSnapshot's battle narration text block (D_84199DE8). */
u8 *BattleSnapshot_GetActiveTextBlock(void) { return sActiveSnapshotTextBlock; }
/* Returns a pointer to the active BattleSnapshot's trainer dialogue string and portrait metadata (D_84199F76). */
u8 *BattleSnapshot_GetActiveDialogue(void) { return &sActiveTextDurationAndDialogue[2]; }

/* Returns the controller port (0..3) assigned to side arg0 and trainer sub-slot arg1 for HUD palette coloring. */
u8 BattleHud_GetSideControllerPort(u8 arg0, u8 arg1) {
    return sSide0ControllerPort0[arg0 * 24 + arg1];
}
/* Returns a pointer to side arg0's 24-byte BattleSideDisplayState (HP, status, species, illegal-move flags). */
u8 *BattleHud_GetSideDisplayState(u8 arg0) { return sSideDisplayStates + arg0 * 24; }
/* Sets side arg0's uiReady flag (0 while blocking HUD animations run, 1 when idle). */
void BattleSelection_SetSideUiReady(u8 arg0, s32 arg1) { sSide0UiReady[arg0 * 24] = arg1; }
extern void Battle_StartEndSequence(u8, u16);
/* Called by the battle logic thread on KO victory or double-KO draw to start end presentation and block. */
void Battle_SignalBattleEnd(u8 arg0) {
    sBattleContext->winnerSide = arg0;
    if (((unk_D_84195200 *)sBattleActivePartyMons[0])->unk_26 != 0 || ((unk_D_84195200 *)sBattleActivePartyMons[1])->unk_26 != 0) {
        Battle_StartEndSequence(arg0, 0x67);
    } else {
        Battle_StartEndSequence(arg0, 0x69);
    }
    BattleThread_WaitSyncMessage();
}
/* Returns side arg0's current smoothly interpolated displayed HP float. */
f32 BattleHud_GetDisplayedHp(u8 arg0) { return *(f32 *)(sSide0DisplayedHp + arg0 * 24); }
#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

M2C_UNK BgStage_AdvanceFrame();   /* extern */
M2C_UNK func_800088DC();   /* extern */
M2C_UNK Announcer_PlayBattleOpening();   /* extern */
M2C_UNK Game_ReadInputs();   /* extern */
M2C_UNK func_8410A608();   /* extern */
M2C_UNK func_8410A884();   /* extern */
M2C_UNK func_8410A9B4();   /* extern */
M2C_UNK Battle_UpdateTimers();   /* extern */
M2C_UNK func_84145BA0(u8); /* extern */
M2C_UNK func_8414605C();   /* extern */
M2C_UNK func_841482BC();   /* extern */

extern s32 sBattleLoopRunning;
extern s32 sBattleHudRenderEnabled;

/* Main per-frame battle loop coordinating input, timers, HUD animations, 3D scene, snapshots, and demo/replay exits. */
void Battle_MainLoop(void) {
    s32 var_s7;

    var_s7 = 0;
    if (sBattleContext->replayMode == 2) {
        func_84147228(0x19, 0U, 0, 5, 3);
    }
    if (*sBattleDemoMode != 0) {
        func_84147228(0x1A, 0U, 0, 5, 3);
    } else {
        BattleSnapshot_InitCurrentHeader(0U, 0x65U);
        func_84136CA8();
    }
    func_84147228(0x18, 0U, 0, 7, 1);
    BattleThread_Start();
    if (*sBattleDemoMode != 0) {
        sBattlePhase = 1;
    } else {
        sBattleSnapshotQueue.records[sBattleSnapshotQueue.writeIndex - 1].enabled = 0;
    }
    func_84147228(1, 0U, 0, 0xF, 0);
    func_84147228(1, 1U, 0, 0xF, 0);
    do {
        Game_ReadInputs();
        Battle_UpdateTimers();
        if ((s32)sBattleInputLockoutFrames > 0) {
            sBattleInputLockoutFrames -= 1;
        }
        func_841482BC();
        Battle_UpdatePhase();
        if (var_s7 == 0) {
            var_s7 = 1;
            Announcer_PlayBattleOpening();
        }
        if ((sBattlePhase != 8) && (sBattleSceneRenderEnabled != 0)) {
            func_8410A608();
        }
        if (sBattlePhase != 8) {
            BattleSnapshot_UpdatePump();
        }
        BattleSnapshot_UpdateDisplay();
        BattleSnapshot_AdvanceSideChanges();
        BattleSnapshot_ClearFrameFlags();
        func_800088DC();
        if (sBattleSceneRenderEnabled != 0) {
            func_8410A884();
        } else {
            Battle_RenderBlankFallback();
        }
        switch (sBattlePhase) {
        case 8:
            func_8410A9B4();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            if (sBattleHudRenderEnabled != 0) {
                func_84145BA0(*sBattleDemoMode);
            }
            break;
        case 6:
            func_8414605C();
            break;
        }
        BgStage_AdvanceFrame();
        if ((*sBattleDemoMode != 0) && (sBattleInputLockoutFrames == 0) && (sBattlePhase != 7) &&
            (M2C_FIELD(D_80087200, u16 *, 8) & 0xD000)) {
            Battle_StartExitFadeOut(0x14U);
        }
        if ((sBattleContext->replayMode == 2) && (sBattleInputLockoutFrames == 0) && (sBattlePhase != 7) &&
            (M2C_FIELD(D_80087200, u16 *, 8) & 0x1000)) {
            Battle_StartExitFadeOut(0x14U);
            sBattleReplayAborted = 1;
        }
    } while (sBattleLoopRunning != 0);
    BattleThread_Destroy();
}
extern void _bcopy(void *, void *, s32);
extern s32 func_80064728(void *);
extern u8 Pokemon_GetType1(u8);
extern u8 Pokemon_GetType2(u8);
extern ColorAdjustment Model_ComputeNicknameColorVariant(u8 *);
extern void _bzero(void *, s32);
/* Initializes a 0x54-byte active battler record from a party Pokémon (species, types, moves, PP, stats, stages=7, color). */
void Battle_InitActiveMonFromParty(u8 *arg0, u8 *arg1) {
    u8 i;
    _bzero(arg0, 0x54);
    arg0[0] = arg1[0];
    *(u16 *)(arg0 + 0x2C) = func_80064728(arg1);
    arg0[1] = Pokemon_GetType1(arg0[0]);
    arg0[2] = Pokemon_GetType2(arg0[0]);
    _bcopy(arg1 + 2, arg0 + 5, 4);
    _bcopy(arg1 + 0x18, arg0 + 9, 4);
    *(u16 *)(arg0 + 0x2E) = *(u16 *)(arg1 + 0x16);
    _bcopy(arg1 + 0x2A, arg0 + 0x32, 0xA);
    _bcopy(arg1 + 0x2A, arg0 + 0x3C, 0xA);
    for (i = 0; i < 7; ++i)
        *(arg0 + i + 0x1E) = 7;
    *(ColorAdjustment *)(arg0 + 0x50) = Model_ComputeNicknameColorVariant(arg1);
}

extern u8 Move_GetBasePp(u8);
extern s32 Pokemon_ExpForLevel(s32, u16);
extern s32 Pokemon_GetSpeciesName(u8);
extern s8 *HAL_Strcpy(s8 *, s8 *);
extern void Pokemon_RecalcStats(u8 *);
/* Populates a 6-Pokémon Lv.100 debug fallback team with descending moves (251..), max StatExp, and OT 'Satoru'. */
void BattleParty_InitializeFallbackTeam(u8 arg0) {
    struct Label7 {
        u8 bytes[7];
    };
    u8 *data;
    s32 i;
    s32 j;

    sBattleTeams[arg0] = ((u8(*)[1248])sBattleContext)[arg0];
    ((u8 *)sBattleTeams[arg0])[2] = 1;
    ((u8 *)sBattleTeams[arg0])[7] = 6;
    ((u8 *)sBattleTeams[arg0])[8] = 3;
    ((u8 *)sBattleTeams[arg0])[9] = 3;
    ((u8 *)sBattleTeams[arg0])[3] = 3;
    for (i = 0; i < 6; i++) {
        sBattleActivePartyMons[arg0] = (u8 *)sBattleTeams[arg0] + i * 88 + 24;
        sBattleActivePartyMons[arg0][0] = arg0 * 3 + i + 6;
        for (j = 0; j < 4; j++) {
            sBattleActivePartyMons[arg0][j + 2] = 251 - arg0 * 24 - i * 4 - j;
            sBattleActivePartyMons[arg0][j + 24] = Move_GetBasePp(sBattleActivePartyMons[arg0][j + 2]);
        }
        sBattleActivePartyMons[arg0][29] = 100;
        ((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_08 = Pokemon_ExpForLevel(sBattleActivePartyMons[arg0][0], sBattleActivePartyMons[arg0][29]);
        ((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_0C = 0xFFFF;
        ((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_0E = 0xFFFF;
        ((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_10 = 0xFFFF;
        ((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_12 = 0xFFFF;
        ((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_14 = 0xFFFF;
        ((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_16 = Math_NextLcg() & 0xFFFF;
        sBattleActivePartyMons[arg0][28] = 255;
        data = (u8 *)Pokemon_GetSpeciesName(sBattleActivePartyMons[arg0][0]);
        HAL_Strcpy((s8 *)(sBattleActivePartyMons[arg0] + 52), (s8 *)data);
        *(struct Label7 *)(sBattleActivePartyMons[arg0] + 64) = *(struct Label7 *)sFallbackTrainerOtName;
        Pokemon_RecalcStats(sBattleActivePartyMons[arg0]);
        ((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_26 = ((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_28;
    }
    data = (u8 *)sBattleTeams[arg0];
    sBattleActivePartyMons[arg0] = data + 24;
    sBattleActiveMons[arg0] = data + 1080;
}
extern void GbSave_LoadMainSaveBuffer(s32);
extern u8 *Deck_Open(s32, s32, s32, s32);
extern s32 Deck_ReadEntries(u8 *, s32, u8 *);
extern s32 Deck_Close(u8 *);
extern void BattleParty_InitializeFallbackTeam(u8);
extern void *sBattleTeams[];
/* Loads up to 6 party Pokémon from the Game Boy Transfer Pak save on port arg0, falling back to BattleParty_InitializeFallbackTeam if empty. */
void Battle_LoadPlayerDeck(u8 arg0) {
    struct Team {
        u8 bytes[1248];
    };
    u8 *handle;
    s32 value;

    value = arg0;
    sBattleTeams[arg0] = ((struct Team *)sBattleContext)[arg0].bytes;
    sBattleActivePartyMons[arg0] = (u8 *)sBattleTeams[arg0] + 24;
    sBattleActiveMons[arg0] = (u8 *)sBattleTeams[arg0] + 1080;
    GbSave_LoadMainSaveBuffer(value);
    handle = Deck_Open(32, value, 0, 0);
    ((u8 *)sBattleTeams[arg0])[2] = 1;
    value = Deck_ReadEntries((u8 *)sBattleTeams[arg0] + 24, 6, handle);
    ((u8 *)sBattleTeams[arg0])[7] = value;
    if (((u8 *)sBattleTeams[arg0])[7] == 0) {
        BattleParty_InitializeFallbackTeam(arg0);
    } else {
        ((u8 *)sBattleTeams[arg0])[8] = ((u8 *)sBattleTeams[arg0])[7];
        ((u8 *)sBattleTeams[arg0])[9] = ((u8 *)sBattleTeams[arg0])[8];
        ((u8 *)sBattleTeams[arg0])[3] = ((u8 *)sBattleTeams[arg0])[8];
    }
    Deck_Close(handle);
}
/* Binds controller pointers, resets per-side selection states, and updates HUD widget sub-indices and colors. */
void Battle_InitializeSideDisplayStates(void) {
    s32 i;
    u8 side;
    u8 *state;
    u8 *team;
    u8(*inputs)[40];
    for (inputs = (u8(*)[40])D_800CE060, i = 0; i < 2; i++) {
        state = ((u8 *)sSideSelectionStates) + i * 24;
        team = (u8 *)sBattleTeams[i];
        *(void **)(state + 0) = inputs[state[10]];
        *(void **)(state + 4) = inputs[state[11]];
        state[13] = 1;
        state[14] = 1;
        state[15] = 10;
        state[8] = 0;
        state[12] = 1;
        if (team[2] == 2 && team[10] >= team[3]) {
            state[9] = 1;
        } else {
            state[9] = 0;
        }
        side = i;
        func_84147228(1, side, 0, 8, state[9]);
        func_84147228(1, side, 0, 3, 0);
        func_84147228(0, side, 0, 8, state[9]);
        func_84147228(0, side, 0, 3, 0);
        func_84147228(2, side, 0, 8, state[9]);
        func_84147228(2, side, 0, 3, 0);
        func_84147228(10, side, 0, 8, state[9]);
        func_84147228(10, side, 0, 3, 0);
        func_84147228(14, side, 0, 8, state[9]);
        func_84147228(14, side, 0, 3, 0);
        func_84147228(15, side, 0, 8, state[9]);
        func_84147228(15, side, 0, 3, 0);
        func_84147228(28, side, 0, 8, state[9]);
        func_84147228(28, side, 0, 3, 0);
    }
}
#include "color_adjustment.h"
#include "3280.h"
#include "fragments/demo_battle_driver/fragment86.h"
/* Zeroes the 0x4D84-byte snapshot queue and seeds the active snapshot's initial side appearance fields. */
void BattleSnapshot_InitializeBuffer(void) {
    s32 i;

    _bzero(&sBattleSnapshotQueue, sizeof(sBattleSnapshotQueue));
    for (i = 0; i < 2; i++) {
        u8 **left = &sBattleActiveMons[i];
        u8 **right = &sBattleActivePartyMons[i];
        u8 *fields = sActiveSnapshot + i * 16;
        u8 *colors = sActiveSnapshotSide0Color + i * 16;
        *(u16 *)(fields + 0xC) = *(u16 *)(*(u8 **)left + 0x2C);
        *(u16 *)(fields + 0xE) = 1;
        *(u16 *)(fields + 0x10) = 0;
        *(u16 *)(fields + 0x14) = *(u16 *)(*(u8 **)right + 0x16);
        *(ColorAdjustment *)(colors) = *(ColorAdjustment *)((u8 *)*(u32 *)left + 0x50);
    }
}
extern BattleSideSelectionState sSideSelectionStates[2];
extern s32 GbSave_GetPresentPortMask(void);
extern void Battle_LoadPlayerDeck(u8);
extern void BattleParty_InitializeFallbackTeam(u8);
extern void BattleHud_InitSideDisplayState(u8, u8 *);
extern void Announcer_AttachBattleState(void *);
extern s32 Display_GetRefreshRate(void);
extern void *sBattleTeams[];
/* Initializes all battle runtime state: teams, active battlers, display states, snapshots, legality, announcer, COM, timers, replay, and battle thread. */
void Battle_InitState(s32 arg0, u8 *arg1) {
    u8 i;
    u8 j;
    struct BattleName {
        u8 bytes[8];
    };
    struct PartyRow {
        u8 bytes[88];
    };
    struct Team {
        u8 header[24];
        struct PartyRow rows[12];
        u8 tail[168];
    };

    sBattlePhase = 2;
    D_84195279 = 2;
    sIdleCameraStep = 2;
    sBattleTurnNumber = 0;
    sBattleDemoTeamsGenerated = 0;
    sBattleReplayAborted = 0;
    sBattleContext = (void *)arg1;
    if (sBattleContext != NULL) {
        sBattleDemoMode[0] = sBattleContext->demoMode;
        sBattleCompletedTurns = 0;
        if (sBattleContext->teams[0].trainerType == 0) {
            if (sBattleDemoMode[0] != 0) {
                Teams_GenerateLevel100_fragment86(sBattleContext, arg0);
                sBattleDemoTeamsGenerated = 1;
            } else {
                main_pool_push_state(0x504D4C44);
                for (i = 0; i < 2; i++) {
                    if (GbSave_GetPresentPortMask() & (1 << i)) {
                        Battle_LoadPlayerDeck(i);
                    } else {
                        BattleParty_InitializeFallbackTeam(i);
                    }
                }
                main_pool_pop_state(0x504D4C44);
            }
            for (i = 0; i < 2; i++) {
                sBattleTeams[i] = &((struct Team *)sBattleContext)[i];
                ((u8 *)sBattleTeams[i])[10] = 0;
                sBattleActivePartyMons[i] = (u8 *)sBattleTeams[i] + 24;
                sBattleActiveMons[i] = (u8 *)sBattleTeams[i] + 1080;
                ((u8 *)sBattleTeams[i])[1178] = 0;
            }
            *(struct BattleName *)((u8 *)sBattleTeams[0] + 1164) = *(struct BattleName *)sDefaultSide0TrainerName;
            *(struct BattleName *)((u8 *)sBattleTeams[1] + 1164) = *(struct BattleName *)sDefaultSide1TrainerName;
            sSideSelectionStates[0].controllerPort0 = 0;
            sSideSelectionStates[1].controllerPort0 = 1;
            sSideSelectionStates[0].controllerPort1 = 2;
            sSideSelectionStates[1].controllerPort1 = 3;
        } else {
            sBattleTeams[0] = sBattleContext;
            sBattleTeams[1] = &((struct Team *)sBattleContext)[1];
            sBattleActivePartyMons[0] = ((struct Team *)sBattleTeams[0])->rows[((u8 *)sBattleTeams[0])[10]].bytes;
            sBattleActivePartyMons[1] = ((struct Team *)sBattleTeams[1])->rows[((u8 *)sBattleTeams[1])[10]].bytes;
            sBattleActiveMons[0] = (u8 *)sBattleTeams[0] + 1080;
            sBattleActiveMons[1] = (u8 *)sBattleTeams[1] + 1080;
            sSideSelectionStates[0].controllerPort0 = ((u8 *)sBattleTeams[0])[4];
            sSideSelectionStates[0].controllerPort1 = ((u8 *)sBattleTeams[0])[5];
            sSideSelectionStates[1].controllerPort0 = ((u8 *)sBattleTeams[1])[4];
            sSideSelectionStates[1].controllerPort1 = ((u8 *)sBattleTeams[1])[5];
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < ((u8 *)sBattleTeams[i])[7]; j++) {
                ((struct Team *)sBattleTeams[i])->rows[j].bytes[36] = 0;
            }
        }
        Battle_InitActiveMonFromParty(sBattleActiveMons[0], sBattleActivePartyMons[0]);
        Battle_InitActiveMonFromParty(sBattleActiveMons[1], sBattleActivePartyMons[1]);
        BattleHud_InitSideDisplayState(0, sBattleActivePartyMons[0]);
        BattleHud_InitSideDisplayState(1, sBattleActivePartyMons[1]);
        Battle_InitializeSideDisplayStates();
        BattleSnapshot_InitializeBuffer();
        Battle_ScanIllegalPartyMoves();
        Announcer_AttachBattleState(sBattleContext);
        sBattleComControlEnabled[0] = 1;
        sBattleComControlEnabled[1] = 1;
        sIdleCameraActive = 0;
        func_84148680();
        if (sBattleDemoMode[0] != 0) {
            sBattleContext->battleTimerMinutes = 7;
            sBattleContext->turnTimerSeconds = 7;
        }
        if (sBattleContext->battleTimerMinutes != 0) {
            sBattleTimerState[0].flags |= 1;
        }
        if (sBattleContext->turnTimerSeconds != 0) {
            sBattleTimerState[0].flags |= 2;
        }
        sBattleTimerState[0].flags |= 4;
        sBattleTimerState[0].totalTimeLimit = sBattleContext->battleTimerMinutes * Display_GetRefreshRate() * 60;
        sBattleTimerState[0].turnTimeLimit = sBattleContext->turnTimerSeconds * Display_GetRefreshRate();
        sBattleTimerState[0].elapsed = 0;
        sBattleTimerState[0].turnElapsed = 0;
        sBattleTimerState[0].totalTimeLimitSeconds = sBattleContext->battleTimerMinutes * 60;
        if (sBattleContext->replayMode != 2) {
            *(u32 *)sBattleContext->replayBuffer = osGetCount();
        }
        if (sBattleContext->replayMode == 1) {
            HAL_Memset((u8 *)sBattleContext->replayBuffer + 4, 0xFF, 103);
        }
        BattleThread_Create();
    }
}
#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

M2C_UNK Asset_LoadToSegment(u32, M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK Gfx_FreeDisplayListBuffers();                            /* extern */
M2C_UNK Gfx_InitDisplayListBuffers(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK StageFade_StartFromOpaque(M2C_UNK);                      /* extern */
s32 func_800082E0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK StageContext_Activate(s32);                                      /* extern */
M2C_UNK StageContext_Deactivate();                                         /* extern */
M2C_UNK Audio_FadeOutAllForStage(M2C_UNK);                                  /* extern */
M2C_UNK func_80047610();                                         /* extern */
M2C_UNK ResourceManager_Init(M2C_UNK);                                  /* extern */
M2C_UNK func_8004C398();                                         /* extern */
M2C_UNK func_8410AA18(s32, s32, u8 *);                           /* extern */
void Battle_InitState(s32, u8 *);                                /* extern */
M2C_UNK func_8414831C(u8);                                       /* extern */
M2C_UNK main_pool_pop_state(M2C_UNK);                            /* extern */
M2C_UNK main_pool_push_state(M2C_UNK);                           /* extern */
extern M2C_UNK D_1000000;
extern M2C_UNK D_446E30;
extern M2C_UNK D_447D00;

/* Top-level entry point for fragment79 (battle_engine): initializes graphics/archives/battle state, runs Battle_MainLoop, and tears down. */
u8 Battle_Entry(s32 arg0, s32 arg1) {
    s32 sp24;

    main_pool_push_state(0x504D4254);
    Gfx_InitDisplayListBuffers(0x20000, 0);
    sp24 = func_800082E0(0, 1, 3, 1, 2, 1);
    Asset_LoadToSegment((u32)((s32)&D_1000000 & 0x0F000000) >> 0x18, &D_446E30, &D_447D00, 0);
    ResourceManager_Init(0x43);
    Battle_InitState(arg0, arg1);
    func_8410AA18(sp24, arg0, sActiveSnapshot);
    func_8414831C(*sBattleDemoMode);
    BattleDialogue_InitAllSides();
    StageContext_Activate(sp24);
    StageFade_StartFromOpaque(0xA);
    sBattleInputLockoutFrames = 0xA;
    Battle_MainLoop();
    StageContext_Deactivate();
    Audio_FadeOutAllForStage(4);
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x504D4254);
    return sBattleReplayAborted;
}
