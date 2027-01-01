#include "global.h"
#include "fragment79.h"
#include "4CC20.h"
#include "638E0.h"
#include "63CF0.h"
#include "641E0.h"
#include "6AA80.h"

/* Existing retail debug literal immediately preceding this TU's early tables. */
const char D_8418AD80[] = "SendFightThread\n";

extern StatStageMultiplier sAccuracyStageMultipliers[];
// Apply accuracy and inverse evasion stages, flooring each result at one.
// The u16 working value preserves the retail product and quotient truncations.
void Battle_ApplyAccuracyEvasionStages(u8 *accuracy, u8 accuracy_stage, u8 evasion_stage) {
    u16 scaled_accuracy;

    scaled_accuracy = *accuracy;
    scaled_accuracy *= sAccuracyStageMultipliers[(u8)(accuracy_stage - 1)].multiplier;
    scaled_accuracy /= sAccuracyStageMultipliers[(u8)(accuracy_stage - 1)].divisor;
    if (scaled_accuracy == 0) {
        scaled_accuracy = 1;
    }
    scaled_accuracy *= sAccuracyStageMultipliers[(u8)(13 - evasion_stage)].multiplier;
    scaled_accuracy /= sAccuracyStageMultipliers[(u8)(13 - evasion_stage)].divisor;
    if (scaled_accuracy == 0) {
        scaled_accuracy = 1;
    }
    if (scaled_accuracy >= 256) {
        scaled_accuracy = 255;
    }
    *accuracy = scaled_accuracy;
}

/* mkdraft:BattleDamage_ComputeFlailReversalPower begin */

/* Computes Flail and Reversal base power (20..200) by scaling HP ratio by 48 and scanning threshold table sFlailReversalPowerTable. */
u8 BattleDamage_ComputeFlailReversalPower(u16 numerator, u16 denominator) {
    s32 scaled = (numerator * 48) / denominator;
    s32 index = 0;
    do {
        if (sFlailReversalPowerTable[index * 2] >= scaled) {
            break;
        }
        index++;
    } while (sPresentOutcomeTable != &sFlailReversalPowerTable[index * 2]);
    return sFlailReversalPowerTable[index * 2 + 1];
}
/* mkdraft:BattleDamage_ComputeFlailReversalPower end */

/* Builds a status-aware snapshot header for a user-side idle or failed action (command 4 sleep, 2 frozen, 3 normal). */
void BattleSnapshot_BuildUserActionFailHeader(u8 arg0) {
    if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_SLEEP_MASK) {
        BattleSnapshot_BuildCurrentHeader(arg0, 4);
    } else if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_FREEZE) {
        BattleSnapshot_BuildCurrentHeader(arg0, 2);
    } else {
        BattleSnapshot_BuildCurrentHeader(arg0, 3);
    }
}

/* Sets move ID and builds a status-aware target hit-reaction header (0xB sleep, 0xD frozen, 0xA normal), flagging Substitute if sBattleSubstituteHitState is nonzero. */
void BattleSnapshot_BuildTargetHitHeader(u8 arg0, u8 arg1) {
    BattleSnapshot_SetCurrentMoveId(arg1);
    if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_SLEEP_MASK) {
        BattleSnapshot_BuildCurrentHeader(arg0, 0xB);
    } else if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_FREEZE) {
        BattleSnapshot_BuildCurrentHeader(arg0, 0xD);
    } else {
        BattleSnapshot_BuildCurrentHeader(arg0, 0xA);
    }
    if (sBattleSubstituteHitState != 0) {
        BattleSnapshot_SetCurrentSideFlags(arg0, BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE);
    }
}

/* Sets move ID and hit result 1 (miss/fail) on current and bookmarked slot 0, then builds a status-aware miss header (0x13 sleep, 0x12 frozen, 0x11 normal). */
void BattleSnapshot_BuildTargetMissHeader(u8 arg0, u8 arg1) {
    BattleSnapshot_SetCurrentMoveId(arg1);
    BattleSnapshot_SetCurrentHitResult(1);
    BattleSnapshot_SetBookmarkedHitResult(0, 1);
    if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_SLEEP_MASK) {
        BattleSnapshot_BuildCurrentHeader(arg0, 0x13);
    } else if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_FREEZE) {
        BattleSnapshot_BuildCurrentHeader(arg0, 0x12);
    } else {
        BattleSnapshot_BuildCurrentHeader(arg0, 0x11);
    }
    if (sBattleSubstituteHitState != 0) {
        BattleSnapshot_SetCurrentSideFlags(arg0, BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE);
    }
}

/* Sets move ID to Destiny Bond (0xC2) and builds snapshot header command 0x55 for the Destiny Bond KO reaction. */
void BattleSnapshot_BuildDestinyBondKoHeader(u8 arg0) {
    BattleSnapshot_SetCurrentMoveId(0xC2);
    BattleSnapshot_BuildCurrentHeader(arg0, 0x55);
}

/* Appends critical-hit text (41) and queues trainer dialogue events 3/4 when sBattleDisplayCritResult is 1, or appends OHKO text (62) when 2. */
void BattleSnapshot_AppendCritOrOhkoMessage(u8 arg0) {
    u8 other = 1 - arg0;

    switch (sBattleDisplayCritResult) {
    case 1:
        BattleSnapshot_SetCurrentTextMeta(arg0, -1);
        BattleSnapshot_AppendCurrentText(41);
        BattleDialogue_ArmEvent(arg0, 4);
        BattleDialogue_ArmEvent(other, 3);
        if (BattleSnapshot_TryQueueCurrentDialogue(other, -1, 60, 3, 0) == 0) {
            func_8004C54C(26, sBattleActivePartyMons[arg0]->nickname);
            func_8004C54C(28, sBattleActivePartyMons[other]->nickname);
            BattleSnapshot_TryQueueCurrentDialogue(arg0, -1, 60, 4, 0);
            func_8004C54C(26, sBattleActivePartyMons[other]->nickname);
            func_8004C54C(28, sBattleActivePartyMons[arg0]->nickname);
        }
        break;
    case 2:
        BattleSnapshot_SetCurrentTextMeta(arg0, -1);
        BattleSnapshot_AppendCurrentText(62);
        break;
    }
}

extern u8 sBattleDisplayCritResult, sBattleDisplayEffectiveness;
/* Appends super-effective (0x25) or not-very-effective (0x44) text based on cached effectiveness sBattleDisplayEffectiveness unless the hit was an OHKO. */
void BattleSnapshot_AppendEffectivenessMessage(u8 arg0) {
    if (sBattleDisplayCritResult != 2) {
        if (sBattleDisplayEffectiveness >= 0xB) {
            BattleSnapshot_SetCurrentTextMeta(arg0, -1);
            BattleSnapshot_AppendCurrentText(0x25);
        } else if (sBattleDisplayEffectiveness < 0xA) {
            BattleSnapshot_SetCurrentTextMeta(arg0, -1);
            BattleSnapshot_AppendCurrentText(0x44);
        }
    }
}

/* Appends Endure survival text (0x62) when sBattleSurvivalTrigger is 1, or Focus Band text (0x86) with defender held item name when 2. */
void BattleSnapshot_AppendEndureOrBandMessage(u8 arg0) {
    switch (sBattleSurvivalTrigger) {
    case 1:
        BattleSnapshot_SetCurrentTextMeta(arg0, -1);
        BattleSnapshot_AppendCurrentText(0x62);
        break;
    case 2:
        BattleSnapshot_SetCurrentTextMeta(arg0, -1);
        func_8004C54C(0x2A, Item_GetName(sBattleDefenderHeldItem));
        BattleSnapshot_AppendCurrentText(0x86);
        break;
    }
}

/* Appends the Substitute took-damage message (0x7D) when sBattleSubstituteHitState indicates a Substitute absorbed the attack. */
void BattleSnapshot_AppendSubstituteHitMessage(u8 arg0) {
    if (sBattleSubstituteHitState == 0) return;
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    BattleSnapshot_AppendCurrentText(0x7D);
}

extern void BattleSnapshot_AdvanceWriteSlot(void);
/* Queues Substitute break text (0x7B), header 0x27, bookmark slot 3, and snapshot advance when sBattleSubstituteHitState equals 2. */
void BattleSnapshot_QueueSubstituteBreak(u8 arg0) {
    if (sBattleSubstituteHitState == 2) {
        BattleSnapshot_SetCurrentTextMeta(arg0, -1);
        BattleSnapshot_AppendCurrentText(0x7B);
        BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
        BattleSnapshot_BuildCurrentHeader(arg0, 0x27);
        BattleSnapshot_BookmarkWriteSlot(3);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Maps crit/OHKO, type effectiveness, and trapping/effect-0x75 overrides to a snapshot hit-result code (0..5) for current and bookmarked slot 0. */
void BattleSnapshot_UpdateCurrentHitResult(void) {
    if (sBattleDisplayCritResult == 1 || sBattleDisplayCritResult == 2) { BattleSnapshot_SetCurrentHitResult(4); BattleSnapshot_SetBookmarkedHitResult(0, 4); }
    else if (sBattleDisplayEffectiveness >= 0xB) { BattleSnapshot_SetCurrentHitResult(3); BattleSnapshot_SetBookmarkedHitResult(0, 3); }
    else if (sBattleDisplayEffectiveness < 0xA) { BattleSnapshot_SetCurrentHitResult(2); BattleSnapshot_SetBookmarkedHitResult(0, 2); }
    else { BattleSnapshot_SetCurrentHitResult(0); BattleSnapshot_SetBookmarkedHitResult(0, 0); }
    if (sBattleCurrentMoveId == 0x14 || sBattleCurrentMoveId == 0x23 || sBattleCurrentMoveId == 0x84) { BattleSnapshot_SetCurrentHitResult(5); BattleSnapshot_SetBookmarkedHitResult(0, 5); }
    if (Move_GetEffect(sBattleCurrentMoveId) == 0x75) { BattleSnapshot_SetCurrentHitResult(5); BattleSnapshot_SetBookmarkedHitResult(0, 5); }
}

/* Builds a status-aware snapshot header when transitioning to a side's turn (command 8 sleep, 9 frozen, 7 normal). */
void BattleSnapshot_BuildTurnStartHeader(u8 arg0) {
    if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_SLEEP_MASK) {
        BattleSnapshot_BuildCurrentHeader(arg0, 8);
    } else if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_FREEZE) {
        BattleSnapshot_BuildCurrentHeader(arg0, 9);
    } else {
        BattleSnapshot_BuildCurrentHeader(arg0, 7);
    }
}

/* Builds the recall/faint snapshot header (0x37 fainted, 0x1F sleep, 0x20 frozen, 0x1E normal) and marks side change kind 5. */
void BattleSnapshot_BuildSwitchOutHeader(u8 arg0) {
    BattleMon *ptr = sBattleActivePartyMons[arg0];
    if (ptr->hp == 0) {
        BattleSnapshot_BuildCurrentHeader(arg0, 0x37);
    } else if (ptr->statusCondition & STATUS_SLEEP_MASK) {
        BattleSnapshot_BuildCurrentHeader(arg0, 0x1F);
    } else if (ptr->statusCondition & STATUS_FREEZE) {
        BattleSnapshot_BuildCurrentHeader(arg0, 0x20);
    } else {
        BattleSnapshot_BuildCurrentHeader(arg0, 0x1E);
    }
    BattleSnapshot_SetCurrentSideChange(arg0, -1, 0, 5);
}

/* Builds a status-aware switch-in snapshot header for post-faint (0x29..0x2B), Baton Pass (0x38..0x3A), or normal (0x21/0x23/0x24) send-out. */
void BattleSnapshot_BuildSwitchInHeader(u8 arg0, s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_SLEEP_MASK) {
            BattleSnapshot_BuildCurrentHeader(arg0, 0x2A);
        } else if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_FREEZE) {
            BattleSnapshot_BuildCurrentHeader(arg0, 0x2B);
        } else {
            BattleSnapshot_BuildCurrentHeader(arg0, 0x29);
        }
    } else if (arg2 != 0) {
        if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_SLEEP_MASK) {
            BattleSnapshot_BuildCurrentHeader(arg0, 0x39);
        } else if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_FREEZE) {
            BattleSnapshot_BuildCurrentHeader(arg0, 0x3A);
        } else {
            BattleSnapshot_BuildCurrentHeader(arg0, 0x38);
        }
    } else {
        if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_SLEEP_MASK) {
            BattleSnapshot_BuildCurrentHeader(arg0, 0x23);
        } else if (sBattleActivePartyMons[arg0]->statusCondition & STATUS_FREEZE) {
            BattleSnapshot_BuildCurrentHeader(arg0, 0x24);
        } else {
            BattleSnapshot_BuildCurrentHeader(arg0, 0x21);
        }
    }
}

extern void BattleSnapshot_SetCurrentHitResult(s32); extern void BattleSnapshot_OrCurrentAnimFlags(u8);
/* Builds snapshot header 0x41 for self stat changes, or delegates to BattleSnapshot_BuildTargetHitHeader with anim flag 8 and hit result 5 for target stat changes. */
void BattleSnapshot_BuildStatChangeHeader(u8 arg0) {
    if (arg0 == sBattleAttackerSide) {
        BattleSnapshot_BuildCurrentHeader(arg0, 0x41);
    } else {
        BattleSnapshot_BuildTargetHitHeader(arg0, sBattleCurrentMoveId);
        BattleSnapshot_OrCurrentAnimFlags(8);
        BattleSnapshot_SetCurrentHitResult(5);
    }
}

extern s32 Species_GetName(s32);
/* Binds species names and nicknames of the acting side (slots 0x19/0x1A) and opposing side (slots 0x1B/0x1C) for text formatting. */
void BattleText_BindActiveMonNames(u8 arg0) {
    u8 other;

    func_8004C54C(0x19, Species_GetName(sBattleActiveMons[arg0]->species));
    func_8004C54C(0x1A, sBattleActivePartyMons[arg0]->nickname);
    other = 1 - arg0;
    func_8004C54C(0x1B, Species_GetName(sBattleActiveMons[other]->species));
    func_8004C54C(0x1C, sBattleActivePartyMons[other]->nickname);
}

/* Linearly searches a 0xFF-terminated byte array for a target byte, returning 1 if found or 0 otherwise. */
s32 BattleUtil_IsByteInTerminatedList(u8 arg0, u8 *arg1) {
    while (*arg1 != 0xFF) {
        if (*arg1 == arg0) {
            return 1;
        }
        arg1++;
    }
    return 0;
}

static u8 sBattleRngBuffer[10];
extern void Math_SeedLcg(u32);
extern u32 Math_NextLcg(void);
/* Seeds the LCG with a halfword-swapped seed and fills the 10-byte battle RNG buffer sBattleRngBuffer with scaled bytes under masked interrupts. */
void Battle_SeedRandomByteBuffer(u32 seed) {
    s32 i;
    const f32 byte_scale = 255.0f;

    osSetIntMask(1);
    Math_SeedLcg(((seed & 0xFFFF0000) >> 16) | ((seed & 0xFFFF) << 16));

    for (i = 0; i < 10; i++) {
        sBattleRngBuffer[i] = (u32)(((f32)Math_NextLcg() / 4294967296.0f) * byte_scale);
    }

    osSetIntMask(0x3FFF01);
}

/* Returns the next byte from the 10-byte battle RNG buffer sBattleRngBuffer, advancing every entry via x = x*5 + 1 when sBattleRngBufferIndex reaches 10. */
u8 BattleRng_NextByte(void) {
    s32 i;

    if (sBattleRngBufferIndex >= 10) {
        for (i = 0; i < 10; i++) {
            sBattleRngBuffer[i] = sBattleRngBuffer[i] * 5 + 1;
        }
        sBattleRngBufferIndex = 0;
    }
    return sBattleRngBuffer[sBattleRngBufferIndex++];
}

extern u8 sBattleRngBuffer[];
/* Returns the byte at the specified index in the 10-byte battle RNG buffer sBattleRngBuffer. */
u8 BattleRng_GetBufferByte(u8 arg0) {
    return sBattleRngBuffer[arg0];
}

/* Returns the current read index sBattleRngBufferIndex into the 10-byte battle RNG buffer. */
u8 BattleRng_GetBufferIndex(void) {
    return sBattleRngBufferIndex;
}

/* Returns 1 if the given held item's effect ID is in the consumable held-item table sConsumableHeldItemEffects, or 0 otherwise. */
s32 BattleItem_IsConsumableHeldItem(u8 arg0) {
    return BattleUtil_IsByteInTerminatedList((u8)Item_GetEffect(arg0), sConsumableHeldItemEffects);
}

/* Swaps the upper and lower 4-bit nibbles of a byte. */
u8 BattleUtil_SwapByteNibbles(u8 arg0) {
    return (arg0 << 4) | (arg0 >> 4);
}

/* Returns 1 if the move's Gen 2 type ID is 0x14 (Fire) or higher (special category), or 0 for physical types. */
s32 BattleMove_IsSpecialCategory(u8 arg0) {
    if (Move_GetType(arg0) < 0x14) return 0;
    return 1;
}

extern u8 sBattleCritFlag, sBattleAttackerSide, sBattleDefenderSide;
/* Returns 1 if damage calculation should use stage-modified stats and screens, or 0 when a critical hit ignores unfavorable stat stages. */
s32 BattleDamage_ShouldUseModifiedStats(u8 arg0) {
    if (sBattleCritFlag == 0) return 1;
    if (arg0 == 0) {
        if (sBattleActiveMons[sBattleDefenderSide]->statStages[1] < sBattleActiveMons[sBattleAttackerSide]->statStages[0]) return 1;
        return 0;
    }
    if (sBattleActiveMons[sBattleDefenderSide]->statStages[4] < sBattleActiveMons[sBattleAttackerSide]->statStages[3]) return 1;
    return 0;
}

// Loads move metadata, records its move slot, and selects its effect command stream.
// The copy includes the 0xFF terminator and is limited to the 30-byte command buffer.
void Battle_LoadMoveCommandStream(u8 move_id) {
    u8 *source;
    u8 *destination;
    u8 slot_move;
    s32 i;
    sBattleCurrentMoveId = move_id;
    sBattleCurrentMoveSlot = 0;
    sBattleCurrentMoveType = Move_GetType(sBattleCurrentMoveId);
    sBattleCurrentMovePower = Move_GetPower(sBattleCurrentMoveId);
    sBattleCurrentMoveAccuracy = Move_GetAccuracy(sBattleCurrentMoveId);
    sBattleCurrentMoveEffect = Move_GetEffect(sBattleCurrentMoveId);
    func_8004C54C(29, (s32)Move_GetName(sBattleCurrentMoveId));
    i = 0;
    source = sBattleActiveMons[sBattleAttackerSide];
    do {
        slot_move = source[5];
        if (slot_move != 0 && slot_move == sBattleCurrentMoveId) {
            sBattleCurrentMoveSlot = i;
            break;
        }
        source++;
    } while ((s32)++i < 4);
    for (destination = sBattleCommandStream, source = sMoveEffectCommandStreams[sBattleCurrentMoveEffect], i = 0xFF;;) {
        ++destination;
        destination[-1] = *source;
        if (destination[-1] == i) {
            break;
        }
        source++;
        if (destination == sBattleCommandStreamEnd) {
            break;
        }
    }
}

/* Marks the active move as called indirectly (unk_26[3] = 1) and resets the command stream cursor sBattleCommandCursor to -1 so the next iteration starts at index 0. */
void BattleCommand_RestartForCalledMove(void) {
    sBattleActiveMons[sBattleAttackerSide]->unk_26[3] = 1;
    sBattleCommandCursor = -1;
}

/* Advances command stream cursor sBattleCommandCursor forward until reaching opcode arg0 or the 0xFF stream terminator. */
void BattleCommand_SeekForwardToOpcode(u8 arg0) {
    while ((sBattleCommandStream[sBattleCommandCursor] != 0xFF) && (sBattleCommandStream[sBattleCommandCursor] != arg0)) {
        sBattleCommandCursor++;
    }
}

/* Rewinds command stream cursor sBattleCommandCursor backward to one slot before opcode arg0 so the dispatcher re-executes from arg0. */
void BattleCommand_SeekBackwardToOpcode(u8 arg0) {
    while ((sBattleCommandCursor > 0) && (arg0 != sBattleCommandStream[sBattleCommandCursor])) {
        sBattleCommandCursor--;
    }
    sBattleCommandCursor--;
}

/* Writes 0xFF terminators into the next three command stream slots after sBattleCommandCursor to halt move command execution. */
void BattleCommand_TerminateStream(void) {
    sBattleCommandStream[sBattleCommandCursor + 1] = 0xFF;
    sBattleCommandStream[sBattleCommandCursor + 2] = 0xFF;
    sBattleCommandStream[sBattleCommandCursor + 3] = 0xFF;
}

/* Scales a base stat by the stat-stage fraction in sStatStageMultipliers for stage arg2 (1..13) and clamps the result to 1..999. */
void BattleStats_ApplyStageMultiplier(u16 *arg0, u16 arg1, u8 arg2) {
    if (arg2 != 0) {
        *arg0 = (arg1 * sStatStageMultipliers[(arg2 - 1) * 2]) / sStatStageMultipliers[(arg2 - 1) * 2 + 1];
        if (*arg0 == 0) {
            *arg0 = 1;
        }
        if (*arg0 >= 1000) {
            *arg0 = 999;
        }
    }
}

/* Scales a base stat by the reciprocal stat-stage fraction in sStatStageMultipliers for stage arg2 (1..13) and clamps the result to 1..999. */
void BattleStats_ApplyInverseStageMultiplier(u16 *arg0, u16 arg1, u8 arg2) {
    if (arg2 != 0) {
        *arg0 = (arg1 * sStatStageMultipliers[(arg2 - 1) * 2 + 1]) / sStatStageMultipliers[(arg2 - 1) * 2];
        if (*arg0 == 0) {
            *arg0 = 1;
        }
        if (*arg0 >= 1000) {
            *arg0 = 999;
        }
    }
}

/* Recomputes all five modified stats (Atk..SpD) from unmodified stats and statStages, then applies paralysis speed quartering (0x40) and burn attack halving (0x10). */
void BattleStats_RecalculateAllModified(BattleMonRuntime *arg0, u8 arg1) {
    u16 flags;
    s32 i;

    i = 0;
    do {
        BattleStats_ApplyStageMultiplier(&((BattleMonRuntimeStats *)arg0)->modified[i], ((BattleMonRuntimeStats *)arg0)->unmodified[i], arg0->statStages[i]);
        i = (i + 1) & 0xFF;
    } while (i < 5);
    flags = *(u16 *)((u8 *)&arg1 - 1);
    if (!arg0) {
    }
    if (flags & STATUS_PARALYSIS) {
        arg0->modifiedSpeed >>= 2;
    }
    if (flags & STATUS_BURN) {
        arg0->modifiedAttack >>= 1;
    }
}

/* Recomputes a single modified stat (index 0..4) for a side from its unmodified stat and current stat stage. */
void BattleStats_RecalculateSingleStat(u8 arg0, u8 arg1) {
    BattleMonRuntime *base;

    base = sBattleActiveMons[arg0];
    BattleStats_ApplyStageMultiplier(&((BattleMonRuntimeStats *)base)->modified[arg1], ((BattleMonRuntimeStats *)base)->unmodified[arg1], base->statStages[arg1]);
}

/* Recomputes all five modified stats for the given battle side using its active party Pokemon's current statusCondition. */
void BattleStats_RecalculateSideStats(u8 arg0) {
    BattleStats_RecalculateAllModified(sBattleActiveMons[arg0], sBattleActivePartyMons[arg0]->statusCondition);
}

/* Checks whether a side's held berry cures its current major status (PSN/FRZ/BRN/SLP/PAR/ALL, effects 10..15), clears the status, queues cure text/animation, and consumes the item. */
s32 BattleItem_TryCureMajorStatus(u8 arg0) {
    s32 kind;
    u8 flags;

    kind = Item_GetEffect(sBattleActivePartyMons[arg0]->heldItem);
    flags = sBattleActivePartyMons[arg0]->statusCondition;
    switch (kind) {
    case 10:
        if ((flags & STATUS_POISON) == 0) {
            return 0;
        }
        break;
    case 11:
        if ((flags & STATUS_FREEZE) == 0) {
            return 0;
        }
        break;
    case 12:
        if ((flags & STATUS_BURN) == 0) {
            return 0;
        }
        break;
    case 13:
        if ((flags & STATUS_SLEEP_MASK) == 0) {
            return 0;
        }
        break;
    case 14:
        if ((flags & STATUS_PARALYSIS) == 0) {
            return 0;
        }
        break;
    case 15:
        if ((flags & (STATUS_SLEEP_MASK | STATUS_POISON | STATUS_BURN | STATUS_FREEZE | STATUS_PARALYSIS)) == 0) {
            return 0;
        }
        break;
    default:
        return 0;
    }
    BattleSnapshot_SetCurrentSideStatus(arg0, -1, 0);
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    BattleSnapshot_AppendCurrentText(72);
    BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
    if (flags & 0x20) {
        BattleSnapshot_BuildCurrentHeader(arg0, 44);
    } else if (flags & 7) {
        BattleSnapshot_BuildCurrentHeader(arg0, 29);
        BattleCom_ClearMonTrackedFlag(sBattleAttackerSide, sBattleTeams[sBattleAttackerSide]->activePartyIndex, 0x20);
    } else {
        BattleSnapshot_BuildCurrentHeader(arg0, 86);
    }
    BattleSnapshot_AdvanceWriteSlot();
    sBattleActivePartyMons[arg0]->statusCondition = 0;
    sBattleActiveMons[arg0]->unk_13[1] = 0;
    sBattleActiveMons[arg0]->subStatus5 &= (0xFFFF & ~SUBSTATUS5_TOXIC);
    sBattleActiveMons[arg0]->subStatus1 &= (0xFFFF & ~SUBSTATUS1_NIGHTMARE);
    if (kind == 15) {
        sBattleActiveMons[arg0]->subStatus3 &= (0xFFFF & ~SUBSTATUS3_CONFUSED);
    }
    BattleStats_RecalculateSideStats(arg0);
    if (BattleItem_IsConsumableHeldItem(sBattleActivePartyMons[arg0]->heldItem)) {
        sBattleActivePartyMons[arg0]->heldItem = 0;
    }
    return 1;
}

/* Checks whether a confused active Pokemon holds Bitter Berry (effect 16) or MiracleBerry (effect 15), clears confusion (subStatus3 & 0x80), queues cure text (95), and consumes the item. */
void BattleItem_TryCureConfusion(u8 arg0) {
    s32 result;

    if (sBattleActiveMons[arg0]->subStatus3 & SUBSTATUS3_CONFUSED) {
        result = Item_GetEffect(sBattleActivePartyMons[arg0]->heldItem);
        if (result == 16 || result == 15) {
            sBattleActiveMons[arg0]->subStatus3 &= ~SUBSTATUS3_CONFUSED;
            BattleSnapshot_SetCurrentTextMeta(arg0, -1);
            func_8004C54C(28, (s32)sBattleActivePartyMons[arg0]->nickname);
            func_8004C54C(42, Item_GetName(sBattleActivePartyMons[arg0]->heldItem));
            BattleSnapshot_AppendCurrentText(95);
            BattleSnapshot_BuildCurrentHeader(arg0, 86);
            BattleSnapshot_AdvanceWriteSlot();
            sBattleActivePartyMons[arg0]->heldItem = 0;
        }
    }
}

/* Returns 1 if the current move effect is a stat-lowering effect (0x12..0x18, 0x3A..0x40, 0x44..0x4A) and the target side has Mist active (subStatus4 & 2). */
s32 BattleStats_IsBlockedByMist(u8 arg0) {
    if ((s32) sBattleCurrentMoveEffect < 0x12) {
        return 0;
    }
    if ((s32) sBattleCurrentMoveEffect < 0x19) {
        return ((sBattleActiveMons[arg0]->subStatus4) & SUBSTATUS4_MIST) != 0;
    }
    if ((s32) sBattleCurrentMoveEffect < 0x3A) {
        return 0;
    }
    if ((s32) sBattleCurrentMoveEffect < 0x41) {
        return ((sBattleActiveMons[arg0]->subStatus4) & SUBSTATUS4_MIST) != 0;
    }
    if ((s32) sBattleCurrentMoveEffect < 0x44) {
        return 0;
    }
    if ((s32) sBattleCurrentMoveEffect < 0x4B) {
        return ((sBattleActiveMons[arg0]->subStatus4) & SUBSTATUS4_MIST) != 0;
    }
    return 0;
}

/* Returns 1 if a stat stage can be raised (stage < 13 and modified stat < 999) or lowered (stage >= 2 and modified stat >= 2) for the given side and stat. */
s32 BattleStats_CanModifyStage(u8 arg0, u8 arg1, u8 arg2) {
    if (arg2 == 0) {
        if (sBattleActiveMons[arg0]->statStages[arg1] >= 0xD) return 0;
        if (arg1 != 5 && arg1 != 6 && ((BattleMonRuntimeStats *)sBattleActiveMons[arg0])->modified[arg1] >= 0x3E7) return 0;
    } else {
        if (sBattleActiveMons[arg0]->statStages[arg1] < 2) return 0;
        if (arg1 != 5 && arg1 != 6 && ((BattleMonRuntimeStats *)sBattleActiveMons[arg0])->modified[arg1] < 2) return 0;
    }
    return 1;
}

/* Returns 1 if a stat change is allowed to affect the target, rejecting missed/failed moves, secondary-effect blocks, and Substitute or Fly/Dig protection on stat drops. */
s32 BattleStats_CanApplyTargetStageChange(u8 arg0, u8 arg1) {
    if (sBattleMoveFailed != 0) {
        return 0;
    }
    if (sBattleSecondaryEffectBlocked != 0) {
        return 0;
    }
    if (arg1 == 1) {
        if (sBattleActiveMons[arg0]->subStatus4 & SUBSTATUS4_SUBSTITUTE) {
            return 0;
        }
        if (sBattleActiveMons[arg0]->subStatus3 & SUBSTATUS3_SEMI_INVULNERABLE) {
            return 0;
        }
    }
    return 1;
}

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
void BattleStats_ApplyGuardedStageChange(u8 side, u8 stat, u8 amount, u8 lower) {
    sBattleStatChangeParam = stat | ((amount - 1) << 4);
    if (BattleStats_CanApplyTargetStageChange(side, lower) == 0) {
        sBattleStatChangeResult = 1;
        sBattleMoveFailed = 1;
        return;
    }
    if (lower == 1 && BattleStats_IsBlockedByMist(side) != 0) {
        sBattleStatChangeResult = 3;
        sBattleMoveFailed = 1;
        return;
    }
    if (BattleStats_CanModifyStage(side, stat, lower) != 0) {
        sBattleActiveMons[side]->statStages[stat] += (1 - lower * 2) * amount;
        if (sBattleActiveMons[side]->statStages[stat] >= 0xE) {
            sBattleActiveMons[side]->statStages[stat] = 0xD;
            }
        if (sBattleActiveMons[side]->statStages[stat] <= 0) {
            sBattleActiveMons[side]->statStages[stat] = 1;
        }
        if (stat < 5) {
            BattleStats_RecalculateSingleStat(side, stat);
        }
        if (stat == 6 && sBattleCurrentMoveId == 0x6B) {
            sBattleActiveMons[side]->minimized = 1;
        }
        sBattleStatChangeResult = 0;
        return;
    }
    sBattleStatChangeResult = 2;
    sBattleMoveFailed = 1;
}

/* Applies a stat stage change bypassing hit/Substitute guards (still checking Mist and stage bounds), updating modified stats for stat < 4 and Minimize state. */
void BattleStats_ApplyUnguardedStageChange(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    arg1 = arg1 & 0xFF;
    sBattleStatChangeParam = arg1 | ((arg2 - 1) << 4);
    if (arg3 == 1 && BattleStats_IsBlockedByMist(arg0) != 0) {
        sBattleStatChangeResult = 3;
        return;
    }
    if (BattleStats_CanModifyStage(arg0, arg1, arg3) != 0) {
        sBattleActiveMons[arg0]->statStages[arg1] += (1 - arg3 * 2) * arg2;
        if (sBattleActiveMons[arg0]->statStages[arg1] >= 0xE) {
            sBattleActiveMons[arg0]->statStages[arg1] = 0xD;
            }
        if (sBattleActiveMons[arg0]->statStages[arg1] <= 0) {
            sBattleActiveMons[arg0]->statStages[arg1] = 1;
        }
        if (arg1 < 4) {
            BattleStats_RecalculateSingleStat(arg0, arg1);
        }
        if (arg1 == 6 && sBattleCurrentMoveId == 0x6B) {
            sBattleActiveMons[arg0]->minimized = 1;
        }
        sBattleStatChangeResult = 0;
        return;
    }
    sBattleStatChangeResult = 2;
}

/* mkdraft:BattleParty_CountAliveMons begin */

/* Counts party Pokemon with HP > 0 across 0..pickedCount-1 for a side, caches the total in BattleTeam.unk_009, and returns it. */
s32 BattleParty_CountAliveMons(u8 arg0) {
    u8 count = 0;
    BattleTeam *ptr = sBattleTeams[arg0];
    s32 i = 0;

    if (ptr->pickedCount > 0) {
        do {
            if (*(u16 *)((u8 *) ptr + i + 0x3E) > 0) {
                count++;
            }
            i += US_JP(0x58, 0x54);
        } while (i < ptr->pickedCount * (s32)sizeof(BattleMon));
    }
    ptr->unk_009 = count;
    return count;
}
/* mkdraft:BattleParty_CountAliveMons end */

/* Counts party Pokemon with HP > 0 within the index range [arg1, arg2) for the given battle side. */
s32 BattleParty_CountAliveInRange(u8 arg0, u8 arg1, u8 arg2) {
    u8 count = 0;
    s32 i;

    for (i = arg1; i < arg2; i++) {
        if (sBattleTeams[arg0]->party[i].hp > 0) {
            count++;
        }
    }
    return count;
}

extern void BattleParty_CountActiveTrainerAlive(u8); extern s32 BattleParty_CountPartnerTrainerAlive(u8); extern s32 BattleParty_CountAliveMons(u8); extern s32 BattleParty_CountAliveInRange(u8, u8, u8); extern s32 BattleEffect_IsValidConversionMoveSlot(u8);
/* Counts alive party Pokemon belonging to the currently active trainer's slice of a tag-team side. */
void BattleParty_CountActiveTrainerAlive(u8 arg0) {
    BattleTeam *ptr = sBattleTeams[arg0];

    if (ptr->activePartyIndex < ptr->partnerSplitIndex) {
        BattleParty_CountAliveInRange(arg0, 0, ptr->partnerSplitIndex);
    } else {
        BattleParty_CountAliveInRange(arg0, ptr->partnerSplitIndex, ptr->pickedCount);
    }
}

/* Counts alive party Pokemon belonging to the non-active partner trainer's slice of a tag-team side. */
s32 BattleParty_CountPartnerTrainerAlive(u8 arg0) {
    BattleTeam *ptr = sBattleTeams[arg0];

    if (ptr->activePartyIndex < ptr->partnerSplitIndex) {
        BattleParty_CountAliveInRange(arg0, ptr->partnerSplitIndex, ptr->pickedCount);
    } else {
        BattleParty_CountAliveInRange(arg0, 0, ptr->partnerSplitIndex);
    }
}

