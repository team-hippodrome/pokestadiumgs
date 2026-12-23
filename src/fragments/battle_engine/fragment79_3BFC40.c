#include "global.h"
#include "fragment79.h"
#include "638E0.h"
#include "63CF0.h"
#include "641E0.h"
#include "moves.h"

extern s32 BattleCom_HasMonTrackedFlag(u8, u8, s32);
extern void BattleCom_InitAccuracyContext(u8 *, u8, u8);
extern void BattleCom_PlanMoveDamageAndHeal(void *, u8);
/* Scores sleep-inflicting moves (effect 1), respecting Sleep Clause, Mint Berry, Safeguard, and Nightmare/Dream Eater synergy. */
void BattlePlan_ScoreSleep(Frag79Entry *plan, u8 side, u8 chance) {
    unk_D_8419E780 *other;
    unk_func_84154C10 *own;
    Frag79Eval *base;
    s32 amount;
    unk_BattleTeam_49C *table;
    base = &plan->eval;
    other = BattleCom_GetSimSideState(1 - side);
    own = BattleCom_GetSimActiveMon(side);
    if (other->mon.statusCondition != 0) return;
    if ((other->unk_03 & 4) != 0) return;
    if ((other->mon.subStatus4 & SUBSTATUS4_SUBSTITUTE) != 0) return;
    if (Item_GetEffect(other->mon.heldItem) == 23) return;
    if (BattleCom_TeamHasAliveStatusMask(1 - side, 7) != 0) return;
    base->flags |= 2;
    table = BattleCom_GetTrainerProfile(side);
    amount = table->unk_0C * BattleCom_GetMajorStatusWeight() * chance / 255;
    base->unk34[side] += amount;
    if (BattleRecord_HasMove(own, 171) != 0) {
        base->unk34[side] += amount;
    }
    if (BattleRecord_HasMove(own, 138) != 0) {
        base->unk34[side] += amount;
    }
    base->unk08[(u32)side] = chance;
}

extern s32 BattleCom_GetSimTypeEffectiveness(unk_func_84154C10 *, u8);
/* Scores Poison and Toxic moves (effects 2, 33, 66, 77), checking Poison immunity, Safeguard, and Protect synergy. */
void BattlePlan_ScorePoison(Frag79Entry *plan, u8 side, u8 move, u8 chance) {
    unk_func_84154C10 *own;
    unk_D_8419E780 *other;
    Frag79Eval *base;
    u8 move_type;
    s32 amount;
    u8 *cursor;
    base = &plan->eval;
    own = BattleCom_GetSimActiveMon(side);
    other = BattleCom_GetSimSideState((1 - (u32)side) & 0xFF);
    move_type = Move_GetType(move);
    if (other->mon.statusCondition != 0) return;
    if ((other->unk_03 & 4) != 0) return;
    if ((other->mon.subStatus4 & SUBSTATUS4_SUBSTITUTE) != 0) return;
    if (Item_GetEffect(other->mon.heldItem) == 20) return;
    cursor = &other->mon;
    if (BattleCom_SimMonHasType(cursor, 3) != 0) return;
    if (BattleCom_GetSimTypeEffectiveness(cursor, move_type) == 0) return;
    base->unk08[(u32)side] = chance;
    cursor = BattleCom_GetTrainerProfile(side);
    amount = cursor[13] * BattleCom_GetMajorStatusWeight() * chance / 255;
    base->unk34[side] += amount;
    if (move == TOXIC) { base->unk34[side] += amount >> 1; }
    if (BattleCom_SimMonHasMoveEffect(own, 111) != 0) {
        base->unk34[side] += amount;
    }
    base->flags |= 2;
}

/* Scores Burn-chance moves (effects 4, 108, 125), penalizing thawing a frozen foe and rewarding Protect synergy. */
void BattlePlan_ScoreBurn(Frag79Entry *plan, u8 side, u8 move, u8 chance) {
    unk_D_8419E780 *other;
    unk_func_84154C10 *own;
    Frag79Eval *base;
    u8 move_type;
    s32 amount;
    unk_BattleTeam_49C *table;
    base = &plan->eval;
    other = BattleCom_GetSimSideState((1 - (u32)side) & 0xFF);
    own = BattleCom_GetSimActiveMon(side);
    move_type = Move_GetType(move);
    table = BattleCom_GetTrainerProfile(side);
    amount = table->unk_0E * BattleCom_GetMajorStatusWeight() * chance / 255;
    if (other->mon.statusCondition != 0) {
        if ((other->mon.statusCondition & STATUS_FREEZE) != 0) {
            base->unk08[(u32)side] = chance;
            base->unk34[side] -= amount;
        }
        return;
    }
    if ((other->unk_03 & 4) != 0) return;
    if ((other->mon.subStatus4 & SUBSTATUS4_SUBSTITUTE) != 0) return;
    if (Item_GetEffect(other->mon.heldItem) == 21) return;
    if (BattleCom_SimMonHasType(&other->mon, move_type) != 0) return;
    if (BattleCom_GetSimTypeEffectiveness(&other->mon, move_type) == 0) return;
    base->flags |= 2;
    base->unk08[(u32)side] = chance;
    base->unk34[side] += amount;
    if (BattleCom_SimMonHasMoveEffect(own, 111) != 0) {
        base->unk34[side] += amount;
    }
}

/* Scores Freeze-chance moves (effect 5), respecting Freeze Clause, Sun weather, Ice Berry, and Ice immunity. */
void BattlePlan_ScoreFreeze(Frag79Entry *plan, u8 side, u8 move, u8 chance) {
    unk_D_8419E780 *other;
    u8 *cursor;
    u8 move_type;
    Frag79Eval *base;
    u8 amount;
    u8 other_side;
    base = &plan->eval;
    other_side = (1 - (u32)side) & 0xFF;
    other = BattleCom_GetSimSideState(other_side);
    move_type = Move_GetType(move);
    if (other->mon.statusCondition != 0) return;
    if ((other->unk_03 & 4) != 0) return;
    if ((other->mon.subStatus4 & SUBSTATUS4_SUBSTITUTE) != 0) return;
    if (Item_GetEffect(other->mon.heldItem) == 22) return;
    if (BattleCom_GetSimBattleState()->unk_198 == 2) return;
    cursor = &other->mon;
    if (BattleCom_SimMonHasType(cursor, move_type) != 0) return;
    if (BattleCom_GetSimTypeEffectiveness(cursor, move_type) == 0) return;
    if (BattleCom_TeamHasAliveStatusMask(other_side, 0x20) != 0) return;
    base->unk08[(u32)side] = chance;
    amount = BattleCom_GetMajorStatusWeight();
    cursor = BattleCom_GetTrainerProfile(side);
    base->unk34[side] += cursor[15] * amount * chance / 255;
}

/* Scores Paralysis moves (effects 6, 67, 152), checking PRZCureBerry, Safeguard, Substitute, and type immunity. */
void BattlePlan_ScoreParalysis(Frag79Entry *plan, u8 side, u8 move, u8 chance) {
    unk_D_8419E780 *other;
    unk_BattleTeam_49C *table;
    u8 move_type;
    Frag79Eval *base;
    u8 amount;
    base = &plan->eval;
    other = BattleCom_GetSimSideState((1 - (u32)side) & 0xFF);
    move_type = Move_GetType(move);
    if (other->mon.statusCondition != 0) return;
    if ((other->unk_03 & 4) != 0) return;
    if ((other->mon.subStatus4 & SUBSTATUS4_SUBSTITUTE) != 0) return;
    if (Item_GetEffect(other->mon.heldItem) == 24) return;
    if (BattleCom_GetSimTypeEffectiveness(&other->mon, move_type) == 0) return;
    base->flags |= 2;
    base->unk08[(u32)side] = chance;
    amount = BattleCom_GetMajorStatusWeight();
    table = BattleCom_GetTrainerProfile(side);
    base->unk34[side] += table->unk_10 * amount * chance / 255;
}

