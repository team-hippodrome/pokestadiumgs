#include "global.h"
#include "fragment79.h"
#include "638E0.h"
#include "moves.h"

/* Empty stub at the start of fragment79_3BEAF0.c. */
void func_8414F260(void) {
}

/* Penalizes a move's secondary-effect score in unk_18 when the opponent can KO COM this turn. */
void BattleCom_PenalizeEffectIfOppKos(unk_D_8419D7C0 *arg0) {
    s32 value;
    s32 amount;

    value = arg0->unk_02[(u8)(1 - BattleCom_GetDecidingSide())];
    amount = arg0->unk_14;
    if (value != 0) {
        if (amount < 0) {
            amount = -amount;
        }
        if (value < 0x80) {
        // karodo: empty check on the magnitude; the original keeps its branch.
        if (!amount) {
        }
            arg0->unk_18 = (value + 10) * -amount / 255;
        } else {
            arg0->unk_18 = -amount;
        }
    }
}

/* mkdraft:BattleCom_PenalizeEffectIfComKos begin */

// Stores the magnitude at +0x14 of arg0, negated, at +0x18: scaled by (level + 10) / 255
// when the level is below 0x80, stored unscaled otherwise. The level is the largest of the
// four bytes at +3 of the u16 selected by the side in the sComCandidatePlans record that
// BattleCom_GetCandidatePlan returns; the record is selected by byte 0xA of the side record times 4 plus i.
// BattleCom_PenalizeEffectIfOppKos applies the same scaling to a single level read from a u16 table.

/* Penalizes a move's secondary-effect score in unk_18 when any of COM's active moves can already KO the opponent. */
void BattleCom_PenalizeEffectIfComKos(unk_D_8419D7C0 *arg0) {
    u8 side;
    s32 amount;
    s32 i;
    u8 max;
    s32 side_offset;
    u8 **entry;
    u8 level;

    // FAKE: BattleCom_GetDecidingSide returns u8, so the mask is a no-op; without it IDO drops the
    // andi (diff score 110).
    side = BattleCom_GetDecidingSide() & 0xFF;
    amount = arg0->unk_14;
    entry = &sBattleTeams[side];
    side_offset = side * 2;
    max = 0;
    for (i = 0; i != 4; i++) {
        level = ((u8 *)BattleCom_GetCandidatePlan((((*entry)[0xA] * 4) + i)))[side_offset + 3];
        if (max < level) {
            max = level;
        }
    }
    if (max != 0) {
        if (amount < 0) {
            amount = -amount;
        }
        if (max < 0x80) {
            arg0->unk_18 = -amount * (max + 10) / 255;
            return;
        }
        arg0->unk_18 = -amount;
    }
}
/* mkdraft:BattleCom_PenalizeEffectIfComKos end */

/* Sets deprioritized flag 0x10 on a candidate if COM's KO chance is below 0xB2 (~70%). */
void BattleCom_DeprioritizeNonKoMove(unk_D_8419D7C0 *arg0) {
    u8 value = BattleCom_GetDecidingSide();
    if (arg0->unk_02[value] < 0xB2) {
        arg0->unk_00 |= 0x10;
    }
}

/* Subtracts a candidate's effect bonus unk_14 from unk_18 if the opponent has a move with counter-effect arg1. */
void BattleCom_CancelBonusIfOppHasEffect(unk_D_8419D7C0 *arg0, u8 arg1) {
    u8 value = BattleCom_GetDecidingSide();
    if (BattleCom_SimMonHasMoveEffect(BattleCom_GetSimActiveMon(1 - value), arg1) != 0) {
        arg0->unk_18 = arg0->unk_18 - arg0->unk_14;
    }
}

/* mkdraft:BattleCom_CancelBonusIfCanDealDmg begin */