/* Returns 1 if the side has at least one other healthy party Pokemon available to switch in (partner slice in tag mode, or >= 2 alive otherwise). */
s32 BattleParty_HasSwitchableMon(u8 arg0) {
    if (sBattleTeams[arg0]->unk_012 != 0) {
        return 0 < BattleParty_CountPartnerTrainerAlive(arg0);
    } else {
        return BattleParty_CountAliveMons(arg0) >= 2;
    }
}

extern void BattleSnapshot_SetCurrentHitResult(s32); extern u8 sActiveSnapshotFlags; extern u8 sMetronomeExcludedMoves[];
/* Returns the count of healthy Pokemon on the active trainer's side, accounting for tag-team splits via unk_012. */
s32 BattleParty_CountActiveSideAlive(u8 arg0) {
    if (sBattleTeams[arg0]->unk_012 != 0) {
        BattleParty_CountActiveTrainerAlive(arg0);
    } else {
        return BattleParty_CountAliveMons(arg0);
    }
}

/* Returns 1 if the currently acting side (sBattleAttackerSide) is the first mover of the turn (sBattleFirstMoverSide), or 0 if acting second. */
s32 BattleTurn_IsActingFirst(void) {
    return sBattleAttackerSide == sBattleFirstMoverSide;
}

/* Returns 1 if the active Pokemon on side arg0 has type1 or type2 equal to arg1, or 0 otherwise. */
s32 BattleMon_HasType(u8 arg0, u8 arg1)
{
  s32 result = arg1 == sBattleActiveMons[arg0]->type1;
  BattleMonRuntime *ptr = sBattleActiveMons[arg0];
  if (result == 0)
  {
    result = ptr->type2 == arg1;
  }
  return result;
}

/* Searches the active Pokemon's four move slots for move ID arg1, returning its 1-based slot index (1..4) or 0 if not found. */
s32 BattleMon_FindMoveSlotOneBased(u8 arg0, u8 arg1) {
    BattleMonRuntime *ptr;
    s32 i;
    u8 value;
    arg1 &= 0xFF;
    ptr = sBattleActiveMons[arg0];
    i = 0;
    while (1) {
        value = ptr->moves[(unsigned long)i];
        if (value != 0) {
            if (value == arg1) {
                return (i + 1) & 0xFF;
            }
            i = (i + 1) & 0xFF;
            if (i < 4) {
                continue;
            }
        }
        return 0;
    }
}

/* Returns 1 if the move's effect is one of the six Gen 2 two-turn charge or Bide effects (0x91, 0x27, 0x4B, 0x97, 0x9B, 0x1A). */
s32 BattleMove_IsMultiTurnOrBideEffect(u8 arg0) {
    switch (Move_GetEffect(arg0)) {
    case 0x91:
        return 1;
    case 0x27:
        return 1;
    case 0x4B:
        return 1;
    case 0x97:
        return 1;
    case 0x9B:
        return 1;
    case 0x1A:
        return 1;
    }
    return 0;
}

/* Returns 1 if a move's effect is excluded from selection by Sleep Talk, delegating to BattleMove_IsMultiTurnOrBideEffect. */
s32 BattleMove_IsSleepTalkEffectExcluded(u8 move) {
    return BattleMove_IsMultiTurnOrBideEffect(move);
}

/* Clears multi-turn move flags (Rollout, Bide, Thrash/Outrage, two-turn charge, Fly/Dig semi-invulnerability, and Fury Cutter streak) when a turn is interrupted. */
void BattleMove_ClearMultiTurnState(u8 arg0) {
    sBattleActiveMons[arg0]->subStatus1 &= (0xFFFF & ~SUBSTATUS1_ROLLOUT);
    sBattleActiveMons[arg0]->subStatus3 &= (0xFFFF & ~SUBSTATUS3_MULTI_TURN_LOCKED);
    if (sBattleTeams[arg0]->unk_001 == 0x13 || sBattleTeams[arg0]->unk_001 == 0x5B) {
        sBattleActiveMons[arg0]->subStatus3 &= (0xFFFF & ~SUBSTATUS3_SEMI_INVULNERABLE);
    }
    sBattleActiveMons[arg0]->unk_13[5] = 0;
}

/* Returns 1 if the active Pokemon is locked into recharge (subStatus4 & 0x20), Bide/rampage/charge (subStatus3 & 0x13), or Rollout (subStatus1 & 0x40). */
s32 BattleMove_IsLockedInMultiTurn(u8 arg0) {
    BattleMonRuntime *ptr = sBattleActiveMons[arg0];
    if (ptr->subStatus4 & SUBSTATUS4_RECHARGE) {
        return 1;
    }
    if (ptr->subStatus3 & SUBSTATUS3_MULTI_TURN_LOCKED) {
        return 1;
    }
    if (ptr->subStatus1 & SUBSTATUS1_ROLLOUT) {
        return 1;
    }
    return 0;
}

/* Sets the turn-abort flag sBattleTurnAborted to 1 and zeroes sBattleCurrentDamage so the command sequence does not run. */
void BattleTurn_AbortMoveExecution(void) {
    sBattleTurnAborted = 1;
    sBattleCurrentDamage = 0;
}

extern u16 sBattleCalcAttackStat, sBattleCalcDefenseStat;
/* Populates attack, defense (including own Reflect), level, and base power 40 (0x28) for a typeless physical confusion self-hit. */
void BattleDamage_PrepareConfusionSelfHit(void) {
    sBattleCurrentDamage = 0;
    sBattleCalcAttackStat = sBattleActiveMons[sBattleAttackerSide]->modifiedAttack;
    sBattleCalcDefenseStat = sBattleActiveMons[sBattleAttackerSide]->modifiedDefense;
    if (sBattleTeams[US_JP(sBattleAttackerSide, sBattleDefenderSide)]->sideScreens & SIDE_SCREEN_REFLECT)
        sBattleCalcDefenseStat = sBattleCalcDefenseStat << 1;
    if (sBattleCalcAttackStat >= 0x100 || sBattleCalcDefenseStat >= 0x100) {
        sBattleCalcAttackStat >>= 2;
        if (!sBattleCalcAttackStat)
            sBattleCalcAttackStat = 1;
        sBattleCalcDefenseStat >>= 2;
        if (!sBattleCalcDefenseStat)
            sBattleCalcDefenseStat = 1;
    }
    sBattleCurrentMovePower = 0x28;
    sBattleCalcAttackerLevel = sBattleActivePartyMons[sBattleAttackerSide]->level;
}

/* Records the resolved move ID into activeMon.unk_03, updates selectedMoveSlot if known, and loads its command stream via Battle_LoadMoveCommandStream. */
void BattleMove_PrepareActiveMoveStream(void) {
    s32 result;

    sBattleActiveMons[sBattleAttackerSide]->unk_03 = sBattleTeams[sBattleAttackerSide]->unk_001;
    result = BattleMon_FindMoveSlotOneBased(sBattleAttackerSide, sBattleActiveMons[sBattleAttackerSide]->unk_03);
    if (result != 0) {
        sBattleActiveMons[sBattleAttackerSide]->selectedMoveSlot = result - 1;
    }
    Battle_LoadMoveCommandStream(sBattleActiveMons[sBattleAttackerSide]->unk_03);
}

/* Computes maxHp >> arg1 for a side's active Pokemon, clamped to its current HP so losses never underflow. */
s32 BattleMon_CalcClampedHpFractionLoss(u8 arg0, u8 arg1) {
    BattleMon *ptr = sBattleActivePartyMons[arg0];
    s32 result;
    u16 limit;
    result = (u16)(ptr->maxHp >> arg1);
    limit = ptr->hp;
    if (result > limit) {
        result = limit & 0xFFFF;
    }
    return result;
}

/* Computes maxHp >> arg1 for a side's active Pokemon, clamped to maxHp - hp so heals never overflow. */
s32 BattleMon_CalcClampedHpFractionHeal(u8 arg0, u8 arg1) {
    BattleMon *record = sBattleActivePartyMons[arg0];
    s32 result = (record->maxHp >> arg1) & 0xFFFF;
    if (record->maxHp < record->hp + result)
        result = (record->maxHp - record->hp) & 0xFFFF;
    return result;
}

/* mkdraft:BattleMon_DeductHp begin */

/* Subtracts up to arg1 HP from the side's active party Pokemon, clamping at 0 HP, and returns the actual HP lost. */
u16 BattleMon_DeductHp(u8 arg0, u16 arg1)
{
  BattleMon *ptr = sBattleActivePartyMons[arg0];
  u16 take = arg1;
  arg0 = 0;
  if ((ptr->hp) < arg1)
  {
    arg1 = ptr->hp;
    take = arg1;
  }
  ptr->hp = (ptr->hp) - take;
  return arg1;
}
/* mkdraft:BattleMon_DeductHp end */

/* Adds up to arg1 HP to the side's active party Pokemon, clamping at maxHp, and returns the actual HP restored. */
u16 BattleMon_RestoreHp(u8 arg0, u16 arg1) {
    BattleMon *ptr = sBattleActivePartyMons[arg0];

    if (ptr->maxHp < ptr->hp + arg1) {
        arg1 = ptr->maxHp - ptr->hp;
    }
    ptr->hp += arg1;
    return arg1;
}

/* Queues confusion self-hit text (0x5C) and header 1, calculates 40-power self-hit damage, deducts HP, and records the HP change snapshot. */
void BattleTurn_ApplyConfusionSelfDamage(void) {
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(0x5C);
    BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 1);
    BattleSnapshot_AdvanceWriteSlot();
    sBattleCritFlag = 0;
    BattleDamage_PrepareConfusionSelfHit();
    BattleDamage_AccumulateBaseDamage();
    sBattleCurrentDamage = BattleMon_DeductHp(sBattleAttackerSide, sBattleCurrentDamageLow);
    BattleSnapshot_SetCurrentSideChange(sBattleAttackerSide, -1, -sBattleCurrentDamage, 1);
}

/* Resets all seven stat stages (Attack through Evasion) of the specified side's active Pokemon to neutral (7). */
void BattleStats_ResetSideStages(u8 arg0) {
    sBattleActiveMons[arg0]->statStages[0] = 7;
    sBattleActiveMons[arg0]->statStages[1] = 7;
    sBattleActiveMons[arg0]->statStages[2] = 7;
    sBattleActiveMons[arg0]->statStages[3] = 7;
    sBattleActiveMons[arg0]->statStages[4] = 7;
    sBattleActiveMons[arg0]->statStages[5] = 7;
    sBattleActiveMons[arg0]->statStages[6] = 7;
}

/* Clears all volatile battle flags, counters, Disabled/Minimized state, trapping links, and turns-active counter when a side switches out or initializes. */
void BattleMon_ClearVolatileState(u8 arg0) {
    BattleMonRuntime **other;
    sBattleActiveMons[arg0]->unk_26[0] = 0;
    sBattleActiveMons[arg0]->unk_26[1] = 0;
    sBattleActiveMons[arg0]->subStatus1 = 0;
    sBattleActiveMons[arg0]->subStatus2 = 0;
    sBattleActiveMons[arg0]->subStatus3 = 0;
    sBattleActiveMons[arg0]->subStatus4 = 0;
    sBattleActiveMons[arg0]->subStatus5 = 0;
    sBattleActiveMons[arg0]->unk_13[2] = 0;
    other = &sBattleActiveMons[1 - arg0];
    sBattleActiveMons[arg0]->unk_13[5] = 0;
    sBattleActiveMons[arg0]->unk_13[6] = 0;
    sBattleActiveMons[arg0]->unk_1D = 0;
    sBattleActiveMons[arg0]->disabledMove = 0;
    sBattleActiveMons[arg0]->minimized = 0;
    sBattleActiveMons[arg0]->unk_1B = 0;
    (*other)->unk_26[0] = 0;
    (*other)->unk_1B = 0;
    (*other)->subStatus5 &= (0xFFFF & ~SUBSTATUS5_CANT_ESCAPE);
    sBattleTeams[arg0]->unk_006 = 0;
}

/* Clears the Attract infatuation flag (subStatus1 & 0x80) on both active Pokemon. */
void BattleMon_ClearBothInfatuation(void) {
    sBattleActiveMons[0]->subStatus1 &= (0xFFFF & ~SUBSTATUS1_IN_LOVE);
    sBattleActiveMons[1]->subStatus1 &= (0xFFFF & ~SUBSTATUS1_IN_LOVE);
}

/* Queues target-protected (0xA5) or no-effect (0xA4) text with a target miss header and advances the snapshot queue. */
void BattleSnapshot_QueueMoveNoEffect(u8 arg0, u8 arg1, u8 arg2) {
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    if ((arg2 != 0) && (sBattleActiveMons[arg1]->subStatus1 & SUBSTATUS1_PROTECT)) {
        BattleSnapshot_AppendCurrentText(0xA5);
    } else {
        BattleSnapshot_AppendCurrentText(0xA4);
    }
    BattleSnapshot_BuildTargetMissHeader(arg1, sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Queues target-protected (0x56) or missed (0x55) text with a target miss header and advances the snapshot queue. */
void BattleSnapshot_QueueMoveMissed(u8 arg0, u8 arg1, u8 arg2) {
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    if ((arg2 != 0) && (sBattleActiveMons[arg1]->subStatus1 & SUBSTATUS1_PROTECT)) {
        BattleSnapshot_AppendCurrentText(0x56);
    } else {
        BattleSnapshot_AppendCurrentText(0x55);
    }
    BattleSnapshot_BuildTargetMissHeader(arg1, sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Queues generic failure text (0xB5) with a target-side miss header and advances the snapshot queue. */
void BattleSnapshot_QueueTargetMoveFailed(u8 arg0) {
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    BattleSnapshot_AppendCurrentText(0xB5U);
    BattleSnapshot_BuildTargetMissHeader((1 - arg0) & 0xFF, sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Queues generic failure text (0xB5) with a user-side fail header and advances the snapshot queue. */
void BattleSnapshot_QueueUserMoveFailed(u8 arg0) {
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    BattleSnapshot_AppendCurrentText(0xB5U);
    BattleSnapshot_BuildUserActionFailHeader(arg0);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Queues target-protected (0xB6) if defender used Protect/Detect, or generic failure text (0xB5), with a target miss header and advances the snapshot queue. */
void BattleSnapshot_QueueMoveFailedOrProtected(u8 arg0) {
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    if (sBattleActiveMons[1 - arg0]->subStatus1 & SUBSTATUS1_PROTECT) {
        BattleSnapshot_AppendCurrentText(0xB6);
    } else {
        BattleSnapshot_AppendCurrentText(0xB5);
    }
    BattleSnapshot_BuildTargetMissHeader((1 - arg0) & 0xFF, sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
}

extern void Announcer_SetSelectedMove(s32, s32);
/* Resolves each side's selected command into a move ID (handling Encore, Bide, and Struggle), resets non-continuing move streaks, and notifies the announcer. */
void BattleMove_ResolveSelectedMoves(void) {
    s32 side;
    u8 effect;
    for (side = 0; side < 2; side = (u8)(side + 1)) {
        if (sBattleTeams[side]->selectedCommand != 255) {
            if (sBattleTeams[side]->selectedCommand < 4) {
                if (sBattleActiveMons[side]->subStatus5 & SUBSTATUS5_ENCORED) {
                    sBattleTeams[side]->unk_001 = sBattleActiveMons[side]->unk_26[1];
                } else if (sBattleActiveMons[side]->subStatus3 & SUBSTATUS3_BIDE) {
                    sBattleTeams[side]->unk_001 = 117;
                } else if ((sBattleActiveMons[side]->pp[sBattleTeams[side]->selectedCommand] & 0x3F) > 0) {
                    sBattleTeams[side]->unk_001 = sBattleActiveMons[side]->moves[sBattleTeams[side]->selectedCommand];
                } else {
                    sBattleTeams[side]->unk_001 = 165;
                }
            } else {
                sBattleTeams[side]->unk_001 = 0;
            }
        }
        if (BattleMove_IsLockedInMultiTurn(side) == 0) sBattleActiveMons[side]->unk_26[3] = 0;
        effect = Move_GetEffect(sBattleTeams[side]->unk_001);
        if (effect != 119) sBattleActiveMons[side]->unk_13[5] = 0;
        if ((u8)effect != 81) {
            sBattleActiveMons[side]->subStatus4 &= ~SUBSTATUS4_RAGE;
            sBattleActiveMons[side]->unk_1D = 0;
        }
        if ((u8)effect != 111 && (u8)effect != 116) sBattleActiveMons[side]->unk_13[6] = 0;
        Announcer_SetSelectedMove(side & 0xFF, sBattleTeams[side]->unk_001 > 0 ? sBattleTeams[side]->unk_001 : -1);
    }
}

// Hidden Power base power from a packed DV word (attack, defense, speed and special
// nibbles from high to low): (5 * (top bit of each DV) + (special DV & 3)) / 2 + 31.
s32 BattleDamage_CalcHiddenPowerPower(u16 dvs) {
    u16 power = ((dvs & 0x8000) >> 12) | ((dvs & 0x800) >> 9) | ((dvs & 0x80) >> 6) | ((dvs & 8) >> 3);

    power *= 5;
    power += dvs & 3;
    power >>= 1;
    power += 31;
    return power;
}

/* Calculates Hidden Power type ID (Fighting..Dark, skipping Normal, Bird, and Curse) from the Attack and Defense DV low-2-bit nibbles. */
s32 BattleDamage_CalcHiddenPowerType(u16 arg0) {
    u8 value;

    value = (((arg0 & 0x3000) >> 10) | ((arg0 & 0x300) >> 8)) + 1;
    if (value >= 6) {
        value++;
        if (value >= 10) {
            value += 10;
        }
    }
    return value;
}

/* Returns 1 if any non-fainted Pokemon in the given side's picked party has any status bit matching mask arg1. */
s32 BattleParty_HasAliveMonWithStatus(u8 arg0, u16 arg1) {
    s32 i = 0;
    BattleTeam *ptr = sBattleTeams[arg0];

    for (; i < ptr->pickedCount; i++) {
        if ((ptr->party[i].hp != 0) && (ptr->party[i].statusCondition & arg1)) {
            return 1;
        }
    }
    return 0;
}

/* Loads the localized stat name string (Attack, Defense, Speed, Sp. Atk, Sp. Def, Accuracy, Evasion, or All Stats) from text table 16 into text slot 43. */
void BattleText_BindStatName(u8 arg0) {
    switch (arg0) {
    case 0:
        func_8004C54C(43, (s32)Text_GetString(16, 9));
        break;
    case 1:
        func_8004C54C(43, (s32)Text_GetString(16, 11));
        break;
    case 2:
        func_8004C54C(43, (s32)Text_GetString(16, 13));
        break;
    case 3:
        func_8004C54C(43, (s32)Text_GetString(16, 14));
        break;
    case 4:
        func_8004C54C(43, (s32)Text_GetString(16, 15));
        break;
    case 5:
        func_8004C54C(43, (s32)Text_GetString(16, 12));
        break;
    case 6:
        func_8004C54C(43, (s32)Text_GetString(16, 10));
        break;
    case 7:
        func_8004C54C(43, (s32)Text_GetString(16, 8));
        break;
    }
}

// Stores (arg0 & 1) << 4 | (arg1 & 0xF) into the first 0xFF byte of the
// 12-byte table at sBattleContext + 0x9C8; when no slot is free it overwrites
// the last one.
void BattleContext_RecordFaintOrder(u8 arg0, u8 arg1) {
    s32 slot = 0;

    while (sBattleContext->faintOrder[slot] != 0xFF && slot != 11) {
        slot++;
    }
    sBattleContext->faintOrder[slot] = ((arg0 & 1) << 4) | (arg1 & 0xF);
}

/* Returns 1 if the side is controlled by a valid COM trainer (0 < comProfileId < 0xFF) and trainer speech is not suppressed (unk_011 == 0). */
s32 BattleDialogue_CanComSpeak(u8 arg0) {
    u8 x = sBattleTeams[arg0]->comProfileId;

    if (sBattleTeams[arg0]->unk_011 != 0) {
        return 0;
    }
    if (x > 0 && x < 0xFF) {
        return 1;
    }
    return 0;
}

extern MoveStatRecord *BattleCom_GetMonTrackedRecord(u8, u8);
/* Evaluates pre-move status gates (recharge, sleep, freeze, flinch, Disable countdown, confusion, infatuation, disabled move, paralysis) and aborts if unable to act. */
void BattleTurn_CheckMoveStatus(void) {
    if (sBattleTeams[sBattleAttackerSide]->unk_001 == 0) {
        BattleTurn_AbortMoveExecution();
        return;
    }
    sBattleMoveFailed = 0;
    sBattleSecondaryEffectBlocked = 0;
    sBattleKickCounter = 0;
    sBattleTypeModifier = 10;
    sBattleDisplayEffectiveness = 10;
    sBattleDisplayCritResult = 0;
    sBattleSubstituteHitState = 0;
    sBattleSurvivalTrigger = 0;
    sBattleLastAppliedDamage = 0;
    D_841951EA = 0;
    if (sBattleActiveMons[sBattleAttackerSide]->subStatus4 & SUBSTATUS4_RECHARGE) {
        sBattleActiveMons[sBattleAttackerSide]->subStatus4 &= ~SUBSTATUS4_RECHARGE;
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(84);
        BattleSnapshot_AdvanceWriteSlot();
        BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
        BattleSnapshot_AdvanceWriteSlot();
        BattleMove_ClearMultiTurnState(sBattleAttackerSide);
        BattleTurn_AbortMoveExecution();
        return;
    }
    if (sBattleActivePartyMons[sBattleAttackerSide]->statusCondition & STATUS_SLEEP_MASK) {
        BattleCom_GetMonTrackedRecord(sBattleAttackerSide, sBattleTeams[sBattleAttackerSide]->activePartyIndex)->unk_0C[1]++;
        sBattleActivePartyMons[sBattleAttackerSide]->statusCondition--;
        if (sBattleActivePartyMons[sBattleAttackerSide]->statusCondition > 0) {
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_AppendCurrentText(168);
            BattleSnapshot_AdvanceWriteSlot();
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 4);
            if (sBattleTeams[sBattleAttackerSide]->unk_001 != 173 && sBattleTeams[sBattleAttackerSide]->unk_001 != 214) {
                BattleSnapshot_AdvanceWriteSlot();
                BattleMove_ClearMultiTurnState(sBattleAttackerSide);
                BattleTurn_AbortMoveExecution();
                return;
            }
        } else {
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_AppendCurrentText(169);
            BattleSnapshot_AdvanceWriteSlot();
            BattleSnapshot_SetCurrentSideStatus(sBattleAttackerSide, -1, 0);
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 29);
            BattleMove_ClearMultiTurnState(sBattleAttackerSide);
            sBattleActiveMons[sBattleAttackerSide]->subStatus1 &= ~SUBSTATUS1_NIGHTMARE;
            BattleCom_ClearMonTrackedFlag(sBattleAttackerSide, sBattleTeams[sBattleAttackerSide]->activePartyIndex, 0x20);
        }
    }
    if (sBattleActivePartyMons[sBattleAttackerSide]->statusCondition & STATUS_FREEZE) {
        BattleSnapshot_AdvanceWriteSlot();
        if (sBattleTeams[sBattleAttackerSide]->unk_001 != 172 && sBattleTeams[sBattleAttackerSide]->unk_001 != 221) {
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_AppendCurrentText(66);
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 2);
            BattleSnapshot_AdvanceWriteSlot();
            BattleMove_ClearMultiTurnState(sBattleAttackerSide);
            BattleTurn_AbortMoveExecution();
            return;
        } else {
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_SetCurrentSideStatus(sBattleAttackerSide, -1, 0);
            BattleSnapshot_AppendCurrentText(77);
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 44);
            sBattleActivePartyMons[sBattleAttackerSide]->statusCondition &= ~STATUS_FREEZE;
        }
    }
    if (sBattleActiveMons[sBattleAttackerSide]->subStatus3 & SUBSTATUS3_FLINCHED) {
        BattleSnapshot_AdvanceWriteSlot();
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(90);
        BattleText_BindActiveMonNames(sBattleDefenderSide);
        BattleDialogue_ArmEvent(sBattleDefenderSide, 6);
        BattleSnapshot_TryQueueCurrentDialogue(sBattleDefenderSide, -2, 60, 6, 7);
        BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
        BattleSnapshot_AdvanceWriteSlot();
        sBattleActiveMons[sBattleAttackerSide]->subStatus3 &= ~SUBSTATUS3_FLINCHED;
        BattleMove_ClearMultiTurnState(sBattleAttackerSide);
        BattleTurn_AbortMoveExecution();
        return;
    }
    if (sBattleActiveMons[sBattleAttackerSide]->unk_13[2] > 0) {
        sBattleActiveMons[sBattleAttackerSide]->unk_13[2]--;
        sBattleActiveMons[sBattleAttackerSide]->unk_13[2] &= 0xF;
        if (sBattleActiveMons[sBattleAttackerSide]->unk_13[2] == 0) {
            sBattleActiveMons[sBattleAttackerSide]->disabledMove = 0;
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_AppendCurrentText(159);
        }
    }
    if (sBattleActiveMons[sBattleAttackerSide]->subStatus3 & SUBSTATUS3_CONFUSED) {
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        sBattleActiveMons[sBattleAttackerSide]->unk_13[0]--;
        if (sBattleActiveMons[sBattleAttackerSide]->unk_13[0] == 0) {
            sBattleActiveMons[sBattleAttackerSide]->subStatus3 &= ~SUBSTATUS3_CONFUSED;
            BattleSnapshot_AppendCurrentText(93);
        } else {
            BattleSnapshot_AppendCurrentText(91);
            BattleSnapshot_AdvanceWriteSlot();
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 38);
            if (BattleRng_NextByte() < 128) {
                BattleSnapshot_AdvanceWriteSlot();
                sBattleActiveMons[sBattleAttackerSide]->subStatus3 &= SUBSTATUS3_CONFUSED;
                BattleTurn_ApplyConfusionSelfDamage();
                BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 16);
                BattleSnapshot_AdvanceWriteSlot();
                BattleMove_ClearMultiTurnState(sBattleAttackerSide);
                BattleTurn_AbortMoveExecution();
                return;
            }
        }
    }
    if (sBattleActiveMons[sBattleAttackerSide]->subStatus1 & SUBSTATUS1_IN_LOVE) {
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(120);
        BattleSnapshot_AdvanceWriteSlot();
        if (BattleRng_NextByte() >= 128) {
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_AppendCurrentText(121);
            BattleMove_ClearMultiTurnState(sBattleAttackerSide);
            BattleTurn_AbortMoveExecution();
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 6);
            BattleSnapshot_AdvanceWriteSlot();
            return;
        } else {
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 6);
        }
    }
    if (sBattleTeams[sBattleAttackerSide]->unk_001 != 0 && sBattleTeams[sBattleAttackerSide]->unk_001 == sBattleActiveMons[sBattleAttackerSide]->disabledMove) {
        sBattleActiveMons[sBattleAttackerSide]->subStatus3 &= ~SUBSTATUS3_CHARGED;
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        func_8004C54C(29, (s32)Move_GetName(sBattleTeams[sBattleAttackerSide]->unk_001));
        BattleSnapshot_AppendCurrentText(42);
        BattleSnapshot_AdvanceWriteSlot();
        BattleMove_ClearMultiTurnState(sBattleAttackerSide);
        BattleTurn_AbortMoveExecution();
        BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
        BattleSnapshot_AdvanceWriteSlot();
        return;
    }
    if (sBattleActivePartyMons[sBattleAttackerSide]->statusCondition & STATUS_PARALYSIS) {
        if (BattleRng_NextByte() < 63) {
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_AppendCurrentText(109);
            BattleSnapshot_AdvanceWriteSlot();
            BattleMove_ClearMultiTurnState(sBattleAttackerSide);
            BattleTurn_AbortMoveExecution();
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 54);
            BattleSnapshot_AdvanceWriteSlot();
        }
    }
}