/* Scores self stat-boosting moves, including Defense Curl+Rollout combo, physical/special move synergy, and Baton Pass. */
void BattlePlan_ScoreStatIncrease(Frag79Entry *plan, u8 side, u8 move, u8 chance, u8 stage, u8 gain) {
    u8 factor;
    unk_func_84154C10 *own;
    unk_func_84154C10 *other;
    Frag79Eval *base;
    unk_BattleTeam_49C *table;
    s32 amount;
    own = BattleCom_GetSimActiveMon(side);
    other = BattleCom_GetSimActiveMon(1 - side);
    base = &plan->eval;
    table = BattleCom_GetTrainerProfile(side);
    if (move == DEFENSE_CURL && (own->subStatus2 & SUBSTATUS2_CURLED) == 0 && BattleRecord_HasMove(own, ROLLOUT) != 0) {
        base->unk08[(u32)side] = chance;
        base->unk34[side] += table->unk_0B * BattleCom_GetMoveComboWeight() * chance / 255;
    }
    if (own->statStages[stage] >= 13) return;
    if (stage < 5 && (&own->modifiedAttack)[stage] >= 999) return;
    base->unk08[(u32)side] = chance;
    if (own->statStages[stage] + gain >= 14) {
        gain = 13 - own->statStages[stage];
    }
    factor = (13 - own->statStages[stage]) * gain;
    amount = (&table->unk_17)[stage] * BattleCom_GetStatStageWeight(stage) * factor * chance / 255;
    base->unk34[side] += amount;
    switch (stage) {
    case 0:
        if (BattleMoveState_FindStrongestMove(side, 0) != 0) base->unk34[side] += amount >> 1;
        break;
    case 1:
        if (BattleMoveState_FindStrongestMove(1 - side, 0) != 0) base->unk34[side] += amount >> 1;
        break;
    case 2:
        if (other->modifiedSpeed < own->modifiedSpeed) base->unk34[side] = 0;
        break;
    case 3:
        if (BattleMoveState_FindStrongestMove(side, 1) != 0) base->unk34[side] += amount >> 1;
        break;
    case 4:
        if (BattleMoveState_FindStrongestMove(1 - side, 1) != 0) base->unk34[side] += amount >> 1;
        break;
    }
    if (BattleRecord_HasMove(own, 226) != 0 && sBattleTeams[side]->unk_009 >= 2) {
        base->unk34[side] += amount;
    }
    base->flags |= 2;
}

/* Scores opponent stat-lowering moves, checking Substitute, Mist, stage floor, and relevant attack/defense synergy. */
void BattlePlan_ScoreStatReduction(u8 *plan, u8 side, u8 move, u8 chance, u8 stage, u8 drop) {
    u8 factor;
    unk_func_84154C10 *own;
    unk_func_84154C10 *other;
    u8 move_type;
    s32 amount;
    Frag79Eval *header;
    unk_BattleTeam_49C *table;
    own = BattleCom_GetSimActiveMon(side);
    other = BattleCom_GetSimActiveMon(1 - side);
    header = (Frag79Eval *)(plan + 4);
    if ((other->subStatus4 & SUBSTATUS4_SUBSTITUTE) != 0) return;
    if ((other->subStatus4 & SUBSTATUS4_MIST) != 0) return;
    if (other->statStages[stage] < 2) return;
    if (stage < 5 && (&other->modifiedAttack)[stage] < 2) return;
    if (Move_GetPower(move) > 0) {
        move_type = Move_GetType(move);
        if (BattleCom_GetSimTypeEffectiveness(other, move_type) == 0) return;
    }
    header->unk08[side] = chance;
    if (other->statStages[stage] - drop <= 0) {
        drop = other->statStages[stage] - 1;
    }
    factor = (other->statStages[stage] - 1) * drop;
    table = BattleCom_GetTrainerProfile(side);
    amount = (&table->unk_1E)[stage] * BattleCom_GetStatStageWeight(stage) * factor * chance / 255;
    switch (stage) {
    case 0:
        if (BattleMoveState_FindStrongestMove(1 - side, 0) != 0) amount += amount >> 1;
        break;
    case 1:
        if (BattleMoveState_FindStrongestMove(side, 0) != 0) amount += amount >> 1;
        break;
    case 2:
        if (other->modifiedSpeed < own->modifiedSpeed) amount = 0;
        break;
    case 3:
        if (BattleMoveState_FindStrongestMove(1 - side, 1) != 0) amount += amount >> 1;
        break;
    case 4:
        if (BattleMoveState_FindStrongestMove(side, 1) != 0) amount += amount >> 1;
        break;
    }
    header->unk34[side] += amount;
    header->flags |= 2;
}

/* Scores Haze (effect 25) by evaluating every non-neutral stat stage change on both Pokemon. */
void BattlePlan_ScoreHaze(Frag79Entry *plan, u8 side) {
    s32 first_stage;
    s32 second_stage;
    BattlePlanStageRecord *records[2];
    s32 i;
    Frag79Eval *base;
    base = &plan->eval;
    records[0] = (void *)BattleCom_GetSimActiveMon(0);
    records[1] = (void *)BattleCom_GetSimActiveMon(1);
    for (i = 0; i < 7; i++) {
        first_stage = records[0]->stages[i];
        if (first_stage >= 8) {
            BattlePlan_ScoreStatReduction(plan, 1, 114, 0xFF, i, first_stage - 7);
        } else if (first_stage < 7) {
            BattlePlan_ScoreStatIncrease(plan, 0, 114, 0xFF, i, 7 - first_stage);
        }
        second_stage = records[1]->stages[i];
        if (second_stage >= 8) {
            BattlePlan_ScoreStatReduction(plan, 0, 114, 0xFF, i, second_stage - 7);
        } else if (second_stage < 7) {
            BattlePlan_ScoreStatIncrease(plan, 1, 114, 0xFF, i, 7 - second_stage);
        }
    }
    base->unk08[(u32)side] = 0xFF;
    base->flags |= 2;
}

/* Scores rampage moves' self-confusion effect (effect 27: Thrash, Petal Dance, Outrage). */
void BattlePlan_AddRampageBonus(Frag79Entry *plan, u8 side) {
    unk_D_8419E780 *state;
    u8 *sub;
    u8 value;
    Frag79Eval *base;
    unk_BattleTeam_49C *table;
    u8 amount;
    base = &plan->eval;
    state = BattleCom_GetSimSideState(side);
    sub = (u8 *) state + 8;
    if ((state->unk_03 & 4) == 0) {
        //!bug: Later comparisons test the stored Boolean, not the getter result.
        value = Item_GetEffect(sub[1]) != 25;
        if (value != 0 && value != 16 && value != 15) {
            base->unk08[(u32)side] = 0xFF;
            amount = BattleCom_GetVolatileStatusWeight();
            table = BattleCom_GetTrainerProfile(side);
            base->unk34[side] += table->unk_12 * amount;
        }
    }
}

/* Scores Roar and Whirlwind (effect 28) based on opponent's Attack and Special Attack stat boosts. */
void BattleCom_ScorePhazeMove(Frag79Entry *arg0, u8 arg1) {
    Frag79Eval *base;
    u8 *sub;
    unk_D_8419E780 *state;
    s32 mult;
    u8 var;
    unk_BattleTeam_49C *table;

    base = &arg0->eval;
    state = BattleCom_GetSimSideState((1 - (u32)arg1) & 0xFF);
    sub = (u8 *) state + 8;
    if (state->unk_02 >= 2) {
        var = 0;
        table = BattleCom_GetTrainerProfile(arg1);
        mult = table->unk_3F * BattleCom_GetUtilityEffectWeight();
        if (sub[0xD] >= 9) {
            var = (sub[0xD] - 7) >> 1;
        }
        if (sub[0x10] >= 9) {
            var += (sub[0x10] - 7) >> 1;
        }
        base->unk08[(u32)arg1] = 0xFF;
        base->unk34[arg1] += var * mult;
        base->flags |= 2;
    }
}

/* Checks whether move slot arg1 is a valid Conversion target type (non-empty, non-Curse ???, not already user's type). */
s32 BattleCom_IsValidConversionSlot(unk_func_84154C10 *arg0, u8 arg1) {
    u8 value;
    u8 result;
    value = arg0->moves[arg1];
    if (value == 0) return 0;
    result = Move_GetType(value);
    if (result == 0x13) return 0;
    if (BattleCom_SimMonHasType(arg0, result) != 0) return 0;
    return 1;
}