/* Cancels a move's effect bonus if any active move can deal more than threshold arg1/255 of the opponent's max HP. */
void BattleCom_CancelBonusIfCanDealDmg(unk_D_8419D7C0 *arg0, s32 arg1) {
    s32 scale;
    s32 moves_per_slot;
    s32 sp34;
    s32 temp_s4;
    s32 temp_v1_2;
    s32 var_s0;
    u16 var_s2;
    u16 temp_v1;
    s32 var_v0;
    unk_func_84154C10 *temp_s1;
    u8 temp_a0;
    u8 temp_v0;

    scale = 0xFF;
    moves_per_slot = 4;
    temp_v0 = BattleCom_GetDecidingSide();
    temp_s4 = temp_v0 & 0xFF;
    temp_a0 = (1 - temp_v0) & 0xFF;
    sp34 = arg0->unk_14;
    temp_s1 = BattleCom_GetSimActiveMon(temp_a0);
    var_s2 = 0;
    for (var_s0 = 0; var_s0 != 4;) {
        temp_v1 = BattleCom_GetCandidatePlan(((sBattleTeams[temp_s4]->activePartyIndex * moves_per_slot) + var_s0) & 0xFF)->unk_06;
        var_s0 += 1;
        if ((s32)temp_v1 < (s32)temp_s1->hp) {
            var_v0 = temp_v1;
        } else {
            var_v0 = temp_s1->hp;
        }
        temp_v1_2 = ((s32)(var_v0 * scale) / (s32)temp_s1->maxHp) & 0xFF;
        if (var_s2 < temp_v1_2) {
            var_s2 = temp_v1_2 & 0xFF;
        }
    }
    if ((s32)(u8)arg1 < var_s2) {
        arg0->unk_18 = arg0->unk_18 - sp34;
    }
}
/* mkdraft:BattleCom_CancelBonusIfCanDealDmg end */

/* Penalizes a move's effect score whenever either the opponent or COM threatens a KO this turn. */
void BattleCom_PenalizeEffectOnEitherKo(unk_D_8419D7C0 *arg0) {
    BattleCom_PenalizeEffectIfOppKos(arg0);
    BattleCom_PenalizeEffectIfComKos(arg0);
}

/* Applies KO penalties to Fire burn-chance moves and deprioritizes non-KO hits against a frozen opponent. */
void BattleCom_AdjustBurnMoveVsFrozen(unk_D_8419D7C0 *arg0) {
    u8 value;
    unk_func_84154C10 *ptr;
    BattleCom_PenalizeEffectOnEitherKo(arg0);
    value = BattleCom_GetDecidingSide();
    ptr = BattleCom_GetSimActiveMon(1 - value);
    if (ptr->statusCondition & STATUS_FREEZE) {
        BattleCom_DeprioritizeNonKoMove(arg0);
    }
}

/* Cancels Double Team/Minimize setup bonus if opponent has Swift/Lock-On/Haze/Foresight (unless profile ignores counters). */
void BattleCom_AdjustEvasionBoostPlan(unk_D_8419D7C0 *arg0) {
    u8 value = BattleCom_GetDecidingSide();
    unk_BattleTeam_49C *ptr = BattleCom_GetTrainerProfile(value);
    if ((*(s32 *)ptr << 15) >= 0) {
        BattleCom_CancelBonusIfOppHasEffect(arg0, 0x11);
        BattleCom_CancelBonusIfOppHasEffect(arg0, 0x5E);
        BattleCom_CancelBonusIfOppHasEffect(arg0, 0x19);
        BattleCom_CancelBonusIfOppHasEffect(arg0, 0x71);
    }
}