/* Records the last used move, selects the move announcement message variant from sMoveAnnounceUsedMoves1..E8, updates move slot history, and queues move-use dialogue. */
void BattleMove_AnnounceUse(void) {
    u16 message;
    if (sBattleActiveMons[sBattleAttackerSide]->unk_26[3] == 0) {
        sBattleActiveMons[sBattleAttackerSide]->unk_26[0] = sBattleCurrentMoveId;
        sBattleActiveMons[sBattleAttackerSide]->unk_26[1] = sBattleCurrentMoveId;
    }
    if (BattleUtil_IsByteInTerminatedList(sBattleCurrentMoveId, sMoveAnnounceUsedMoves1)) message = 185;
    else if (BattleUtil_IsByteInTerminatedList(sBattleCurrentMoveId, sMoveAnnounceUsedMoves2)) message = 166;
    else if (BattleUtil_IsByteInTerminatedList(sBattleCurrentMoveId, sMoveAnnounceUsedMoves3)) message = 184;
    else if (BattleUtil_IsByteInTerminatedList(sBattleCurrentMoveId, sMoveAnnounceAttackMoves)) message = 101;
    else message = 43;
    func_8004C54C(29, (s32)Move_GetName(sBattleCurrentMoveId));
    if (sBattleActiveMons[sBattleAttackerSide]->unk_26[3] != 0) {
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendPrevText(message);
    } else {
    BattleMoveState_UpdateMoveSlot(sBattleAttackerSide, sBattleTeams[sBattleAttackerSide]->selectedCommand);
    BattleDialogue_ArmEvent(sBattleAttackerSide, 8);
    BattleDialogue_ArmEvent(sBattleAttackerSide, 12);
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(message);
    if (BattleSnapshot_TryQueueCurrentDialogue(sBattleAttackerSide, -1, 60, 8, sBattleCurrentMoveId) == 0) {
        BattleSnapshot_TryQueueCurrentDialogue(sBattleAttackerSide, -1, 60, 12, sBattleCurrentMoveEffect);
    }
    if (sBattleCurrentMoveId != 228 || BattleSnapshot_GetCurrentCommand() != 0) BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Deducts 1 PP from the active move (and party copy unless Transformed or Mimic-replaced), or fails with out-of-PP text (0x92/0x93) and terminates the stream. */
void BattleMove_DeductActiveMovePp(void) {
    if (sBattleActiveMons[sBattleAttackerSide]->unk_26[3] != 0) {
        return;
    }
    if (sBattleCurrentMoveId == 0xA5) {
        return;
    }
    if (sBattleActiveMons[sBattleAttackerSide]->subStatus3 & SUBSTATUS3_NO_PP_DEDUCT) {
        return;
    }
    if ((sBattleActiveMons[sBattleAttackerSide]->pp[sBattleCurrentMoveSlot] & 0x3F) > 0) {
        sBattleActiveMons[sBattleAttackerSide]->pp[sBattleCurrentMoveSlot]--;
        if (sBattleActiveMons[sBattleAttackerSide]->subStatus5 & SUBSTATUS5_TRANSFORMED) {
            return;
        }
        if (sBattleActivePartyMons[sBattleAttackerSide]->moves[sBattleCurrentMoveSlot] == 0x66) {
            if (sBattleActiveMons[sBattleAttackerSide]->moves[sBattleCurrentMoveSlot] != 0x66) {
                return;
            }
        }
        sBattleActivePartyMons[sBattleAttackerSide]->pp[sBattleCurrentMoveSlot]--;
        return;
    }
    sBattleMoveFailed = 1;
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    if ((sBattleCurrentMoveEffect == 0x1A) || (sBattleCurrentMoveEffect == 0x1B) || (sBattleCurrentMoveEffect == 0x27) || (sBattleCurrentMoveEffect == 0x4B) || (sBattleCurrentMoveEffect == 0x75) || (sBattleCurrentMoveEffect == 0x91) || (sBattleCurrentMoveEffect == 0x97) || (sBattleCurrentMoveEffect == 0x9B)) {
        BattleSnapshot_AppendCurrentText(0x93);
    } else {
        BattleSnapshot_AppendCurrentText(0x92);
    }
    BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 5);
    BattleSnapshot_AdvanceWriteSlot();
    BattleCommand_TerminateStream();
}

/* Computes the critical-hit stage (Lucky Punch Chansey, Stick Farfetch'd, Focus Energy, high-crit moves sHighCritMoves, Scope Lens) and rolls against sCritStageThresholds. */
void BattleDamage_RollCriticalHit(void) {
    u8 stage;
    sBattleCritFlag = 0;
    sBattleDisplayCritResult = 0;
    if ((u8)sBattleCurrentMovePower != 0) {
        stage = 0;
        switch (sBattleActiveMons[sBattleAttackerSide]->species) {
        case 113:
            if (sBattleAttackerHeldItem == 30) {
                stage = 2;
            }
            break;
        case 83:
            if (sBattleAttackerHeldItem == 105) {
                stage = 2;
            }
            break;
        default:
            if (sBattleActiveMons[sBattleAttackerSide]->subStatus4 & SUBSTATUS4_FOCUS_ENERGY) {
                stage = 1;
            }
            if (BattleUtil_IsByteInTerminatedList(sBattleCurrentMoveId, sHighCritMoves)) {
                stage += 2;
            }
            if (Item_GetEffect(sBattleAttackerHeldItem) == 73) {
                stage++;
            }
            break;
        }
        if (BattleRng_NextByte() < sCritStageThresholds[stage]) {
            sBattleCritFlag = 1;
            sBattleDisplayCritResult = 1;
        }
    }
}

/* Selects physical or special attack/defense stats, applies Reflect/Light Screen, Thick Club, Light Ball, Metal Powder Ditto, and >= 256 quarter-scaling. */
void BattleDamage_PrepareAttackDefense(void) {
    sBattleCurrentDamage = 0;
    if ((u8)sBattleCurrentMovePower == 0) return;
    if ((u8)sBattleCurrentMoveType < 20) {
        if (BattleDamage_ShouldUseModifiedStats(0)) {
            sBattleCalcAttackStat = sBattleActiveMons[sBattleAttackerSide]->modifiedAttack;
            sBattleCalcDefenseStat = sBattleActiveMons[sBattleDefenderSide]->modifiedDefense;
            if (sBattleTeams[sBattleDefenderSide]->sideScreens & SIDE_SCREEN_REFLECT) sBattleCalcDefenseStat <<= 1;
        } else {
            sBattleCalcAttackStat = sBattleActiveMons[sBattleAttackerSide]->unmodifiedAttack;
            sBattleCalcDefenseStat = sBattleActiveMons[sBattleDefenderSide]->unmodifiedDefense;
        }
        if (sBattleAttackerHeldItem == 118 && (sBattleActiveMons[sBattleAttackerSide]->species == 104 || sBattleActiveMons[sBattleAttackerSide]->species == 105)) sBattleCalcAttackStat <<= 1;
    } else {
        if (BattleDamage_ShouldUseModifiedStats(1)) {
            sBattleCalcAttackStat = sBattleActiveMons[sBattleAttackerSide]->modifiedSpecialAttack;
            sBattleCalcDefenseStat = sBattleActiveMons[sBattleDefenderSide]->modifiedSpecialDefense;
            if (sBattleTeams[sBattleDefenderSide]->sideScreens & SIDE_SCREEN_LIGHT_SCREEN) sBattleCalcDefenseStat <<= 1;
        } else {
            sBattleCalcAttackStat = sBattleActiveMons[sBattleAttackerSide]->unmodifiedSpecialAttack;
            sBattleCalcDefenseStat = sBattleActiveMons[sBattleDefenderSide]->unmodifiedSpecialDefense;
        }
        if (sBattleAttackerHeldItem == 163 && sBattleActiveMons[sBattleAttackerSide]->species == 25) sBattleCalcAttackStat <<= 1;
    }
    if (sBattleCalcAttackStat >= 256 || sBattleCalcDefenseStat >= 256) {
        sBattleCalcAttackStat >>= 2;
        if (sBattleCalcAttackStat == 0) sBattleCalcAttackStat = 1;
        sBattleCalcDefenseStat >>= 2;
        if (sBattleCalcDefenseStat == 0) sBattleCalcDefenseStat = 1;
    }
    if (sBattleDefenderHeldItem == 35 && sBattleActiveMons[sBattleDefenderSide]->species == 132) {
        sBattleCalcDefenseStat = sBattleCalcDefenseStat + (sBattleCalcDefenseStat >> 1);
        if (sBattleCalcDefenseStat >= 256) {
            sBattleCalcAttackStat >>= 1;
            if (sBattleCalcAttackStat == 0) sBattleCalcAttackStat = 1;
            sBattleCalcDefenseStat >>= 1;
        }
    }
    sBattleCalcAttackerLevel = sBattleActivePartyMons[sBattleAttackerSide]->level;
}

/* Applies STAB (1.5x), weather damage modifiers (including SolarBeam rain halving), and type effectiveness, setting miss flag sBattleMoveFailed on immunity. */
void BattleDamage_ApplyTypeAndWeather(void) {
    u8 result;
    if (sBattleCurrentMoveId != 165) {
    if (BattleMon_HasType(sBattleAttackerSide, sBattleCurrentMoveType) != 0) {
            sBattleCurrentDamage += sBattleCurrentDamage >> 1;
            sBattleTypeModifier |= 0x80;
        }
        BattleDamage_ApplyWeatherModifier(&sBattleCurrentDamage, sBattleContext->weather, sBattleCurrentMoveType);
        if (sBattleCurrentMoveEffect == 151 && sBattleContext->weather == 1) {
            sBattleCurrentDamage >>= 1;
        }
        result = Type_ApplyEffectiveness(&sBattleCurrentDamage, sBattleCurrentMoveType, sBattleActiveMons[sBattleDefenderSide]->type1, sBattleActiveMons[sBattleDefenderSide]->type2, (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_IDENTIFIED) != 0);
        if (result == 0) sBattleMoveFailed = 1;
        sBattleTypeModifier = (sBattleTypeModifier & 0x80) | result;
    }
}

// Scales the damage at sBattleCurrentDamage by a random 217..255 out of 255, then raises a
// zero result to 1. //@pokestadium0/src/fragments/battle/turn_order.c Battle_RandomizeDamage
void BattleDamage_ApplyRandomVariance(void) {
    u8 r;

    if (sBattleCurrentDamage >= 2) {
        r = BattleRng_NextByte();
        while (r < 217) {
            r = BattleRng_NextByte();
        }
        sBattleCurrentDamage = (s32)(sBattleCurrentDamage * r) / 255;
        if (sBattleCurrentDamage == 0) {
            sBattleCurrentDamage++;
        }
    }
}

extern u8 sBattleCurrentMoveEffect; extern u8 sBattleMoveFailed;
/* Sets the move-failed/missed flag sBattleMoveFailed to 1 and zeroes sBattleCurrentDamage except for Jump Kick / Hi Jump Kick (effect 0x2D) which keep damage for crash recoil. */
void BattleMove_MarkMissed(void) { if (sBattleCurrentMoveEffect != 0x2D) sBattleCurrentDamage = 0; sBattleMoveFailed = 1; }

/* Clears the defender's Lock-On/Mind Reader flag (subStatus5 & 0x20) and returns 1 to bypass accuracy checks unless using Ground moves against a Flying target. */
s32 BattleMove_ConsumeLockOnGuarantee(void)
{
  BattleMonRuntime *temp_v0;
  u8 temp_v1;
  temp_v0 = sBattleActiveMons[sBattleDefenderSide];
  if ((temp_v0->subStatus5) & SUBSTATUS5_LOCK_ON)
  {
    temp_v0->subStatus5 = (u8) ((temp_v0->subStatus5) & (0xFFFF & ~SUBSTATUS5_LOCK_ON));
    if (((sBattleActiveMons[sBattleDefenderSide]->subStatus3) & SUBSTATUS3_FLYING) && (((sBattleCurrentMoveId == 0x59) || (sBattleCurrentMoveId == 0x5A)) || (sBattleCurrentMoveId == 0xDE)))
    {
      return 0;
    }
    return 1;
  }
  return 0;
}

/* Returns 1 if the target is airborne (Fly, subStatus3 & 0x40) or underground (Dig, subStatus3 & 0x20) and the current move cannot hit that state. */
s32 BattleMove_IsBlockedBySemiInvulnerable(void) {
    s32 state;
    state = sBattleActiveMons[sBattleDefenderSide]->subStatus3;
    if ((state & SUBSTATUS3_SEMI_INVULNERABLE) == 0) {
        return 0;
    }
    if (state & SUBSTATUS3_FLYING) {
        if (sBattleCurrentMoveId == 0x10 || sBattleCurrentMoveId == 0x12 || sBattleCurrentMoveId == 0x57 || sBattleCurrentMoveId == 0xEF) {
            return 0;
        }
        return 1;
    }
    if (sBattleCurrentMoveId == 0x59 || sBattleCurrentMoveId == 0x5A || sBattleCurrentMoveId == 0xDE) {
        return 0;
    }
    return 1;
}

/* Returns 1 if the current move is Thunder (0x57) and the active weather is Rain (1), granting an accuracy bypass. */
s32 BattleMove_IsThunderInRain(void) {
    if ((sBattleCurrentMoveId == 0x57) && ((sBattleContext->weather) == 1)) {
        return 1;
    }
    return 0;
}

/* Applies attacker accuracy and defender evasion stage multipliers to sBattleCurrentMoveAccuracy unless the defender is identified by Foresight (subStatus1 & 8). */
void BattleMove_ApplyAccuracyModifiers(void) {
    BattleMonRuntime *temp_v0;
    temp_v0 = sBattleActiveMons[sBattleDefenderSide];
    if (!(temp_v0->subStatus1 & SUBSTATUS1_IDENTIFIED)) {
        Battle_ApplyAccuracyEvasionStages(&sBattleCurrentMoveAccuracy, sBattleActiveMons[sBattleAttackerSide]->statStages[5], temp_v0->statStages[6]);
    }
}

/* Evaluates full move hit checks: Dream Eater sleep requirement, Protect, Substitute, Lock-On, Fly/Dig, Thunder in rain, Swift/always-hit, stages, BrightPowder, and RNG roll. */
void BattleMove_CheckHitAccuracy(void) {
    unsigned short value;
    if ((sBattleCurrentMoveEffect == 8 && !(sBattleActivePartyMons[sBattleDefenderSide]->statusCondition & STATUS_SLEEP_MASK)) || (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_PROTECT) ||
        ((sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) && (sBattleCurrentMoveEffect == 3 || sBattleCurrentMoveEffect == 8))) {
        BattleMove_MarkMissed();
        return;
    }
    if (BattleMove_ConsumeLockOnGuarantee() != 0)
        return;
    if (BattleMove_IsBlockedBySemiInvulnerable() != 0) {
        BattleMove_MarkMissed();
        return;
    }
    if (BattleMove_IsThunderInRain() != 0 || (sBattleActiveMons[sBattleAttackerSide]->subStatus4 & SUBSTATUS4_X_ACCURACY) || sBattleCurrentMoveEffect == 0x11 || sBattleDemoTeamsGenerated != 0)
        return;
    BattleMove_ApplyAccuracyModifiers();
    if (Item_GetEffect(sBattleDefenderHeldItem) == 0x4D) {
        value = Item_GetEffectParam(sBattleDefenderHeldItem);
        if (sBattleCurrentMoveAccuracy >= value)
            sBattleCurrentMoveAccuracy -= value;
        else
            sBattleCurrentMoveAccuracy = 0;
    }
    if (sBattleCurrentMoveAccuracy != 0xFF && BattleRng_NextByte() >= sBattleCurrentMoveAccuracy)
        BattleMove_MarkMissed();
}

/* Handles missed/immune/protected attacks: appends failure text, applies Jump Kick / Hi Jump Kick 1/8 crash recoil (effect 45), cleans up Beat Up (251), and terminates the stream. */
void BattleEffect_HandleMoveFailure(void) {
    if (sBattleMoveFailed != 0) {
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        if ((sBattleTypeModifier & 0x7F) == 0) {
            BattleSnapshot_AppendCurrentText(102);
        } else if (sBattleCurrentMoveEffect == 148) {
            BattleSnapshot_AppendCurrentText(129);
            if (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_PROTECT) BattleSnapshot_AppendCurrentText(182);
            else BattleSnapshot_AppendCurrentText(181);
        } else if (sBattleCritFlag != 255) {
            if (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_PROTECT) BattleSnapshot_AppendCurrentText(86);
            else BattleSnapshot_AppendCurrentText(85);
        } else {
            BattleSnapshot_AppendCurrentText(191);
        }
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
        sBattleCritFlag = 0;
        if (sBattleCurrentMoveEffect == 45 && (sBattleTypeModifier & 0x7F)) {
            sBattleCurrentDamage >>= 3;
            if (sBattleCurrentDamage == 0) sBattleCurrentDamage = 1;
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_AppendCurrentText(38);
            if (sBattleActivePartyMons[sBattleAttackerSide]->hp < sBattleCurrentDamage) sBattleCurrentDamage = sBattleActivePartyMons[sBattleAttackerSide]->hp;
            BattleSnapshot_SetCurrentSideChange(sBattleAttackerSide, -1, (s16)-BattleMon_DeductHp(sBattleAttackerSide, (u16)sBattleCurrentDamage), 2);
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 20);
            BattleSnapshot_AdvanceWriteSlot();
        }
        if (sBattleCurrentMoveId == 251) {
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 40);
            BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
            BattleSnapshot_AdvanceWriteSlot();
            sBattleActiveMons[sBattleAttackerSide]->subStatus3 &= (0xFFFF & ~SUBSTATUS3_IN_LOOP);
        }
        BattleCommand_TerminateStream();
    }
}

/* Adds sBattleCurrentDamage to the defender's Bide damage accumulator (effectCounter), clamping at 0xFFFF, when the defender has no Substitute. */
void BattleEffect_AccumulateBideDamage(void) {
    BattleMonRuntime *temp_v0;

    temp_v0 = sBattleActiveMons[sBattleDefenderSide];
    if (!((temp_v0->subStatus4) & SUBSTATUS4_SUBSTITUTE)) {
        temp_v0->effectCounter += sBattleCurrentDamage;
        temp_v0 = sBattleActiveMons[sBattleDefenderSide];
        if ((u32)(temp_v0->effectCounter) >= 0x10000U) {
            temp_v0->effectCounter = 0xFFFF;
        }
    }
}

extern void BattleCommand_FalseSwipe(void);
/* Checks Endure (subStatus1 & 0x20) and Focus Band (item effect 0x4F), accumulates Bide damage, and deducts sBattleCurrentDamage from defender Substitute or HP. */
void BattleDamage_ApplyDamageToTarget(void) {
    u8 chance;

    sBattleSurvivalTrigger = 0;
    if (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_ENDURE) {
        BattleCommand_FalseSwipe();
        if (sBattleLethalDamageClamped == 1) {
            sBattleSurvivalTrigger = 1;
        }
    } else if (Item_GetEffect(sBattleDefenderHeldItem) == 0x4F) {
        chance = Item_GetEffectParam(sBattleDefenderHeldItem);
        if (BattleRng_NextByte() < chance) {
            BattleCommand_FalseSwipe();
            if (sBattleLethalDamageClamped == 1) {
                sBattleSurvivalTrigger = 2;
            }
        }
    }
    BattleEffect_AccumulateBideDamage();
    if (sBattleCurrentDamage != 0) {
        sBattleSubstituteHitState = 0;
        if (sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) {
            sBattleSubstituteHitState = 1;
            if (sBattleCurrentDamage >= sBattleActiveMons[sBattleDefenderSide]->substituteHp) {
                sBattleActiveMons[sBattleDefenderSide]->subStatus4 &= ~SUBSTATUS4_SUBSTITUTE;
                sBattleActiveMons[sBattleDefenderSide]->substituteHp = 0;
                sBattleSubstituteHitState = 2;
            } else {
                sBattleActiveMons[sBattleDefenderSide]->substituteHp -= sBattleCurrentDamage;
            }
            sBattleCurrentDamage = 0;
        } else {
            if (sBattleActivePartyMons[sBattleDefenderSide]->hp < sBattleCurrentDamage) {
                sBattleCurrentDamage = sBattleActivePartyMons[sBattleDefenderSide]->hp;
            }
            sBattleActivePartyMons[sBattleDefenderSide]->hp -= sBattleCurrentDamage;
        }
        sBattleLastAppliedDamage = sBattleCurrentDamage;
    }
}

extern u8 sBattleCritFlag;

/* Clears the temporary critical-hit / OHKO flag sBattleCritFlag back to 0 if it was set to 1 or 2. */
void BattleDamage_ResetCritFlag(void) {
    switch (sBattleCritFlag) {
    case 0:
        return;
    case 1:
        break;
    case 2:
        break;
    }
    sBattleCritFlag = 0;
}

/* mkdraft:BattleDamage_CacheEffectiveness begin */

/* Copies the type-effectiveness bits (sBattleTypeModifier & 0x7F) into the display cache sBattleDisplayEffectiveness. */
void BattleDamage_CacheEffectiveness(void) {
    s32 c, v;
    // FAKE: c is always 0, so uopt deletes the branch but keeps its join label
    // before the jr. as1 declines to move the store into the delay slot across
    // that label, which is what leaves the trailing nop. Without it: score 325.
    c = sBattleTypeModifier & 0;
    v = sBattleTypeModifier & 0x7F;
    if (c) {
    } else {
        sBattleDisplayEffectiveness = v;
    }
}
/* mkdraft:BattleDamage_CacheEffectiveness end */

/* Checks whether the defender fainted (HP <= 0), triggers Destiny Bond (subStatus5 & 0x40) to KO the attacker, cleans up Beat Up (0xFB), and halts the command stream. */
void BattleEffect_CheckTargetFaintAndDestinyBond(void) {
    s16 *status = &D_841951EC;
    *status = 0;
    if (sBattleActivePartyMons[sBattleDefenderSide]->hp <= 0) {
        if (sBattleActiveMons[sBattleDefenderSide]->subStatus5 & SUBSTATUS5_DESTINY_BOND) {
            if (sBattleActivePartyMons[sBattleAttackerSide]->hp > 0) {
                func_8004C54C(0x1A, sBattleActivePartyMons[sBattleAttackerSide]->nickname);
                func_8004C54C(0x1C, sBattleActivePartyMons[sBattleDefenderSide]->nickname);
                BattleSnapshot_SetCurrentSideChange(sBattleAttackerSide, -1, -(s32)sBattleActivePartyMons[sBattleAttackerSide]->hp, 2);
                BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
                BattleSnapshot_AppendCurrentText(0x83);
                BattleSnapshot_BuildDestinyBondKoHeader(sBattleAttackerSide);
                BattleSnapshot_AdvanceWriteSlot();
            }
            sBattleActivePartyMons[sBattleAttackerSide]->hp = 0;
        }
        if (sBattleCurrentMoveId == 0xFB) {
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x28);
            BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
            BattleSnapshot_AdvanceWriteSlot();
        }
        BattleCommand_TerminateStream();
    }
}

/* Increments the defender's Rage counter (unk_1D up to 255) and queues Rage-building text (0x43) and header 0x41 when hit while Rage (subStatus4 & 0x40) is active. */
void BattleEffect_BuildTargetRage(void) {
    if (sBattleMoveFailed == 0) {
        BattleMonRuntime *ptr = sBattleActiveMons[sBattleDefenderSide];
        if (ptr->subStatus4 & SUBSTATUS4_RAGE) {
            if (ptr->unk_1D < 0xFF) {
                ptr->unk_1D++;
                BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
                BattleSnapshot_AppendCurrentText(0x43);
                BattleSnapshot_BuildCurrentHeader(sBattleDefenderSide, 0x41);
                BattleSnapshot_AdvanceWriteSlot();
            }
        }
    }
}

/* Inflicts secondary poison (status bit 0x08) on the defender unless blocked by Substitute, existing status, immunity, Poison type (3), item effect 20, or Safeguard. */
void BattleEffect_ApplySecondaryPoison(void) {
    if ((sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) != 0) {
        return;
    }
    if (sBattleActivePartyMons[sBattleDefenderSide]->statusCondition != 0) {
        return;
    }
    if ((sBattleTypeModifier & 0x7F) == 0) {
        return;
    }
    if (BattleMon_HasType(sBattleDefenderSide, 3) != 0) {
        return;
    }
    if (Item_GetEffect(sBattleDefenderHeldItem) == 20) {
        return;
    }
    if (sBattleSecondaryEffectBlocked != 0) {
        return;
    }
    if ((sBattleTeams[sBattleDefenderSide]->sideScreens & SIDE_SCREEN_SAFEGUARD) != 0) {
        return;
    }
    sBattleActivePartyMons[sBattleDefenderSide]->statusCondition |= STATUS_POISON;
    BattleSnapshot_SetPrevSideStatus(sBattleDefenderSide, 0xFFFF, 0x8);
    BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
    BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
    BattleSnapshot_SetPrevTextMeta(sBattleDefenderSide, -1);
    BattleSnapshot_AppendPrevText(148);
    if (BattleSnapshot_TryQueuePrevDialogue(sBattleAttackerSide, -2, 60, 6, 2) == 0) {
        BattleSnapshot_TryQueuePrevDialogue(sBattleDefenderSide, -2, 60, 5, 2);
    }
    BattleItem_TryCureMajorStatus(sBattleDefenderSide);
}

extern MoveStatRecord *BattleCom_GetMonTrackedRecord(u8, u8);
/* Inflicts primary Sleep (2..4 turns) on the defender, enforcing item immunity (effect 23), Sleep Clause, Substitute, and miss checks, and queues sleep snapshot and dialogue. */
void BattleEffect_ApplySleep(void) {
    u8 choice;
    u8 next;

    if (Item_GetEffect(sBattleDefenderHeldItem) == 23) {
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(71);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
        return;
    }
    if (sBattleActivePartyMons[sBattleDefenderSide]->statusCondition & STATUS_SLEEP_MASK) {
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(32);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
        return;
    }
    if (sBattleActivePartyMons[sBattleDefenderSide]->statusCondition || BattleParty_HasAliveMonWithStatus(sBattleDefenderSide, STATUS_SLEEP_MASK) ||
        (sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE)) {
        BattleSnapshot_QueueMoveNoEffect(sBattleAttackerSide, sBattleDefenderSide, 0);
        return;
    }
    if (sBattleMoveFailed) {
        BattleSnapshot_QueueMoveMissed(sBattleAttackerSide, sBattleDefenderSide, 1);
        return;
    }
    for (;;) {
        choice = BattleRng_NextByte() & 7;
        next = choice;
        if (choice == 1) {
            next = BattleRng_NextByte() & 7;
        }
        if (next > 0 && next < 4) break;
    }
    sBattleActivePartyMons[sBattleDefenderSide]->statusCondition = next + 1;
    BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
    BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
    BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
    BattleSnapshot_AppendCurrentText(167);
    if (BattleSnapshot_TryQueueCurrentDialogue(sBattleAttackerSide, -2, 60, 6, 1) == 0)
        BattleSnapshot_TryQueueCurrentDialogue(sBattleDefenderSide, -2, 60, 5, 1);
    BattleSnapshot_SetCurrentSideStatus(sBattleDefenderSide, -1, 7);
    BattleSnapshot_BuildCurrentHeader(sBattleDefenderSide, 12);
    BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
    if (sBattleCurrentMoveId == 142) BattleSnapshot_SetCurrentHitResult(5);
    BattleSnapshot_AdvanceWriteSlot();
    if (!BattleItem_TryCureMajorStatus(sBattleDefenderSide)) BattleMove_ClearMultiTurnState(sBattleDefenderSide);
    BattleCom_GetMonTrackedRecord(sBattleDefenderSide, sBattleTeams[sBattleDefenderSide]->activePartyIndex)->unk_0C[1] = 0;
}

/* Heals the attacker for half of sBattleCurrentDamage (minimum 1, clamped to maxHp), appends drain text (0xAF), and queues the move-specific drain header. */
void BattleEffect_ApplyHpDrain(void) {
    u16 amount;

    amount = sBattleCurrentDamage >> 1;
    if (amount == 0) {
        amount++;
    }
    if (sBattleActivePartyMons[sBattleAttackerSide]->hp + amount > sBattleActivePartyMons[sBattleAttackerSide]->maxHp) {
        amount = sBattleActivePartyMons[sBattleAttackerSide]->maxHp - sBattleActivePartyMons[sBattleAttackerSide]->hp;
    }
    sBattleActivePartyMons[sBattleAttackerSide]->hp += amount;
    BattleSnapshot_SetCurrentSideChange(sBattleAttackerSide, -1, amount, 1);
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(0xAF);
    switch (sBattleCurrentMoveId) {
        case 0x8D:
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x51);
            break;
        case 0x47:
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x54);
            break;
        case 0x48:
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x52);
            break;
        case 0xCA:
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x53);
            break;
        default:
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x4A);
            break;
    }
    BattleSnapshot_AdvanceWriteSlot();
}

/* Heals the attacker for half of sBattleCurrentDamage (clamped to maxHp), appends Dream Eater drain text (0xBE), and queues drain header 0x4A. */
void BattleEffect_ApplyDreamEaterDrain(void) {
    u16 delta = (u16)(sBattleCurrentDamage >> 1);
    u16 old_value = sBattleActivePartyMons[sBattleAttackerSide]->hp;
    u16 limit = sBattleActivePartyMons[sBattleAttackerSide]->maxHp;
    if (limit < old_value + delta) { delta = limit - old_value; }
    sBattleActivePartyMons[sBattleAttackerSide]->hp = old_value + delta;
    BattleSnapshot_SetCurrentSideChange(sBattleAttackerSide, -1, (s16)delta, 1);
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(0xBE);
    BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x4A);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Thaws a frozen defender if hit by a burn-effect move, or inflicts secondary burn (0x10), halving defender Attack unless blocked by type, status, Substitute, item 21, or Safeguard. */
void BattleEffect_ApplySecondaryBurn(void) {
    if ((sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) == 0) {
        if (sBattleActivePartyMons[sBattleDefenderSide]->statusCondition != 0) {
            if ((sBattleActivePartyMons[sBattleDefenderSide]->statusCondition & STATUS_FREEZE) != 0) {
                BattleSnapshot_SetPrevSideStatus(sBattleDefenderSide, 0xFFFF, 0);
                BattleSnapshot_SetPrevTextMeta(sBattleDefenderSide, -1);
                BattleSnapshot_AppendPrevText(119);
                BattleSnapshot_BuildPrevHeader(sBattleDefenderSide, 15);
                sBattleActivePartyMons[sBattleDefenderSide]->statusCondition = 0;
            }
        } else {
            if ((sBattleTypeModifier & 0x7F) != 0 &&
                ((u8)sBattleCurrentMoveType == 0 || BattleMon_HasType(sBattleDefenderSide, (u8)sBattleCurrentMoveType) == 0) &&
                Item_GetEffect(sBattleDefenderHeldItem) != 21 &&
                sBattleSecondaryEffectBlocked == 0 &&
                (sBattleTeams[sBattleDefenderSide]->sideScreens & SIDE_SCREEN_SAFEGUARD) == 0) {
                sBattleActiveMons[sBattleDefenderSide]->modifiedAttack >>= 1;
                sBattleActivePartyMons[sBattleDefenderSide]->statusCondition |= STATUS_BURN;
                BattleSnapshot_SetPrevSideStatus(sBattleDefenderSide, 0xFFFF, 0x10);
                BattleSnapshot_SetPrevTextMeta(sBattleDefenderSide, -1);
                BattleSnapshot_AppendPrevText(188);
                BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
                BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
                if (BattleSnapshot_TryQueuePrevDialogue(sBattleAttackerSide, -2, 60, 6, 4) == 0) {
                    BattleSnapshot_TryQueuePrevDialogue(sBattleDefenderSide, -2, 60, 5, 4);
                }
                BattleItem_TryCureMajorStatus(sBattleDefenderSide);
            }
        }
    }
}

/* Inflicts secondary freeze (0x20) unless blocked by Sunny Day (weather 2), same type, Freeze Clause, Substitute, item 22, or Safeguard, and cancels interrupted charge/Fly/Dig state. */
void BattleEffect_ApplySecondaryFreeze(void) {
    u16 saved;

    if ((sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) != 0) {
        return;
    }
    if (sBattleActivePartyMons[sBattleDefenderSide]->statusCondition != 0) {
        return;
    }
    if ((sBattleTypeModifier & 0x7F) == 0) {
        return;
    }
    if (sBattleContext->weather == 2) {
        return;
    }
    if ((u8)sBattleCurrentMoveType != 0 && BattleMon_HasType(sBattleDefenderSide, (u8)sBattleCurrentMoveType) != 0) {
        return;
    }
    if (Item_GetEffect(sBattleDefenderHeldItem) == 22) {
        return;
    }
    if (sBattleSecondaryEffectBlocked != 0) {
        return;
    }
    if (BattleParty_HasAliveMonWithStatus(sBattleDefenderSide, STATUS_FREEZE) != 0) {
        return;
    }
    if (sBattleTeams[sBattleDefenderSide]->sideScreens & SIDE_SCREEN_SAFEGUARD) {
        return;
    }
    sBattleActivePartyMons[sBattleDefenderSide]->statusCondition |= STATUS_FREEZE;
    BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
    BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
    if (sBattleSubstituteHitState == 2) {
        BattleSnapshot_SetCurrentSideStatus(sBattleDefenderSide, -1, 0x20);
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(65);
        BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
        BattleSnapshot_BuildCurrentHeader(sBattleDefenderSide, 59);
        BattleSnapshot_ClearCurrentSideFlags(sBattleDefenderSide, BATTLE_SNAPSHOT_SIDE_FLAG_FLYING | BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND);
        if (BattleSnapshot_TryQueueCurrentDialogue(sBattleAttackerSide, -2, 60, 6, 5) == 0) {
            BattleSnapshot_TryQueueCurrentDialogue(sBattleDefenderSide, -2, 60, 5, 5);
        }
        BattleSnapshot_AdvanceWriteSlot();
    } else {
        BattleSnapshot_SetPrevSideStatus(sBattleDefenderSide, 65535, 0x20);
        BattleSnapshot_SetPrevTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendPrevText(65);
        BattleSnapshot_BuildPrevHeader(sBattleDefenderSide, 14);
        if (BattleSnapshot_TryQueuePrevDialogue(sBattleAttackerSide, -2, 60, 6, 5) == 0) {
            BattleSnapshot_TryQueuePrevDialogue(sBattleDefenderSide, -2, 60, 5, 5);
        }
    }
    if (BattleItem_TryCureMajorStatus(sBattleDefenderSide) == 0) {
        sBattleActiveMons[sBattleDefenderSide]->subStatus1 &= ~SUBSTATUS1_ENDURE;
        sBattleActiveMons[sBattleDefenderSide]->subStatus3 &= ~SUBSTATUS3_MULTI_TURN_LOCKED;
        sBattleActiveMons[sBattleDefenderSide]->unk_13[5] = 0;
        if (sBattleActiveMons[sBattleDefenderSide]->unk_03 == 19 || sBattleActiveMons[sBattleDefenderSide]->unk_03 == 91) {
            sBattleActiveMons[sBattleDefenderSide]->subStatus3 &= ~SUBSTATUS3_SEMI_INVULNERABLE;
        }
        sBattleActiveMons[sBattleDefenderSide]->subStatus4 &= ~SUBSTATUS4_RECHARGE;
        sBattleActiveMons[sBattleDefenderSide]->unk_26[2] = 1;
    }
    if (sBattleSubstituteHitState == 2 && (sBattleActiveMons[sBattleDefenderSide]->unk_03 == 19 || sBattleActiveMons[sBattleDefenderSide]->unk_03 == 91)) {
        saved = sBattleActivePartyMons[sBattleDefenderSide]->statusCondition;
        sBattleActivePartyMons[sBattleDefenderSide]->statusCondition = 0;
        BattleSnapshot_BuildBookmarkedHeader(3, sBattleDefenderSide, 39);
        sBattleActivePartyMons[sBattleDefenderSide]->statusCondition = saved;
    }
}

/* Inflicts secondary paralysis (0x40) on the defender, quartering its modifiedSpeed unless blocked by Substitute, status, immunity, item 24, or Safeguard. */
void BattleEffect_ApplySecondaryParalyze(void) {
    if ((sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) == 0 &&
        sBattleActivePartyMons[sBattleDefenderSide]->statusCondition == 0 &&
        (sBattleTypeModifier & 0x7F) != 0 &&
        Item_GetEffect(sBattleDefenderHeldItem) != 24 &&
        sBattleSecondaryEffectBlocked == 0 &&
        (sBattleTeams[sBattleDefenderSide]->sideScreens & SIDE_SCREEN_SAFEGUARD) == 0) {
        sBattleActivePartyMons[sBattleDefenderSide]->statusCondition |= STATUS_PARALYSIS;
        BattleSnapshot_SetPrevSideStatus(sBattleDefenderSide, 0xFFFF, 0x40);
        BattleSnapshot_SetPrevTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendPrevText(108);
        BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
        BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
        if (BattleSnapshot_TryQueuePrevDialogue(sBattleAttackerSide, -2, 60, 6, 6) == 0) {
            BattleSnapshot_TryQueuePrevDialogue(sBattleDefenderSide, -2, 60, 5, 6);
        }
        sBattleActiveMons[sBattleDefenderSide]->modifiedSpeed >>= 2;
        BattleItem_TryCureMajorStatus(sBattleDefenderSide);
    }
}

/* Sets the attacker's HP and statusCondition to 0 and clears Leech Seed and Destiny Bond flags when using Self-Destruct or Explosion. */
void BattleEffect_ApplyBoomSelfKo(void) {
    BattleSnapshot_SetCurrentSideChange(sBattleAttackerSide, -1, (s16)(-sBattleActivePartyMons[sBattleAttackerSide]->hp), 3);
    BattleSnapshot_SetCurrentSideStatus(sBattleAttackerSide, -1, 0);
    sBattleActivePartyMons[sBattleAttackerSide]->statusCondition = 0;
    sBattleActivePartyMons[sBattleAttackerSide]->hp = 0;
    sBattleActiveMons[sBattleAttackerSide]->subStatus4 &= (0xFFFF & ~SUBSTATUS4_LEECH_SEED);
    sBattleActiveMons[sBattleAttackerSide]->subStatus5 &= (0xFFFF & ~SUBSTATUS5_DESTINY_BOND);
}

/* Copies the defender's last used move (unk_26[0]) if valid and not already known by the user, loads its command stream, and restarts execution; fails with text 0x8C otherwise. */
void BattleEffect_ApplyMirrorMove(void) {
    u8 a2;

    sBattleActiveMons[sBattleAttackerSide]->unk_26[0] = 0;
    sBattleActiveMons[sBattleAttackerSide]->unk_26[1] = 0;

    a2 = sBattleActiveMons[sBattleDefenderSide]->unk_26[0];

    if (a2 == 0 || a2 == sBattleActiveMons[sBattleAttackerSide]->moves[0] || a2 == sBattleActiveMons[sBattleAttackerSide]->moves[1] || a2 == sBattleActiveMons[sBattleAttackerSide]->moves[2] || a2 == sBattleActiveMons[sBattleAttackerSide]->moves[3]) {
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x8C);
        BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
        BattleSnapshot_AdvanceWriteSlot();
        BattleCommand_TerminateStream();
    } else {
        sBattleTeams[sBattleAttackerSide]->selectedCommand = 0xFF;
        sBattleTeams[sBattleAttackerSide]->unk_001 = a2;
        Battle_LoadMoveCommandStream(a2);
        BattleCommand_RestartForCalledMove();
    }
}
/* Empty no-op stub occupying command slot 0x17 of sBattleCommandHandlers (referenced by Pay Day effect 0x22 stream sPayDayCommandStream). */
void func_84129B60_padding1(void) {}

/* Returns 1 if the attacker's move slot arg0 is non-empty, not Curse-type (0x13), and differs from both of the attacker's current types. */
s32 BattleEffect_IsValidConversionMoveSlot(u8 arg0) {
    u8 value;
    value = sBattleActiveMons[sBattleAttackerSide]->moves[arg0];
    if (value == 0) {
        return 0;
    }
    value = Move_GetType(value);
    if (value == 0x13) {
        return 0;
    }
    if (value == sBattleActiveMons[sBattleAttackerSide]->type1) {
        return 0;
    }
    if (value == sBattleActiveMons[sBattleAttackerSide]->type2) {
        return 0;
    }
    return 1;
}