/* Returns 1 if the Pokemon has at least one valid move slot for Conversion. */
s32 BattleCom_HasValidConversionMove(unk_func_84154C10 *arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (BattleCom_IsValidConversionSlot(arg0, i) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Counts valid Conversion move slots whose type resists or is immune to the incoming attack type. */
u8 BattlePlan_CountResistingMoveSlots(u8 side, u8 target_type) {
    u8 count;
    unk_func_84154C10 *record;
    s32 i;
    u8 move_type;
    count = 0;
    record = BattleCom_GetSimActiveMon(side);
    for (i = 0; i < 4; i++) {
        if (BattleCom_IsValidConversionSlot(record, i) != 0) {
            move_type = Move_GetType(record->moves[(u32)i]);
            if (Type_GetEffectiveness(target_type, move_type, move_type, 0) < 10) {
                count++;
            }
        }
    }
    return count;
}

extern u8 BattleCom_PredictBestAttackMove(u8);
/* Scores Conversion (effect 30) proportional to how many move slots resist the opponent's expected attack type. */
void BattlePlan_AddConversionBonus(Frag79Entry *plan, u8 side) {
    u8 other_side;
    u8 move;
    Frag79Eval *base;
    unk_BattleTeam_49C *table;
    u8 incoming_type;
    u8 count;
    u8 amount;
    base = &plan->eval;
    other_side = 1 - side;
    move = *(u8 *)((u32)plan + (u32)other_side + 6);
    if (move == 0) {
        move = BattleCom_PredictBestAttackMove(other_side);
    }
    if (BattleCom_HasValidConversionMove(BattleCom_GetSimActiveMon(side)) != 0) {
        base->unk08[(u32)side] = 0xFF;
        amount = BattleCom_GetUtilityEffectWeight();
        table = BattleCom_GetTrainerProfile(side);
        incoming_type = Move_GetType(move);
        count = BattlePlan_CountResistingMoveSlots(side, incoming_type);
        base->unk34[side] += count * table->unk_30 * amount;
        base->flags |= 2;
    }
}

/* Scores flinch-chance moves (effects 31, 141, 146) when COM moves first against an active non-Substitute foe. */
void BattlePlan_AddFlinchBonus(u8 *plan, u8 side, u8 chance) {
    unk_func_84154C10 *other;
    Frag79Eval *base;
    unk_BattleTeam_49C *table;
    u8 amount;
    base = (void *)(plan + 4);
    other = BattleCom_GetSimActiveMon((1 - (u32)side) & 0xFF);
    if (((other->subStatus4 & SUBSTATUS4_SUBSTITUTE) == 0) && ((other->statusCondition & (STATUS_SLEEP_MASK | STATUS_FREEZE)) == 0)) {
        if (BattleCom_DoesComActFirst(plan) != 0) {
            base->unk08[side] = chance;
            amount = BattleCom_GetFlinchScoreWeight();
            table = BattleCom_GetTrainerProfile(side);
            base->unk34[side] += table->unk_11 * amount * chance / 255;
            base->flags |= 2;
        }
    }
}

extern s32 BattleCom_GetRecoveryBonusWeight(void);
/* Adds base utility bonus for HP-recovery moves (Recover, Softboiled, Rest, Milk Drink, Morning Sun, Synthesis, Moonlight). */
void BattleCom_ScoreRecoveryBonus(void *arg0, u8 arg1, u8 arg2) {
    unk_func_84154C10 *state;
    Frag79Eval *base;
    u8 pad;
    void *table;
    s32 amount;
    state=BattleCom_GetSimActiveMon((s32)arg1);
    if (state->hp!=state->maxHp) {
        base=(s32)(u32)arg0+4;
        table=BattleCom_GetTrainerProfile(arg1);
        amount=*(u8 *)((u8 *)table+0x3D) * BattleCom_GetRecoveryBonusWeight();
        base->unk08[(u32)arg1]=0xFF;
        if (*(u8 *)((u8 *)arg0+1)&2) amount>>=2;
        base->unk34[(u32)arg1]+=amount;
        base->flags|=2;
    }
}

/* Scores Light Screen (effect 35) when not already active on the user's side. */
void BattleCom_ScoreLightScreen(Frag79Entry *arg0, u8 arg1) {
    Frag79Eval *base;
    unk_BattleTeam_49C *table;
    u32 *entry;
    u8 amount;
    base = &arg0->eval;
    if ((BattleCom_GetSimSideState(arg1)->unk_03 & 8) == 0) {
        base->unk08[arg1] = 0xFF;
        amount = BattleCom_GetUtilityEffectWeight();
        table = BattleCom_GetTrainerProfile(arg1);
        entry = (u32 *)((u8 *)(u32)base + (arg1 << 2) + 0x34);
        *entry += table->unk_25 * amount;
        base->flags |= 2;
    }
}

/* Scores Tri Attack (effect 36) by dividing its effect chance equally across Burn, Freeze, and Paralysis. */
void BattleCom_ScoreTriAttack(void *arg0, u8 arg1, u8 arg2) {
    u8 local = arg2 / 3;

    BattlePlan_ScoreBurn(arg0, arg1, 0xA1, local);
    BattlePlan_ScoreFreeze(arg0, arg1, 0xA1, local);
    BattlePlan_ScoreParalysis(arg0, arg1, 0xA1, local);
}

extern s32 BattleCom_GetPredictedSwitchScore(void);
/* Scores partial-trapping moves (Bind, Wrap, Fire Spin, Clamp, Whirlpool; effect 42) scaled by switch prediction and Perish Song. */
void BattleCom_ScorePartialTrap(Frag79Entry *arg0, u8 arg1) {
    unk_func_84154C10 *state;
    Frag79Eval *base;
    s32 amount;
    unk_BattleTeam_49C *table;
    state = BattleCom_GetSimActiveMon((1 - (u32)arg1) & 0xFF);
    if (state->unk_23 > 0) return;
    if (state->subStatus4 & SUBSTATUS4_SUBSTITUTE) return;
    table = BattleCom_GetTrainerProfile(arg1);
    base = &arg0->eval;
    amount = table->unk_2D * BattleCom_GetUtilityEffectWeight();
    base->unk34[arg1] += amount;
    base->unk34[arg1] += (amount * BattleCom_GetPredictedSwitchScore()) / 128;
    if ((state->subStatus1 & SUBSTATUS1_PERISH_SONG) && state->unk_1F >= 2) base->unk34[arg1] += amount;
    base->unk08[arg1] = 0xFF;
    base->flags |= 2;
}

/* Scores Mist (effect 46) when Mist is not already active on the user. */
void BattleCom_ScoreMist(Frag79Entry *arg0, u8 arg1) {
    Frag79Eval *base;
    unk_func_84154C10 *state;
    unk_BattleTeam_49C *table;
    u8 amount;
    base = &arg0->eval;
    state = BattleCom_GetSimActiveMon(arg1);
    if (0 == (state->subStatus4 & SUBSTATUS4_MIST)) {
        base->unk08[(u32)arg1] = 0xFF;
        amount = BattleCom_GetUtilityEffectWeight();
        table = BattleCom_GetTrainerProfile(arg1);
        base->unk34[arg1] += table->unk_26 * amount;
        base->flags |= 2;
    }
}

/* Scores Focus Energy (effect 47) when Focus Energy is not already active on the user. */
void BattleCom_ScoreFocusEnergy(Frag79Entry *arg0, u8 arg1) {
    Frag79Eval *base;
    unk_func_84154C10 *state;
    unk_BattleTeam_49C *table;
    u8 amount;
    base = &arg0->eval;
    state = BattleCom_GetSimActiveMon(arg1);
    if (0 == (state->subStatus4 & SUBSTATUS4_FOCUS_ENERGY)) {
        base->unk08[(u32)arg1] = 0xFF;
        amount = BattleCom_GetUtilityEffectWeight();
        table = BattleCom_GetTrainerProfile(arg1);
        base->unk34[arg1] += table->unk_27 * amount;
        base->flags |= 2;
    }
}

/* Scores confusion moves (effects 49, 76, and Swagger helper), checking Bitter Berry, Safeguard, Substitute, and Protect synergy. */
void BattleCom_ScoreConfusion(s32 arg0, u8 arg1, u8 arg2) {
    unk_D_8419E780 *state;
    u8 *sub;
    unk_func_84154C10 *other;
    Frag79Eval *base;
    s32 amount;
    unk_BattleTeam_49C *table;
    s32 unused;

    state = BattleCom_GetSimSideState((1 - (u32)arg1) & 0xFF);
    sub = (u8 *) state + 8;
    other = BattleCom_GetSimActiveMon(arg1);
    if (Item_GetEffect(sub[1]) == 0x19) return;
    if (sub[0x17] & 0x80) return;
    if (sub[0x18] & 0x10) return;
    base = arg0 + 4;
    if (state->unk_03 & 4) return;
    base->unk08[(u32)arg1] = arg2;
    table = BattleCom_GetTrainerProfile(arg1);
    amount = (table->unk_12 * BattleCom_GetVolatileStatusWeight() * arg2) / 255;
    base->unk34[arg1] += amount;
    if (BattleCom_SimMonHasMoveEffect(other, 0x6F)) {
        base->unk34[arg1] += amount;
    }
    base->flags |= 2;
}

/* Marks Transform (effect 57) as an effective plan when the opponent is not already Transformed. */
void BattleCom_ScoreTransform(Frag79Entry *arg0, u8 arg1) {
    Frag79Eval *base;
    base = &arg0->eval;
    if ((BattleCom_GetSimActiveMon((1 - arg1) & 0xFF)->subStatus5 & SUBSTATUS5_TRANSFORMED) == 0) {
        base->unk08[arg1] = 0xFF;
        base->flags |= 2;
    }
}

/* Scores Reflect (effect 65) when Reflect is not already active on the user's side. */
void BattleCom_ScoreReflect(Frag79Entry *arg0, u8 arg1) {
    unk_D_8419E780 *state;
    unk_BattleTeam_49C *table;
    Frag79Eval *base;
    u8 value;
    state = BattleCom_GetSimSideState(arg1);
    base = &arg0->eval;
    if ((state->unk_03 & 0x10) == 0) {
        base->unk08[arg1] = 0xFF;
        value = BattleCom_GetUtilityEffectWeight();
        table = BattleCom_GetTrainerProfile(arg1);
        base->unk34[arg1] += (table->unk_28) * value;
        base->flags |= 2;
    }
}

/* Marks Substitute (effect 79) as an effective plan when user has no Substitute and HP exceeds 1/4 max HP. */
void BattleCom_ScoreSubstitute(Frag79Entry *arg0, u8 arg1) {
    unk_func_84154C10 *state;
    Frag79Eval *base;
    state = BattleCom_GetSimActiveMon(arg1);
    base = &arg0->eval;
    if (((state->subStatus4 & SUBSTATUS4_SUBSTITUTE) == 0) &&
        (((s32) state->maxHp >> 2) < (s32) state->hp)) {
        base->unk08[arg1] = 0xFF;
        base->flags |= 2;
    }
}

/* Scores Mimic (effect 82) when the opponent's last move is non-empty, not Struggle, and not already known. */
void BattlePlan_AddMimicBonus(Frag79Entry *plan, u8 side) {
    unk_func_84154C10 *own;
    unk_func_84154C10 *other;
    u8 move;
    s32 i;
    unk_BattleTeam_49C *table;
    Frag79Eval *base;
    u8 amount;
    base = &plan->eval;
    own = BattleCom_GetSimActiveMon(side);
    other = BattleCom_GetSimActiveMon((1 - (u32)side) & 0xFF);
    move = other->unk_24;
    if ((move != 0) && (move != STRUGGLE)) {
        for (i = 0; i < 4; i++) {
            if (own->moves[i] == move) {
                return;
            }
        }
        base->unk08[(u32)side] = 0xFF;
        amount = BattleCom_GetUtilityEffectWeight();
        table = BattleCom_GetTrainerProfile(side);
        base->unk34[side] += table->unk_3E * amount;
        base->flags |= 2;
    }
}

/* Adds base utility bonus for Metronome (effect 83). */
void BattleCom_ScoreMetronome(Frag79Entry *arg0, u8 arg1) {
    unk_BattleTeam_49C *table;
    u32 *entry;
    u8 amount;
    Frag79Eval *base;
    base = &arg0->eval;
    base->unk08[arg1] = 0xFF;
    amount = BattleCom_GetUtilityEffectWeight();
    table = BattleCom_GetTrainerProfile(arg1);
    entry = (u32 *)((u8 *)(u32)base + (arg1 << 2) + 0x34);
    *entry += table->unk_2F * amount;
    base->flags |= 2;
}

/* Scores Leech Seed (effect 84) against non-Grass, unseeded, non-Substitute targets with Protect synergy. */
void BattlePlan_AddLeechSeedBonus(Frag79Entry *plan, u8 side) {
    unk_func_84154C10 *own;
    unk_func_84154C10 *other;
    Frag79Eval *base;
    u32 amount;
    unk_BattleTeam_49C *table;
    own = BattleCom_GetSimActiveMon(side);
    other = BattleCom_GetSimActiveMon((1 - (u32)side) & 0xFF);
    base = &plan->eval;
    if ((other->subStatus4 & (SUBSTATUS4_SUBSTITUTE | SUBSTATUS4_LEECH_SEED)) == 0 && BattleCom_SimMonHasType(other, 22) == 0) {
        base->unk08[(u32)side] = 0xFF;
        table = BattleCom_GetTrainerProfile(side);
        amount = table->unk_13 * BattleCom_GetVolatileStatusWeight();
        base->unk34[side] += amount;
        if (BattleCom_SimMonHasMoveEffect(own, 111) != 0) {
            base->unk34[side] += amount;
        }
        base->flags |= 2;
    }
}

/* Scores Disable (effect 86) when opponent has a valid last move and no move is currently disabled. */
void BattleCom_ScoreDisable(Frag79Entry *arg0, u8 arg1) {
    Frag79Eval *base;
    unk_func_84154C10 *state;
    u8 flag;

    base = &arg0->eval;
    state = BattleCom_GetSimActiveMon((1 - (u32)arg1) & 0xFF);
    flag = state->unk_24;
    if (flag == 0) {
        return;
    }
    if (flag == 0xA5) {
        return;
    }
    if (state->unk_1D > 0) {
        return;
    }
    base->unk08[(u32)arg1] = 0xFF;
    base->unk34[arg1] += BattleCom_GetTrainerProfile(arg1)->unk_29 * BattleCom_GetUtilityEffectWeight();
    base->flags |= 2;
}

/* Scores Encore (effect 90) when opponent has an encorable last move and is not already Encored. */
void BattleCom_ScoreEncore(Frag79Entry *arg0, u8 arg1) {
    s32 sp18;
    Frag79Eval *base;
    u8 value;
    unk_func_84154C10 *table;
    u8 sp1F;

    table = BattleCom_GetSimActiveMon((1 - (u32)arg1) & 0xFF);
    value = table->unk_25;
    if ((value != 0) && (value != 0xA5) && (value != 0xE3) && (value != 0x77)) {
        base = &arg0->eval;
        if (!(table->subStatus5 & SUBSTATUS5_ENCORED)) {
            base->unk08[(u32)arg1] = 0xFF;
            sp18 = base;
            sp1F = BattleCom_GetVolatileStatusWeight();
            table = BattleCom_GetTrainerProfile(arg1);
            *(u32 *)((u8 *)(u32)sp18 + ((u32)arg1 << 2) + 0x34) += table->friendship * sp1F;
            *(u8 *)(u32)sp18 |= 2;
        }
    }
}

/* Scores Conversion2 (effect 93) when opponent's last move type is super-effective and differs from user's types. */
void BattleCom_ScoreConversion2(Frag79Entry *arg0, u8 arg1) {
    unk_func_84154C10 *ptr1;
    s32 index;
    Frag79Eval *base;
    u8 val1;
    u8 val2;
    s32 mult;
    unk_func_84154C10 *ptr2;

    base = &arg0->eval;
    index = arg1;
    ptr1 = BattleCom_GetSimActiveMon(index);
    ptr2 = BattleCom_GetSimActiveMon((1 - index) & 0xFF);
    val1 = ptr2->unk_24;
    if (val1 != 0) {
        val2 = Move_GetType(val1);
        if ((val2 != 0x13) && (BattleCom_SimMonHasType(ptr1, val2) == 0)) {
            base->unk08[index] = 0xFF;
            ptr2 = BattleCom_GetTrainerProfile(index);
            mult = *(u8 *)((u8 *)ptr2 + 0x31) * BattleCom_GetUtilityEffectWeight();
            if (Type_GetEffectiveness(val2, ptr1->type1, ptr1->type2, 0) >= 0xB) {
                base->unk34[index] += mult;
            }
            base->flags |= 2;
        }
    }
}

/* Scores Lock-On and Mind Reader (effect 94) when opponent has no Substitute and is not already locked on. */
void BattleCom_ScoreLockOn(Frag79Entry *arg0, u8 arg1) {
    unk_func_84154C10 *state;
    Frag79Eval *base;
    s32 amount;
    unk_BattleTeam_49C *table;
    
    state = BattleCom_GetSimActiveMon((1 - (u32)arg1) & 0xFF);
    if (state->subStatus4 & SUBSTATUS4_SUBSTITUTE) return;
    base = &arg0->eval;
    if (state->subStatus5 & SUBSTATUS5_LOCK_ON) return;
    
    base->unk08[(u32)arg1] = 0xFF;
    table = BattleCom_GetTrainerProfile(arg1);
    amount = BattleCom_GetUtilityEffectWeight();
    amount *= table->unk_32;
    base->unk34[arg1] += amount;
    base->flags |= 2;
    
}

/* Marks Destiny Bond (effect 98) as an effective plan when user's team has at least two remaining Pokemon. */
void BattleCom_ScoreDestinyBond(Frag79Entry *arg0, u8 arg1) {
    Frag79Eval *base;
    base = &arg0->eval;
    if (sBattleTeams[arg1]->unk_009 >= 2) {
        base->unk08[arg1] = 0xFF;
        base->flags |= 2;
    }
}

/* Scores Spite (effect 100) when the opponent has a valid non-Struggle last move. */
void BattleCom_ScoreSpite(void *arg0, u8 arg1) {
    u8 scratch[8];
    unk_BattleTeam_49C *table;
    Frag79Eval *base;
    u8 mult;
    u8 value;

    value = BattleCom_GetSimActiveMon((1 - (u32)arg1) & 0xFF)->unk_24;
    if ((value != 0) && (value != 0xA5)) {
        base = ((s32)(u32)arg0 + 4) ^ 0;
        base->unk08[(u32)arg1] = 0xFF;
        mult = BattleCom_GetDelayedMoveWeight();
        table = BattleCom_GetTrainerProfile(arg1);
        base->unk34[arg1] += table->unk_33 * mult;
        base->flags |= 2;
    }
}

// Counts the side's entries that are active and have hp left.
u8 BattleCom_CountStatusedAliveMons(u8 arg0) {
    u8 count = 0;
    s32 i;
    BattleMon *e;

    for (i = 0; i < ((BattleTeam **)sBattleTeams)[arg0]->pickedCount; i++) {
        e = &((BattleTeam **)sBattleTeams)[arg0]->party[i];
        if (e->hp > 0 && e->statusCondition) {
            count++;
        }
    }
    return count;
}

/* Scores Heal Bell (effect 102) proportional to the number of alive statused teammates. */
void BattlePlan_AddHealBellBonus(Frag79Entry *plan, u8 side) {
    unk_func_84154C10 *own;
    Frag79Eval *base;
    u32 amount;
    unk_BattleTeam_49C *table;
    own = BattleCom_GetSimActiveMon(side);
    base = &plan->eval;
    if (BattleCom_TeamHasAliveStatusMask(side, 0xFF) != 0 || (own->subStatus3 & SUBSTATUS3_CONFUSED) != 0) {
        base->flags |= 2;
        base->unk08[(u32)side] = 0xFF;
        table = BattleCom_GetTrainerProfile(side);
        amount = table->unk_34 * BattleCom_GetUtilityEffectWeight();
        base->unk34[side] += amount * BattleCom_CountStatusedAliveMons(side);
    }
}

/* Scores Thief (effect 105) when user holds no item and opponent holds a non-Mail item. */
void BattlePlan_AddStealableItemBonus(Frag79Entry *plan, u8 side) {
    unk_func_84154C10 *own;
    unk_func_84154C10 *other;
    Frag79Eval *base;
    unk_BattleTeam_49C *table;
    u8 amount;
    own = BattleCom_GetSimActiveMon(side);
    other = BattleCom_GetSimActiveMon((1 - (u32)side) & 0xFF);
    base = &plan->eval;
    if (own->heldItem == 0 && other->heldItem != 0 && Item_IsMail(other->heldItem) == 0) {
        base->unk08[(u32)side] = 0xFF;
        amount = BattleCom_GetUtilityEffectWeight();
        table = BattleCom_GetTrainerProfile(side);
        base->unk34[side] += table->unk_35 * amount;
        base->flags |= 2;
    }
}

/* Scores Sleep Talk (effect 97) when the user is currently asleep. */
void BattleCom_ScoreSleepTalk(Frag79Entry *arg0, u8 arg1) {
    Frag79Eval *base;
    unk_func_84154C10 *state;
    unk_BattleTeam_49C *table;
    u8 amount;
    base = &arg0->eval;
    state = BattleCom_GetSimActiveMon(arg1);
    if (((state->statusCondition & STATUS_SLEEP_MASK) != 0)) {
        base->unk08[(u32)arg1] = 0xFF;
        amount = BattleCom_GetUtilityEffectWeight();
        table = BattleCom_GetTrainerProfile(arg1);
        base->unk34[arg1] += table->unk_36 * amount;
        base->flags |= 2;
    }
}

extern s32 BattleCom_GetPredictedSwitchScore(void);
/* Scores Mean Look and Spider Web (effect 106) when opponent can switch, lacks Baton Pass, and is not already trapped. */
void BattleCom_ScoreMeanLook(Frag79Entry *arg0, u8 arg1)
{
    unk_func_84154C10 *state;
    unk_func_84154C10 *other;
    Frag79Eval *base;
    s32 amount;
    u8 *table;

    base = &arg0->eval;
    state = BattleCom_GetSimActiveMon(arg1);
    table = (void *)(u32)arg1;
    other = BattleCom_GetSimActiveMon((u8)(1 - (u32)table));
    if (!(state->subStatus5 & SUBSTATUS5_CANT_ESCAPE) && (sBattleTeams[1 - (u32)table]->unk_009 >= 2) && (BattleCom_SimMonHasMoveEffect(other, 0x7F) == 0)) {
        table = BattleCom_GetTrainerProfile(arg1);
        amount = BattleCom_GetUtilityEffectWeight();
        amount *= table[0x2D];
        base->unk34[arg1] += amount;
        base->unk34[arg1] += (amount * BattleCom_GetPredictedSwitchScore()) / 128;
        if ((other->subStatus1 & SUBSTATUS1_PERISH_SONG) && (other->unk_1F >= 2)) {
            base->unk34[arg1] += amount;
        }
        base->unk08[(u32)arg1] = 0xFF;
        base->flags |= 2;
    }
}

/* Scores Nightmare (effect 107) against a sleeping, non-Substitute opponent not already afflicted by Nightmare. */
void BattleCom_ScoreNightmare(Frag79Entry *arg0, u8 arg1) {
    Frag79Eval *base;
    unk_func_84154C10 *state;
    unk_BattleTeam_49C *table;

    state = BattleCom_GetSimActiveMon((1 - (u32)arg1) & 0xFF);
    if (!(state->subStatus4 & SUBSTATUS4_SUBSTITUTE)) {
        if (state->statusCondition & STATUS_SLEEP_MASK) {
            base = &arg0->eval;
            if (!(state->subStatus1 & SUBSTATUS1_NIGHTMARE)) {
                base->unk08[(u32)arg1] = 0xFF;
                table = BattleCom_GetTrainerProfile(arg1);
                base->unk34[arg1] = table->unk_16 * BattleCom_GetUtilityEffectWeight();
                base->flags |= 2;
            }
        }
    }
}

/* Scores Curse (effect 109): Ghost-type curse against uncursed non-Sub foe, or +Atk/+Def/-Spd stat stages for non-Ghosts. */
void BattlePlan_ScoreCurse(Frag79Entry *plan, u8 side) {
    unk_func_84154C10 *own;
    unk_func_84154C10 *other;
    u8 other_side;
    Frag79Eval *base;
    unk_BattleTeam_49C *table;
    base = &plan->eval;
    own = BattleCom_GetSimActiveMon(side);
    other_side = 1 - side;
    other = BattleCom_GetSimActiveMon(other_side);
    if (BattleCom_SimMonHasType(own, 8) != 0) {
        if (((other->subStatus1 & SUBSTATUS1_CURSE) == 0) && ((other->subStatus4 & SUBSTATUS4_SUBSTITUTE) == 0)) {
            base->unk08[(u32)side] = 0xFF;
            table = BattleCom_GetTrainerProfile(side);
            base->unk34[side] = table->unk_16 * BattleCom_GetUtilityEffectWeight();
            base->flags |= 2;
        }
    } else {
        BattlePlan_ScoreStatIncrease(plan, side, 174, 0xFF, 0, 1);
        BattlePlan_ScoreStatIncrease(plan, side, 174, 0xFF, 1, 1);
        BattlePlan_ScoreStatReduction(plan, other_side, 174, 0xFF, 2, 1);
    }
}


/* Scores Protect and Detect (effect 111) scaled by consecutive-use odds when stalling charging, Poison, Burn, Nightmare, Curse, or Perish Song. */
void BattleCom_ScoreProtect(Frag79Entry *arg0, u8 arg1) {
    u8 chance;
    unk_func_84154C10 *own;
    unk_func_84154C10 *other;
    Frag79Eval *base;
    s32 amount;
    unk_BattleTeam_49C *table;
    own = BattleCom_GetSimActiveMon(arg1);
    other = BattleCom_GetSimActiveMon((1 - (u32)arg1) & 0xFF);
    base = &arg0->eval;
    chance = 0xFF >> own->unk_21;
    base->unk08[(u32)arg1] = chance;
    table = BattleCom_GetTrainerProfile(arg1);
    amount = table->unk_37 * BattleCom_GetUtilityEffectWeight() * chance / 255;
    if (other->subStatus3 & SUBSTATUS3_CHARGED) ((u32 *)(u32)base)[(u32)arg1 + 13] += amount;
    if (other->statusCondition & (STATUS_POISON | STATUS_BURN)) {
        ((u32 *)(u32)base)[(u32)arg1 + 13] += amount >> 1;
        if (other->subStatus5 & SUBSTATUS5_TOXIC) ((u32 *)(u32)base)[(u32)arg1 + 13] += amount;
    }
    if (other->subStatus1 & (SUBSTATUS1_NIGHTMARE | SUBSTATUS1_CURSE)) ((u32 *)(u32)base)[(u32)arg1 + 13] += amount;
    if (other->subStatus1 & SUBSTATUS1_PERISH_SONG) {
        // FAKE: the constant branch changes the a1/a2 register assignment of the
        // bump; without it the differ scores 65.
        if (1) { ((u32 *)(u32)base)[(u32)arg1 + 13] += amount; }
    }
    base->flags |= 2;
}

/* Scores Spikes (effect 112) when Spikes are not already set on the opponent's side. */
void BattleCom_ScoreSpikes(Frag79Entry *arg0, u8 arg1) {
    Frag79Eval *base;
    unk_BattleTeam_49C *table;
    u32 *entry;
    u8 amount;
    base = &arg0->eval;
    if ((BattleCom_GetSimSideState((0x1 - (u32)arg1) & 0xFF)->unk_03 & 1) == 0) {
        base->unk08[(u32)arg1] = 0xFF;
        amount = BattleCom_GetUtilityEffectWeight();
        table = BattleCom_GetTrainerProfile(arg1);
        entry = (u32 *)((u8 *)(u32)base + ((u32)arg1 << 2) + 0x34);
        *entry += table->unk_38 * amount;
        base->flags |= 2;
    }
}

/* Checks if a Pokemon only knows Normal or Fighting moves (used to score Foresight against Ghost types). */
s32 BattlePlan_HasOnlyNormalOrFightingMoves(unk_func_84154C10 *state) {
    s32 i;
    u16 type;
    for (i = 0; i < 4; i++) {
        if (state->moves[i] == 0) {
            break;
        }
        type = Move_GetType(state->moves[i]);
        //!bug The retail code tests the power getter address instead of calling it.
        if (type != 0 && type != 1 && Move_GetPower != NULL) {
            return 0;
        }
    }
    return 1;
}

/* Counts accuracy/evasion/Ghost-immunity obstacles that Foresight (effect 113) would overcome. */
u8 BattlePlan_CountHitObstacles(u8 side) {
    u8 result;
    unk_func_84154C10 *own;
    unk_func_84154C10 *other;
    result = 0;
    own = BattleCom_GetSimActiveMon(side);
    other = BattleCom_GetSimActiveMon((1 - side) & 0xFF);
    if (own->statStages[5] < 7) {
        result = 1;
    }
    if (other->statStages[6] >= 8) {
        result++;
    }
    if (BattleCom_SimMonHasType(other, 8) != 0 && BattlePlan_HasOnlyNormalOrFightingMoves(own) != 0) {
        result += 2;
    }
    return result;
}

/* Scores Foresight (effect 113) proportional to active hit obstacles when target is not already Foresighted. */
void BattlePlan_AddHitObstacleBonus(Frag79Entry *plan, u8 side) {
    u8 count;
    unk_func_84154C10 *other;
    Frag79Eval *base;
    unk_BattleTeam_49C *table;
    u32 *score;
    u8 amount;
    BattleCom_GetSimActiveMon(side);
    other = BattleCom_GetSimActiveMon((1 - (u32)side) & 0xFF);
    base = &plan->eval;
    if ((other->subStatus1 & SUBSTATUS1_IDENTIFIED) == 0) {
        base->unk08[(u32)side] = 0xFF;
        count = BattlePlan_CountHitObstacles(side);
        if (count > 0) {
            amount = BattleCom_GetUtilityEffectWeight();
            table = BattleCom_GetTrainerProfile(side);
            score = (u32 *)((u32)base + ((u32)side << 2));
            score[13] += count * table->unk_39 * amount;
            base->flags |= 2;
        }
    }
}

/* Scores Perish Song (effect 114) when user has >=2 alive mons, heavily boosted vs opponent's last Pokemon or with Protect. */
void BattlePlan_AddPerishSongBonus(Frag79Entry *plan, u8 side) {
    unk_func_84154C10 *own;
    Frag79Eval *base;
    s32 index;
    u32 amount;
    unk_BattleTeam_49C *table;
    own = BattleCom_GetSimActiveMon(side);
    index = side;
    base = &plan->eval;
    if ((BattleCom_GetSimActiveMon((1 - index) & 0xFF)->subStatus1 & SUBSTATUS1_PERISH_SONG) == 0 && sBattleTeams[side]->unk_009 >= 2) {
        base->unk08[(u32)side] = 0xFF;
        table = BattleCom_GetTrainerProfile(side);
        amount = table->unk_3A * BattleCom_GetUtilityEffectWeight();
        base->unk34[side] += amount;
        if (sBattleTeams[1 - index]->unk_009 == 1) {
            base->unk34[side] += amount * 3;
        }
        if (BattleCom_SimMonHasMoveEffect(own, 111) != 0) {
            base->unk34[side] += amount;
        }
        base->flags |= 2;
    }
}

/* Scores Sandstorm (effect 115) when weather is not Sandstorm, favoring Rock/Ground/Steel immunity and Protect synergy. */
void BattlePlan_AddSandstormBonus(Frag79Entry *plan, u8 side) {
    unk_func_84154C10 *own;
    unk_func_84154C10 *other;
    Frag79Eval *base;
    s32 amount;
    unk_BattleTeam_49C *table;
    base = &plan->eval;
    own = BattleCom_GetSimActiveMon(side);
    other = BattleCom_GetSimActiveMon((1 - (u32)side) & 0xFF);
    if (BattleCom_GetSimBattleState()->unk_198 == 3) return;
    base->unk08[(u32)side] = 0xFF;
    table = BattleCom_GetTrainerProfile(side);
    amount = table->unk_2C * BattleCom_GetWeatherScoreWeight();
    if (BattleCom_SimMonHasType(own, 5) != 0 || BattleCom_SimMonHasType(own, 4) != 0 || BattleCom_SimMonHasType(own, 9) != 0) {
        base->unk34[side] += amount;
    }
    if (BattleCom_SimMonHasType(other, 5) != 0 || BattleCom_SimMonHasType(other, 4) != 0 || BattleCom_SimMonHasType(other, 9) != 0) {
        base->unk34[side] -= amount;
    }
    if (BattleCom_SimMonHasMoveEffect(own, 111) != 0) {
        base->unk34[side] += amount;
    }
    base->unk34[side] += amount / 2;
    base->flags |= 2;
}

/* Scores Endure (effect 116) scaled by consecutive-use odds when user knows Flail/Reversal and is not yet at minimum HP tier. */
void BattlePlan_ScoreEndure(Frag79Entry *plan, u8 side) {
    u8 chance;
    unk_func_84154C10 *own;
    Frag79Eval *base;
    s32 amount;
    unk_BattleTeam_49C *table;
    base = &plan->eval;
    own = BattleCom_GetSimActiveMon(side);
    chance = 0xFF >> own->unk_21;
    plan->eval.unk08[(u32)side] = chance;
    table = BattleCom_GetTrainerProfile(side);
    amount = table->unk_37 * BattleCom_GetUtilityEffectWeight() * chance / 255;
    if (BattleCom_SimMonHasMoveEffect(own, 99) != 0) {
        if (own->hp * 48 / own->maxHp >= 6) {
            base->unk34[side] += amount;
        }
    }
    base->flags |= 2;
}

/* Scores Swagger (effect 118) confusion effect only when the opponent's Attack stage is below maximum (+6). */
void BattleCom_ScoreSwagger(s32 arg0, u8 arg1, u8 arg2) {
    if ((s32) (BattleCom_GetSimActiveMon((1 - arg1) & 0xFF)->statStages[0]) < 0xD) {
        BattleCom_ScoreConfusion(arg0, arg1, arg2);
    }
}

extern s32 func_80064474(u8, u16);
/* Scores Attract (effect 120) when opponent is not infatuated and the two Pokemon have opposite non-neutral genders. */
void BattleCom_ScoreAttract(Frag79Entry *arg0, u8 arg1) {
    u8 val1;
    unk_func_84154C10 *ptr1, *ptr2;
    s32 index;
    Frag79Eval *base;
    u8 amount;
    u8 val2;

    base = &arg0->eval;
    index = arg1;
    ptr1 = BattleCom_GetSimActiveMon(index);
    ptr2 = BattleCom_GetSimActiveMon((1 - index) & 0xFF);
    if (!(ptr2->subStatus1 & SUBSTATUS1_IN_LOVE)) {
        val1 = func_80064474(ptr1->species, ptr1->dvs);
        val2 = func_80064474(ptr2->species, ptr2->dvs);
        if ((val1 != 0) && (val2 != 0) && (val1 != val2)) {
            base->unk08[index] = 0xFF;
            amount = BattleCom_GetVolatileStatusWeight();
            ptr1 = BattleCom_GetTrainerProfile(index);
            base->unk34[index] += ((unk_BattleTeam_49C *)ptr1)->unk_15 * amount;
            base->flags |= 2;
        }
    }
}

/* Scores Safeguard (effect 124) when not active on user's side, with a combo bonus if user has a rampage move. */
void BattleCom_ScoreSafeguard(Frag79Entry *arg0, u8 arg1) {
    unk_D_8419E780 *state;
    u8 *sub;
    Frag79Eval *base;
    unk_BattleTeam_49C *table;
    s32 unused;
    base = &arg0->eval;
    state = BattleCom_GetSimSideState(arg1);
    sub = (u8 *) state + 8;
    table = BattleCom_GetTrainerProfile(arg1);
    if (!(state->unk_03 & 4)) {
        if (BattleCom_SimMonHasMoveEffect(sub, 0x1B) != 0) {
            base->unk34[arg1] += table->unk_0B * BattleCom_GetMoveComboWeight();
        }
        base->unk08[(u32)arg1] = 0xFF;
        base->unk34[arg1] += table->unk_3B * BattleCom_GetUtilityEffectWeight();
        base->flags |= 2;
    }
}

/* Scores Baton Pass (effect 127) proportional to the number of positively boosted stat stages on the active Pokemon. */
void BattlePlan_AddBatonPassBonus(Frag79Entry *plan, u8 side) {
    unk_D_8419E780 *record;
    u8 *sub;
    s32 amount;
    unk_BattleTeam_49C *table;
    s32 i;
    s32 stage_index;
    Frag79Eval *base;
    base = &plan->eval;
    record = BattleCom_GetSimSideState(side);
    sub = (u8 *) record + 8;
    table = BattleCom_GetTrainerProfile(side);
    if (record->unk_02 < 2) return;
    amount = table->unk_2E * BattleCom_GetUtilityEffectWeight();
    if (record->unk_01 != sBattleTeams[side]->activePartyIndex) {
        goto mark_plan;
    }
    i = 0;
    do {
        stage_index = i + 13;
        if (sub[stage_index] >= 8) {
            base->unk34[side] += amount >> 2;
        }
        i++;
    } while (i < 7);
mark_plan:
    base->flags |= 2;
}

/* Counts active removable hazards/traps on side arg0: Leech Seed, Spikes, and partial trapping. */
u8 BattleCom_CountRapidSpinHazards(u8 arg0) {
    unk_D_8419E780 *state;
    u8 result;
    state = BattleCom_GetSimSideState(arg0);
    result = 0;
    if ((state->mon.subStatus4 & SUBSTATUS4_LEECH_SEED) != 0)
        result = 1;
    if ((state->unk_03 & 1) != 0) {
        result++;
        result &= 0xFF;
    }
    if (state->mon.unk_23 > 0)
        result++;
    return result;
}

/* Scores Rapid Spin (effect 129) proportional to the number of removable hazards/traps on the user's side. */
void BattlePlan_AddConditionCountBonus(u8 *state, u8 side) {
    Frag79Eval *base;
    u32 *entry;
    u8 count;
    u8 amount;
    base = (Frag79Eval *) ((u8 *) state + 4);
    state[(u32)side + 12] = 0xFF;
    amount = BattleCom_GetUtilityEffectWeight();
    count = BattleCom_CountRapidSpinHazards(side);
    entry = (u32 *)((s32) base + ((u32)side << 2));
    entry[13] += ((u32)count << 7) * amount;
    base->flags |= 2;
}

extern u8 BattleCom_PredictBestAttackMove(u8);
/* Scores Rain Dance (effect 136) when not raining, rewarding Water moves, opposing Fire moves, and Thunder. */
void BattlePlan_AddRainDanceBonus(u8 *plan, u8 side) {
    unk_func_84154C10 *own;
    Frag79Eval *base;
    s32 amount;
    unk_BattleTeam_49C *table;
    own = BattleCom_GetSimActiveMon(side);
    base = (void *)(plan + 4);
    if (BattleCom_GetSimBattleState()->unk_198 != 1) {
        base->unk08[side] = 0xFF;
        table = BattleCom_GetTrainerProfile(side);
        amount = table->unk_2B * BattleCom_GetWeatherScoreWeight();
        if (BattleRecord_HasPoweredMoveOfType(own, 21) != 0) {
            base->unk34[side] += amount;
        }
        if (Move_GetType(BattleCom_PredictBestAttackMove((1 - (u32)side) & 0xFF)) == 20) {
            base->unk34[side] += amount;
        }
        if (BattleRecord_HasMove(own, 87) != 0) {
            base->unk34[side] += amount;
        }
        base->unk34[side] += amount / 2;
        base->flags |= 2;
    }
}

/* Scores Sunny Day (effect 137) when not sunny, rewarding Fire moves, opposing Water moves, and SolarBeam. */
void BattlePlan_AddSunnyDayBonus(u8 *plan, u8 side) {
    unk_func_84154C10 *own;
    Frag79Eval *base;
    s32 amount;
    unk_BattleTeam_49C *table;
    own = BattleCom_GetSimActiveMon(side);
    base = (void *)(plan + 4);
    if (BattleCom_GetSimBattleState()->unk_198 != 2) {
        base->unk08[side] = 0xFF;
        table = BattleCom_GetTrainerProfile(side);
        amount = table->unk_2A * BattleCom_GetWeatherScoreWeight();
        if (BattleRecord_HasPoweredMoveOfType(own, 20) != 0) {
            base->unk34[side] += amount;
        }
        if (Move_GetType(BattleCom_PredictBestAttackMove((1 - (u32)side) & 0xFF)) == 21) {
            base->unk34[side] += amount;
        }
        if (BattleRecord_HasMove(own, 76) != 0) {
            base->unk34[side] += amount;
        }
        base->unk34[side] += amount / 2;
        base->flags |= 2;
    }
}

/* Scores Belly Drum (effect 142) when user has at least half HP and Attack is below maximum. */
void BattleCom_ScoreBellyDrum(void *arg0, u8 arg1)
{
  unk_func_84154C10 *state;
  int new_var;
  state = BattleCom_GetSimActiveMon(arg1);
  new_var = 4;
  BattleCom_GetSimActiveMon((1 - ((u32) arg1)) & 0xFF);
  if ((((state->hp) >= ((state->maxHp) >> 1)) && (state->statStages[0] < 0xD)) && ((state->modifiedAttack) < 0x3E7))
  {
    BattlePlan_ScoreStatIncrease(arg0, arg1, 0xBB, 0xFF, 0, 0xD);
    *(((u8 *) arg0) + new_var) |= 2;
  }
}

/* Checks if own Pokemon has any lowered stat stage (<7) or opponent has any raised stat stage (>7). */
s32 BattlePlan_HasUnfavorableStages(u8 *plan, u8 side) {
    s32 i;
    unk_func_84154C10 *own;
    unk_func_84154C10 *other;
    own = (void *)BattleCom_GetSimActiveMon(side);
    other = (void *)BattleCom_GetSimActiveMon((1 - (u32)side) & 0xFF);
    for (i = 0; i < 7; i++) {
        if (own->statStages[i] < 7) {
            return 1;
        }
        if (other->statStages[i] > 7) {
            return 1;
        }
    }
    return 0;
}

/* Scores Psych Up (effect 143) by valuing every stat stage where the opponent is higher than the user. */
void BattlePlan_AddPsychUpBonus(Frag79Entry *plan, u8 side) {
    unk_func_84154C10 *own;
    s32 i;
    s32 difference;
    unk_func_84154C10 *other;
    Frag79Eval *base;
    base = &plan->eval;
    own = (void *)BattleCom_GetSimActiveMon(side);
    other = (void *)BattleCom_GetSimActiveMon((1 - (u32)side) & 0xFF);
    if (BattlePlan_HasUnfavorableStages(plan, side) != 0) {
        for (i = 0; i < 7; i++) {
            difference = other->statStages[i] - own->statStages[i];
            if (difference > 0) {
                BattlePlan_ScoreStatIncrease(plan, side, 244, 0xFF, i, difference);
            }
        }
        base->flags |= 2;
    }
}

/* Scores Future Sight (effect 148) when no Future Sight attack is already pending for this side. */
void BattleCom_ScoreFutureSight(void *arg0, u8 arg1) {
    Frag79Eval *base;
    unk_BattleTeam_49C *table;
    u8 *entry;
    u8 amount;

    base = (u8 *)arg0 + 4;
    if (BattleCom_GetSimActiveMon(arg1)->unk_22 == 0) {
        base->unk08[arg1] = 0xFF;
        amount = BattleCom_GetDelayedMoveWeight();
        table = BattleCom_GetTrainerProfile(arg1);
        entry = table;
        base->unk34[arg1] += entry[0x3C] * amount;
        base->flags |= 2;
    }
}

/* Main move-effect secondary bonus dispatcher for COM turn simulation. */
void BattleCom_ScoreMoveSecondaryEffect(void *arg0, u8 arg1) {
    s32 effect;
    u8 selected_move;
    u8 roll;

    selected_move = *(u8 *)((u8 *)arg0 + arg1 + 6);
    roll = Move_GetEffectChance(selected_move);
    if (selected_move == 0)
        return;
    if (BattleCom_GetDecidingSide() == arg1) {
        effect = Move_GetEffect(selected_move);
        switch (effect) {
        case 1:
        BattlePlan_ScoreSleep(arg0, arg1, 0xFF);
            break;
        case 33:
        case 66:
        BattlePlan_ScorePoison(arg0, arg1, selected_move, 0xFF);
            break;
        case 2:
        case 77:
        BattlePlan_ScorePoison(arg0, arg1, selected_move, roll);
            break;
        case 4:
        case 108:
        case 125:
        BattlePlan_ScoreBurn(arg0, arg1, selected_move, roll);
            break;
        case 5:
        BattlePlan_ScoreFreeze(arg0, arg1, selected_move, roll);
            break;
        case 67:
        BattlePlan_ScoreParalysis(arg0, arg1, selected_move, 0xFF);
            break;
        case 6:
        case 152:
        BattlePlan_ScoreParalysis(arg0, arg1, selected_move, roll);
            break;
        case 10:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 0, 1);
            break;
        case 50:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 0, 2);
            break;
        case 139:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, roll, 0, 2);
            break;
        case 11:
        case 145:
        case 156:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 1, 1);
            break;
        case 51:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 1, 2);
            break;
        case 138:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, roll, 1, 2);
            break;
        case 12:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 2, 1);
            break;
        case 52:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 2, 2);
            break;
        case 13:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 3, 1);
            break;
        case 53:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 3, 2);
            break;
        case 14:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 4, 1);
            break;
        case 54:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 4, 2);
            break;
        case 15:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 5, 1);
            break;
        case 55:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 5, 2);
            break;
        case 16:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 6, 1);
            break;
        case 56:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, 0xFF, 6, 2);
            break;
        case 140:
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, roll, 0, 1);
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, roll, 1, 1);
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, roll, 2, 1);
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, roll, 3, 1);
        BattlePlan_ScoreStatIncrease(arg0, arg1, selected_move, roll, 4, 1);
            break;
        case 18:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 0, 1);
            break;
        case 58:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 0, 2);
            break;
        case 68:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, roll, 0, 1);
            break;
        case 19:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 1, 1);
            break;
        case 59:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 1, 2);
            break;
        case 69:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, roll, 1, 1);
            break;
        case 20:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 2, 1);
            break;
        case 60:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 2, 2);
            break;
        case 70:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, roll, 2, 1);
            break;
        case 21:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 3, 1);
            break;
        case 61:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 3, 2);
            break;
        case 71:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, roll, 3, 1);
            break;
        case 22:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 4, 1);
            break;
        case 62:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 4, 2);
            break;
        case 72:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, roll, 4, 1);
            break;
        case 23:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 5, 1);
            break;
        case 63:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 5, 2);
            break;
        case 73:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, roll, 5, 1);
            break;
        case 24:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 6, 1);
            break;
        case 64:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, 0xFF, 6, 2);
            break;
        case 74:
        BattlePlan_ScoreStatReduction(arg0, arg1, selected_move, roll, 6, 1);
            break;
        case 25:
        BattlePlan_ScoreHaze(arg0, arg1);
            break;
        case 27:
        BattlePlan_AddRampageBonus(arg0, arg1);
            break;
        case 28:
        BattleCom_ScorePhazeMove(arg0, arg1);
            break;
        case 30:
        BattlePlan_AddConversionBonus(arg0, arg1);
            break;
        case 141:
        BattlePlan_AddFlinchBonus(arg0, arg1, 0xFF);
            break;
        case 31:
        case 146:
        BattlePlan_AddFlinchBonus(arg0, arg1, roll);
            break;
        case 32:
        case 132:
        case 133:
        case 134:
        BattleCom_ScoreRecoveryBonus(arg0, arg1, selected_move);
            break;
        case 35:
        BattleCom_ScoreLightScreen(arg0, arg1);
            break;
        case 36:
        BattleCom_ScoreTriAttack(arg0, arg1, roll);
            break;
        case 42:
        BattleCom_ScorePartialTrap(arg0, arg1);
            break;
        case 46:
        BattleCom_ScoreMist(arg0, arg1);
            break;
        case 47:
        BattleCom_ScoreFocusEnergy(arg0, arg1);
            break;
        case 49:
        BattleCom_ScoreConfusion((s32)arg0, arg1, 0xFF);
            break;
        case 76:
        BattleCom_ScoreConfusion((s32)arg0, arg1, roll);
            break;
        case 57:
        BattleCom_ScoreTransform(arg0, arg1);
            break;
        case 65:
        BattleCom_ScoreReflect(arg0, arg1);
            break;
        case 79:
        BattleCom_ScoreSubstitute(arg0, arg1);
            break;
        case 82:
        BattlePlan_AddMimicBonus(arg0, arg1);
            break;
        case 83:
        BattleCom_ScoreMetronome(arg0, arg1);
            break;
        case 84:
        BattlePlan_AddLeechSeedBonus(arg0, arg1);
            break;
        case 86:
        BattleCom_ScoreDisable(arg0, arg1);
            break;
        case 90:
        BattleCom_ScoreEncore(arg0, arg1);
            break;
        case 93:
        BattleCom_ScoreConversion2(arg0, arg1);
            break;
        case 94:
        BattleCom_ScoreLockOn(arg0, arg1);
            break;
        case 98:
        BattleCom_ScoreDestinyBond(arg0, arg1);
            break;
        case 100:
        BattleCom_ScoreSpite(arg0, arg1);
            break;
        case 102:
        BattlePlan_AddHealBellBonus(arg0, arg1);
            break;
        case 105:
        BattlePlan_AddStealableItemBonus(arg0, arg1);
            break;
        case 97:
        BattleCom_ScoreSleepTalk(arg0, arg1);
            break;
        case 106:
        BattleCom_ScoreMeanLook(arg0, arg1);
            break;
        case 107:
        BattleCom_ScoreNightmare(arg0, arg1);
            break;
        case 109:
        BattlePlan_ScoreCurse(arg0, arg1);
            break;
        case 111:
        BattleCom_ScoreProtect(arg0, arg1);
            break;
        case 112:
        BattleCom_ScoreSpikes(arg0, arg1);
            break;
        case 113:
        BattlePlan_AddHitObstacleBonus(arg0, arg1);
            break;
        case 114:
        BattlePlan_AddPerishSongBonus(arg0, arg1);
            break;
        case 115:
        BattlePlan_AddSandstormBonus(arg0, arg1);
            break;
        case 116:
        BattlePlan_ScoreEndure(arg0, arg1);
            break;
        case 118:
        BattleCom_ScoreSwagger(arg0, arg1, roll);
            break;
        case 120:
        BattleCom_ScoreAttract(arg0, arg1);
            break;
        case 124:
        BattleCom_ScoreSafeguard(arg0, arg1);
            break;
        case 127:
        BattlePlan_AddBatonPassBonus(arg0, arg1);
            break;
        case 129:
        BattlePlan_AddConditionCountBonus(arg0, arg1);
            break;
        case 136:
        BattlePlan_AddRainDanceBonus(arg0, arg1);
            break;
        case 137:
        BattlePlan_AddSunnyDayBonus(arg0, arg1);
            break;
        case 142:
        BattleCom_ScoreBellyDrum(arg0, arg1);
            break;
        case 143:
        BattlePlan_AddPsychUpBonus(arg0, arg1);
            break;
        case 148:
        BattleCom_ScoreFutureSight(arg0, arg1);
        }
    }
}