/* Penalizes accuracy-lowering moves if COM can KO or if opponent has Swift/Lock-On/Haze/Foresight. */
void BattleCom_AdjustAccuracyDropPlan(unk_D_8419D7C0 *arg0) {
    u8 value;
    unk_BattleTeam_49C *ptr;
    BattleCom_PenalizeEffectIfComKos(arg0);
    value = BattleCom_GetDecidingSide();
    ptr = BattleCom_GetTrainerProfile(value);
    if ((*(s32 *)ptr << 15) >= 0) {
        BattleCom_CancelBonusIfOppHasEffect(arg0, 0x11);
        BattleCom_CancelBonusIfOppHasEffect(arg0, 0x5E);
        BattleCom_CancelBonusIfOppHasEffect(arg0, 0x19);
        BattleCom_CancelBonusIfOppHasEffect(arg0, 0x71);
    }
}

/* mkdraft:BattleCom_ScoreSleepTalkAverage begin */

// Averages the s32 fields at +0x1C and +0x20 of each qualifying move's sComCandidatePlans
// record (BattleCom_GetCandidatePlan) over the party record at sBattleActiveMons[side], then adds that
// average to the s32 accumulator at +0x18 of arg0. Move slots run from +5 to +8;
// a zero slot ends the scan, and slot +0x25 holds a move that is skipped.

/* Adds the average unweighted score (unk_1C + unk_20) of all valid Sleep Talk target moves to arg0->unk_18. */
void BattleCom_ScoreSleepTalkAverage(unk_D_8419D7C0 *arg0) {
    u8 move;
    u8 side;
    s32 record_base;
    s32 total;
    s32 i;
    unk_D_8419D7C0 *record;

    side = BattleCom_GetDecidingSide();
    total = 0;
    record_base = sBattleTeams[side]->activePartyIndex * 4;
    for (i = 0; i != 4; i++) {
        move = sBattleActiveMons[side]->moves[i];
        if (move == 0) {
            break;
        }
        if (BattleMove_IsMultiTurnOrBideEffect(move) == 0 && move != SLEEP_TALK && move != sBattleActiveMons[side]->disabledMove) {
            record = BattleCom_GetCandidatePlan(record_base + i);
            total += record->unk_1C;
            total += record->unk_20;
        }
    }
    if (i >= 2) {
        total = total / i;
    }
    if (total < 0) {
        total = 1;
    }
    arg0->unk_18 += total;
}
/* mkdraft:BattleCom_ScoreSleepTalkAverage end */

/* Cancels Perish Song bonus when COM already has a move dealing over 83/255 (~32.5%) of opponent's max HP. */
void BattleCom_AdjustPerishSongPlan(unk_D_8419D7C0 *arg0) {
    BattleCom_CancelBonusIfCanDealDmg(arg0, 83);
}

/* Cancels Endure bonus if opponent cannot KO, or scales it up by opponent's KO probability. */
void BattleCom_AdjustEndurePlan(unk_D_8419D7C0 *arg0) {
    u8 temp_v0;
    u8 temp_t7;

    temp_v0 = BattleCom_GetDecidingSide();
    temp_t7 = 1 - temp_v0;
    BattleCom_PenalizeEffectIfComKos(arg0);
    if (arg0->unk_02[temp_t7] == 0) {
        arg0->unk_18 = -arg0->unk_14;
    } else {
        arg0->unk_18 += arg0->unk_14 * arg0->unk_02[temp_t7] / 128;
    }
}

/* mkdraft:BattleCom_AdjustAttractPlan begin */