/* Returns 1 if the attacker has at least one move slot whose type is valid for Conversion. */
s32 BattleEffect_HasValidConversionMove(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (BattleEffect_IsValidConversionMoveSlot((u8) i) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Changes the attacker's type1 and type2 to the type of a randomly chosen valid known move and appends type-change text (0x3C), or fails with text 0xB5. */
void BattleEffect_ApplyConversion(void) {
    u8 var;

    if (BattleEffect_HasValidConversionMove() != 0) {
        do {
            var = BattleRng_NextByte() & 3;
        } while (BattleEffect_IsValidConversionMoveSlot(var) == 0);

        var = Move_GetType(sBattleActiveMons[sBattleAttackerSide]->moves[var]);
        sBattleActiveMons[sBattleAttackerSide]->type1 = var;
        sBattleActiveMons[sBattleAttackerSide]->type2 = var;
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        func_8004C54C(0x2F, Type_GetName(var));
        BattleSnapshot_AppendPrevText(0x3C);
    } else {
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendPrevText(0xB5);
    }
}

extern u8 sBattleAttackerSide, sBattleDefenderSide;
// Resets all seven stat stages (bytes 0x1E-0x24, 7 = neutral; BattleStats_CanModifyStage bounds them to
// 1-13) of both active Pokemon, then has BattleStats_RecalculateSideStats recompute the five stats at 0x3C
// from those stages.
void BattleEffect_ApplyHaze(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        sBattleActiveMons[sBattleAttackerSide]->statStages[i] = 7;
        sBattleActiveMons[sBattleDefenderSide]->statStages[i] = 7;
    }
    BattleStats_RecalculateSideStats(sBattleAttackerSide);
    BattleStats_RecalculateSideStats(sBattleDefenderSide);
    BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendPrevText(104);
}

/* Decrements the Bide turn counter (unk_12): while > 0 queues storing-energy text (0x35) and stops; at 0 unleashes 2x effectCounter damage (capped at 0xFFFF) and seeks to opcode 0x1B. */
void BattleEffect_UpdateOrUnleashBide(void) {
    if (sBattleActiveMons[sBattleAttackerSide]->subStatus3 & SUBSTATUS3_BIDE) {
        sBattleActiveMons[sBattleAttackerSide]->unk_12--;
        if (sBattleActiveMons[sBattleAttackerSide]->unk_12 > 0) {
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_AppendCurrentText(0x35);
            BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
            BattleSnapshot_AdvanceWriteSlot();
            BattleCommand_TerminateStream();
        } else {
            sBattleActiveMons[sBattleAttackerSide]->subStatus3 &= ~SUBSTATUS3_BIDE;
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_AppendCurrentText(0x36);
            *(u8 *)&sBattleCurrentMovePower = 1;
            sBattleCurrentDamage = sBattleActiveMons[sBattleAttackerSide]->effectCounter * 2;
            sBattleActiveMons[sBattleAttackerSide]->effectCounter = 0;
            sBattleActiveMons[sBattleAttackerSide]->unk_26[3] = 0;
            sBattleCurrentMoveId = 0x75;
            if (sBattleCurrentDamage >= 0x10000) {
                sBattleCurrentDamage = 0xFFFF;
            }
            if (sBattleCurrentDamage == 0) {
                sBattleMoveFailed = 1;
            }
            BattleCommand_SeekForwardToOpcode(0x1B);
        }
    }
}

/* Starts Bide by setting active flag subStatus3 */
void BattleEffect_StartBide(void) {
    u8 *temp_v0;

    sBattleActiveMons[sBattleAttackerSide]->subStatus3 |= SUBSTATUS3_BIDE;
    sBattleActiveMons[sBattleAttackerSide]->effectCounter = 0;
    sBattleActiveMons[sBattleAttackerSide]->unk_12 = (BattleRng_NextByte() & 1) + 2;
    BattleCommand_TerminateStream();
}

/* Returns 1 if Roar or Whirlwind can force a switch: the user must act second (BattleTurn_IsActingFirst == 0) and the target must have a switchable party Pokemon. */
s32 BattleEffect_CanForceSwitchOut(u8 arg0) {
    s32 var_a0;

    var_a0 = BattleTurn_IsActingFirst() == 0;
    if (var_a0 != 0) {
        var_a0 = BattleParty_HasSwitchableMon(arg0) != 0;
    }
    return var_a0;
}

/* Returns 1 if party slot arg1 on side arg0 cannot be chosen by Roar/Whirlwind (already active, out of range, fainted, or wrong tag-team half). */
s32 BattleEffect_IsInvalidForceSwitchSlot(u8 arg0, u8 arg1) {
    s32 result = arg1;
    BattleTeam *ptr = sBattleTeams[arg0];
    u8 *record = ptr;
    record += (u32)arg1 * sizeof(BattleMon);
    if (result == ptr->activePartyIndex)
        return 1;
    if (result >= ptr->pickedCount)
        return 1;
    if (*(u16 *)(record + 0x3E) == 0)
        return 1;
    if (ptr->unk_012 != 0) {
        if (ptr->activePartyIndex < ptr->partnerSplitIndex) {
            if (result < ptr->partnerSplitIndex)
                return 1;
        } else if (result >= ptr->partnerSplitIndex)
            return 1;
    }
    return 0;
}

/* Executes Roar/Whirlwind: picks a random valid target party slot, switches it in via Battle_ApplyForcedSwitchIn, queues dragged-out text (0x45) and headers 0x2D..0x2F, and applies Spikes. */
void BattleEffect_ForceSwitchOut(void) {
    if (BattleEffect_CanForceSwitchOut(sBattleDefenderSide) != 0) {
        if (sBattleMoveFailed != 0)
            BattleSnapshot_QueueMoveMissed(sBattleAttackerSide, sBattleDefenderSide, 1);
        else {
            u8 value;
            do {
                value = BattleRng_NextByte() & 7;
            } while (BattleEffect_IsInvalidForceSwitchSlot(sBattleDefenderSide, value) != 0);
            BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
            BattleSnapshot_AdvanceWriteSlot();
            Battle_ApplyForcedSwitchIn(sBattleDefenderSide, value);
            BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
            func_8004C54C(0x1C, sBattleActivePartyMons[sBattleDefenderSide]->nickname);
            BattleSnapshot_AppendCurrentText(0x45);
            if (sBattleActivePartyMons[sBattleDefenderSide]->statusCondition & STATUS_SLEEP_MASK)
                BattleSnapshot_BuildCurrentHeader(sBattleDefenderSide, 0x2F);
            else if (sBattleActivePartyMons[sBattleDefenderSide]->statusCondition & STATUS_FREEZE)
                BattleSnapshot_BuildCurrentHeader(sBattleDefenderSide, 0x2E);
            else
                BattleSnapshot_BuildCurrentHeader(sBattleDefenderSide, 0x2D);
            BattleSnapshot_AdvanceWriteSlot();
            Battle_ApplySpikesDamage(sBattleDefenderSide);
        }
    } else
        BattleSnapshot_QueueTargetMoveFailed(sBattleAttackerSide);
}

/* Initializes or decrements the multi-hit counter (unk_12 / effectCounter) for 2-hit (0x2C/0x4D), Triple Kick (0x68), Beat Up (0x9A), and 2..5-hit moves, rewinding to opcode 3 between hits. */
void BattleEffect_AdvanceMultiHitLoop(void) {
    u8 choice;
    u8 timer;
    if (sBattleActiveMons[sBattleAttackerSide]->subStatus3 & SUBSTATUS3_IN_LOOP) {
        sBattleActiveMons[sBattleAttackerSide]->unk_12--;
        if (sBattleActiveMons[sBattleAttackerSide]->unk_12 != 0) goto update;
        sBattleActiveMons[sBattleAttackerSide]->subStatus3 &= ~SUBSTATUS3_IN_LOOP;
        sBattleActiveMons[sBattleAttackerSide]->effectCounter = 0;
        if (sBattleCurrentMoveId == 0xFB) {
            BattleSnapshot_SetPrevAnimParams(0, 0);
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x28);
            BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
            BattleSnapshot_AdvanceWriteSlot();
        }
        return;
    }
    sBattleActiveMons[sBattleAttackerSide]->subStatus3 |= SUBSTATUS3_IN_LOOP;
    switch (sBattleCurrentMoveEffect) {
    case 0x2C:
    case 0x4D:
        sBattleActiveMons[sBattleAttackerSide]->unk_12 = 1;
        sBattleActiveMons[sBattleAttackerSide]->effectCounter = 2;
        break;
    case 0x68:
        do { choice = BattleRng_NextByte() & 3; } while (choice == 0);
        choice = (u8)(choice - 1);
        if (choice > 0) {
            sBattleActiveMons[sBattleAttackerSide]->unk_12 = choice;
            choice = (u8)(choice + 1);
            sBattleActiveMons[sBattleAttackerSide]->effectCounter = choice;
        } else {
            sBattleActiveMons[sBattleAttackerSide]->subStatus3 &= ~SUBSTATUS3_IN_LOOP;
            sBattleActiveMons[sBattleAttackerSide]->effectCounter = 1;
            BattleSnapshot_SetBookmarkedAnimParams(1, 0, 0);
            return;
        }
        break;
    case 0x9A:
        if (sBattleTeams[sBattleAttackerSide]->pickedCount < 2) {
            sBattleActiveMons[sBattleAttackerSide]->subStatus3 &= ~SUBSTATUS3_IN_LOOP;
            BattleSnapshot_SetPrevAnimParams(0, 0);
            BattleCommand_BeatUpFailText();
            BattleCommand_TerminateStream();
            return;
        }
        sBattleActiveMons[sBattleAttackerSide]->unk_12 = sBattleTeams[sBattleAttackerSide]->pickedCount - 1;
        sBattleActiveMons[sBattleAttackerSide]->effectCounter = sBattleTeams[sBattleAttackerSide]->unk_009;
        break;
    default:
        choice = BattleRng_NextByte() & 3;
        if (choice >= 2) choice = BattleRng_NextByte() & 3;
        choice += 1;
        sBattleActiveMons[sBattleAttackerSide]->unk_12 = choice;
        choice = (u8)(choice + 1);
        sBattleActiveMons[sBattleAttackerSide]->effectCounter = choice;
    }
update:
    BattleCommand_SeekBackwardToOpcode(3);
}

/* Sets the defender's flinch flag (subStatus3 */
void BattleEffect_ApplyFlinch(void) {
    if (!(sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) &&
        !(sBattleActivePartyMons[sBattleDefenderSide]->statusCondition & (STATUS_SLEEP_MASK | STATUS_FREEZE)) &&
        (BattleTurn_IsActingFirst() != 0) &&
        (sBattleSecondaryEffectBlocked == 0)) {
        sBattleActiveMons[sBattleDefenderSide]->subStatus3 |= SUBSTATUS3_FLINCHED;
        sBattleActiveMons[sBattleDefenderSide]->subStatus4 &= (0xFFFF & ~SUBSTATUS4_RECHARGE);
    }
}

/* Resolves OHKO moves (Guillotine, Horn Drill, Fissure): fails if immune or user level < target level, else adds 2x level difference to accuracy, checks hit, and sets damage to 65535. */
void BattleEffect_ApplyOneHitKo(void) {
    sBattleCurrentDamage = 0;
    if (!(sBattleTypeModifier & 0x7F) || sBattleActivePartyMons[sBattleAttackerSide]->level < sBattleActivePartyMons[sBattleDefenderSide]->level) {
        sBattleCritFlag = 255;
        sBattleDisplayCritResult = 255;
        sBattleMoveFailed = 1;
    } else {
        u16 result = Move_GetAccuracy(sBattleCurrentMoveId);
        result += (sBattleActivePartyMons[sBattleAttackerSide]->level - sBattleActivePartyMons[sBattleDefenderSide]->level) * 2;
        if (result >= 256) {
            result = 255;
        }
        sBattleCurrentMoveAccuracy = result;
        BattleMove_CheckHitAccuracy();
        if (sBattleMoveFailed == 0) {
            sBattleCurrentDamage = 65535;
            sBattleCritFlag = 2;
            sBattleDisplayCritResult = 2;
        }
    }
}

/* Deals 1/4 of sBattleCurrentDamage (minimum 1) as recoil damage to the attacker and queues recoil text (0x38) and header 0x14 if the defender's side still has alive Pokemon. */
void BattleEffect_ApplyRecoilDamage(void) {
    s32 amount;
    s32 value;
    if (BattleParty_CountActiveSideAlive(sBattleDefenderSide) > 0) {
        amount = sBattleCurrentDamage >> 2;
        if (amount == 0) amount++;
        value = sBattleActivePartyMons[sBattleAttackerSide]->hp;
        if (value < amount) amount = value;
        sBattleActivePartyMons[sBattleAttackerSide]->hp = value - amount;
        BattleSnapshot_SetCurrentSideChange(sBattleAttackerSide, -1, (s16)(-amount), 2);
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x38);
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x14);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Sets the attacker's Mist flag (subStatus4 */
void BattleEffect_ApplyMist(void) {
    BattleMonRuntime *ptr = sBattleActiveMons[sBattleAttackerSide];
    if (ptr->subStatus4 & SUBSTATUS4_MIST) {
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendPrevText(0xB5);
    } else {
        ptr->subStatus4 |= SUBSTATUS4_MIST;
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendPrevText(0x2F);
    }
}

/* Sets the attacker's Focus Energy flag (subStatus4 */
void BattleEffect_ApplyFocusEnergy(void) {
    BattleMonRuntime *ptr = sBattleActiveMons[sBattleAttackerSide];
    if (ptr->subStatus4 & SUBSTATUS4_FOCUS_ENERGY) {
        BattleSnapshot_QueueUserMoveFailed(sBattleAttackerSide);
        return;
    }
    ptr->subStatus4 |= SUBSTATUS4_FOCUS_ENERGY;
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(0x58);
    BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Inflicts primary confusion (2..5 turns, subStatus3 */
void BattleEffect_ApplyConfusion(void) {
    u8 type;
    if (Item_GetEffect(sBattleDefenderHeldItem) == 25) {
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(71);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
    } else {
        if ((sBattleActiveMons[sBattleDefenderSide]->subStatus3 & SUBSTATUS3_CONFUSED) != 0) {
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_AppendCurrentText(96);
            BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
            BattleSnapshot_AdvanceWriteSlot();
        } else if ((sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) != 0) {
            if (sBattleCurrentMoveEffect != 76 && sBattleCurrentMoveEffect != 92 && sBattleCurrentMoveEffect != 118) {
                BattleSnapshot_QueueMoveNoEffect(sBattleAttackerSide, sBattleDefenderSide, 1);
            }
        } else if (sBattleMoveFailed != 0) {
            if (sBattleCurrentMoveEffect != 76 && sBattleCurrentMoveEffect != 92 && sBattleCurrentMoveEffect != 118) {
                BattleSnapshot_QueueMoveMissed(sBattleAttackerSide, sBattleDefenderSide, 1);
            }
        } else {
            sBattleActiveMons[sBattleDefenderSide]->unk_13[0] = (BattleRng_NextByte() & 0x3) + 2;
            sBattleActiveMons[sBattleDefenderSide]->subStatus3 |= SUBSTATUS3_CONFUSED;
            BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
            BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
            BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
            BattleSnapshot_AppendCurrentText(94);
            if (BattleSnapshot_TryQueueCurrentDialogue(sBattleAttackerSide, -2, 60, 6, 9) == 0) {
                BattleSnapshot_TryQueueCurrentDialogue(sBattleDefenderSide, -2, 60, 5, 9);
            }
            BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
            if (sBattleCurrentMoveId == 186) {
                BattleSnapshot_SetCurrentHitResult(5);
            } else {
                BattleSnapshot_SetCurrentHitResult(0);
            }
            BattleSnapshot_AdvanceWriteSlot();
            type = Item_GetEffect(sBattleDefenderHeldItem);
            if (type == 15 || type == 16) {
                sBattleActivePartyMons[sBattleDefenderSide]->heldItem = 0;
                sBattleDefenderHeldItem = 0;
                sBattleActiveMons[sBattleDefenderSide]->subStatus3 &= ~SUBSTATUS3_CONFUSED;
                BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
                BattleSnapshot_AppendCurrentText(95);
                BattleSnapshot_BuildCurrentHeader(sBattleDefenderSide, 86);
                BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
                BattleSnapshot_AdvanceWriteSlot();
            }
        }
    }
}

/* Inflicts secondary confusion (2..5 turns) on the defender unless blocked by item 25, secondary block, Safeguard, Substitute, or existing confusion, and triggers Bitter/Miracle Berry cure. */
void BattleEffect_ApplySecondaryConfusion(void) {
    u8 type;
    if (Item_GetEffect(sBattleDefenderHeldItem) != 25 && sBattleSecondaryEffectBlocked == 0 && !(sBattleTeams[sBattleDefenderSide]->sideScreens & SIDE_SCREEN_SAFEGUARD) && !(sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) && !(sBattleActiveMons[sBattleDefenderSide]->subStatus3 & SUBSTATUS3_CONFUSED)) {
        sBattleActiveMons[sBattleDefenderSide]->unk_13[0] = (BattleRng_NextByte() & 3) + 2;
        sBattleActiveMons[sBattleDefenderSide]->subStatus3 |= SUBSTATUS3_CONFUSED;
        BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
        BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
        BattleSnapshot_SetPrevTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendPrevText(94);
        if (BattleSnapshot_TryQueuePrevDialogue(sBattleAttackerSide, -2, 60, 6, 9) == 0) {
            BattleSnapshot_TryQueuePrevDialogue(sBattleDefenderSide, -2, 60, 5, 9);
        }
        type = Item_GetEffect(sBattleDefenderHeldItem);
        if (type == 15 || type == 16) {
            sBattleActivePartyMons[sBattleDefenderSide]->heldItem = 0;
            sBattleDefenderHeldItem = 0;
            sBattleActiveMons[sBattleDefenderSide]->subStatus3 &= ~SUBSTATUS3_CONFUSED;
            BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
            BattleSnapshot_AppendCurrentText(95);
            BattleSnapshot_BuildCurrentHeader(sBattleDefenderSide, 86);
            BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
            BattleSnapshot_AdvanceWriteSlot();
        }
    }
}

extern MoveStatRecord *BattleCom_GetMonTrackedRecord(u8, u8);
extern s32 BattleCom_SetMonTrackedFlag(u8, u8, s32);

/* Heals the attacker for full HP with 2-turn sleep and status cure when using Rest (0x9C), or heals 1/2 max HP for Recover/Softboiled/Milk Drink; fails with text 0x76 at full HP. */
void BattleEffect_ApplyRecoveryOrRest(void) {
    if (sBattleActivePartyMons[sBattleAttackerSide]->hp >= sBattleActivePartyMons[sBattleAttackerSide]->maxHp) {
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x76);
        BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
        BattleSnapshot_AdvanceWriteSlot();
        return;
    }
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    if (sBattleCurrentMoveId == 0x9C) {
        sBattleActiveMons[sBattleAttackerSide]->subStatus5 &= (0xFFFF & ~SUBSTATUS5_TOXIC);
        BattleCom_SetMonTrackedFlag(sBattleAttackerSide, sBattleTeams[sBattleAttackerSide]->activePartyIndex, 0x20);
        BattleCom_GetMonTrackedRecord(sBattleAttackerSide, sBattleTeams[sBattleAttackerSide]->activePartyIndex)->unk_0C[1] = 0;
        if (sBattleActivePartyMons[sBattleAttackerSide]->statusCondition != 0) {
            BattleSnapshot_AppendCurrentText(0x4F);
        } else {
            BattleSnapshot_AppendCurrentText(0x4E);
        }
        sBattleActivePartyMons[sBattleAttackerSide]->statusCondition = 3;
        BattleStats_RecalculateSideStats(sBattleAttackerSide);
        BattleSnapshot_SetCurrentSideChange(sBattleAttackerSide, -1, (s16)BattleMon_RestoreHp(sBattleAttackerSide, sBattleActivePartyMons[sBattleAttackerSide]->maxHp), 1);
        BattleSnapshot_SetCurrentSideStatus(sBattleAttackerSide, -1, 7);
    } else {
        BattleSnapshot_SetCurrentSideChange(sBattleAttackerSide, -1, (s16)BattleMon_RestoreHp(sBattleAttackerSide, (u16)BattleMon_CalcClampedHpFractionHeal(sBattleAttackerSide, 1)), 1);
    }
    BattleSnapshot_AppendCurrentText(0x50);
    BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0);
    BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
}

void _bcopy(void *, void *, s32);
s32 Model_ComputeNicknameColorForSpecies(u8 *, BattleMon *, u8);              /* extern */

/* Copies the defender's species, DVs, minimized state, moves (5 PP each, 1 PP for Sketch 0xA6), types, stats, stat stages, and nickname color onto the attacker, setting subStatus5 */
void BattleEffect_ApplyTransform(void) {
    u8 var_a1;
    BattleMonRuntime *temp_v0;
    BattleMonRuntime *temp_v0_2;
    u8 temp_a0;

    sBattleActiveMons[sBattleAttackerSide]->unk_26[0] = 0;
    sBattleActiveMons[sBattleAttackerSide]->unk_26[1] = 0;
    temp_v0 = sBattleActiveMons[sBattleDefenderSide];
    if ((temp_v0->subStatus5 & SUBSTATUS5_TRANSFORMED) || (temp_v0->subStatus3 & SUBSTATUS3_SEMI_INVULNERABLE)) {
        BattleSnapshot_SetBookmarkedHitResult(0U, 1U);
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendPrevText(0xB5U);
        return;
    }
    temp_v0_2 = sBattleActiveMons[sBattleAttackerSide];
    temp_v0_2->subStatus5 |= SUBSTATUS5_TRANSFORMED;
    sBattleActiveMons[sBattleAttackerSide]->unk_13[2] = 0;
    sBattleActiveMons[sBattleAttackerSide]->disabledMove = 0;
    sBattleActiveMons[sBattleAttackerSide]->species = sBattleActiveMons[sBattleDefenderSide]->species;
    sBattleActiveMons[sBattleAttackerSide]->displaySpecies = sBattleActiveMons[sBattleDefenderSide]->displaySpecies;
    sBattleActiveMons[sBattleAttackerSide]->dvs = sBattleActiveMons[sBattleDefenderSide]->dvs;
    sBattleActiveMons[sBattleAttackerSide]->minimized = sBattleActiveMons[sBattleDefenderSide]->minimized;
    _bcopy(sBattleActiveMons[sBattleDefenderSide]->moves, sBattleActiveMons[sBattleAttackerSide]->moves, 4);
    _bcopy(&sBattleActiveMons[sBattleDefenderSide]->type1, &sBattleActiveMons[sBattleAttackerSide]->type1, 2);
    _bcopy(&sBattleActiveMons[sBattleDefenderSide]->unmodifiedAttack, &sBattleActiveMons[sBattleAttackerSide]->unmodifiedAttack, 0xA);
    _bcopy(&sBattleActiveMons[sBattleDefenderSide]->modifiedAttack, &sBattleActiveMons[sBattleAttackerSide]->modifiedAttack, 0xA);
    _bcopy(sBattleActiveMons[sBattleDefenderSide]->statStages, sBattleActiveMons[sBattleAttackerSide]->statStages, 7);
    Model_ComputeNicknameColorForSpecies(&sBattleActiveMons[sBattleAttackerSide]->colorAdjustment, sBattleActivePartyMons[sBattleAttackerSide], sBattleActiveMons[sBattleDefenderSide]->species);
    for (var_a1 = 0; var_a1 < 4; var_a1++) {
        temp_a0 = sBattleActiveMons[sBattleAttackerSide]->moves[var_a1];
        if (temp_a0 == 0) {
            sBattleActiveMons[sBattleAttackerSide]->pp[var_a1] = 0;
        } else if (temp_a0 == 0xA6) {
            sBattleActiveMons[sBattleAttackerSide]->pp[var_a1] = 1;
        } else {
            sBattleActiveMons[sBattleAttackerSide]->pp[var_a1] = 5;
        }
    }
    BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendPrevText(0x3DU);
    BattleSnapshot_SetPrevSideAppearance(sBattleAttackerSide);
}

/* Activates Light Screen (effect 0x23, bit 8, text 0x4B) or Reflect (effect 0x41, bit 0x10, text 0x4C) for 5 turns on the attacker's team, or fails if already active. */
void BattleEffect_ApplyScreen(void) {
    BattleTeam *ptr;
    u8 flags;
    if (sBattleCurrentMoveEffect == 0x23) {
        ptr = sBattleTeams[sBattleAttackerSide];
        flags = ptr->sideScreens;
        if (flags & SIDE_SCREEN_LIGHT_SCREEN) {
            BattleSnapshot_QueueUserMoveFailed(sBattleAttackerSide);
            return;
        }
        ptr->sideScreens = flags | SIDE_SCREEN_LIGHT_SCREEN;
        sBattleTeams[sBattleAttackerSide]->lightScreenTurns = 5;
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x4B);
        BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
        BattleSnapshot_AdvanceWriteSlot();
    } else if (sBattleCurrentMoveEffect == 0x41) {
        ptr = sBattleTeams[sBattleAttackerSide];
        flags = ptr->sideScreens;
        if (flags & SIDE_SCREEN_REFLECT) {
            BattleSnapshot_QueueUserMoveFailed(sBattleAttackerSide);
            return;
        }
        ptr->sideScreens = flags | SIDE_SCREEN_REFLECT;
        sBattleTeams[sBattleAttackerSide]->reflectTurns = 5;
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x4C);
        BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Inflicts primary Poison (0x08) or Toxic bad poison (effect 33, subStatus5 */
void BattleEffect_ApplyPoisonOrToxic(void) {
    if ((sBattleTypeModifier & 0x7F) == 0 || BattleMon_HasType(sBattleDefenderSide, 3) != 0) {
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(102);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
    } else if ((sBattleActivePartyMons[sBattleDefenderSide]->statusCondition & STATUS_POISON) != 0) {
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(150);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
    } else if (Item_GetEffect(sBattleDefenderHeldItem) == 20) {
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(71);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
    } else {
        if (sBattleActivePartyMons[sBattleDefenderSide]->statusCondition != 0 || (sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) != 0) {
            BattleSnapshot_QueueMoveNoEffect(sBattleAttackerSide, sBattleDefenderSide, 0);
        } else if (sBattleMoveFailed != 0) {
            BattleSnapshot_QueueMoveMissed(sBattleAttackerSide, sBattleDefenderSide, 1);
        } else {
            sBattleActivePartyMons[sBattleDefenderSide]->statusCondition = sBattleActivePartyMons[sBattleDefenderSide]->statusCondition | STATUS_POISON;
            BattleSnapshot_SetCurrentSideStatus(sBattleDefenderSide, -1, 0x8);
            BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
            BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
            if (sBattleCurrentMoveEffect == 33) {
                sBattleActiveMons[sBattleDefenderSide]->subStatus5 |= SUBSTATUS5_TOXIC;
                sBattleActiveMons[sBattleDefenderSide]->unk_13[1] = 0;
                BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
                BattleSnapshot_AppendCurrentText(149);
                if (BattleSnapshot_TryQueueCurrentDialogue(sBattleAttackerSide, -2, 60, 6, 3) == 0) {
                    BattleSnapshot_TryQueueCurrentDialogue(sBattleDefenderSide, -2, 60, 5, 3);
                }
            } else {
                BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
                BattleSnapshot_AppendCurrentText(148);
                if (BattleSnapshot_TryQueueCurrentDialogue(sBattleAttackerSide, -2, 60, 6, 2) == 0) {
                    BattleSnapshot_TryQueueCurrentDialogue(sBattleDefenderSide, -2, 60, 5, 2);
                }
            }
            BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
            BattleSnapshot_AdvanceWriteSlot();
            BattleItem_TryCureMajorStatus(sBattleDefenderSide);
        }
    }
}

/* Inflicts primary paralysis (0x40) on the defender, recalculating its speed, checking type immunity, existing status, item 24, Substitute, miss, and berry cure. */
void BattleEffect_ApplyParalyze(void) {
    if ((sBattleTypeModifier & 0x7F) == 0) {
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(102);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
    } else if ((sBattleActivePartyMons[sBattleDefenderSide]->statusCondition & STATUS_PARALYSIS) != 0) {
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(110);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
    } else if (Item_GetEffect(sBattleDefenderHeldItem) == 24) {
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(71);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
    } else {
        if (sBattleActivePartyMons[sBattleDefenderSide]->statusCondition != 0 || (sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) != 0) {
            BattleSnapshot_QueueMoveNoEffect(sBattleAttackerSide, sBattleDefenderSide, 0);
        } else if (sBattleMoveFailed != 0) {
            BattleSnapshot_QueueMoveMissed(sBattleAttackerSide, sBattleDefenderSide, 1);
        } else {
            sBattleActivePartyMons[sBattleDefenderSide]->statusCondition = sBattleActivePartyMons[sBattleDefenderSide]->statusCondition | STATUS_PARALYSIS;
            BattleStats_RecalculateSideStats(sBattleDefenderSide);
            BattleSnapshot_SetCurrentSideStatus(sBattleDefenderSide, -1, 0x40);
            BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
            BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
            if (BattleSnapshot_TryQueueCurrentDialogue(sBattleAttackerSide, -2, 60, 6, 6) == 0) {
                BattleSnapshot_TryQueueCurrentDialogue(sBattleDefenderSide, -2, 60, 5, 6);
            }
            BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
            BattleSnapshot_AppendCurrentText(108);
            BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
            BattleSnapshot_AdvanceWriteSlot();
            BattleItem_TryCureMajorStatus(sBattleDefenderSide);
        }
    }
}

/* Creates a Substitute doll (subStatus4 */
void BattleEffect_ApplySubstitute(void) {
    BattleMon *resource;
    u8 flags;
    u16 value;
    flags = sBattleActiveMons[sBattleAttackerSide]->subStatus4;
    if (SUBSTATUS4_SUBSTITUTE & flags) {
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x7E);
        BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
        BattleSnapshot_AdvanceWriteSlot();
        return;
    }
    resource = sBattleActivePartyMons[sBattleAttackerSide];
    if (((resource->maxHp) >> 2) >= resource->hp) {
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x7F);
        BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
        BattleSnapshot_AdvanceWriteSlot();
        return;
    }
    sBattleActiveMons[sBattleAttackerSide]->subStatus4 = flags | SUBSTATUS4_SUBSTITUTE;
    value = (u8)BattleMon_CalcClampedHpFractionLoss(sBattleAttackerSide, 2);
    sBattleActiveMons[sBattleAttackerSide]->substituteHp = value;
    sBattleActiveMons[sBattleAttackerSide]->unk_1B = 0;
    sBattleActiveMons[sBattleAttackerSide]->unk_1C = 0;
    BattleSnapshot_SetCurrentSideChange(sBattleAttackerSide, -1, (s16)(-BattleMon_DeductHp(sBattleAttackerSide, value)), 1);
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(0x7C);
    BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0);
    BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Sets the attacker's must-recharge flag (subStatus4 */
extern u8 sBattleAttackerSide;  void BattleEffect_SetRechargeFlag(void) { sBattleActiveMons[sBattleAttackerSide]->subStatus4 |= SUBSTATUS4_RECHARGE; }

/* Returns 1 if the defender's last used move can be copied by Mimic (move hit, target not Fly/Dig, last move nonzero and not Struggle 0xA5, and not already known). */
s32 BattleEffect_CanMimicTargetMove(void) {
    u8 value; u8 i;
    if (sBattleMoveFailed != 0) return 0;
    if ((sBattleActiveMons[sBattleDefenderSide]->subStatus3 & SUBSTATUS3_SEMI_INVULNERABLE) != 0) return 0;
    value = sBattleActiveMons[sBattleDefenderSide]->unk_26[0];
    if (value == 0 || value == 0xA5) return 0;
    for (i = 0; i < 4; i++) if (sBattleActiveMons[sBattleAttackerSide]->moves[(unsigned long)i] == value) return 0;
    return 1;
}

/* Replaces the attacker's Mimic move slot with the defender's last used move (5 PP) and appends learned text (0x85), or appends protected/failed text (0xB6/0xB5). */
void BattleEffect_ApplyMimic(void) {
    sBattleActiveMons[sBattleAttackerSide]->unk_26[0] = 0;
    sBattleActiveMons[sBattleAttackerSide]->unk_26[1] = 0;
    if (BattleEffect_CanMimicTargetMove() != 0) {
        sBattleActiveMons[sBattleAttackerSide]->moves[sBattleCurrentMoveSlot] = sBattleActiveMons[sBattleDefenderSide]->unk_26[0];
        sBattleActiveMons[sBattleAttackerSide]->pp[sBattleCurrentMoveSlot] = 5;
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        func_8004C54C(0x1EU, (s32)Move_GetName(sBattleActiveMons[sBattleDefenderSide]->unk_26[0]));
        BattleSnapshot_AppendCurrentText(0x85U);
    } else {
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        if (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_PROTECT) {
            BattleSnapshot_AppendCurrentText(0xB6U);
        } else {
            BattleSnapshot_AppendCurrentText(0xB5U);
        }
    }
    BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
    BattleSnapshot_AdvanceWriteSlot();
}

extern u8 sMetronomeExcludedMoves[]; extern s32 BattleUtil_IsByteInTerminatedList(u8, u8 *);
/* Returns 1 if move ID arg0 is invalid for Metronome (0, >= 0xFC, in exclusion list sMetronomeExcludedMoves, or already known by the attacker). */
s32 BattleEffect_IsMetronomeMoveExcluded(u8 arg0) {
    u8 i;

    if (arg0 == 0 || arg0 >= 0xFC) {
        return 1;
    }
    if (BattleUtil_IsByteInTerminatedList(arg0, sMetronomeExcludedMoves) != 0) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (sBattleActiveMons[sBattleAttackerSide]->moves[(unsigned long) i] == arg0) {
            return 1;
        }
    }
    return 0;
}

/* Rolls a random non-excluded move via BattleEffect_IsMetronomeMoveExcluded, loads its command stream, and restarts execution for the called move. */
void BattleEffect_ApplyMetronome(void) {
    u8 value;
    sBattleActiveMons[sBattleAttackerSide]->unk_26[0] = 0;
    sBattleActiveMons[sBattleAttackerSide]->unk_26[1] = 0;
    do {
        value = BattleRng_NextByte() & 0xFF;
    } while (BattleEffect_IsMetronomeMoveExcluded(value));
    sBattleTeams[sBattleAttackerSide]->selectedCommand = 0xFF;
    sBattleTeams[sBattleAttackerSide]->unk_001 = value;
    Battle_LoadMoveCommandStream(value);
    BattleCommand_RestartForCalledMove();
}

/* mkdraft:BattleEffect_ApplyLeechSeed begin */

/* Plants Leech Seed (subStatus4 */
void BattleEffect_ApplyLeechSeed(void) {
    s32 id;

    if (BattleMon_HasType(sBattleDefenderSide, 22) != 0) {
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(102);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
    } else {
        id = sBattleDefenderSide;
        if ((sBattleActiveMons[id]->subStatus4 & SUBSTATUS4_SUBSTITUTE) || (sBattleActiveMons[id]->subStatus4 & SUBSTATUS4_LEECH_SEED)) {
            BattleSnapshot_SetCurrentTextMeta(id, -1);
            BattleSnapshot_AppendCurrentText(87);
            BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
            BattleSnapshot_AdvanceWriteSlot();
        } else if (sBattleMoveFailed != 0) {
            BattleSnapshot_QueueMoveMissed(sBattleAttackerSide, id, 1);
        } else {
            sBattleActiveMons[id]->subStatus4 |= SUBSTATUS4_LEECH_SEED;
            BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
            BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_AppendCurrentText(186);
            if (BattleSnapshot_TryQueueCurrentDialogue(sBattleAttackerSide, -2, 60, 6, 13) == 0) {
                BattleSnapshot_TryQueueCurrentDialogue(sBattleDefenderSide, -2, 60, 5, 13);
            }
            BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
            BattleSnapshot_AdvanceWriteSlot();
        }
    }
}
/* mkdraft:BattleEffect_ApplyLeechSeed end */

/* Queues the Splash no-effect message (0x87) and move animation header 0 for the attacker. */
void BattleEffect_ApplySplash(void) {
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(0x87U);
    BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0U);
    BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Disables the defender's last used move (if nonzero, not Struggle 165, has PP > 0, and none already disabled) for 2..8 turns, packing slot and duration into unk_13[2]. */