/* Applies KO penalties to Attract and cancels its bonus if switching out scores higher than staying in. */
void BattleCom_AdjustAttractPlan(unk_D_8419D7C0 *arg0) {
    u8 temp_s0;
    s32 temp_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    unk_D_8419D7C0 *temp_v0;

    var_s3 = 0x80000000;
    var_s4 = 0x80000000;
    BattleCom_PenalizeEffectIfOppKos(arg0);
    BattleCom_PenalizeEffectIfComKos(arg0);
    var_s2 = 0;
    do {
        temp_s0 = var_s2;
        if (BattleCom_HasCandidateFlag(temp_s0, 1U) != 0) {
            temp_v0 = BattleCom_GetCandidatePlan(temp_s0);
            if (temp_v0 != arg0) {
                temp_s1 = temp_v0->unk_10 + temp_v0->unk_14 + temp_v0->unk_0C;
                if (BattleCom_HasCandidateFlag(temp_s0, 2U) != 0) {
                    if (var_s4 < temp_s1) {
                        var_s4 = temp_s1;
                    }
                } else if (var_s3 < temp_s1) {
                    var_s3 = temp_s1;
                }
            }
        }
        var_s2 += 1;
    } while (var_s2 != 0x18);
    if (var_s3 < var_s4) {
        arg0->unk_18 = arg0->unk_18 - arg0->unk_14;
    }
}
/* mkdraft:BattleCom_AdjustAttractPlan end */

/* Penalizes Haze when opponent threatens a KO unless the opponent has +3 or higher key stat boosts. */
void BattleCom_AdjustHazePlan(unk_D_8419D7C0 *arg0) {
    u8 side = BattleCom_GetDecidingSide();
    u8 other = 1 - side;
    u8 ok = 1;
    unk_func_84154C10 *self;
    unk_func_84154C10 *mon;

    self = BattleCom_GetSimActiveMon(side);
    mon = BattleCom_GetSimActiveMon(other);
    if (mon->statStages[0] >= 10) {
        ok = 0;
    }
    if (mon->statStages[3] >= 10) {
        ok = 0;
    }
    if (BattleCom_GetSimSideState(side)->unk_02 >= 2) {
        if (mon->statStages[6] >= 10) {
            ok = 0;
        }
        if (mon->statStages[1] >= 10) {
            ok = 0;
        }
        if (mon->statStages[4] >= 10) {
            ok = 0;
        }
    }
    if (ok) {
        BattleCom_PenalizeEffectIfOppKos(arg0);
    }
}

/* Dispatches post-simulation bonus/penalty adjustments based on a candidate's move effect ID. */
void BattleCom_AdjustCandidateByEffect(unk_D_8419D7C0 *arg0) {
    switch (Move_GetEffect(arg0->unk_28[0].eval.moves[BattleCom_GetDecidingSide()])) {
        case 5:
        case 6:
        case 31:
        case 49:
        case 67:
        case 76:
        case 111:
        case 113:
            BattleCom_PenalizeEffectIfComKos(arg0);
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 26:
        case 30:
        case 46:
        case 47:
        case 50:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 81:
        case 82:
        case 84:
        case 109:
        case 129:
        case 138:
        case 139:
        case 140:
        case 142:
        case 145:
            BattleCom_PenalizeEffectIfOppKos(arg0);
            break;
        case 2:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 24:
        case 33:
        case 36:
        case 42:
        case 58:
        case 59:
        case 60:
        case 61:
        case 62:
        case 64:
        case 66:
        case 68:
        case 69:
        case 70:
        case 71:
        case 72:
        case 74:
        case 77:
        case 90:
        case 94:
        case 100:
        case 101:
        case 106:
        case 115:
        case 136:
        case 137:
        case 156:
            BattleCom_PenalizeEffectOnEitherKo(arg0);
            break;
        case 4:
            BattleCom_AdjustBurnMoveVsFrozen(arg0);
            break;
        case 16:
        case 56:
            BattleCom_AdjustEvasionBoostPlan(arg0);
            break;
        case 23:
        case 63:
        case 73:
            BattleCom_AdjustAccuracyDropPlan(arg0);
            break;
        case 97:
            BattleCom_ScoreSleepTalkAverage(arg0);
            break;
        case 25:
            BattleCom_AdjustHazePlan(arg0);
            break;
        case 114:
            BattleCom_AdjustPerishSongPlan((s32)arg0);
            break;
        case 116:
            BattleCom_AdjustEndurePlan((s32)arg0);
            break;
        case 120:
            BattleCom_AdjustAttractPlan(arg0);
            break;
    }
}