void BattleEffect_ApplyDisable(void) {
    u8 turns;
    u8 move;
    move = sBattleActiveMons[sBattleDefenderSide]->unk_26[0];
    if (sBattleActiveMons[sBattleDefenderSide]->unk_13[2] > 0 || move == 0 || move == 165 || (sBattleActiveMons[sBattleDefenderSide]->pp[sBattleActiveMons[sBattleDefenderSide]->selectedMoveSlot] & 0x3F) == 0) {
        BattleSnapshot_QueueMoveFailedOrProtected(sBattleAttackerSide);
    } else if (sBattleMoveFailed != 0) {
        BattleSnapshot_QueueMoveMissed(sBattleAttackerSide, sBattleDefenderSide, 1);
    } else {
        do {
            turns = BattleRng_NextByte() & 0x7;
        } while (turns == 0);
        turns++;
        turns += BattleUtil_SwapByteNibbles(sBattleActiveMons[sBattleDefenderSide]->selectedMoveSlot + 1);
        sBattleActiveMons[sBattleDefenderSide]->unk_13[2] = turns;
        sBattleActiveMons[sBattleDefenderSide]->disabledMove = move;
        func_8004C54C(30, (s32)Move_GetName(move));
        BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
        BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(82);
        if (BattleSnapshot_TryQueueCurrentDialogue(sBattleAttackerSide, -2, 60, 6, 8) == 0) {
            BattleSnapshot_TryQueueCurrentDialogue(sBattleDefenderSide, -2, 60, 5, 8);
        }
        BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_SetCurrentHitResult(5);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Executes the charge turn for Razor Wind (0xD), SolarBeam (0x4C), Skull Bash (0x82), Sky Attack (0x8F), Fly (0x13), and Dig (0x5B), setting subStatus3 charge/invulnerability bits and failing if asleep. */
void BattleEffect_ApplyTwoTurnCharge(void) {
    if (sBattleActivePartyMons[sBattleAttackerSide]->statusCondition & STATUS_SLEEP_MASK) {
        BattleSnapshot_QueueTargetMoveFailed(sBattleAttackerSide);
        BattleCommand_TerminateStream();
        return;
    }
    if (sBattleActiveMons[sBattleAttackerSide]->unk_26[3] == 0) {
        sBattleActiveMons[sBattleAttackerSide]->unk_26[0] = sBattleCurrentMoveId;
        sBattleActiveMons[sBattleAttackerSide]->unk_26[1] = sBattleCurrentMoveId;
        BattleSnapshot_AdvanceWriteSlot();
    }
    sBattleCurrentDamage = 0;
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
    switch (sBattleCurrentMoveId) {
        case 0xD:
            BattleSnapshot_AppendCurrentText(0x51);
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x16);
            break;
        case 0x4C:
            BattleSnapshot_AppendCurrentText(0xAA);
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x17);
            break;
        case 0x82:
            BattleSnapshot_AppendCurrentText(0x9E);
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x18);
            break;
        case 0x8F:
            BattleSnapshot_AppendCurrentText(0x37);
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x19);
            break;
        case 0x13:
            BattleSnapshot_AppendCurrentText(0x69);
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x1A);
            break;
        case 0x5B:
            BattleSnapshot_AppendCurrentText(0x24);
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x1B);
            break;
    }
    sBattleActiveMons[sBattleAttackerSide]->subStatus3 |= SUBSTATUS3_CHARGED;
    switch (sBattleCurrentMoveId) {
        case 0x13:
            sBattleActiveMons[sBattleAttackerSide]->subStatus3 |= SUBSTATUS3_FLYING;
            break;
        case 0x5B:
            sBattleActiveMons[sBattleAttackerSide]->subStatus3 |= SUBSTATUS3_UNDERGROUND;
            break;
    }
    BattleSnapshot_AdvanceWriteSlot();
    if (sBattleCurrentMoveEffect == 0x91)
        BattleCommand_SeekForwardToOpcode(0xFE);
    else
        BattleCommand_TerminateStream();
}

/* Clears charging/Fly/Dig flags on turn two of a two-turn move and skips past the charge command (cmd 0x31). */
void BattleCommand_CheckChargeTurn(void) {
    BattleMonRuntime *rec = sBattleActiveMons[sBattleAttackerSide];
    if (rec->subStatus3 & SUBSTATUS3_CHARGED) {
        rec->subStatus3 &= (0xFFFF & ~(SUBSTATUS3_CHARGED | SUBSTATUS3_SEMI_INVULNERABLE));
        BattleCommand_SeekForwardToOpcode(0x31);
    }
}

/* Applies 2-5 turn binding trap duration and trapping move ID to a defender without an active trap or Substitute. */
void BattleCommand_ApplyTrapTarget(void) {
    BattleMonRuntime *temp_v0;
    temp_v0 = sBattleActiveMons[sBattleDefenderSide];
    if ((temp_v0->unk_1B <= 0) && !(temp_v0->subStatus4 & SUBSTATUS4_SUBSTITUTE)) {
        sBattleActiveMons[sBattleDefenderSide]->unk_1B =
            (BattleRng_NextByte() & 3) + 3;
        sBattleActiveMons[sBattleDefenderSide]->unk_1C = sBattleCurrentMoveId;
    }
}

/* Starts a 2-3 turn rampage lock (sets bit 0x02 in subStatus3, unk_12 = 1..2) when the user is awake. */
void BattleCommand_StartRampage(void) {
    BattleMonRuntime *temp_v0;

    if (!((sBattleActivePartyMons[sBattleAttackerSide]->statusCondition) & STATUS_SLEEP_MASK)) {
        temp_v0 = sBattleActiveMons[sBattleAttackerSide];
        (temp_v0->subStatus3) = (u8) ((temp_v0->subStatus3) | SUBSTATUS3_RAMPAGE);
        sBattleActiveMons[sBattleAttackerSide]->unk_12 = (s8) ((BattleRng_NextByte() & 1) + 1);
    }
}

/* Decrements the active rampage counter, confuses the user upon expiry unless Safeguard is active, and skips rampage setup (cmd 0x34). */
void BattleCommand_CheckRampage(void) {
    if ((sBattleActiveMons[sBattleAttackerSide]->subStatus3 & SUBSTATUS3_RAMPAGE) == 0) {
        return;
    }
    sBattleActiveMons[sBattleAttackerSide]->unk_12--;
    if (sBattleActiveMons[sBattleAttackerSide]->unk_12 == 0) {
        sBattleActiveMons[sBattleAttackerSide]->subStatus3 &= (0xFFFF & ~SUBSTATUS3_RAMPAGE);
        if ((sBattleTeams[sBattleAttackerSide]->sideScreens & SIDE_SCREEN_SAFEGUARD) == 0) {
            sBattleActiveMons[sBattleAttackerSide]->subStatus3 |= SUBSTATUS3_CONFUSED;
            sBattleActiveMons[sBattleAttackerSide]->unk_13[0] = (BattleRng_NextByte() & 1) + 2;
        }
    }
    BattleCommand_SeekForwardToOpcode(0x34);
}

/* Computes fixed or special-formula damage for level-based moves (Seismic Toss/Night Shade), Psywave, Super Fang, Flail/Reversal, and SonicBoom/Dragon Rage. */
void BattleDamage_ApplySpecialFormula(void) {
    s32 limit;
    s32 roll;
    u8 bounded_roll;
    s32 level;
    switch (sBattleCurrentMoveEffect) {
    case 87:
        sBattleCurrentDamage = sBattleActivePartyMons[sBattleAttackerSide]->level;
        break;
    case 88:
        level = sBattleActivePartyMons[sBattleAttackerSide]->level;
        limit = (level >> 1) + level;
        do {
            roll = BattleRng_NextByte();
            bounded_roll = (u8)roll;
        } while (roll == 0 || bounded_roll > limit);
        sBattleCurrentDamage = roll;
        break;
    case 40:
        limit = sBattleActivePartyMons[sBattleDefenderSide]->hp >> 1;
        if (limit == 0) limit++;
        sBattleCurrentDamage = limit;
        break;
    case 99:
        sBattleCurrentMovePower = BattleDamage_ComputeFlailReversalPower(sBattleActivePartyMons[sBattleAttackerSide]->hp, sBattleActivePartyMons[sBattleAttackerSide]->maxHp);
        BattleDamage_PrepareAttackDefense();
        BattleDamage_AccumulateBaseDamage();
        sBattleCurrentMovePower = 1;
        break;
    default:
        if ((sBattleCurrentMoveId == 49 || sBattleCurrentMoveId == 82) && ((((SpecialDamageBits *)sBattleContext->rules)->fixed_damage) == 0)) {
            sBattleCurrentDamage = 0;
            sBattleMoveFailed = 1;
        } else {
            sBattleCurrentDamage = (u8)sBattleCurrentMovePower;
        }
        break;
    }
}

/* Doubles incoming physical damage for Counter when the user moves second against a non-immune defender whose last move was a physical attack. */
void BattleCommand_Counter(void) {
    u8 field = sBattleActiveMons[sBattleDefenderSide]->unk_26[0];
    sBattleMoveFailed = 1;
    if (field != 0 && field != 0x44) {
        if (Type_GetEffectiveness(0, sBattleActiveMons[sBattleDefenderSide]->type1, sBattleActiveMons[sBattleDefenderSide]->type2,
                          (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_IDENTIFIED) != 0) == 0) {
            sBattleTypeModifier = 0;
            sBattleDisplayEffectiveness = 0;
            return;
        }
        if (BattleTurn_IsActingFirst() == 0 && Move_GetPower(field) != 0 && BattleMove_IsSpecialCategory(field) != 1) {
            if (sBattleCurrentDamage != 0) {
                sBattleCurrentDamage *= 2;
                if (sBattleCurrentDamage >= 0x10000)
                    sBattleCurrentDamage = 0xFFFF;
                sBattleMoveFailed = 0;
            }
        }
    }
}

/* Locks the defender into repeating its last move for 3-6 turns if the move is valid and has PP remaining. */
void BattleEffect_ApplyEncore(void) {
    u8 move;
    u8 slot;
    s32 raw_slot;
    move = sBattleActiveMons[sBattleDefenderSide]->unk_26[1];
    raw_slot = BattleMon_FindMoveSlotOneBased(sBattleDefenderSide, move);
    slot = raw_slot;
    if (move == 0 || move == 165 || move == 227 || move == 119 || raw_slot == 0 || (sBattleActiveMons[sBattleDefenderSide]->moves[raw_slot + 3] & 63) == 0 || (sBattleActiveMons[sBattleDefenderSide]->subStatus5 & SUBSTATUS5_ENCORED)) {
        BattleSnapshot_QueueMoveNoEffect(sBattleAttackerSide, sBattleDefenderSide, 0);
        return;
    }
    if (sBattleMoveFailed != 0) {
        BattleSnapshot_QueueMoveMissed(sBattleAttackerSide, sBattleDefenderSide, 1);
        return;
    }
    sBattleActiveMons[sBattleDefenderSide]->subStatus5 |= SUBSTATUS5_ENCORED;
    sBattleActiveMons[sBattleDefenderSide]->unk_13[3] = (BattleRng_NextByte() & 3) + 3;
    if (BattleTurn_IsActingFirst() != 0) {
        sBattleTeams[sBattleDefenderSide]->unk_001 = move;
        sBattleActiveMons[sBattleDefenderSide]->unk_03 = move;
        sBattleActiveMons[sBattleDefenderSide]->selectedMoveSlot = slot - 1;
    }
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(50);
    BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
    BattleSnapshot_SetCurrentHitResult(5);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Averages the current HP of attacker and defender, capped at each Pokemon's maxHp, unless blocked by Substitute or a miss. */
void BattleEffect_ApplyPainSplit(void) {
    u16 average;
    s32 changes[2];
    s32 capped;
    if (sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) {
        BattleSnapshot_QueueMoveNoEffect(sBattleAttackerSide, sBattleDefenderSide, 0);
        return;
    }
    if (sBattleMoveFailed) {
        BattleSnapshot_QueueMoveMissed(sBattleAttackerSide, sBattleDefenderSide, 1);
        return;
    }
    average = sBattleActivePartyMons[sBattleAttackerSide]->hp + sBattleActivePartyMons[sBattleDefenderSide]->hp;
    average >>= 1;
    capped = average < sBattleActivePartyMons[sBattleAttackerSide]->maxHp ? average : sBattleActivePartyMons[sBattleAttackerSide]->maxHp;
    changes[sBattleAttackerSide] = capped - sBattleActivePartyMons[sBattleAttackerSide]->hp;
    capped = average < sBattleActivePartyMons[sBattleDefenderSide]->maxHp ? average : sBattleActivePartyMons[sBattleDefenderSide]->maxHp;
    changes[sBattleDefenderSide] = capped - sBattleActivePartyMons[sBattleDefenderSide]->hp;
    sBattleActivePartyMons[sBattleAttackerSide]->hp += changes[sBattleAttackerSide];
    sBattleActivePartyMons[sBattleDefenderSide]->hp += changes[sBattleDefenderSide];
    BattleSnapshot_SetCurrentSideChange(sBattleAttackerSide, -1, changes[sBattleAttackerSide], 1);
    BattleSnapshot_SetCurrentSideChange(sBattleDefenderSide, -1, changes[sBattleDefenderSide], 1);
    sBattleCurrentDamage = 0;
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(70);
    BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
    BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Fails Snore and aborts the command stream if the attacker is not currently asleep. */
void BattleCommand_CheckSnoreSleep(void) {
    if (!((sBattleActivePartyMons[sBattleAttackerSide]->statusCondition) & STATUS_SLEEP_MASK)) {
        sBattleCurrentDamage = 0;
        sBattleMoveFailed = 1;
        BattleSnapshot_QueueMoveFailedOrProtected(sBattleAttackerSide);
        BattleCommand_TerminateStream();
    }
}

/* Returns 1 if candidate type arg1 is a valid Pokemon type that resists or is immune to incoming move type arg0. */
s32 BattleEffect_IsConversion2TypeValid(u8 arg0, u8 arg1) {
    u8 value = arg1;
    if ((value < 10) || ((value >= 20) && (value < 28))) {
        if (Type_GetEffectiveness(arg0, value, value, (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_IDENTIFIED) != 0) < 10) {
            return 1;
        }
    }
    return 0;
}

/* Changes the user's type to a random type that resists or is immune to the defender's last used move type. */
void BattleCommand_Conversion2(void) {
    u8 status = sBattleActiveMons[sBattleDefenderSide]->unk_26[0];
    u8 result = Move_GetType(status);
    if (status == 0 || result == 0x13) {
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        if (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_PROTECT) BattleSnapshot_AppendPrevText(0xB6);
        else BattleSnapshot_AppendPrevText(0xB5);
        return;
    }
    if (sBattleMoveFailed != 0) {
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        if (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_PROTECT) BattleSnapshot_AppendPrevText(0x56);
        else BattleSnapshot_AppendPrevText(0x55);
        return;
    }
    for (;;) {
        u8 candidate = BattleRng_NextByte() & 0x1F;
        if (BattleEffect_IsConversion2TypeValid(result, candidate)) {
            sBattleActiveMons[sBattleAttackerSide]->type1 = candidate;
            sBattleActiveMons[sBattleAttackerSide]->type2 = candidate;
            BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
            func_8004C54C(0x2F, Type_GetName(candidate));
            BattleSnapshot_AppendPrevText(0x3C);
            return;
        }
    }
}

/* Sets the Lock-On/Mind Reader flag (bit 0x20 in subStatus5) on the defender unless blocked by Substitute or a miss. */
void BattleCommand_LockOn(void) {
    BattleMonRuntime *ptr = sBattleActiveMons[sBattleDefenderSide];
    if (ptr->subStatus4 & SUBSTATUS4_SUBSTITUTE) {
        BattleSnapshot_QueueMoveNoEffect(sBattleAttackerSide, sBattleDefenderSide, 0);
    } else if (sBattleMoveFailed != 0) {
        BattleSnapshot_QueueMoveMissed(sBattleAttackerSide, sBattleDefenderSide, 1);
    } else {
        ptr->subStatus5 |= SUBSTATUS5_LOCK_ON;
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x6A);
        BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_SetCurrentHitResult(5);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Clears the user's last-move tracking and queues the no-effect message (0x87) for Sketch in Stadium battles. */
void BattleCommand_Sketch(void) {
    sBattleActiveMons[sBattleAttackerSide]->unk_26[0] = 0;
    sBattleActiveMons[sBattleAttackerSide]->unk_26[1] = 0;
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(0x87U);
    BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0U);
    BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Clears the defender's frozen status condition (0x20) when present. */
void BattleCommand_DefrostOpponent(void) {
    BattleMon *temp_v0;

    temp_v0 = sBattleActivePartyMons[sBattleDefenderSide];
    if ((temp_v0->statusCondition) & STATUS_FREEZE) {
        (temp_v0->statusCondition) = 0U;
    }
}

/* Checks whether a sleeping attacker has at least one eligible non-disabled, non-excluded move for Sleep Talk. */
s32 BattleMove_HasSleepTalkChoice(void) {
    s32 slot;
    if (sBattleMoveFailed != 0) return 0;
    if ((sBattleActivePartyMons[sBattleAttackerSide]->statusCondition & STATUS_SLEEP_MASK) == 0) return 0;
    for (slot = 0; slot < 4; slot = (u8)(slot + 1)) {
        sBattleCurrentMoveId = sBattleActiveMons[sBattleAttackerSide]->moves[slot];
        if (sBattleCurrentMoveId == 0) return 0;
        if (BattleMove_IsSleepTalkEffectExcluded(sBattleCurrentMoveId) == 0 && sBattleCurrentMoveId != 214 && sBattleCurrentMoveId != sBattleActiveMons[sBattleAttackerSide]->disabledMove) return 1;
    }
    return 0;
}

/* Returns 1 if the specified move slot is non-empty, not Sleep Talk (214), not disabled, and not effect-excluded. */
s32 BattleMove_IsSleepTalkSlotEligible(u8 slot) {
    u8 move = sBattleActiveMons[sBattleAttackerSide]->moves[slot];
    if (move == 0 || move == 214 || BattleMove_IsSleepTalkEffectExcluded(move) != 0 || move == sBattleActiveMons[sBattleAttackerSide]->disabledMove) return 0;
    return 1;
}

/* Randomly selects an eligible move while asleep, loads its command stream, and restarts execution; fails if none are eligible. */
void BattleCommand_SleepTalk(void) {
    u8 choice;
    sBattleActiveMons[sBattleAttackerSide]->unk_26[0] = 0;
    sBattleActiveMons[sBattleAttackerSide]->unk_26[1] = 0;
    if (BattleMove_HasSleepTalkChoice() != 0) {
        do {
            choice = BattleRng_NextByte() & 3;
        } while (BattleMove_IsSleepTalkSlotEligible(choice) == 0);
        sBattleTeams[sBattleAttackerSide]->selectedCommand = 0xFF;
        sBattleTeams[sBattleAttackerSide]->unk_001 = sBattleActiveMons[sBattleAttackerSide]->moves[choice];
        Battle_LoadMoveCommandStream(sBattleActiveMons[sBattleAttackerSide]->moves[choice]);
        BattleCommand_RestartForCalledMove();
    } else {
        BattleSnapshot_QueueUserMoveFailed(sBattleAttackerSide);
    }
}

/* Arms Destiny Bond (bit 0x40 in subStatus5) if the user's side has at least two unfainted Pokemon, failing on the last Pokemon. */
void BattleCommand_DestinyBond(void) {
    BattleMonRuntime *temp_v0;

    if (BattleParty_CountActiveSideAlive(sBattleAttackerSide) >= 2) {
        temp_v0 = sBattleActiveMons[sBattleAttackerSide];
        (temp_v0->subStatus5) = (u8) ((temp_v0->subStatus5) | SUBSTATUS5_DESTINY_BOND);
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendPrevText(0x82);
        return;
    }
    BattleSnapshot_QueueTargetMoveFailed(sBattleAttackerSide);
}

extern void func_8004C594(s32, s32);
/* Reduces the PP of the defender's last used move by 2-5 points if the move is valid and has PP remaining. */
void BattleCommand_Spite(void) {
    u8 amount;
    u8 move;
    s16 slot;
    s32 raw_slot;

    move = sBattleActiveMons[sBattleDefenderSide]->unk_26[0];
    raw_slot = BattleMon_FindMoveSlotOneBased(sBattleDefenderSide, move);
    slot = (u8)raw_slot;
    if (move == 0 || move == 0xA5 || raw_slot == 0 || !(sBattleActiveMons[sBattleDefenderSide]->moves[raw_slot + 3] & 0x3F)) {
        BattleSnapshot_QueueMoveNoEffect(sBattleAttackerSide, sBattleDefenderSide, 0);
        return;
    }
    if (sBattleMoveFailed != 0) {
        BattleSnapshot_QueueMoveMissed(sBattleAttackerSide, sBattleDefenderSide, 1);
        return;
    }
    slot = (u8)(slot - 1);
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    raw_slot = (s32)Move_GetName(sBattleActiveMons[sBattleDefenderSide]->moves[slot]);
    func_8004C54C(0x1E, raw_slot);
    amount = (BattleRng_NextByte() & 3) + 2;
    if ((sBattleActiveMons[sBattleDefenderSide]->pp[slot] & 0x3F) < amount) {
        sBattleActiveMons[sBattleDefenderSide]->pp[slot] &= 0x3F;
        amount = sBattleActiveMons[sBattleDefenderSide]->pp[slot];
    }
    sBattleActiveMons[sBattleDefenderSide]->pp[slot] -= amount;
    func_8004C594(1, amount);
    if (!(sBattleActiveMons[sBattleDefenderSide]->subStatus5 & SUBSTATUS5_TRANSFORMED)) {
        sBattleActivePartyMons[sBattleDefenderSide]->pp[slot] -= amount;
    }
    BattleSnapshot_AppendCurrentText(0x98);
    BattleSnapshot_SetCurrentHitResult(5);
    BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Clamps lethal damage to defender->hp - 1 so the target survives with 1 HP and clears the OHKO flag. */
void BattleCommand_FalseSwipe(void) {
    if (sBattleCurrentDamage < sBattleActivePartyMons[sBattleDefenderSide]->hp) {
        sBattleLethalDamageClamped = 0;
    } else {
        sBattleLethalDamageClamped = 1;
        sBattleCurrentDamage = sBattleActivePartyMons[sBattleDefenderSide]->hp - 1;
        sBattleLastAppliedDamage = sBattleCurrentDamage;
        if (sBattleCritFlag == 2) {
            sBattleCritFlag = 0;
            sBattleDisplayCritResult = 0;
        }
    }
}

/* Cures primary status conditions and Nightmare on the user's active Pokemon and all picked party members for Heal Bell. */
void BattleEffect_ClearPartyStatus(void) {
    u8 next_index;
    u16 previous_status;
    s32 index;
    BattleMon *pokemon;
    BattleTeam *party;
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(180);
    BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
    BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0);
    BattleSnapshot_AdvanceWriteSlot();
    sBattleActiveMons[sBattleAttackerSide]->subStatus1 &= ~SUBSTATUS1_NIGHTMARE;
    pokemon = sBattleActivePartyMons[sBattleAttackerSide];
    previous_status = pokemon->statusCondition;
    pokemon->statusCondition = 0;
    BattleSnapshot_SetCurrentSideStatus(sBattleAttackerSide, -1, 0);
    BattleStats_RecalculateSideStats(sBattleAttackerSide);
    if (previous_status & 0x20) {
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 44);
    } else if (previous_status & 7) {
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 29);
        BattleCom_ClearMonTrackedFlag(sBattleAttackerSide, sBattleTeams[sBattleAttackerSide]->activePartyIndex, 0x20);
    } else {
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 86);
    }
    BattleSnapshot_AdvanceWriteSlot();
    index = 0;
    sBattleActiveMons[sBattleAttackerSide]->unk_13[1] = 0;
    party = sBattleTeams[sBattleAttackerSide];
    while (index < party->pickedCount) {
        party->party[index].statusCondition = 0;
        next_index = index + 1;
        index = next_index;
        party = sBattleTeams[sBattleAttackerSide];
    }
}

/* Applies King's Rock (HELD_FLINCH, 0x4B) flinch chance to a hit defender without a Substitute. */
void BattleCommand_ApplyHeldFlinch(void) {
    u8 limit;
    if ((sBattleMoveFailed == 0) &&
        (Item_GetEffect(sBattleAttackerHeldItem) == 0x4B) &&
        !(sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE)) {
        limit = Item_GetEffectParam(sBattleAttackerHeldItem);
        if (BattleRng_NextByte() < limit) {
            sBattleActiveMons[sBattleDefenderSide]->subStatus4 &= (0xFFFF & ~SUBSTATUS4_RECHARGE);
            sBattleActiveMons[sBattleDefenderSide]->subStatus3 |= SUBSTATUS3_FLINCHED;
        }
    }
}

/* Multiplies current damage by (sBattleKickCounter + 1) for successive Triple Kick hits, clamped to 0xFFFF. */
void BattleCommand_ScaleTripleKickDamage(void) {
    if (sBattleKickCounter != 0) {
        sBattleCurrentDamage *= sBattleKickCounter + 1;
        if (sBattleCurrentDamage >= 0x10000) sBattleCurrentDamage = 0xFFFF;
    }
}

/* Increments the Triple Kick hit counter sBattleKickCounter after each kick. */
void BattleCommand_IncrementKickCounter(void) {
    sBattleKickCounter += 1;
}

/* Steals the defender's non-Mail held item if the attacker is not holding an item and the secondary effect succeeded. */
void BattleCommand_Thief(void) {
    u8 value;

    if (sBattleActivePartyMons[sBattleAttackerSide]->heldItem == 0) {
        value = sBattleActivePartyMons[sBattleDefenderSide]->heldItem;
        if ((value != 0) && (Item_IsMail(value) == 0) && (sBattleSecondaryEffectBlocked == 0)) {
            sBattleActivePartyMons[sBattleAttackerSide]->heldItem = sBattleActivePartyMons[sBattleDefenderSide]->heldItem;
            sBattleActivePartyMons[sBattleDefenderSide]->heldItem = 0;
            BattleSnapshot_SetPrevTextMeta(sBattleDefenderSide, -1);
            BattleSnapshot_AppendPrevText(0x2D);
            BattleSnapshot_OrPrevAnimFlags(0x20);
        }
    }
}

/* Sets the escape-prevention trap flag (bit 0x80 in subStatus5) unless the target is Flying/Underground or the trap is already active. */
void BattleCommand_ApplyMeanLook(void) {
    if ((sBattleActiveMons[sBattleDefenderSide]->subStatus3 & SUBSTATUS3_SEMI_INVULNERABLE) != 0 || (sBattleActiveMons[sBattleAttackerSide]->subStatus5 & SUBSTATUS5_CANT_ESCAPE) != 0) {
        BattleSnapshot_QueueTargetMoveFailed(sBattleAttackerSide);
    } else {
        sBattleActiveMons[sBattleAttackerSide]->subStatus5 |= SUBSTATUS5_CANT_ESCAPE;
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(0xAE);
        BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Inflicts Nightmare (bit 0x01 in subStatus1) on a sleeping defender without Substitute, Flying, Underground, or existing Nightmare. */
void BattleCommand_Nightmare(void) {
    BattleMonRuntime *ptr = sBattleActiveMons[sBattleDefenderSide];
    if ((ptr->subStatus3 & SUBSTATUS3_SEMI_INVULNERABLE) || (ptr->subStatus4 & SUBSTATUS4_SUBSTITUTE) || !(sBattleActivePartyMons[sBattleDefenderSide]->statusCondition & STATUS_SLEEP_MASK) || (ptr->subStatus1 & SUBSTATUS1_NIGHTMARE)) {
        BattleSnapshot_QueueTargetMoveFailed(sBattleAttackerSide);
    } else {
        ptr->subStatus1 |= SUBSTATUS1_NIGHTMARE;
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(30);
        BattleSnapshot_SetCurrentHitResult(5);
        BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Empty no-op battle command slot referenced by Flame Wheel (0x6C) and Sacred Fire (0x7D). */
void BattleCommand_NoOp074(void) {
}

extern void BattleCommand_RaiseUserAttack(void);
extern void BattleCommand_RaiseUserDefense(void);
/* Executes Curse: Ghost users sacrifice half max HP to curse the target (bit 0x02 in subStatus1); non-Ghost users lower Speed and raise Attack and Defense. */
void BattleCommand_Curse(void) {
    u16 amount;
    u32 damage;
    u8 changed;
    if (BattleMon_HasType(sBattleAttackerSide, 8) != 0) {
        if ((sBattleActiveMons[sBattleDefenderSide]->subStatus3 & SUBSTATUS3_SEMI_INVULNERABLE) != 0 ||
            (sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) != 0 ||
            (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_CURSE) != 0) {
            BattleSnapshot_QueueTargetMoveFailed(sBattleAttackerSide);
        } else {
            BattleCommand_EmitMoveUseAnim();
            sBattleActiveMons[sBattleDefenderSide]->subStatus1 |= SUBSTATUS1_CURSE;
            amount = BattleMon_CalcClampedHpFractionLoss(sBattleAttackerSide, 1);
            damage = BattleMon_DeductHp(sBattleAttackerSide, amount);
            BattleSnapshot_SetPrevSideChange(sBattleAttackerSide, -1, (s16)(-damage), 1);
            BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
            BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
            BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_AppendPrevText(103);
            if (BattleSnapshot_TryQueuePrevDialogue(sBattleAttackerSide, -2, 60, 6, 11) == 0) {
                BattleSnapshot_TryQueuePrevDialogue(sBattleDefenderSide, -2, 60, 5, 11);
            }
            BattleSnapshot_OrPrevAnimFlags(0x80);
            BattleSnapshot_SetCurrentHitResult(5);
            BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
            BattleSnapshot_AdvanceWriteSlot();
        }
    } else if (BattleStats_CanModifyStage(sBattleAttackerSide, 0, 0) != 0 || BattleStats_CanModifyStage(sBattleAttackerSide, 1, 0) != 0) {
        sBattleMoveFailed = 0;
        changed = 0;
        BattleStats_ApplyUnguardedStageChange(sBattleAttackerSide, 2, 1, 1);
        if (sBattleStatChangeResult == 0) {
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleText_BindStatName((u8)(sBattleStatChangeParam & 0xF));
            func_8004C54C(28, sBattleActivePartyMons[sBattleAttackerSide]->nickname);
            BattleSnapshot_AppendCurrentText(141);
            func_8004C54C(28, sBattleActivePartyMons[sBattleDefenderSide]->nickname);
            changed = 1;
        }
        sBattleMoveFailed = 0;
        BattleCommand_RaiseUserAttack();
        if (sBattleStatChangeResult == 0) {
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleText_BindStatName((u8)(sBattleStatChangeParam & 0xF));
            BattleSnapshot_AppendCurrentText(143);
        }
        sBattleMoveFailed = 0;
        BattleCommand_RaiseUserDefense();
        if (sBattleStatChangeResult == 0) {
            BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
            BattleText_BindStatName((u8)(sBattleStatChangeParam & 0xF));
            BattleSnapshot_AppendCurrentText(143);
        }
        BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
        if (changed != 0) {
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 79);
        } else {
            BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 65);
        }
        BattleSnapshot_AdvanceWriteSlot();
    } else {
        BattleSnapshot_AdvanceWriteSlot();
        sBattleStatChangeResult = 2;
        sBattleStatChangeParam = 7;
        BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleText_BindStatName((u8)(sBattleStatChangeParam & 0xF));
        BattleSnapshot_AppendCurrentText(99);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Checks consecutive-use success probability (0xFF >> unk_13[6]) for Protect, Detect, and Endure, resetting the streak on failure. */
s32 BattleEffect_RollProtectChance(void) {
    u8 pad[8];
    s32 count;
    u8 value;
    if (BattleTurn_IsActingFirst() != 0) {
        if (!(sBattleActiveMons[sBattleAttackerSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE)) {
            count = (0xFF >> sBattleActiveMons[sBattleAttackerSide]->unk_13[6]) & 0xFF;
            if (count > 0) {
                do {
                    value = BattleRng_NextByte();
                } while (value == 0);
                value = (value - 1) & 0xFF;
                if (value < count) {
                    sBattleActiveMons[sBattleAttackerSide]->unk_13[6]++;
                    return 1;
                }
            }
        }
    }
    sBattleActiveMons[sBattleAttackerSide]->unk_13[6] = 0;
    BattleSnapshot_QueueUserMoveFailed(sBattleAttackerSide);
    return 0;
}

/* Rolls consecutive protection odds and sets the Protect/Detect flag (bit 0x04 in subStatus1) on the user for the turn. */
void BattleCommand_Protect(void) {
    BattleMonRuntime *temp_v0;

    if (BattleEffect_RollProtectChance() != 0) {
        temp_v0 = sBattleActiveMons[sBattleAttackerSide];
        (temp_v0->subStatus1) = (u8) ((temp_v0->subStatus1) | SUBSTATUS1_PROTECT);
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x74U);
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0U);
        BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Lays Spikes (bit 0x01 in sideScreens) on the defender's side, failing if Spikes are already set. */
void BattleCommand_Spikes(void) {
    BattleTeam *ptr = sBattleTeams[sBattleDefenderSide];
    if (ptr->sideScreens & SIDE_SCREEN_SPIKES) {
        BattleSnapshot_QueueMoveFailedOrProtected(sBattleAttackerSide);
        return;
    }
    ptr->sideScreens |= SIDE_SCREEN_SPIKES;
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(0x70);
    BattleSnapshot_SetCurrentHitResult(5);
    BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Identifies the defender (bit 0x08 in subStatus1) so Ghost immunities and evasion boosts are bypassed, unless Flying/Underground or already identified. */
void BattleCommand_Foresight(void) {
    BattleMonRuntime *ptr;

    ptr = sBattleActiveMons[sBattleDefenderSide];
    if ((ptr->subStatus3 & SUBSTATUS3_SEMI_INVULNERABLE) || (ptr->subStatus1 & SUBSTATUS1_IDENTIFIED)) {
        BattleSnapshot_QueueMoveFailedOrProtected(sBattleAttackerSide);
    } else if (sBattleMoveFailed != 0) {
        BattleSnapshot_QueueMoveMissed(sBattleAttackerSide, sBattleDefenderSide, 1);
    } else {
        ptr->subStatus1 |= SUBSTATUS1_IDENTIFIED;
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0);
        BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x84);
        BattleSnapshot_SetCurrentHitResult(5);
        BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Starts the 3-turn Perish Song countdown (bit 0x10 in subStatus1, unk_13[4] = 4) on unaffected active Pokemon, failing if both have it or user has under 2 alive Pokemon. */
void BattleCommand_PerishSong(void) {
    if (((sBattleActiveMons[sBattleAttackerSide]->subStatus1 & SUBSTATUS1_PERISH_SONG) && (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_PERISH_SONG)) || BattleParty_CountActiveSideAlive(sBattleAttackerSide) < 2) {
        BattleSnapshot_QueueUserMoveFailed(sBattleAttackerSide);
        return;
    }
    if ((sBattleActiveMons[sBattleAttackerSide]->subStatus1 & SUBSTATUS1_PERISH_SONG) == 0) {
        sBattleActiveMons[sBattleAttackerSide]->subStatus1 |= SUBSTATUS1_PERISH_SONG;
        sBattleActiveMons[sBattleAttackerSide]->unk_13[4] = 4;
    }
    if ((sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_PERISH_SONG) == 0) {
        sBattleActiveMons[sBattleDefenderSide]->subStatus1 |= SUBSTATUS1_PERISH_SONG;
        sBattleActiveMons[sBattleDefenderSide]->unk_13[4] = 4;
    }
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(63);
    BattleSnapshot_SetCurrentHitResult(5);
    BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
    BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 89);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Sets active weather to Sandstorm (3) for 5 turns and queues the weather message and trainer dialogue, failing if Sandstorm is already active. */
void BattleCommand_StartSandstorm(void) {
    if (sBattleContext->weather == 3) {
        BattleSnapshot_QueueUserMoveFailed(sBattleAttackerSide);
    } else {
        sBattleContext->weather = 3;
        sBattleContext->weatherTurns = 5;
        BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
        BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendPrevText(178);
        if (BattleSnapshot_TryQueuePrevDialogue(sBattleAttackerSide, -1, 60, 6, 16) == 0) {
            BattleSnapshot_TryQueuePrevDialogue(sBattleDefenderSide, -1, 60, 5, 16);
        }
    }
}

/* Rolls consecutive protection odds and sets the Endure flag (bit 0x20 in subStatus1) on the user for the turn. */
void BattleCommand_Endure(void) {
    BattleMonRuntime *temp_v0;

    if (BattleEffect_RollProtectChance() != 0) {
        temp_v0 = sBattleActiveMons[sBattleAttackerSide];
        (temp_v0->subStatus1) = (u8) ((temp_v0->subStatus1) | SUBSTATUS1_ENDURE);
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x61U);
        BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0U);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Skips PP deduction (cmd 2) on continuation turns of Rollout, or resets the Rollout turn counter unk_12 to 0 on turn one. */
void BattleCommand_CheckRollout(void) {
    BattleMonRuntime *temp_v0;

    temp_v0 = sBattleActiveMons[sBattleAttackerSide];
    if ((temp_v0->subStatus1) & SUBSTATUS1_ROLLOUT) {
        BattleCommand_SeekForwardToOpcode(2);
        return;
    }
    temp_v0->unk_12 = 0;
}

/* Updates Rollout's 5-turn lock counter and scales damage by 2^(turn - 1 + defenseCurl), clearing the lock on a miss or after turn 5. */
void BattleCommand_RolloutPower(void) {
    BattleMonRuntime *ptr;
    s32 bit;
    if (!(sBattleActivePartyMons[sBattleAttackerSide]->statusCondition & STATUS_SLEEP_MASK)) {
        if (sBattleMoveFailed) {
            ptr = sBattleActiveMons[sBattleAttackerSide];
            ptr->subStatus1 &= (0xFFFF & ~SUBSTATUS1_ROLLOUT);
            return;
        }
        ptr = sBattleActiveMons[sBattleAttackerSide];
        ptr->unk_12++;
        ptr = sBattleActiveMons[sBattleAttackerSide];
        if (ptr->unk_12 >= 5) {
            ptr->subStatus1 &= (0xFFFF & ~SUBSTATUS1_ROLLOUT);
        } else {
            ptr->subStatus1 |= SUBSTATUS1_ROLLOUT;
        }
        ptr = sBattleActiveMons[sBattleAttackerSide];
        if (ptr->subStatus2 & SUBSTATUS2_CURLED) {
            bit = 1;
        } else {
            bit = 0;
        }
        sBattleCurrentDamage <<= ptr->unk_12 + bit + 31;
        if (sBattleCurrentDamage >= 0x10000) {
            sBattleCurrentDamage = 0xFFFF;
        }
    }
}

/* Unused empty no-op battle command slot in sBattleCommandHandlers. */
void BattleCommand_NoOp084(void) {
}

void BattleAnim_Table_84186004_000(void) {
    if (sBattleMoveFailed != 0) {
        sBattleActiveMons[sBattleAttackerSide]->unk_13[5] = 0;
        return;
    }
    sBattleActiveMons[sBattleAttackerSide]->unk_13[5]++;
    if (sBattleActiveMons[sBattleAttackerSide]->unk_13[5] >= 6) {
        sBattleActiveMons[sBattleAttackerSide]->unk_13[5] = 5;
    }
    sBattleCurrentDamage <<= sBattleActiveMons[sBattleAttackerSide]->unk_13[5] + 0x1F;
    if (sBattleCurrentDamage >= 0x10000) sBattleCurrentDamage = 0xFFFF;
}

/* Returns 1 if Attract can infatuate the defender: hit succeeded, not Flying/Underground, not already infatuated, and opposite valid genders. */
s32 BattleEffect_CanApplyAttract(void) {
    u8 first_value;
    u8 second_value;

    if (sBattleMoveFailed != 0) {
        return 0;
    }
    if ((sBattleActiveMons[sBattleDefenderSide]->subStatus3 & SUBSTATUS3_SEMI_INVULNERABLE) != 0) {
        return 0;
    }
    if (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_IN_LOVE) {
        return 0;
    }
    first_value = func_80064474(sBattleActivePartyMons[sBattleAttackerSide]->species, sBattleActivePartyMons[sBattleAttackerSide]->dvs);
    second_value = func_80064474(sBattleActivePartyMons[sBattleDefenderSide]->species, sBattleActivePartyMons[sBattleDefenderSide]->dvs);
    if (first_value == 0 || second_value == 0 || first_value == second_value) {
        return 0;
    }
    return 1;
}

/* Infatuates the defender (bit 0x80 in subStatus1) when gender and targeting checks pass, queuing text 122 and trainer dialogue. */
void BattleCommand_Attract(void) {
    if (BattleEffect_CanApplyAttract() != 0) {
        sBattleActiveMons[sBattleDefenderSide]->subStatus1 |= SUBSTATUS1_IN_LOVE;
        BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0);
        BattleSnapshot_AdvanceWriteSlot();
        BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
        BattleDialogue_ArmEvent(sBattleDefenderSide, 5);
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(122);
        if (BattleSnapshot_TryQueueCurrentDialogue(sBattleAttackerSide, -2, 60, 6, 10) == 0) {
            BattleSnapshot_TryQueueCurrentDialogue(sBattleDefenderSide, -2, 60, 5, 10);
        }
        BattleSnapshot_SetCurrentHitResult(5);
        BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
        return;
    }
    BattleSnapshot_QueueMoveFailedOrProtected(sBattleAttackerSide);
}

/* Sets base power sBattleCurrentMovePower from user friendship using (friendship * 10) / 25 for Return. */
void BattleCommand_ReturnPower(void) {
    sBattleCurrentMovePower = (s8) ((s32) ((sBattleActivePartyMons[sBattleAttackerSide]->friendship) * 0xA) / 25);
}

/* Rolls Present's outcome table sPresentOutcomeTable to select 40/80/120 base power or heal the defender for 1/4 max HP. */
void BattleEffect_ApplyPresent(void) {
    u8 random;
    u8 (*table)[2];
    u8 bucket;
    int effectiveness;
    table = (u8 (*)[2])sPresentOutcomeTable;
    if (sBattleMoveFailed != 0) return;
    effectiveness = Type_GetEffectiveness((u8)sBattleCurrentMoveType, sBattleActiveMons[sBattleDefenderSide]->type1, sBattleActiveMons[sBattleDefenderSide]->type2, (sBattleActiveMons[sBattleDefenderSide]->subStatus1 & SUBSTATUS1_IDENTIFIED) != 0);
    if (effectiveness != 0) {
        random = BattleRng_NextByte();
        bucket = 0;
        do {
            if ((*table)[0] >= random) {
                sBattleKickCounter = bucket;
                sBattleCurrentMovePower = (*table)[1];
                return;
            }
            bucket++;
            table++;
        } while ((*table)[0] != 255);
        BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0);
        BattleSnapshot_AdvanceWriteSlot();
        if (sBattleActivePartyMons[sBattleDefenderSide]->hp == sBattleActivePartyMons[sBattleDefenderSide]->maxHp) {
            BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
            BattleSnapshot_AppendCurrentText(154);
        } else {
            BattleSnapshot_SetCurrentSideChange(sBattleDefenderSide, -1, (s16)BattleMon_RestoreHp(sBattleDefenderSide, (u16)BattleMon_CalcClampedHpFractionHeal(sBattleDefenderSide, 2)), 1);
            func_8004C54C(26, sBattleActivePartyMons[sBattleDefenderSide]->nickname);
            BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
            BattleSnapshot_AppendCurrentText(80);
            func_8004C54C(26, sBattleActivePartyMons[sBattleAttackerSide]->nickname);
        }
        BattleSnapshot_SetCurrentHitResult(5);
        BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_OrCurrentAnimFlags(64);
        BattleSnapshot_AdvanceWriteSlot();
        BattleCommand_TerminateStream();
    }
}

/* Computes Gen 2 base damage from level, power, attack, defense, type-boosting held items, and critical hits, adding +2. */
void BattleDamage_AccumulateBaseDamage(void) {
    u32 damage;
    if (sBattleCurrentMoveEffect == 7) sBattleCalcDefenseStat >>= 1;
    if (sBattleCalcDefenseStat == 0) sBattleCalcDefenseStat++;
    if (((u8)sBattleCurrentMovePower) != 0) {
        damage = ((sBattleCalcAttackerLevel * 2 / 5 + 2) * ((u8)sBattleCurrentMovePower) * sBattleCalcAttackStat / sBattleCalcDefenseStat) / 50;
        if (Item_BoostsType(sBattleAttackerHeldItem, ((u8)sBattleCurrentMoveType)) != 0) {
            damage *= Item_GetEffectParam(sBattleAttackerHeldItem) + 100;
            damage /= 100;
        }
        if (sBattleCritFlag == 1) {
            damage <<= 1;
            if (damage >= 65536) damage = 65535;
        }
        sBattleCurrentDamage += damage;
        if (sBattleCurrentDamage >= 999) sBattleCurrentDamage = 996;
        sBattleCurrentDamage += 2;
    }
}

/* Sets base power sBattleCurrentMovePower from inverted user friendship using ((255 - friendship) * 10) / 25 for Frustration. */
void BattleCommand_FrustrationPower(void) {
    sBattleCurrentMovePower = ((-(s32)sBattleActivePartyMons[sBattleAttackerSide]->friendship * 10) + 0x9F6) / 25;
}

/* Activates Safeguard on the user's side for 5 turns (sets bit 0x04 in sideScreens, safeguardTurns = 5), failing if already active. */
void BattleCommand_Safeguard(void) {
    if ((sBattleTeams[sBattleAttackerSide]->sideScreens & SIDE_SCREEN_SAFEGUARD) != 0) {
        BattleSnapshot_QueueUserMoveFailed(sBattleAttackerSide);
        return;
    }
    sBattleTeams[sBattleAttackerSide]->sideScreens = sBattleTeams[sBattleAttackerSide]->sideScreens | SIDE_SCREEN_SAFEGUARD;
    sBattleTeams[sBattleAttackerSide]->safeguardTurns = 5;
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(0xA3);
    BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
    BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Blocks incoming status moves if the defender's side has Safeguard active (sideScreens & 4), queuing text 0x73 and aborting the stream. */
void BattleCommand_CheckSafeguard(void) {
    if (sBattleTeams[sBattleDefenderSide]->sideScreens & SIDE_SCREEN_SAFEGUARD) {
        sBattleMoveFailed = 1;
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        BattleSnapshot_AppendCurrentText(0x73);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
        BattleCommand_TerminateStream();
    }
}

void BattleSnapshot_SetCurrentAnimParams(u8, u8);
extern void func_8004C594(s32, s32);
/* Rolls Magnitude strength (4-10) from sMagnitudePowerTable, sets base power sBattleCurrentMovePower, and queues the magnitude text (0x6B) and animation params. */
void BattleCommand_MagnitudePower(void) {
    u8 value;
    u8 count;
    u8 (*p)[2];
    u32 raw;

    raw = BattleRng_NextByte();
    value = raw;
    p = (u8 (*)[2])sMagnitudePowerTable;
    count = 4;
    if ((*p)[0] < (s32)raw) {
        do {
            count++;
            p++;
        } while ((*p)[0] < value);
    }
    sBattleCurrentMovePower = (*p)[1];
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    func_8004C594(1, count);
    BattleSnapshot_AppendCurrentText(0x6B);
    BattleSnapshot_SetCurrentAnimParams(count, count);
}

/* Switches out the user via Battle_ApplySwitchInState while preserving passable state, clearing Disable, Encore, Transform, Attract, trapping, and awake Nightmare. */
void BattleCommand_BatonPass(void) {
    BattleMonRuntime *record;
    if (BattleParty_HasSwitchableMon(sBattleAttackerSide) != 0) {
        BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0);
        BattleSnapshot_AdvanceWriteSlot();
        Battle_ApplySwitchInState(sBattleAttackerSide);
        if ((sBattleActivePartyMons[sBattleAttackerSide]->statusCondition & STATUS_SLEEP_MASK) == 0) {
            record = sBattleActiveMons[sBattleAttackerSide];
            record->subStatus1 &= (0xFFFF & ~SUBSTATUS1_NIGHTMARE);
        }
        sBattleActiveMons[sBattleAttackerSide]->unk_13[2] = 0;
        sBattleActiveMons[sBattleAttackerSide]->disabledMove = 0;
        BattleMon_ClearBothInfatuation();
        record = sBattleActiveMons[sBattleAttackerSide];
        record->subStatus5 &= (0xFFFF & ~(SUBSTATUS5_TRANSFORMED | SUBSTATUS5_ENCORED));
        sBattleActiveMons[sBattleAttackerSide]->unk_26[1] = 0;
        sBattleActiveMons[sBattleAttackerSide]->unk_1B = 0;
        sBattleActiveMons[sBattleDefenderSide]->unk_1B = 0;
    } else {
        BattleSnapshot_QueueUserMoveFailed(sBattleAttackerSide);
    }
}

/* Doubles damage (clamped to 0xFFFF) when targeting a switching-out opponent (unk_010 != 0) and clears the switch flag. */
void BattleCommand_PursuitDouble(void) {
    BattleTeam *rec = sBattleTeams[sBattleDefenderSide];
    u8 *flag = &rec->unk_010;
    if (*flag != 0) {
        sBattleCurrentDamage = sBattleCurrentDamage << 1;
        if (sBattleCurrentDamage >= 0x10000) {
            sBattleCurrentDamage = 0xFFFF;
        }
    }
    *flag = 0;
}

/* Clears Leech Seed (subStatus4 & 0x80), Spikes (sideScreens & 1), and binding traps (unk_1B) from the user's side for Rapid Spin. */
void BattleCommand_ClearHazards(void) {
    if (sBattleActiveMons[sBattleAttackerSide]->subStatus4 & SUBSTATUS4_LEECH_SEED) {
        sBattleActiveMons[sBattleAttackerSide]->subStatus4 &= (0xFFFF & ~SUBSTATUS4_LEECH_SEED);
        BattleSnapshot_SetBookmarkedTextMeta(0, sBattleAttackerSide, -1);
        BattleSnapshot_AppendBookmarkedText(0, 0xAC);
    }
    if (sBattleTeams[sBattleAttackerSide]->sideScreens & SIDE_SCREEN_SPIKES) {
        sBattleTeams[sBattleAttackerSide]->sideScreens &= (0xFFFF & ~SIDE_SCREEN_SPIKES);
        BattleSnapshot_SetBookmarkedTextMeta(0, sBattleAttackerSide, -1);
        BattleSnapshot_AppendBookmarkedText(0, 0xAD);
    }
    if (sBattleActiveMons[sBattleAttackerSide]->unk_1B > 0) {
        sBattleActiveMons[sBattleAttackerSide]->unk_1B = 0;
        BattleSnapshot_SetBookmarkedTextMeta(0, sBattleAttackerSide, -1);
        BattleSnapshot_AppendBookmarkedText(0, 0xAB);
    }
}

/* Restores HP scaled by weather (1/2 in clear, full in Sun, 1/4 in Rain/Sandstorm) for Morning Sun, Synthesis, and Moonlight. */
void BattleEffect_HealByWeather(void) {
    u16 amount;
    u8 shift;
    s32 missing;
    s32 healing;
    u16 maximum_hp;
    u16 current_hp;
    BattleMon *pokemon;
    pokemon = sBattleActivePartyMons[sBattleAttackerSide];
    maximum_hp = pokemon->maxHp;
    current_hp = pokemon->hp;
    if (maximum_hp == current_hp) {
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendPrevText(118);
        return;
    }
    switch (sBattleContext->weather) {
    case 0:
        shift = 1;
        break;
    case 2:
        shift = 0;
        break;
    case 1:
    case 3:
        shift = 2;
        break;
    }
    missing = maximum_hp - current_hp;
    healing = maximum_hp >> shift;
    if (missing < healing) {
        amount = missing;
    } else {
        amount = healing;
    }
    pokemon->hp = current_hp + amount;
    BattleSnapshot_SetPrevSideChange(sBattleAttackerSide, -1, amount, 1);
    BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendPrevText(80);
}

/* Executes Morning Sun by delegating to BattleEffect_HealByWeather. */
void BattleCommand_MorningSun(void) {
    BattleEffect_HealByWeather();
}

/* Executes Synthesis by delegating to BattleEffect_HealByWeather. */
void BattleCommand_Synthesis(void) {
    BattleEffect_HealByWeather();
}

/* Executes Moonlight by delegating to BattleEffect_HealByWeather. */
void BattleCommand_Moonlight(void) {
    BattleEffect_HealByWeather();
}

extern u8 sBattleAttackerSide;  extern s8 sBattleCurrentMoveType; extern s8 sBattleCurrentMovePower; extern s32 BattleDamage_CalcHiddenPowerType(u16); extern s32 BattleDamage_CalcHiddenPowerPower(u16); extern void BattleDamage_PrepareAttackDefense(void);
/* Computes Hidden Power's move type and base power from attacker DVs and recalculates Attack/Defense stats for damage. */
void BattleCommand_HiddenPower(void) {
    u16 val = sBattleActiveMons[sBattleAttackerSide]->dvs;
    sBattleCurrentMoveType = BattleDamage_CalcHiddenPowerType(val);
    sBattleCurrentMovePower = BattleDamage_CalcHiddenPowerPower(val);
    BattleDamage_PrepareAttackDefense();
}

/* Sets active weather to Rain (1) for 5 turns and queues text 0x23 and trainer dialogue event 0xF. */
void BattleCommand_StartRain(void) {
    (sBattleContext->weather) = 1;
    (sBattleContext->weatherTurns) = 5;
    BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
    BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendPrevText(0x23);
    BattleSnapshot_TryQueuePrevDialogue(sBattleAttackerSide, -1, 0x3C, 6, 0xF);
}

/* Sets active weather to Sunny Day (2) for 5 turns and queues text 0x8A and trainer dialogue event 0xE. */
void BattleCommand_StartSun(void) {
    (sBattleContext->weather) = 2;
    (sBattleContext->weatherTurns) = 5;
    BattleDialogue_ArmEvent(sBattleAttackerSide, 6);
    BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendPrevText(0x8A);
    BattleSnapshot_TryQueuePrevDialogue(sBattleAttackerSide, -1, 0x3C, 6, 0xE);
}

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserAttack(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 0, 1, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserDefense(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 1, 1, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserSpeed(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 2, 1, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserSpAtk(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 3, 1, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserSpDef(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 4, 1, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserAccuracy(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 5, 1, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserEvasion(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 6, 1, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserAttack2(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 0, 2, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserDefense2(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 1, 2, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserSpeed2(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 2, 2, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserSpAtk2(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 3, 2, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserSpDef2(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 4, 2, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserAccuracy2(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 5, 2, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleAttackerSide; void BattleCommand_RaiseUserEvasion2(void) { BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, 6, 2, 0); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetAttack(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 0, 1, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetDefense(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 1, 1, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetSpeed(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 2, 1, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetSpAtk(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 3, 1, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetSpDef(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 4, 1, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetAccuracy(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 5, 1, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetEvasion(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 6, 1, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetAttack2(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 0, 2, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetDefense2(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 1, 2, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetSpeed2(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 2, 2, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetSpAtk2(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 3, 2, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetSpDef2(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 4, 2, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetAccuracy2(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 5, 2, 1); }

/* Applies a stat stage change after checking target guards, Mist, and stage bounds, updating modified stats, Minimize state, and result code sBattleStatChangeResult. */
extern u8 sBattleDefenderSide; void BattleCommand_LowerTargetEvasion2(void) { BattleStats_ApplyGuardedStageChange(sBattleDefenderSide, 6, 2, 1); }

/* Queues the stat-rose or greatly-rose message (0x8F/0x90) and stat-up animation snapshot when sBattleStatChangeResult indicates success. */
void BattleCommand_EmitStatUpMessage(void) {
    if (sBattleStatChangeResult == 0) {
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleText_BindStatName(sBattleStatChangeParam & 0xF & 0xFF);
        if (sBattleStatChangeParam & 0xF0) {
            BattleSnapshot_AppendCurrentText(0x90U);
        } else {
            BattleSnapshot_AppendCurrentText(0x8FU);
        }
        BattleSnapshot_BuildStatChangeHeader(sBattleAttackerSide);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Queues the stat-fell or greatly-fell message (0x8D/0x8E) and move-specific stat-down animation snapshot for primary stat-lowering moves. */
void BattleCommand_EmitStatDownMessage(void) {
    if (sBattleStatChangeResult == 0) {
        BattleText_BindStatName((u8)(sBattleStatChangeParam & 0xF));
        BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        switch (sBattleCurrentMoveId) {
            case 0x2D:
            case 0x51:
            case 0x67:
            case 0x6C:
            case 0xB2:
            case 0xCC:
            case 0xE6:
                BattleSnapshot_SetCurrentHitResult(5);
            case 0x1C:
            case 0x94:
                BattleSnapshot_AdvanceWriteSlot();
                BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
                if (sBattleStatChangeParam & 0xF0) {
                    BattleSnapshot_AppendCurrentText(0x8E);
                } else {
                    BattleSnapshot_AppendCurrentText(0x8D);
                }
                BattleSnapshot_BuildCurrentHeader(sBattleDefenderSide, 0x42);
                break;
            case 0x27:
            case 0x2B:
            case 0x86:
            case 0xB8:
                BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
                if (sBattleStatChangeParam & 0xF0) {
                    BattleSnapshot_AppendCurrentText(0x8E);
                } else {
                    BattleSnapshot_AppendCurrentText(0x8D);
                }
                BattleSnapshot_SetCurrentHitResult(6);
                BattleSnapshot_OrCurrentAnimFlags(0x10);
                break;
            default:
                BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
                if (sBattleStatChangeParam & 0xF0) {
                    BattleSnapshot_AppendCurrentText(0x8E);
                } else {
                    BattleSnapshot_AppendCurrentText(0x8D);
                }
                BattleSnapshot_OrCurrentAnimFlags(0x10);
                BattleSnapshot_SetCurrentHitResult(5);
                break;
        }
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Reports failure for stat-raising moves based on sBattleStatChangeResult: generic failure (case 1) or already-at-max text 0x63 (case 2). */
void BattleCommand_ReportStatUpFailure(void) {
    switch (sBattleStatChangeResult) {                           /* irregular */
    case 1:
        BattleSnapshot_QueueTargetMoveFailed(sBattleAttackerSide);
        return;
    case 2:
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        BattleText_BindStatName(sBattleStatChangeParam & 0xF & 0xFF);
        BattleSnapshot_AppendPrevText(0x63);
        /* fallthrough */
    case 0:
        return;
    }
}

/* Reports failure for stat-lowering moves based on sBattleStatChangeResult: generic fail (1), min-stage text 0x64 (2), or Mist-blocked text 0x30 (3). */
void BattleCommand_ReportStatDownFailure(void) {
    switch (sBattleStatChangeResult) {
    case 1:
        BattleSnapshot_QueueTargetMoveFailed(sBattleAttackerSide);
        return;
    case 2:
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleText_BindStatName(sBattleStatChangeParam & 0xF & 0xFF);
        BattleSnapshot_AppendCurrentText(0x64);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
        return;
    case 3:
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x30);
        BattleSnapshot_BuildTargetMissHeader(sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
        return;
    case 0:
    default:
        return;
    }
}

/* Rolls the move's secondary effect chance against Move_GetEffectChance, setting sBattleSecondaryEffectBlocked = 1 if blocked by Substitute or roll fails. */
void BattleCommand_RollEffectChance(void) {
    u8 value;

    sBattleSecondaryEffectBlocked = 0;
    if ((sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) ||
        (value = Move_GetEffectChance(sBattleCurrentMoveId), BattleRng_NextByte() >= value)) {
        sBattleSecondaryEffectBlocked = 1;
    }
}

extern s32 Species_GetName(s32);
/* Swaps the attacker (sBattleAttackerSide) and defender (sBattleDefenderSide) side indices and refreshes species/nickname text buffers for Swagger. */
void BattleCommand_SwapAttackerDefender(void) {
    sBattleAttackerSide = 1 - sBattleAttackerSide;
    sBattleDefenderSide = 1 - sBattleDefenderSide;
    func_8004C54C(0x19, Species_GetName(sBattleActiveMons[sBattleAttackerSide]->species));
    func_8004C54C(0x1A, sBattleActivePartyMons[sBattleAttackerSide]->nickname);
    func_8004C54C(0x1B, Species_GetName(sBattleActiveMons[sBattleDefenderSide]->species));
    func_8004C54C(0x1C, sBattleActivePartyMons[sBattleDefenderSide]->nickname);
}

/* Flinches the defender (bit 0x08 in subStatus3) if moving first against a non-Substituted, awake, unfrozen target; otherwise sets sBattleMoveFailed = 1. */
void BattleCommand_ApplyGuaranteedFlinch(void) {
    if (sBattleMoveFailed == 0) {
        if ((sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) ||
            (sBattleActivePartyMons[sBattleDefenderSide]->statusCondition & (STATUS_SLEEP_MASK | STATUS_FREEZE)) ||
            (BattleTurn_IsActingFirst() == 0)) {
            sBattleMoveFailed = 1;
            return;
        }
        sBattleActiveMons[sBattleDefenderSide]->subStatus3 |= SUBSTATUS3_FLINCHED;
        sBattleActiveMons[sBattleDefenderSide]->subStatus4 &= (0xFFFF & ~SUBSTATUS4_RECHARGE);
    }
}

/* Sacrifices half max HP to maximize Attack stage to +6 (13) for Belly Drum, failing if Attack is maxed or HP <= maxHp / 2. */
void BattleCommand_BellyDrum(void) {
    if (BattleStats_CanModifyStage(sBattleAttackerSide, 0, 0) == 0 || (sBattleActivePartyMons[sBattleAttackerSide]->maxHp >> 1) >= sBattleActivePartyMons[sBattleAttackerSide]->hp) {
        BattleSnapshot_QueueUserMoveFailed(sBattleAttackerSide);
        return;
    }
    {
        s32 value = BattleMon_DeductHp(sBattleAttackerSide, (u16)BattleMon_CalcClampedHpFractionLoss(sBattleAttackerSide, 1));
        BattleSnapshot_SetCurrentSideChange(sBattleAttackerSide, -1, (s16)-value, 1);
        sBattleActiveMons[sBattleAttackerSide]->statStages[0] = 0xD;
        BattleStats_RecalculateSingleStat(sBattleAttackerSide, 0);
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x39);
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x41);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* mkdraft:BattleCommand_PsychUp begin */

/* Copies all 7 stat stages from the defender to the attacker and recalculates stats, failing if all defender stages are neutral (7). */
void BattleCommand_PsychUp(void) {
    s32 var_a1;
    s32 var_v0;
    s32 var_v0_2;

    var_a1 = 0;
    for (var_v0 = 0; var_v0 < 7; var_v0 = (var_v0 + 1) & 0xFF) {
        if (sBattleActiveMons[sBattleDefenderSide]->statStages[var_v0] != 7) {
            var_a1 = 1;
            break;
        }
    }
    if (var_a1 != 0) {
        for (var_v0_2 = 0; var_v0_2 < 7; var_v0_2 = (var_v0_2 + 1) & 0xFF) {
            sBattleActiveMons[sBattleAttackerSide]->statStages[var_v0_2] = sBattleActiveMons[sBattleDefenderSide]->statStages[var_v0_2];
        }
        BattleStats_RecalculateSideStats(sBattleAttackerSide);
        BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendPrevText(0x49);
        return;
    }
    BattleSnapshot_QueueUserMoveFailed(sBattleAttackerSide);
}
/* mkdraft:BattleCommand_PsychUp end */

/* Sets the Rage active flag (bit 0x40 in subStatus4) on the attacker so taking damage builds Rage power. */
extern u8 sBattleAttackerSide;  void BattleCommand_SetRageFlag(void) { sBattleActiveMons[sBattleAttackerSide]->subStatus4 |= SUBSTATUS4_RAGE; }

/* Doubles current damage (clamped to 0xFFFF) if the defender is semi-invulnerable from Fly (subStatus3 & 0x40). */
void BattleCommand_DoubleFlyingDamage(void) {
    if (sBattleActiveMons[sBattleDefenderSide]->subStatus3 & SUBSTATUS3_FLYING) {
        sBattleCurrentDamage = sBattleCurrentDamage << 1;
        if (sBattleCurrentDamage >= 0x10000) {
            sBattleCurrentDamage = 0xFFFF;
        }
    }
}

/* Doubles current damage (clamped to 0xFFFF) if the defender is semi-invulnerable from Dig (subStatus3 & 0x20). */
void BattleCommand_DoubleUndergroundDamage(void) {
    if (sBattleActiveMons[sBattleDefenderSide]->subStatus3 & SUBSTATUS3_UNDERGROUND) {
        sBattleCurrentDamage = sBattleCurrentDamage << 1;
        if (sBattleCurrentDamage >= 0x10000) {
            sBattleCurrentDamage = 0xFFFF;
        }
    }
}

/* Doubles incoming special damage for Mirror Coat when moving second against a non-Dark defender whose last move was a special attack. */
void BattleCommand_MirrorCoat(void) {
    u8 field;
    BattleMonRuntime *rec;

    rec = sBattleActiveMons[sBattleDefenderSide];
    field = rec->unk_26[0];
    sBattleMoveFailed = 1;
    if (field == 0 || field == 0xF3) {
        return;
    }
    if (Type_GetEffectiveness(0x18, rec->type1, rec->type2, (rec->subStatus1 & SUBSTATUS1_IDENTIFIED) != 0) == 0) {
        sBattleTypeModifier = 0;
        sBattleDisplayEffectiveness = 0;
        return;
    }
    if (BattleTurn_IsActingFirst() != 0) {
        return;
    }
    if (Move_GetPower(field) == 0) {
        return;
    }
    if (BattleMove_IsSpecialCategory(field) != 0) {
        if (sBattleCurrentDamage != 0) {
            sBattleCurrentDamage = sBattleCurrentDamage << 1;
            if (sBattleCurrentDamage >= 0x10000) {
                sBattleCurrentDamage = 0xFFFF;
            }
            sBattleMoveFailed = 0;
        }
    }
}

/* When Future Sight's countdown (unk_13[7]) reaches 1, restores stored damage unk_30 and jumps to cmd 0x91 to strike immediately. */
void BattleCommand_CheckFutureSight(void) {
    BattleMonRuntime *temp_v0;

    temp_v0 = sBattleActiveMons[sBattleAttackerSide];
    if (temp_v0->unk_13[7] == 1) {
        temp_v0->unk_13[7] = 0;
        sBattleCurrentDamage = sBattleActiveMons[sBattleAttackerSide]->unk_30;
        BattleCommand_SeekForwardToOpcode(0x91);
    }
}

/* Arms Future Sight for 3 turns (unk_13[7] = 4) with precomputed damage in unk_30, failing if a Future Sight is already pending. */
void BattleCommand_FutureSight(void) {
    if (sBattleActiveMons[sBattleAttackerSide]->unk_26[3] == 0) {
        sBattleActiveMons[sBattleAttackerSide]->unk_26[0] = sBattleCurrentMoveId;
        sBattleActiveMons[sBattleAttackerSide]->unk_26[1] = sBattleCurrentMoveId;
    }
    if (sBattleActiveMons[sBattleAttackerSide]->unk_13[7] != 0) {
        sBattleCurrentDamage = 0;
        BattleSnapshot_QueueTargetMoveFailed(sBattleAttackerSide);
    } else {
        sBattleActiveMons[sBattleAttackerSide]->unk_13[7] = 4;
        sBattleActiveMons[sBattleAttackerSide]->unk_30 = sBattleCurrentDamage;
        sBattleCurrentDamage = 0;
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x80);
        BattleCommand_EmitMoveUseAnim();
    }
    BattleCommand_TerminateStream();
}

/* Doubles current damage (clamped to 0xFFFF) if the defender has used Minimize. */
void BattleCommand_DoubleMinimizeDamage(void) {
    if (sBattleActiveMons[sBattleDefenderSide]->minimized != 0) {
        sBattleCurrentDamage = sBattleCurrentDamage << 1;
        if (sBattleCurrentDamage >= 0x10000) {
            sBattleCurrentDamage = 0xFFFF;
        }
    }
}

/* Skips the SolarBeam charge turn (jumps past cmd 0x31) when Sunny Day weather (2) is active. */
void BattleCommand_SkipSunCharge(void) {
    if ((sBattleContext->weather) == 2) {
        BattleCommand_SeekForwardToOpcode(0x31);
    }
}

/* Overrides Thunder's accuracy sBattleCurrentMoveAccuracy to 0xFF (100%) in Rain (1) or 0x80 (50%) in Sunny Day (2). */
void BattleCommand_ThunderAccuracy(void) {
    u8 value = sBattleContext->weather;
    if (value != 1) {
        if (value == 2) {
            sBattleCurrentMoveAccuracy = 0x80;
        }
    } else {
        sBattleCurrentMoveAccuracy = 0xFF;
    }
}

/* Always fails Teleport in Stadium trainer battles by queuing the failure message (0xB5) and idle snapshot. */
void BattleCommand_Teleport(void) {
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    BattleSnapshot_AppendCurrentText(0xB5U);
    BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Iterates through healthy, status-free party members for Beat Up, loading each attacker's Attack/level against unmodified Defense and queuing attack text. */
void BattleCommand_BeatUp(void) {
    u8 slot;
    sBattleCurrentDamage = 0;
    if ((sBattleActiveMons[sBattleAttackerSide]->subStatus3 & SUBSTATUS3_IN_LOOP) == 0) {
        sBattleActiveMons[sBattleAttackerSide]->unk_12 = 0;
        sBattleBeatUpDidHit = 0;
    }
    slot = sBattleActiveMons[sBattleAttackerSide]->unk_12;
    if (sBattleTeams[sBattleAttackerSide]->party[(u32)slot].hp == 0 || sBattleTeams[sBattleAttackerSide]->party[(u32)slot].statusCondition != 0) {
        BattleCommand_SeekForwardToOpcode(13);
        return;
    }
    sBattleBeatUpDidHit = 1;
    sBattleCalcAttackStat = sBattleTeams[sBattleAttackerSide]->party[(u32)slot].attack;
    sBattleCalcDefenseStat = sBattleActiveMons[sBattleDefenderSide]->unmodifiedDefense;
    sBattleCalcAttackerLevel = sBattleTeams[sBattleAttackerSide]->party[(u32)slot].level;
    BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
    func_8004C54C(26, (s32)sBattleTeams[sBattleAttackerSide]->party[(u32)slot].nickname);
    BattleSnapshot_AppendCurrentText(52);
    BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0);
    if (sBattleActiveMons[sBattleAttackerSide]->subStatus3 & SUBSTATUS3_IN_LOOP) {
        BattleSnapshot_SetCurrentAnimParams((u8)(sBattleActiveMons[sBattleAttackerSide]->effectCounter - slot), (u8)(sBattleActiveMons[sBattleAttackerSide]->effectCounter - 1));
    } else {
        BattleSnapshot_SetCurrentAnimParams(0, 1);
    }
    BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
    BattleSnapshot_SetCurrentPartyMember(sBattleAttackerSide, slot);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Multiplies current damage by (unk_1D + 1) based on how many hits the user took while Rage was active, clamped to 0xFFFF. */
void BattleCommand_ScaleRageDamage(void) {
    sBattleCurrentDamage *= sBattleActiveMons[sBattleAttackerSide]->unk_1D + 1;
    if (sBattleCurrentDamage >= 0x10000) {
        sBattleCurrentDamage = 0xFFFF;
    }
}

/* Zeroes damage and sets miss/immunity flags when a fixed-damage or Bide move hits a type-immune defender. */
void BattleCommand_CheckFixedDmgImmunity(void) {
    BattleMonRuntime *temp_v0;

    temp_v0 = sBattleActiveMons[sBattleDefenderSide];
    if (Type_GetEffectiveness(sBattleCurrentMoveType,
                      temp_v0->type1,
                      temp_v0->type2,
                      ((temp_v0->subStatus1 & SUBSTATUS1_IDENTIFIED) != 0)) == 0) {
        sBattleCurrentDamage = 0;
        sBattleTypeModifier = 0;
        sBattleDisplayEffectiveness = 0;
        sBattleMoveFailed = 1;
    }
}

/* Attempts to raise Attack, Defense, Speed, SpAtk, and SpDef by 1 stage each for AncientPower and queues the all-stats-rose snapshot if any succeeded. */
void BattleCommand_AllStatsUp(void) {
    s32 done = 0;
    s32 i;
    for (i = 0; i < 5; i = (i + 1) & 0xFF) {
        sBattleMoveFailed = 0;
        BattleStats_ApplyGuardedStageChange(sBattleAttackerSide, (u8)i, 1, 0);
        if (sBattleStatChangeResult == 0) done = 1;
    }
    if (done != 0) {
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleText_BindStatName(7);
        BattleSnapshot_AppendCurrentText(0x8F);
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0x4E);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Emits Bide's release outcome: delegates to standard impact on hit, or queues generic failure/immunity text (0x66) on miss. */
void BattleCommand_EmitBideImpact(void) {
    if (sBattleMoveFailed != 0) {
        if (sBattleTypeModifier & 0x7F) {
            BattleSnapshot_QueueTargetMoveFailed(sBattleAttackerSide);
            return;
        }
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x66U);
        BattleSnapshot_BuildTargetMissHeader((s32) sBattleDefenderSide, sBattleCurrentMoveId);
        BattleSnapshot_AdvanceWriteSlot();
        return;
    }
    BattleCommand_EmitStandardImpact();
}

/* Queues the generic failure message when Beat Up finished with no eligible party member able to strike (sBattleBeatUpDidHit == 0). */
void BattleCommand_BeatUpFailText(void) {
    if (sBattleBeatUpDidHit == 0) {
        BattleSnapshot_QueueTargetMoveFailed(sBattleAttackerSide);
    }
}

/* Clears sBattleCurrentDamage to 0 if the move missed or failed (sBattleMoveFailed != 0). */
void BattleCommand_ZeroDamageOnMiss(void) {
    if (sBattleMoveFailed != 0) sBattleCurrentDamage = 0;
}

/* Rolls secondary effect chance for Tri Attack and randomly applies Paralyze (cmd 20), Freeze (cmd 19), or Burn (cmd 18). */
void BattleCommand_ApplyTriAttackStatus(void) {
    u8 val;

    BattleCommand_RollEffectChance();
    do {
        val = BattleUtil_SwapByteNibbles(BattleRng_NextByte()) & 3;
    } while (val == 0);
    switch (val) {
    case 1:
        BattleEffect_ApplySecondaryParalyze();
        break;
    case 2:
        BattleEffect_ApplySecondaryFreeze();
        break;
    case 3:
        BattleEffect_ApplySecondaryBurn();
        break;
    }
}

/* Copies type effectiveness to sBattleDisplayEffectiveness via BattleDamage_CacheEffectiveness on the initial hit of a multi-hit move before the loop flag (subStatus3 & 4) is set. */
void BattleCommand_SyncFirstHitEff(void) {
    if (!((sBattleActiveMons[sBattleAttackerSide]->subStatus3) & SUBSTATUS3_IN_LOOP)) {
        BattleDamage_CacheEffectiveness();
    }
}

/* Resets the attacker's multi-hit / Beat Up loop counter unk_12 to 0 before entering the hit loop. */
extern u8 sBattleAttackerSide;  void BattleCommand_ResetLoopCounter(void) { sBattleActiveMons[sBattleAttackerSide]->unk_12 = 0; }

/* Sets the Defense Curl flag (bit 0x01 in subStatus2) on the attacker so subsequent Rollout hits deal double damage. */
void BattleCommand_SetDefenseCurlFlag(void) { sBattleActiveMons[sBattleAttackerSide]->subStatus2 |= SUBSTATUS2_CURLED; }

/* Emits the attacker's move-use animation snapshot, setting hit result 1 on miss, handling awake Snore (0xAD), and bookmarking slot 0. */
void BattleCommand_EmitMoveUseAnim(void) {
    if (sBattleMoveFailed != 0) {
        BattleSnapshot_SetCurrentHitResult(1);
    }
    if ((sBattleCurrentMoveId == 0xAD) && !((sBattleActivePartyMons[sBattleAttackerSide]->statusCondition) & STATUS_SLEEP_MASK)) {
        BattleSnapshot_BuildUserActionFailHeader(sBattleAttackerSide);
    } else {
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0U);
    }
    BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
    BattleSnapshot_BookmarkWriteSlot(0U);
    BattleSnapshot_AdvanceWriteSlot();
}

s32 func_800630C0(u8);                              /* extern */

/* Emits the standard hit-impact snapshot with crit/effectiveness/Endure/Substitute/Pay Day text, HP loss, OHKO dialogue, COM damage tracking, and Substitute break. */
void BattleCommand_EmitStandardImpact(void) {
    BattleSnapshot_AppendCritOrOhkoMessage(sBattleDefenderSide);
    BattleSnapshot_AppendEffectivenessMessage(sBattleDefenderSide);
    BattleSnapshot_AppendEndureOrBandMessage(sBattleDefenderSide);
    BattleSnapshot_AppendSubstituteHitMessage(sBattleDefenderSide);
    if (sBattleCurrentMoveId == 6) {
        BattleSnapshot_SetCurrentTextMeta(sBattleAttackerSide, -1);
        BattleSnapshot_AppendCurrentText(0x88U);
    }
    BattleSnapshot_UpdateCurrentHitResult();
    BattleSnapshot_SetCurrentSideChange(sBattleDefenderSide, -1, (s16) ((s16) sBattleLastAppliedDamage * -1), 2U);
    if ((s16) sBattleLastAppliedDamage == sBattleActivePartyMons[sBattleDefenderSide]->maxHp) {
        if (BattleDialogue_CanComSpeak(sBattleDefenderSide) != 0) {
            BattleDialogue_ArmEvent(sBattleDefenderSide, 1U);
        } else if (BattleDialogue_CanComSpeak(sBattleAttackerSide) != 0) {
            BattleDialogue_ArmEvent(sBattleAttackerSide, 2U);
        }
    }
    if ((s16) sBattleLastAppliedDamage > 0) {
        if (sBattleTeams[sBattleAttackerSide]->comProfileId != 0) {
            if (func_800630C0(sBattleCurrentMoveId) != 0) {
                BattleMoveState_CopyPartyStatToRecord(sBattleDefenderSide, sBattleTeams[sBattleDefenderSide]->activePartyIndex, 1);
            } else {
                BattleMoveState_CopyPartyStatToRecord(sBattleDefenderSide, sBattleTeams[sBattleDefenderSide]->activePartyIndex, 4);
            }
        }
        if (sBattleTeams[sBattleDefenderSide]->comProfileId != 0) {
            if (func_800630C0(sBattleCurrentMoveId) != 0) {
                BattleMoveState_CopyPartyStatToRecord(sBattleAttackerSide, sBattleTeams[sBattleAttackerSide]->activePartyIndex, 0);
            } else {
                BattleMoveState_CopyPartyStatToRecord(sBattleAttackerSide, sBattleTeams[sBattleAttackerSide]->activePartyIndex, 3);
            }
        }
    }
    BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
    BattleSnapshot_BookmarkWriteSlot(2U);
    BattleSnapshot_AdvanceWriteSlot();
    BattleSnapshot_QueueSubstituteBreak(sBattleDefenderSide);
}

void BattleSnapshot_SetCurrentAnimParams(u8 arg0, u8 arg1);
/* Emits per-kick attacker animation snapshots on continuation hits (subStatus3 & 4) of Triple Kick with hit index anim params. */
void BattleCommand_EmitTripleKickAnim(void) {
    s32 temp_v1;
    BattleMonRuntime *temp_v0;

    if ((sBattleActiveMons[sBattleAttackerSide]->subStatus3) & SUBSTATUS3_IN_LOOP) {
        BattleSnapshot_BuildCurrentHeader(sBattleAttackerSide, 0U);
        BattleSnapshot_SetCurrentMoveId(sBattleCurrentMoveId);
        temp_v0 = sBattleActiveMons[sBattleAttackerSide];
        temp_v1 = (temp_v0->effectCounter);
        BattleSnapshot_SetCurrentAnimParams((temp_v1 - (temp_v0->unk_12)) & 0xFF, (temp_v1 - 1) & 0xFF);
        BattleSnapshot_AdvanceWriteSlot();
    }
}

/* Emits each multi-hit or Beat Up impact snapshot, showing effectiveness on hit 1 and total hit count (0x9C) plus Endure/Focus Band on the final hit. */
void BattleCommand_EmitMultiHitImpact(void) {
    s32 temp_v1;
    BattleMonRuntime *var_v0;
    u8 var_a2;

    BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
    BattleSnapshot_AppendCritOrOhkoMessage(sBattleDefenderSide);
    var_v0 = sBattleActiveMons[sBattleAttackerSide];
    if (!(var_v0->subStatus3 & SUBSTATUS3_IN_LOOP)) {
        BattleSnapshot_AppendEffectivenessMessage(sBattleDefenderSide);
        BattleSnapshot_SetCurrentAnimParams(0U, 1U);
        BattleSnapshot_BookmarkWriteSlot(1U);
    } else {
        var_a2 = var_v0->unk_12;
        if (var_a2 == 1) {
            BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
            if (sBattleCurrentMoveId != 0xFB) {
                func_8004C594(1, sBattleActiveMons[sBattleAttackerSide]->effectCounter);
                BattleSnapshot_AppendCurrentText(0x9CU);
            }
            BattleSnapshot_AppendEndureOrBandMessage(sBattleDefenderSide);
            var_v0 = sBattleActiveMons[sBattleAttackerSide];
            var_a2 = var_v0->unk_12;
        }
        temp_v1 = var_v0->effectCounter;
        BattleSnapshot_SetCurrentAnimParams((temp_v1 - var_a2) & 0xFF, (temp_v1 - 1) & 0xFF);
    }
    BattleSnapshot_AppendSubstituteHitMessage(sBattleDefenderSide);
    BattleSnapshot_UpdateCurrentHitResult();
    BattleSnapshot_SetCurrentSideChange(sBattleDefenderSide, -1, (s16) ((s16) sBattleLastAppliedDamage * -1), 2U);
    BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
    BattleSnapshot_QueueSubstituteBreak(sBattleDefenderSide);
}

/* Emits hit-impact snapshots for trapping moves with move-specific trap text for Bind, Wrap, Fire Spin, Clamp, and Whirlpool. */
void BattleCommand_EmitTrappingImpact(void) {
    BattleSnapshot_AppendCritOrOhkoMessage(sBattleDefenderSide);
    BattleSnapshot_AppendEffectivenessMessage(sBattleDefenderSide);
    BattleSnapshot_AppendEndureOrBandMessage(sBattleDefenderSide);
    BattleSnapshot_AppendSubstituteHitMessage(sBattleDefenderSide);
    if (sBattleActiveMons[sBattleDefenderSide]->unk_1B == 0 || !(sBattleActiveMons[sBattleDefenderSide]->subStatus4 & SUBSTATUS4_SUBSTITUTE) ||
        *(s16 *)&sBattleLastAppliedDamage < sBattleActivePartyMons[sBattleDefenderSide]->hp) {
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        switch (sBattleCurrentMoveId) {
            case 0x14:
                BattleSnapshot_AppendCurrentText(0xA0);
                break;
            case 0x23:
                BattleSnapshot_AppendCurrentText(0x72);
                break;
            case 0x53:
                BattleSnapshot_AppendCurrentText(0xB7);
                break;
            case 0x80:
                BattleSnapshot_AppendCurrentText(0x53);
                break;
            case 0xFA:
                BattleSnapshot_AppendCurrentText(0xB7);
                break;
        }
    }
    BattleSnapshot_UpdateCurrentHitResult();
    BattleSnapshot_SetCurrentSideChange(sBattleDefenderSide, -1, (s16)(-*(s16 *)&sBattleLastAppliedDamage), 2);
    BattleSnapshot_BuildTargetHitHeader(sBattleDefenderSide, sBattleCurrentMoveId);
    BattleSnapshot_AdvanceWriteSlot();
    BattleSnapshot_QueueSubstituteBreak(sBattleDefenderSide);
}

/* Routes 12 pure stat-raising moves to BattleCommand_EmitStatUpMessage, or appends stat-up text and anim flag 8 to the previous snapshot. */
void BattleCommand_EmitSelfStatUpAnim(void) {
    u32 value;

    if (sBattleStatChangeResult == 0) {
        switch (sBattleCurrentMoveId) {
        case 14:
        case 96:
        case 97:
        case 104:
        case 106:
        case 107:
        case 110:
        case 111:
        case 112:
        case 133:
        case 151:
        case 159:
            BattleCommand_EmitStatUpMessage();
            break;
        default:
            BattleSnapshot_SetPrevTextMeta(sBattleAttackerSide, -1);
            BattleSnapshot_OrPrevAnimFlags(8);
            value = sBattleStatChangeParam;
            if (value & 0xF0) {
                BattleText_BindStatName(value & 0xF);
                BattleSnapshot_AppendPrevText(144);
            } else {
                BattleText_BindStatName(value & 0xF);
                BattleSnapshot_AppendPrevText(143);
            }
            break;
        }
    }
}

/* Emits a dedicated stat-down animation snapshot (header 0x42) and text (0x8D/0x8E) on the defender when a secondary stat drop succeeds. */
void BattleCommand_EmitSecondaryStatDown(void) {
    if (sBattleStatChangeResult == 0) {
        BattleSnapshot_BuildCurrentHeader(sBattleDefenderSide, 0x42);
        BattleSnapshot_SetCurrentTextMeta(sBattleDefenderSide, -1);
        {
            int status = sBattleStatChangeParam;
            u8 low = status & 0xF;
            if (status & 0xF0) {
                BattleText_BindStatName(low);
                BattleSnapshot_AppendCurrentText(0x8E);
            } else {
                BattleText_BindStatName(low);
                BattleSnapshot_AppendCurrentText(0x8D);
            }
        }
        BattleSnapshot_AdvanceWriteSlot();
    }
}

extern void (*sBattleCommandHandlers[])(void);
/* Executes the buffered move command stream sBattleCommandStream via the jump table sBattleCommandHandlers until sentinel >= 254 or index 27. */
void BattleCommand_RunSequence(void) {
    s32 command = sBattleCommandStream[0];
    sBattleCommandCursor = 0;
    while (command < 254 && sBattleCommandCursor < 27) {
        sBattleCommandHandlers[command]();
        sBattleCommandCursor++;
        command = sBattleCommandStream[sBattleCommandCursor];
    }
}

/* Runs a side's move turn if not switching out: sets attacker/defender globals, checks status blocks, loads the move stream, and executes commands. */
void Battle_RunSideCommandSequence(u8 arg0) {
    if (sBattleTeams[arg0]->unk_010 == 0) {
        sBattleAttackerSide = arg0;
        sBattleDefenderSide = 1 - arg0;
        sBattleAttackerHeldItem = sBattleActivePartyMons[sBattleAttackerSide]->heldItem;
        sBattleDefenderHeldItem = sBattleActivePartyMons[sBattleDefenderSide]->heldItem;
        BattleText_BindActiveMonNames(sBattleAttackerSide);
        func_8004C54C(42, Item_GetName(sBattleActivePartyMons[sBattleDefenderSide]->heldItem));
        sBattleTurnAborted = 0;
        BattleSnapshot_ClearBookmarks();
        BattleTurn_CheckMoveStatus();
        if (sBattleTurnAborted == 0) {
            BattleMove_PrepareActiveMoveStream();
            BattleCommand_RunSequence();
        }
    }
}


/* Checks both active Pokemon at turn start for Berserk Gene (item 152), consuming it to confuse the holder and raise Attack by 2 stages. */
void Battle_ProcessBerserkGene(void) {
    s32 i;
    s32 ret;
    u8 t;

    for (i = 0; i != 2; i++) {
        if (sBattleActivePartyMons[i]->heldItem == 152) {
            sBattleActivePartyMons[i]->heldItem = 0;
            sBattleActiveMons[i]->subStatus3 |= SUBSTATUS3_CONFUSED;
            ret = BattleRng_NextByte();
            t = i;
            sBattleActiveMons[i]->unk_13[0] = (ret & 3) + 2;
            sBattleMoveFailed = 0;
            sBattleSecondaryEffectBlocked = 0;
            BattleStats_ApplyGuardedStageChange(t, 0, 2, 0);
            BattleSnapshot_SetCurrentTextMeta(t, -1);
            func_8004C54C(26, sBattleActivePartyMons[i]->nickname);
            func_8004C54C(42, Text_GetString(8, 151));
            BattleSnapshot_AppendCurrentText(151);
            func_8004C54C(28, sBattleActivePartyMons[i]->nickname);
            BattleSnapshot_AppendCurrentText(94);
            BattleSnapshot_BuildCurrentHeader(t, 65);
            BattleSnapshot_AdvanceWriteSlot();
        }
    }
}

#include "color_adjustment.h"
extern ColorAdjustment Model_ComputeNicknameColorVariant(BattleMon *);
extern void _bcopy(void *, void *, s32);
extern s32 Species_GetName(s32);
/* Copies a picked party member's species, types, moves, PP, DVs, stats, status stat drops, and color variant into the active runtime slot. */
void Battle_InitializeActivePokemon(u8 arg0, u8 arg1) {
    BattleTeam *base = sBattleTeams[arg0];
    BattleMonRuntime *out = sBattleActiveMons[arg0];
    BattleMon *rec = &sBattleTeams[arg0]->party[arg1];

    base->activePartyIndex = arg1;
    sBattleActivePartyMons[arg0] = rec;
    out->species = rec->species;
    out->displaySpecies = Pokemon_GetDisplaySpecies(rec);
    out->type1 = Pokemon_GetType1(rec->species);
    out->type2 = Pokemon_GetType2(rec->species);
    _bcopy(rec->moves, out->moves, 4);
    _bcopy(rec->pp, out->pp, 4);
    out->dvs = rec->dvs;
    out->unmodifiedAttack = rec->attack;
    out->unmodifiedDefense = rec->defense;
    out->unmodifiedSpeed = rec->speed;
    out->unmodifiedSpecialAttack = rec->specialAttack;
    out->unmodifiedSpecialDefense = rec->specialDefense;
    out->modifiedAttack = rec->attack;
    out->modifiedDefense = rec->defense;
    out->modifiedSpeed = rec->speed;
    out->modifiedSpecialAttack = rec->specialAttack;
    out->modifiedSpecialDefense = rec->specialDefense;
    out->hpAtLastSwitchIn = rec->hp;
    out->colorAdjustment = Model_ComputeNicknameColorVariant(rec);
    if (rec->statusCondition & STATUS_PARALYSIS) out->modifiedSpeed >>= 2;
    if (rec->statusCondition & STATUS_BURN) out->modifiedAttack >>= 1;
    BattleCom_ClearSideTrackedFlag(arg0, 1);
    BattleMoveState_CopySelectedMoves(arg0);
    func_8004C54C(0x19, Species_GetName(rec->species));
    func_8004C54C(0x1A, (s32)rec->nickname);
    { BattleMon **opponent = &sBattleActivePartyMons[1 - arg0];
      func_8004C54C(0x1B, Species_GetName((*opponent)->species));
      func_8004C54C(0x1C, (s32)(*opponent)->nickname); }
    BattleSnapshot_SetCurrentSideChange(arg0, -1, (s32)arg1, 4);
}

/* Initializes the active Pokemon for side arg0 using the party slot encoded in selectedCommand - 4. */
void Battle_SwitchToSelectedPokemon(u8 arg0) {
    Battle_InitializeActivePokemon(arg0, sBattleTeams[arg0]->selectedCommand - 4);
}

/* Applies post-action residual damage to a side for Poison/Toxic, Burn, Leech Seed, Nightmare, and Curse, returning 0 if the Pokemon faints. */
s32 Battle_ApplyResidualStatusDamage(u8 side) {
    u16 amount;
    if (sBattleActivePartyMons[side]->hp == 0) return 0;
    BattleText_BindActiveMonNames(side);
    if (sBattleActivePartyMons[side]->statusCondition & STATUS_POISON) {
        BattleSnapshot_SetCurrentTextMeta(side, -1);
        BattleSnapshot_AppendCurrentText(44);
        if (sBattleActiveMons[side]->subStatus5 & SUBSTATUS5_TOXIC) {
            sBattleActiveMons[side]->unk_13[1]++;
            amount = (sBattleActivePartyMons[side]->maxHp >> 4) * sBattleActiveMons[side]->unk_13[1];
            BattleSnapshot_BuildCurrentHeader(side, 61);
        } else {
            amount = BattleMon_CalcClampedHpFractionLoss(side, 3);
            BattleSnapshot_BuildCurrentHeader(side, 60);
        }
        amount = BattleMon_DeductHp(side, amount);
        BattleSnapshot_SetCurrentSideChange(side, -1, (s16)-amount, 1);
        BattleSnapshot_AdvanceWriteSlot();
    } else if (sBattleActivePartyMons[side]->statusCondition & STATUS_BURN) {
        BattleSnapshot_SetCurrentTextMeta(side, -1);
        BattleSnapshot_AppendCurrentText(189);
        amount = BattleMon_CalcClampedHpFractionLoss(side, 3);
        amount = BattleMon_DeductHp(side, amount);
        BattleSnapshot_SetCurrentSideChange(side, -1, (s16)-amount, 1);
        BattleSnapshot_BuildCurrentHeader(side, 62);
        BattleSnapshot_AdvanceWriteSlot();
    }
    if (sBattleActivePartyMons[side]->hp == 0) return 0;
    if (sBattleActiveMons[side]->subStatus4 & SUBSTATUS4_LEECH_SEED) {
        amount = BattleMon_CalcClampedHpFractionLoss(side, 3);
        amount = BattleMon_DeductHp(side, amount);
        BattleSnapshot_SetCurrentSideChange(side, -1, (s16)-amount, 1);
        amount = BattleMon_RestoreHp(1 - side, amount);
        BattleSnapshot_SetCurrentSideChange(1 - side, -1, (s16)amount, 1);
        BattleSnapshot_SetCurrentTextMeta(side, -1);
        BattleSnapshot_AppendCurrentText(187);
        BattleSnapshot_BuildCurrentHeader(side, 63);
        BattleSnapshot_AdvanceWriteSlot();
    }
    if (sBattleActivePartyMons[side]->hp == 0) return 0;
    if (sBattleActiveMons[side]->subStatus1 & SUBSTATUS1_NIGHTMARE) {
        amount = BattleMon_CalcClampedHpFractionLoss(side, 2);
        amount = BattleMon_DeductHp(side, amount);
        BattleSnapshot_SetCurrentSideChange(side, -1, (s16)-amount, 1);
        BattleSnapshot_SetCurrentTextMeta(side, -1);
        BattleSnapshot_AppendCurrentText(31);
        BattleSnapshot_BuildCurrentHeader(side, 64);
        BattleSnapshot_AdvanceWriteSlot();
    }
    if (sBattleActivePartyMons[side]->hp == 0) return 0;
    if (sBattleActiveMons[side]->subStatus1 & SUBSTATUS1_CURSE) {
        amount = BattleMon_CalcClampedHpFractionLoss(side, 2);
        amount = BattleMon_DeductHp(side, amount);
        BattleSnapshot_SetCurrentSideChange(side, -1, (s16)-amount, 1);
        BattleSnapshot_SetCurrentTextMeta(side, -1);
        BattleSnapshot_AppendCurrentText(139);
        BattleSnapshot_BuildCurrentHeader(side, 67);
        BattleSnapshot_AdvanceWriteSlot();
    }
    if (sBattleActivePartyMons[side]->hp == 0) return 0;
    return 1;
}

/* Deals 1/8 max HP Spikes damage on switch-in to a non-Flying Pokemon when Spikes (sideScreens & 1) are set on its side. */
void Battle_ApplySpikesDamage(u8 arg0) {
    u16 v0;
    s16 result;

    if (sBattleTeams[arg0]->sideScreens & SIDE_SCREEN_SPIKES) {
        if (BattleMon_HasType(arg0, 2) == 0) {
            func_8004C54C(0x1A, sBattleActivePartyMons[arg0]->nickname);
            BattleSnapshot_SetCurrentTextMeta(arg0, -1);
            BattleSnapshot_AppendCurrentText(0x71);
            BattleSnapshot_BuildCurrentHeader(arg0, 0x46);
            v0 = BattleMon_CalcClampedHpFractionLoss(arg0, 3);
            result = -BattleMon_DeductHp(arg0, v0);
            BattleSnapshot_SetCurrentSideChange(arg0, -1, result, 1);
            BattleSnapshot_AdvanceWriteSlot();
        }
    }
}

/* Looks up a side's selected move priority in sMoveEffectPriorities (with Vital Throw 233 returning 0 and default returning 1). */
u8 BattleMove_GetCurrentPriority(u8 side) {
    u8 *table = sMoveEffectPriorities;
    s32 effect = Move_GetEffect(sBattleTeams[side]->unk_001);
    if (sBattleTeams[side]->unk_001 == 233) return 0;
    while (table[0] != 255) {
        if (effect == table[0]) return table[1];
        table += 2;
    }
    return 1;
}

/* Compares move priority between side 0 and side 1, returning 0 on a tie, 1 if side 0 has higher priority, or 2 if side 1 does. */
s32 Battle_CompareMovePriority(void) {
    u8 first;
    s32 second;

    first = BattleMove_GetCurrentPriority(0);
    second = BattleMove_GetCurrentPriority(1);
    if (second == first) {
        return 0;
    }
    if (second < (s32)first) {
        return 1;
    }
    return 2;
}

/* Compares modifiedSpeed between side 0 and side 1 with a 50/50 random tie-break, returning 1 for side 0 first or 2 for side 1 first. */
s32 Battle_CompareSpeedOrder(void) {
    u16 y = sBattleActiveMons[0]->modifiedSpeed;
    u16 x = sBattleActiveMons[1]->modifiedSpeed;
    if (y == x) {
        if (BattleRng_NextByte() < 0x80) {
            return 1;
        }
        return 2;
    }
    if (x < y) {
        return 1;
    }
    return 2;
}

/* Determines turn action order (1..5) from switches, move priority, Quick Claw (HELD_QUICK_CLAW = 74) activation, and Speed. */
s32 Battle_SelectTurnOrder(void) {
    s32 quick[2];
    s32 action;
    u8 chance;
    const s32 invalidAction = 255;
    action = sBattleTeams[0]->selectedCommand;
    if (!(action < 4 || invalidAction == action)) {
        action = sBattleTeams[1]->selectedCommand;
        if (!(action < 4 || invalidAction == action)) return 5;
        return 3;
    }
    action = sBattleTeams[1]->selectedCommand;
    if (!(action < 4 || invalidAction == action)) return 4;
    switch (Battle_CompareMovePriority()) {
    case 0:
        quick[0] = Item_GetEffect(sBattleActivePartyMons[0]->heldItem) == 74;
        quick[1] = Item_GetEffect(sBattleActivePartyMons[1]->heldItem) == 74;
        if (BattleRng_NextByte() & 1) {
            if (quick[0]) {
                chance = Item_GetEffectParam(sBattleActivePartyMons[0]->heldItem);
                if (BattleRng_NextByte() < chance) return 1;
            }
            if (quick[1]) {
                chance = Item_GetEffectParam(sBattleActivePartyMons[1]->heldItem);
                if (BattleRng_NextByte() < chance) return 2;
            }
            return Battle_CompareSpeedOrder();
        } else {
            if (quick[1]) {
                chance = Item_GetEffectParam(sBattleActivePartyMons[1]->heldItem);
                if (BattleRng_NextByte() < chance) return 2;
            }
            if (quick[0]) {
                chance = Item_GetEffectParam(sBattleActivePartyMons[0]->heldItem);
                if (BattleRng_NextByte() < chance) return 1;
            }
            return Battle_CompareSpeedOrder();
        }
    case 1: return 1;
    case 2: return 2;
    }
}

/* Checks both active Pokemon for 0 HP and invokes Battle_ResolveOpponentFaint for any fainted side. */
void Battle_CheckActiveFaints(void) {
    if (((*sBattleActivePartyMons)->hp) == 0) {
        Battle_ResolveOpponentFaint(1);
    }
    if (sBattleActivePartyMons[1]->hp == 0) {
        Battle_ResolveOpponentFaint(0);
    }
}

/* Decrements active Future Sight counters for both sides and triggers the stored Future Sight attack (move 248) when a counter reaches 1. */
void Battle_ResolveFutureSight(void) {
    s32 side;
    s32 other;
    u8 saved;
    for (side = 0; side < 2; side++) {
        if (sBattleActiveMons[side]->unk_13[7] != 0) {
            sBattleActiveMons[side]->unk_13[7]--;
            if (sBattleActiveMons[side]->unk_13[7] == 1) {
                sBattleAttackerSide = side;
                other = 1 - side;
                sBattleDefenderSide = other;
                if (sBattleActivePartyMons[sBattleDefenderSide]->hp > 0) {
                    saved = sBattleTeams[side]->unk_001;
                    sBattleTeams[side]->unk_001 = 248;
                    func_8004C54C(28, sBattleActivePartyMons[sBattleDefenderSide]->nickname);
                    BattleMove_PrepareActiveMoveStream();
                    sBattleMoveFailed = 0;
                    sBattleTypeModifier = 10;
                    sBattleDisplayEffectiveness = 10;
                    sBattleDisplayCritResult = 0;
                    sBattleSubstituteHitState = 0;
                    sBattleSurvivalTrigger = 0;
                    sBattleLastAppliedDamage = 0;
                    D_841951EA = 0;
                    BattleSnapshot_ClearBookmarks();
                    BattleCommand_RunSequence();
                    BattleSnapshot_SetBookmarkedTextMeta(2, other, -1);
                    BattleSnapshot_AppendBookmarkedText(2, 129);
                    sBattleCurrentDamage = 0;
                    sBattleTeams[side]->unk_001 = saved;
                }
            }
        }
    }
}

/* Decrements weatherTurns, queues continuing or ending weather visuals, and deals 1/8 max HP Sandstorm damage to non-Rock/Ground/Steel/Underground Pokemon. */
void Battle_StepWeatherEffects(void) {
    s32 i;
    if (sBattleContext->weather) {
        sBattleContext->weatherTurns = (u8)(sBattleContext->weatherTurns - 1);
        if (sBattleContext->weatherTurns > 0) {
            BattleSnapshot_SetCurrentTextMeta(0, -1);
            switch (sBattleContext->weather) {
                case 1:
                    BattleSnapshot_AppendCurrentText(0x22);
                    BattleSnapshot_BuildCurrentHeader(0, 0x32);
                    break;
                case 2:
                    BattleSnapshot_AppendCurrentText(0x3B);
                    BattleSnapshot_BuildCurrentHeader(0, 0x31);
                    break;
                case 3:
                    BattleSnapshot_AppendCurrentText(0xB1);
                    BattleSnapshot_BuildCurrentHeader(0, 0x30);
                    break;
            }
            BattleSnapshot_AdvanceWriteSlot();
            if (sBattleContext->weather == 3) {
                for (i = 0; i < 2; ++i) {
                    if (!(sBattleActiveMons[i]->subStatus3 & SUBSTATUS3_UNDERGROUND) && BattleMon_HasType((u8)i, 5) == 0 && BattleMon_HasType((u8)i, 4) == 0 &&
                        BattleMon_HasType((u8)i, 9) == 0) {
                        BattleSnapshot_SetCurrentSideChange((u8)i, -1, (s16)(-BattleMon_DeductHp((u8)i, BattleMon_CalcClampedHpFractionLoss((u8)i, 3))), 1);
                        BattleSnapshot_SetCurrentTextMeta((u8)i, -1);
                        func_8004C54C(0x1A, sBattleActivePartyMons[i]->nickname);
                        BattleSnapshot_AppendCurrentText(0xB3);
                        BattleSnapshot_BuildCurrentHeader((u8)i, 0x48);
                        BattleSnapshot_AdvanceWriteSlot();
                    }
                }
            }
        } else {
            BattleSnapshot_SetCurrentTextMeta(0, -1);
            switch (sBattleContext->weather) {
                case 1:
                    BattleSnapshot_AppendCurrentText(0x21);
                    BattleSnapshot_BuildCurrentHeader(0, 0x35);
                    break;
                case 2:
                    BattleSnapshot_AppendCurrentText(0x3A);
                    BattleSnapshot_BuildCurrentHeader(0, 0x34);
                    break;
                case 3:
                    BattleSnapshot_AppendCurrentText(0xB0);
                    BattleSnapshot_BuildCurrentHeader(0, 0x33);
                    break;
            }
            BattleSnapshot_AdvanceWriteSlot();
            sBattleContext->weather = 0;
        }
    }
}

/* Decrements binding trap turns (unk_1B) for both sides, dealing 1/16 max HP damage per turn or freeing the Pokemon when the count reaches 0. */
void Battle_ApplyTrappingDamage(void) {
    s32 i;
    u8 side;
    for (i = 0; i < 2; i++) {
        if (sBattleActiveMons[i]->unk_1B > 0 && !(sBattleActiveMons[i]->subStatus4 & SUBSTATUS4_SUBSTITUTE)) {
            side = i;
            BattleText_BindActiveMonNames(side);
            BattleSnapshot_SetCurrentTextMeta(side, -1);
            func_8004C54C(30, (s32)Move_GetName(sBattleActiveMons[i]->unk_1C));
            sBattleActiveMons[i]->unk_1B--;
            if (sBattleActiveMons[i]->unk_1B > 0) {
            BattleSnapshot_SetCurrentSideChange(side, -1, (s16)-BattleMon_DeductHp(side, BattleMon_CalcClampedHpFractionLoss(side, 4)), 1);
                BattleDialogue_ArmEvent(side, 7);
                BattleSnapshot_TryQueueCurrentDialogue(side, -1, 60, 7, 0);
                BattleSnapshot_AppendCurrentText(161);
                switch (sBattleActiveMons[i]->unk_1C) {
            case 250: BattleSnapshot_BuildCurrentHeader(side, 80); break;
            case 83: BattleSnapshot_BuildCurrentHeader(side, 76); break;
            case 128: BattleSnapshot_BuildCurrentHeader(side, 88); break;
                default: BattleSnapshot_BuildCurrentHeader(side, 69); break;
                }
            } else {
                BattleSnapshot_AppendCurrentText(162);
                BattleSnapshot_BuildUserActionFailHeader(side);
            }
            BattleSnapshot_AdvanceWriteSlot();
        }
    }
}

extern void func_8004C594(s32, s32);
/* Decrements Perish Song counters (unk_13[4]) for affected Pokemon, queuing count messages and knocking out any Pokemon whose counter hits 0. */
void Battle_StepPerishSongCounters(void) {
    s32 i;
    u8 id;

    for (i = 0; i != 2; i++) {
        id = i;
        if (sBattleActiveMons[i]->subStatus1 & SUBSTATUS1_PERISH_SONG) {
            BattleSnapshot_SetCurrentTextMeta(id, -1);
            func_8004C54C(0x1A, sBattleActivePartyMons[i]->nickname);
            sBattleActiveMons[i]->unk_13[4]--;
            if (sBattleActiveMons[i]->unk_13[4] == 0) {
                sBattleActiveMons[i]->subStatus1 &= ~SUBSTATUS1_PERISH_SONG;
                func_8004C594(1, sBattleActiveMons[i]->unk_13[4]);
                BattleSnapshot_AppendCurrentText(0x28);
                BattleSnapshot_SetCurrentSideChange(id, -1, -sBattleActivePartyMons[i]->hp, 1);
                sBattleActivePartyMons[i]->hp = 0;
                BattleSnapshot_BuildCurrentHeader(id, 0x57);
            } else {
                func_8004C594(1, sBattleActiveMons[i]->unk_13[4]);
                BattleSnapshot_AppendCurrentText(0x28);
                BattleSnapshot_BuildCurrentHeader(id, 0x49);
            }
            BattleSnapshot_AdvanceWriteSlot();
        }
    }
}

/* mkdraft:Battle_ProcessLeftoversHealing begin */

/* Heals active Pokemon holding Leftovers (HELD_LEFTOVERS = 3) by 1/16 max HP at end of turn if below max HP. */
void Battle_ProcessLeftoversHealing(void) {
    s32 i;
    u8 player;
    s32 kind;

    kind = 3;
    for (i = 0; i < 2; i++) {
        s32 result;

        result = Item_GetEffect(sBattleActivePartyMons[i]->heldItem);
        if (kind != result) {
            continue;
        }
        player = i;
        if (sBattleActivePartyMons[i]->hp == sBattleActivePartyMons[i]->maxHp) {
            continue;
        }
        BattleSnapshot_SetCurrentSideChange(player, -1, (s16)BattleMon_RestoreHp(player, (u16)BattleMon_CalcClampedHpFractionHeal(player, 4)), 1);
        BattleSnapshot_SetCurrentTextMeta(player, -1);
        func_8004C54C(0x1C, sBattleActivePartyMons[i]->nickname);
        func_8004C54C(0x2A, Item_GetName(sBattleActivePartyMons[i]->heldItem));
        BattleSnapshot_AppendCurrentText(0x40);
        BattleSnapshot_BuildCurrentHeader(player, 0x4A);
        BattleSnapshot_AdvanceWriteSlot();
    }
}
/* mkdraft:Battle_ProcessLeftoversHealing end */

/* Consumes MysteryBerry (HELD_RESTORE_PP = 6) when an active move reaches 0 PP, restoring 5 PP (or 1 PP for Sketch 166). */
void Battle_ProcessPpRestoringHeldItems(void) {
    s32 side;
    s32 slot;
    for (side = 0; side < 2; side++) {
        if (Item_GetEffect(sBattleActivePartyMons[side]->heldItem) == 6) {
            for (slot = 0; slot < 4; slot = (u8)(slot + 1)) {
                if (sBattleActiveMons[side]->moves[slot] == 0) break;
                if (US_JP(sBattleActiveMons[side]->pp[slot] & 0x3F, sBattleActiveMons[side]->pp[slot]) == 0) {
                    if (sBattleActiveMons[side]->moves[slot] == 166) sBattleActiveMons[side]->pp[slot] += 1;
                    else sBattleActiveMons[side]->pp[slot] += 5;
                    if (sBattleActivePartyMons[side]->moves[slot] == sBattleActiveMons[side]->moves[slot] && !(sBattleActiveMons[side]->subStatus5 & SUBSTATUS5_TRANSFORMED)) {
                        if (sBattleActiveMons[side]->moves[slot] == 166) sBattleActivePartyMons[side]->pp[slot] += 1;
                        else sBattleActivePartyMons[side]->pp[slot] += 5;
                    }
                    BattleSnapshot_SetCurrentTextMeta(side, -1);
                    func_8004C54C(26, sBattleActivePartyMons[side]->nickname);
                    func_8004C54C(42, (s32)Item_GetName(sBattleActivePartyMons[side]->heldItem));
                    BattleSnapshot_AppendCurrentText(153);
                    BattleSnapshot_BuildCurrentHeader(side, 77);
                    BattleSnapshot_AdvanceWriteSlot();
                    sBattleActivePartyMons[side]->heldItem = 0;
                }
            }
        }
    }
}

/* Rolls the Gen 2 end-of-turn thaw chance (25/256) for frozen Pokemon not frozen on the current turn (unk_26[2] == 0). */
void Battle_RollFreezeThaw(void) {
    s32 count;
    s32 offset = 0;
    for (count = 0; count != 2; count++) {
        if ((sBattleActivePartyMons[count]->statusCondition & STATUS_FREEZE) != 0) {
            if (sBattleActiveMons[count]->unk_26[2] == 0) {
                if (BattleRng_NextByte() < 0x19) {
                    BattleSnapshot_SetCurrentTextMeta(count, -1);
                    func_8004C54C(0x1C, sBattleActivePartyMons[count]->nickname);
                    BattleSnapshot_SetCurrentSideStatus(count, -1, 0);
                    BattleSnapshot_AppendCurrentText(0x77);
                    BattleSnapshot_BuildCurrentHeader(count, 0x2C);
                    BattleSnapshot_AdvanceWriteSlot();
                    sBattleActivePartyMons[count]->statusCondition = 0;
                }
            }
        }
        offset += 4;
    }
}

/* Decrements each side's Safeguard timer (safeguardTurns) and clears Safeguard with fade message 0x59 when it expires. */
void Battle_StepSafeguardTimers(void) {
    s32 i;

    for (i = 0; i != 2; i++) {
        if (sBattleTeams[i]->sideScreens & SIDE_SCREEN_SAFEGUARD) {
            sBattleTeams[i]->safeguardTurns--;
            if (sBattleTeams[i]->safeguardTurns == 0) {
                sBattleTeams[i]->sideScreens &= ~SIDE_SCREEN_SAFEGUARD;
                BattleSnapshot_SetCurrentTextMeta(i, -1);
                func_8004C54C(0x1A, sBattleActivePartyMons[i]->nickname);
                BattleSnapshot_AppendCurrentText(0x59);
                BattleSnapshot_BuildUserActionFailHeader(i);
                BattleSnapshot_AdvanceWriteSlot();
            }
        }
    }
}

/* Decrements each side's Light Screen (lightScreenTurns, text 74) and Reflect (reflectTurns, text 155) timers, clearing each screen on expiry. */
void Battle_StepScreenTimers(void) {
    s32 i;
    BattleTeam **record;

    for (i = 0; i < 2; i++) {
        record = &sBattleTeams[i];
        if ((*record)->sideScreens & SIDE_SCREEN_LIGHT_SCREEN) {
            (*record)->lightScreenTurns--;
            if ((*record)->lightScreenTurns == 0) {
                (*record)->sideScreens &= ~SIDE_SCREEN_LIGHT_SCREEN;
                BattleSnapshot_SetCurrentTextMeta(i, -1);
                func_8004C54C(26, sBattleActivePartyMons[i]->nickname);
                BattleSnapshot_AppendCurrentText(74);
                BattleSnapshot_BuildUserActionFailHeader(i);
                BattleSnapshot_AdvanceWriteSlot();
            }
        }
        if ((*record)->sideScreens & SIDE_SCREEN_REFLECT) {
            (*record)->reflectTurns--;
            if ((*record)->reflectTurns == 0) {
                (*record)->sideScreens &= ~SIDE_SCREEN_REFLECT;
                BattleSnapshot_SetCurrentTextMeta(i, -1);
                func_8004C54C(26, sBattleActivePartyMons[i]->nickname);
                BattleSnapshot_AppendCurrentText(155);
                BattleSnapshot_BuildUserActionFailHeader(i);
                BattleSnapshot_AdvanceWriteSlot();
            }
        }
    }
}

/* Empty stub function with no body and no callers. */
void func_841330B4(void) {
}

/* Triggers low-HP healing berries (HELD_BERRY = 1) below half HP and checks status/confusion-curing berries for both sides. */
void Battle_ProcessLowHpHeldItems(void) {
    s32 i;
    u8 side;
    BattleMon **entry;
    entry = sBattleActivePartyMons;
    i = 0;
    do {
        func_8004C54C(28, (s32)(*entry)->nickname);
        func_8004C54C(42, (s32)Item_GetName((*entry)->heldItem));
        if (Item_GetEffect((*entry)->heldItem) == 1) {
            if ((*entry)->hp < ((*entry)->maxHp >> 1)) {
                side = i;
                BattleSnapshot_SetCurrentSideChange(side, -1, (s16)BattleMon_RestoreHp(side, (u16)Item_GetEffectParam((*entry)->heldItem)), 1);
                BattleSnapshot_SetCurrentTextMeta(side, -1);
                BattleSnapshot_AppendCurrentText(72);
                BattleSnapshot_BuildCurrentHeader(side, 74);
                BattleSnapshot_AdvanceWriteSlot();
                if (BattleItem_IsConsumableHeldItem((*entry)->heldItem)) {
                    (*entry)->heldItem = 0;
                }
            }
        }
        side = i;
        BattleItem_TryCureMajorStatus(side);
        BattleItem_TryCureConfusion(side);
        i++;
        entry++;
    } while (i < 2);
}

// Same code as Battle_StepSafeguardTimers on sBattleActiveMons's records, with flag 0x10 at 0x11 and its
// counter at 0x16; GS also ends the effect early when the low six bits of the byte at
// 9 + record[4] are clear, and passes 0x1C to func_8004C54C and 0x31 to BattleSnapshot_AppendCurrentText.
void Battle_StepEncoreTimers(void) {
    s32 i;

    for (i = 0; i != 2; i++) {
        if (sBattleActiveMons[i]->subStatus5 & SUBSTATUS5_ENCORED) {
            sBattleActiveMons[i]->unk_13[3]--;
            if (sBattleActiveMons[i]->unk_13[3] == 0 ||
                !(sBattleActiveMons[i]->pp[sBattleActiveMons[i]->selectedMoveSlot] & 0x3F)) {
                sBattleActiveMons[i]->subStatus5 &= ~SUBSTATUS5_ENCORED;
                BattleSnapshot_SetCurrentTextMeta(i, -1);
                func_8004C54C(0x1C, sBattleActivePartyMons[i]->nickname);
                BattleSnapshot_AppendCurrentText(0x31);
                BattleSnapshot_BuildUserActionFailHeader(i);
                BattleSnapshot_AdvanceWriteSlot();
            }
        }
    }
}

/* Intercepts a manual switch-out when the opponent chose Pursuit (effect 0x80), running the opponent's attack first and handling a Pursuit KO. */
s32 Battle_TriggerPursuitOnSwitch(u8 arg0) {
    u8 other = 1 - arg0;

    if (sBattleActivePartyMons[arg0]->hp == 0) {
        return 1;
    }
    if (Move_GetEffect(sBattleTeams[other]->unk_001) == 0x80) {
        Battle_RunSideCommandSequence(other);
        sBattleTeams[other]->unk_001 = 0;
        if (sBattleActivePartyMons[arg0]->hp == 0) {
            BattleContext_RecordFaintOrder(arg0, sBattleTeams[arg0]->activePartyIndex);
            BattleText_BindActiveMonNames(other);
            BattleSnapshot_TryQueueCurrentDialogue(other, -1, 0x3C, 2, 0);
            BattleText_BindActiveMonNames(arg0);
            BattleSnapshot_SetCurrentTextMeta(arg0, -1);
            BattleSnapshot_AppendCurrentText(0x6F);
            BattleSnapshot_BuildCurrentHeader(arg0, 0x1C);
            BattleSnapshot_AdvanceWriteSlot();
            return 1;
        }
    }
    return 0;
}

/* Runs all end-of-turn residual phases in Gen 2 order: Future Sight, weather, trapping, Perish Song, Leftovers, MysteryBerry, thaw, Safeguard, screens, berries, and Encore. */
void Battle_ProcessEndOfTurnEffects(void) {
    Battle_CheckActiveFaints();
    Battle_ResolveFutureSight();
    Battle_CheckActiveFaints();
    Battle_StepWeatherEffects();
    Battle_CheckActiveFaints();
    Battle_ApplyTrappingDamage();
    Battle_CheckActiveFaints();
    Battle_StepPerishSongCounters();
    Battle_CheckActiveFaints();
    Battle_ProcessLeftoversHealing();
    Battle_ProcessPpRestoringHeldItems();
    Battle_RollFreezeThaw();
    Battle_StepSafeguardTimers();
    Battle_StepScreenTimers();
    Battle_ProcessLowHpHeldItems();
    Battle_StepEncoreTimers();
}

// Selects a message and animation from opponent HP loss, with fainting overrides.
void Battle_QueueHpLossFeedback(u8 side) {
    s32 hp_loss_percent;
    u16 animation;
    u16 message;
    s32 opponent_side;

    BattleSnapshot_AdvanceWriteSlot();
    Battle_TriggerPursuitOnSwitch(side);
    BattleSnapshot_SetCurrentTextMeta(side, -1);
    func_8004C54C(25, Species_GetName(sBattleActiveMons[(unsigned int)side]->species));
    func_8004C54C(26, sBattleActivePartyMons[(unsigned int)side]->nickname);
    opponent_side = 1 - side;
    hp_loss_percent =
        (sBattleActiveMons[opponent_side]->hpAtLastSwitchIn -
         sBattleActivePartyMons[opponent_side]->hp) *
        100 / sBattleActivePartyMons[opponent_side]->maxHp;
    if (hp_loss_percent <= 0) {
        animation = 8;
        message = 20;
    } else if (hp_loss_percent < 30) {
        animation = 9;
        message = 19;
    } else if (hp_loss_percent < 70) {
        animation = 10;
        message = 17;
    } else {
        animation = 11;
        message = 21;
    }
    if (BattleDialogue_CanComSpeak(side)) {
        if (sBattleActivePartyMons[(unsigned int)side]->hp == 0) {
            animation = 20;
            message = 21;
        }
        if (BattleSnapshot_TryQueueCurrentDialogue(side, -1, 60, 1, 0) == 0) {
            BattleSnapshot_SetCurrentDialogue(side, -1, 60, animation);
        }
        goto finish;
    }
    if (!BattleDialogue_CanComSpeak(opponent_side)) {
        goto finish;
    }
    if (sBattleActivePartyMons[(unsigned int)side]->hp != 0) {
        goto finish;
    }
    if (BattleParty_CountActiveSideAlive(side) > 0) {
        goto finish;
    }
    BattleText_BindActiveMonNames(opponent_side);
    BattleSnapshot_SetCurrentDialogue(opponent_side, -1, 60, 19);
    BattleText_BindActiveMonNames(side);
finish:
    BattleSnapshot_AppendCurrentText(message);
    BattleSnapshot_BuildSwitchOutHeader(side);
    BattleSnapshot_AdvanceWriteSlot();
}

/* Queues send-out text, animation header, and COM trainer dialogue selected from intro state or opponent remaining HP ratio. */
void Battle_QueueSwitchInHpMessage(u8 arg0, s32 arg1, s32 arg2) {
    s32 ratio;
    u16 animation;
    u16 message;

    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    func_8004C54C(25, Species_GetName(sBattleActiveMons[arg0]->species));
    func_8004C54C(26, sBattleActivePartyMons[arg0]->nickname);
    if (sBattleContext->isIntroTurn) {
        animation = 3;
        message = 22;
        BattleSnapshot_BuildCurrentHeader(arg0, 34);
    } else {
        sBattleActiveMons[1 - arg0]->hpAtLastSwitchIn = sBattleActivePartyMons[1 - arg0]->hp;
        if (sBattleActiveMons[arg0]->hpAtLastSwitchIn == 0) {
            sBattleActiveMons[arg0]->hpAtLastSwitchIn = sBattleActivePartyMons[arg0]->hp;
        }
        ratio = sBattleActivePartyMons[1 - arg0]->hp * 25 / (sBattleActivePartyMons[1 - arg0]->maxHp >> 2);
        if (ratio >= 70 || sBattleActivePartyMons[1 - arg0]->hp == 0) {
            animation = 4;
            message = 22;
        } else if (ratio >= 40) {
            animation = 5;
            message = 18;
        } else if (ratio >= 10) {
            animation = 6;
            message = 16;
        } else {
            animation = 7;
            message = 39;
        }
        BattleSnapshot_BuildSwitchInHeader(arg0, arg1, arg2);
    }
    BattleSnapshot_AppendCurrentText(message);
    if (BattleDialogue_CanComSpeak(arg0)) {
        BattleSnapshot_SetCurrentDialogue(arg0, -1, 60, animation);
    }
    BattleSnapshot_AdvanceWriteSlot();
}

/* Clears last-move history, trapping turns, and selected move ID when a side is forcibly switched out. */
void Battle_ClearForcedSwitchMoveState(u8 arg0) {
    sBattleActiveMons[arg0]->unk_26[0] = 0;
    sBattleActiveMons[1 - arg0]->unk_26[0] = 0;
    sBattleActiveMons[1 - arg0]->unk_26[1] = 0;
    sBattleActiveMons[arg0]->unk_1B = 0;
    sBattleTeams[arg0]->unk_001 = 0;
}

/* Performs a Whirlwind/Roar forced switch-in: clears move state, initializes the new active Pokemon, and resets volatile flags, stat stages, and Attract. */
void Battle_ApplyForcedSwitchIn(u8 arg0, u8 arg1) {
    Battle_ClearForcedSwitchMoveState(arg0);
    Battle_InitializeActivePokemon(arg0, arg1);
    BattleMon_ClearVolatileState(arg0);
    BattleStats_ResetSideStages(arg0);
    BattleMon_ClearBothInfatuation();
}

/* Completes a normal or post-faint switch-in: switches active Pokemon, resets stat stages and volatiles, queues send-out message, and applies Spikes. */
void Battle_RefreshSideAfterSwitch(u8 side) {
    s32 fainted;
    sBattleActiveMons[side]->subStatus4 &= ~SUBSTATUS4_RAGE;
    fainted = 0;
    if (sBattleActivePartyMons[side]->hp == 0) fainted = 1;
    Battle_SwitchToSelectedPokemon(side);
    BattleStats_ResetSideStages(side);
    Battle_QueueSwitchInHpMessage(side, fainted, 0);
    BattleMon_ClearVolatileState(side);
    BattleMon_ClearBothInfatuation();
    sBattleTeams[side]->unk_001 = 0;
    sBattleActiveMons[side]->unk_26[0] = 0;
    sBattleActiveMons[1 - side]->unk_26[0] = 0;
    sBattleActiveMons[side]->unk_26[1] = 0;
    sBattleTypeModifier = 0;
    Battle_LoadMoveCommandStream(0);
    Battle_ApplySpikesDamage(side);
}

/* Executes a player/COM manual switch by arming the Pursuit switch flag (unk_010 = 1), running recall/Pursuit feedback, and refreshing the side. */
void Battle_ExecuteManualSwitch(u8 arg0) {
    sBattleTeams[arg0]->unk_010 = 1;
    Battle_QueueHpLossFeedback(arg0);
    Battle_RefreshSideAfterSwitch(arg0);
}

/* Requests a replacement selection and switches in the new Pokemon for Baton Pass without resetting passable stat stages or volatile flags, then applies Spikes. */
void Battle_ApplySwitchInState(u8 arg0) {
    s32 fainted;
    fainted = 0;
    BattleSnapshot_FlushAndWait();
    if (arg0) BattleThread_RequestTurnChoices(12, 5, 1);
    else BattleThread_RequestTurnChoices(5, 12, 1);
    if (sBattleActivePartyMons[arg0]->hp == 0) fainted = 1;
    Battle_SwitchToSelectedPokemon(arg0);
    BattleStats_RecalculateSideStats(arg0);
    Battle_QueueSwitchInHpMessage(arg0, fainted, 1);
    sBattleTeams[arg0]->unk_001 = 0;
    sBattleActiveMons[arg0]->unk_26[0] = 0;
    sBattleActiveMons[1 - arg0]->unk_26[0] = 0;
    sBattleActiveMons[arg0]->unk_26[1] = 0;
    sBattleTypeModifier = 0;
    Battle_ApplySpikesDamage(arg0);
}

/* Handles single or double KOs: logs faint order, queues faint visuals/dialogue, signals battle end on wipeout (with boom tie rules), and requests replacement switches. */
void Battle_ResolveOpponentFaint(u8 side) {
    s32 remaining[2];
    u8 peer;
    peer = 1 - side;
    sBattleActiveMons[side]->subStatus3 &= (0xFFFF & ~SUBSTATUS3_IN_LOOP);
    sBattleActiveMons[peer]->effectCounter = 0;
    BattleMon_ClearVolatileState(peer);
    BattleContext_RecordFaintOrder(peer, sBattleTeams[peer]->activePartyIndex);
    BattleText_BindActiveMonNames(side);
    BattleSnapshot_TryQueueCurrentDialogue(side, -1, 60, 2, 0);
    BattleText_BindActiveMonNames(peer);
    BattleSnapshot_SetCurrentTextMeta(peer, -1);
    BattleSnapshot_AppendCurrentText(111);
    BattleSnapshot_BuildCurrentHeader(peer, 28);
    BattleSnapshot_AdvanceWriteSlot();
    Battle_QueueHpLossFeedback(peer);
    remaining[peer] = BattleParty_CountActiveSideAlive(peer) > 0;
    if (sBattleActivePartyMons[side]->hp == 0) {
        sBattleActiveMons[peer]->subStatus3 &= (0xFFFF & ~SUBSTATUS3_IN_LOOP);
        sBattleActiveMons[side]->effectCounter = 0;
        BattleMon_ClearVolatileState(side);
        BattleText_BindActiveMonNames(side);
        BattleContext_RecordFaintOrder(side, sBattleTeams[side]->activePartyIndex);
        BattleSnapshot_TryQueueCurrentDialogue(peer, -1, 60, 2, 0);
        BattleSnapshot_SetCurrentTextMeta(side, -1);
        BattleSnapshot_AppendCurrentText(111);
        BattleSnapshot_BuildCurrentHeader(side, 28);
        BattleSnapshot_AdvanceWriteSlot();
        Battle_QueueHpLossFeedback(side);
        BattleSnapshot_FlushAndWait();
        remaining[side] = BattleParty_CountActiveSideAlive(side) > 0;
        if (remaining[0] == 0 && remaining[1] == 0) {
            if (sBattleCurrentMoveEffect == 7) {
                if ((u32)side != 0) Battle_SignalBattleEnd(0);
                else Battle_SignalBattleEnd(1);
            } else Battle_SignalBattleEnd(2);
        } else if (remaining[0] == 0) {
            Battle_SignalBattleEnd(1);
        } else if (remaining[1] == 0) {
            Battle_SignalBattleEnd(0);
        }
        BattleThread_RequestTurnChoices(5, 5, 0);
        Battle_RefreshSideAfterSwitch(side);
    } else {
        BattleSnapshot_FlushAndWait();
        if (remaining[peer] == 0) Battle_SignalBattleEnd(side);
        if (sBattleActivePartyMons != &sBattleActivePartyMons[side]) BattleThread_RequestTurnChoices(5, 12, 0);
        else BattleThread_RequestTurnChoices(12, 5, 0);
    }
    Battle_RefreshSideAfterSwitch(peer);
    BattleSnapshot_FlushAndWait();
}

/* Runs one side's command sequence, clears opponent Protect/Endure/Destiny Bond flags, checks for faints, and applies post-action residual status damage. */
s32 Battle_ResolveSideAfterCommands(u8 side) {
    u8 peer;
    sBattleActiveMons[side]->subStatus5 &= (0xFFFF & ~SUBSTATUS5_DESTINY_BOND);
    Battle_RunSideCommandSequence(side);
    peer = 1 - side;
    sBattleActiveMons[peer]->subStatus1 &= (0xFFFF & ~(SUBSTATUS1_PROTECT | SUBSTATUS1_ENDURE));
    sBattleActiveMons[peer]->subStatus5 &= (0xFFFF & ~SUBSTATUS5_DESTINY_BOND);
    if (sBattleActivePartyMons[peer]->hp == 0) {
        Battle_ResolveOpponentFaint(side);
        return 1;
    }
    if (sBattleActivePartyMons[side]->hp == 0) {
        Battle_ResolveOpponentFaint(peer);
        return 1;
    }
    if (Battle_ApplyResidualStatusDamage(side) == 0) {
        Battle_ResolveOpponentFaint(peer);
        return 1;
    }
    return 0;
}

/* Clears Flinch and returns 1 if the side can choose a new turn command, or 0 if locked by Recharge, Charge, Rampage, or Rollout. */
s32 Battle_CanSelectTurnAction(u8 arg0) {
    if (sBattleActiveMons[arg0]->subStatus4 & SUBSTATUS4_RECHARGE) return 0;
    sBattleActiveMons[arg0]->subStatus3 &= (0xFFFF & ~SUBSTATUS3_FLINCHED);
    if (sBattleActiveMons[arg0]->subStatus3 & SUBSTATUS3_ACTION_LOCKED) return 0;
    if (sBattleActiveMons[arg0]->subStatus1 & SUBSTATUS1_ROLLOUT) return 0;
    return 1;
}

// The engine asks for a side's action; for side 0 the turn's presentation is over and the command menu comes up.
u8 Battle_GetTurnChoicePromptMode(u8 arg0) {
    u8 result;
    u16 index;
    result = 1;
    index = arg0 * 4;
    sBattleTeams[arg0]->selectedCommand = 0xFF;
    if (Battle_CanSelectTurnAction(arg0)) {
        if (sBattleActiveMons[arg0]->subStatus3 & SUBSTATUS3_BIDE) {
            sBattleActiveMons[arg0]->unk_13[5] = 0;
            sBattleActiveMons[arg0]->unk_13[6] = 0;
            sBattleActiveMons[arg0]->unk_1D = 0;
            sBattleActiveMons[arg0]->subStatus4 &= (0xFFFF & ~SUBSTATUS4_RAGE);
        }
    } else {
        result = 0xC;
        sBattleActiveMons[arg0]->unk_13[5] = 0;
        sBattleActiveMons[arg0]->unk_13[6] = 0;
        sBattleActiveMons[arg0]->unk_1D = 0;
        sBattleActiveMons[arg0]->subStatus4 &= (0xFFFF & ~SUBSTATUS4_RAGE);
    }
    return result;
}

/* Resets a BattleTeam's selectedCommand, selected move, turn count, sideScreens, screen timers, and unk_00F..unk_010 at battle start. */
void Battle_ResetTeamTurnState(u8 arg0) {
    BattleTeam **ptr = &sBattleTeams[arg0];
    (*ptr)->selectedCommand = 0xFF;
    (*ptr)->unk_001 = 0;
    (*ptr)->unk_006 = 0;
    (*ptr)->sideScreens = 0;
    (*ptr)->safeguardTurns = 0;
    (*ptr)->lightScreenTurns = 0;
    (*ptr)->reflectTurns = 0;
    (*ptr)->unk_00F = 0;
    (*ptr)->unk_010 = 0;
}

/* Sets each team's partner-split flag (unk_012) when trainerType == 2 and rules != 5 to control tag-battle alive-count queries. */
void Battle_InitPartnerSplitFlags(void) {
    s32 i; s32 flag;
    for (i = 0; i < 2; i++) {
        flag = sBattleTeams[i]->trainerType == 2;
        if (flag != 0) flag = BattleSetup_GetRules() != 5;
        sBattleTeams[i]->unk_012 = flag;
    }
}

/* Initializes battle simulation state: seeds RNG, sets partner flags, clears weather/faintOrder, resets teams/active state/stat stages, and queues opening send-outs. */
void Battle_InitializeBattleState(void) {
    u8 i;

    Battle_SeedRandomByteBuffer(sBattleContext->replayBuffer->unk_00);
    Battle_InitPartnerSplitFlags();
    sBattleContext->isIntroTurn = 1;
    sBattleContext->weather = 0;
    sBattleContext->weatherTurns = 0;
    sBattleContext->winnerSide = 0;
    // Mark every slot of the 12-byte table filled by BattleContext_RecordFaintOrder as empty (0xFF).
    HAL_Memset(sBattleContext->faintOrder, 0xFF, 12);
    for (i = 0; i < 2; i++) {
        Battle_ResetTeamTurnState(i);
        BattleMon_ClearVolatileState(i);
        sBattleActiveMons[i]->unk_12 = 0;
        sBattleActiveMons[i]->unk_13[0] = 0;
        sBattleActiveMons[i]->unk_13[1] = 0;
        sBattleActiveMons[i]->unk_13[2] = 0;
        sBattleActiveMons[i]->unk_13[3] = 0;
        sBattleActiveMons[i]->unk_13[4] = 0;
        sBattleActiveMons[i]->unk_13[5] = 0;
        sBattleActiveMons[i]->unk_13[6] = 0;
        sBattleActiveMons[i]->unk_13[7] = 0;
        sBattleActiveMons[i]->hpAtLastSwitchIn = sBattleActivePartyMons[i]->hp;
        BattleStats_ResetSideStages(i);
    }
    if (sBattleContext->demoMode == 0) {
        BattleSnapshot_SetCurrentSideChange(0, -1, sBattleTeams[0]->activePartyIndex, 4);
        Battle_QueueSwitchInHpMessage(0, 0, 0);
        BattleSnapshot_SetCurrentSideChange(1, -1, sBattleTeams[1]->activePartyIndex, 4);
        Battle_QueueSwitchInHpMessage(1, 0, 0);
    }
    BattleMon_ClearBothInfatuation();
}

/* Executes both sides' moves and switches for the current turn according to the 5-way order returned by Battle_SelectTurnOrder. */
void Battle_ExecuteTurnActions(void) {
    u8 side;
    s32 result;

    switch (Battle_SelectTurnOrder()) {
    case 1:
        BattleSnapshot_BuildCurrentHeader(0, 91);
        BattleSnapshot_SetCurrentSideChange(0, 5, 0, 6);
        sBattleFirstMoverSide = 0;
        result = Battle_ResolveSideAfterCommands(0);
        BattleSnapshot_FlushAndWait();
        sBattleTeams[0]->unk_006++;
        if (result == 0) {
            BattleSnapshot_BuildTurnStartHeader(1);
            BattleSnapshot_SetCurrentSideChange(1, 5, 0, 6);
            Battle_ResolveSideAfterCommands(1);
            BattleSnapshot_FlushAndWait();
            sBattleTeams[1]->unk_006++;
        }
        break;
    case 2:
        BattleSnapshot_BuildCurrentHeader(1, 91);
        BattleSnapshot_SetCurrentSideChange(1, 5, 0, 6);
        sBattleFirstMoverSide = 1;
        result = Battle_ResolveSideAfterCommands(1);
        BattleSnapshot_FlushAndWait();
        sBattleTeams[0]->unk_006++;
        if (result == 0) {
            BattleSnapshot_BuildTurnStartHeader(0);
            BattleSnapshot_SetCurrentSideChange(0, 5, 0, 6);
            Battle_ResolveSideAfterCommands(0);
            BattleSnapshot_FlushAndWait();
            sBattleTeams[1]->unk_006++;
        }
        break;
    case 3:
        BattleSnapshot_BuildCurrentHeader(0, 91);
        BattleSnapshot_SetCurrentSideChange(0, 5, 0, 6);
        sBattleFirstMoverSide = 0;
        Battle_ExecuteManualSwitch(0);
        result = Battle_ResolveSideAfterCommands(0);
        BattleSnapshot_FlushAndWait();
        sBattleTeams[0]->unk_006++;
        if (result == 0) {
            BattleSnapshot_BuildTurnStartHeader(1);
            BattleSnapshot_SetCurrentSideChange(1, 5, 0, 6);
            Battle_ResolveSideAfterCommands(1);
            BattleSnapshot_FlushAndWait();
            sBattleTeams[1]->unk_006++;
        }
        break;
    case 4:
        BattleSnapshot_BuildCurrentHeader(1, 91);
        BattleSnapshot_SetCurrentSideChange(1, 5, 0, 6);
        sBattleFirstMoverSide = 1;
        Battle_ExecuteManualSwitch(1);
        result = Battle_ResolveSideAfterCommands(1);
        BattleSnapshot_FlushAndWait();
        sBattleTeams[1]->unk_006++;
        if (result == 0) {
            BattleSnapshot_BuildTurnStartHeader(0);
            BattleSnapshot_SetCurrentSideChange(0, 5, 0, 6);
            Battle_ResolveSideAfterCommands(0);
            BattleSnapshot_FlushAndWait();
            sBattleTeams[0]->unk_006++;
        }
        break;
    case 5:
        side = BattleRng_NextByte() & 1;
        BattleSnapshot_BuildCurrentHeader(side, 91);
        BattleSnapshot_SetCurrentSideChange(side, 5, 0, 6);
        Battle_ExecuteManualSwitch(side);
        BattleSnapshot_FlushAndWait();
        sBattleTeams[side]->unk_006++;
        BattleSnapshot_BuildTurnStartHeader(1 - side);
        BattleSnapshot_SetCurrentSideChange(1 - side, 5, 0, 6);
        Battle_ExecuteManualSwitch(1 - side);
        Battle_ResolveSideAfterCommands(1 - side);
        BattleSnapshot_FlushAndWait();
        sBattleTeams[1 - side]->unk_006++;
        Battle_ResolveSideAfterCommands(side);
        BattleSnapshot_FlushAndWait();
        break;
    }
}

/* Battle simulation thread entry point: runs initial send-out, then loops turn selection, execution, and end-of-turn resolution. */
void BattleThread_MainLoop(void *arg0) {
    u8 v;
    Battle_InitializeBattleState();
    BattleSnapshot_FlushAndWait();
    sBattleContext->isIntroTurn = (u8)0;
    do {
        sBattleActiveMons[0]->unk_26[2] = (u8)0;
        sBattleActiveMons[1]->unk_26[2] = (u8)0;
        sBattleTeams[0]->unk_010 = (u8)0;
        sBattleTeams[1]->unk_010 = (u8)0;
        sBattleCurrentDamage = 0;
        BattleDialogue_ClearArmedEvents((u8)0);
        BattleDialogue_ClearArmedEvents((u8)1);
        Battle_ProcessBerserkGene();
        BattleSnapshot_FlushAndWait();
        v = (u8)Battle_GetTurnChoicePromptMode((u8)0);
        BattleThread_RequestTurnChoices((u8)v, (u8)Battle_GetTurnChoicePromptMode((u8)1), (u8)0);
        BattleMove_ResolveSelectedMoves();
        BattleSnapshot_BuildCurrentHeader((u8)0, (u8)0x5A);
        BattleSnapshot_AdvanceWriteSlot();
        Battle_ExecuteTurnActions();
        Battle_ProcessEndOfTurnEffects();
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
