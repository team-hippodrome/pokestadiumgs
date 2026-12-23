#include "global.h"
#include "fragment79.h"
#include "638E0.h"
#include "moves.h"

/* Computes single-hit move damage and stores it in direct-HP or Substitute damage slot. */
void BattleCom_PlanStandardDamage(s32 arg0, u8 arg1, u8 arg2) {
    Fragment79DamageContext rec;
    u8 pad[8];

    BattleCom_InitDamageContext(&rec, arg1, arg2);
    BattleCom_EstimateMoveDamage(&rec);
    if (rec.defender->substituteHp > 0) {
        ((Frag79Eval *)arg0)->unk1A[arg1] = rec.damage;
    } else {
        ((Frag79Eval *)arg0)->unk0E[arg1] = rec.damage;
    }
}

/* Simulates HP-draining moves (Absorb, Mega Drain, Leech Life, Giga Drain, Dream Eater) with half-damage healing. */
void BattleEffects_PlanCalculatedRecovery(void *state, u8 side, u8 move) {
    s32 half;
    s32 missing;
    Fragment79DamageContext calculation;
    Frag79Eval *selected;

    BattleCom_InitDamageContext(&calculation, side, move);
    BattleCom_EstimateMoveDamage(&calculation);
    half = calculation.damage >> 1;
    if (calculation.defender->substituteHp == 0) {
        missing = calculation.attacker->maxHp - calculation.attacker->hp;
        selected = (Frag79Eval *)((u32)state + side * 2 + 4);
        selected->unk0A[0] = calculation.damage;
        if (half < missing) {
            selected->unk12[0] = half;
        } else {
            selected->unk12[0] = missing;
        }
    }
}

/* Applies Selfdestruct/Explosion self-KO cost and zeroes damage when down to the last Pokemon. */
void BattleCom_PlanBoomSelfKo(void *arg0, u8 arg1, u8 arg2) {
    unk_func_8414CB10 info; //! bug: never filled in before info.mon is read
    unk_func_84154C10 *mon;
    Frag79Eval *selected;

    if (sBattleTeams[arg1]->unk_009 == 1) {
        ((Frag79Eval *)arg0)->unk0E[arg1] = 0;
    }
    mon = info.mon;
    selected = (Frag79Eval *)((u32)arg0 + arg1 * 2 + 4);
    selected->unk1A[0] = mon->hp;
    selected->unk1E[0] = mon->hp;
}

/* Simulates multi-hit moves (3 hits for 2-5 hit effect 0x1D, 2 hits for Double Kick/Bonemerang/Twineedle) through Substitute. */
void BattleCom_PlanMultiHitDamage(u8 *arg0, u8 arg1, u8 arg2) {
    s32 hp;
    s32 step;
    s32 amount;
    s32 i;
    Fragment79DamageContext calculation;
    Frag79Eval *view;

    BattleCom_InitDamageContext(&calculation, arg1, arg2);
    BattleCom_EstimateMoveDamage(&calculation);
    amount = calculation.damage;
    hp = calculation.defender->substituteHp;
    view = &((Frag79Entry *)arg0)->eval;
    i = (u8)calculation.effect;
    switch (i) {
    case 0x1D:
        step = 3;
        view->flags |= 1;
        break;
    case 0x2C:
    case 0x4D:
        step = 2;
        break;
    }
    for (i = 0; i < step; i++) {
        if (hp > 0) {
            view->unk16[arg1] += hp;
            hp -= amount;
        } else {
            view->unk0A[arg1] += amount;
        }
    }
}

/* Simulates Triple Kick escalating multi-hit damage (effect 104, modeled as 2 hits of 1x and 2x) through Substitute. */
void BattleCom_PlanTripleKickDamage(void *state, u8 side, u8 move) {
    s32 hp;
    s32 amount;
    s32 i;
    s32 count;
    Fragment79DamageContext calculation;

    BattleCom_InitDamageContext(&calculation, side, move);
    BattleCom_EstimateMoveDamage(&calculation);
    amount = calculation.damage;
    hp = calculation.defender->substituteHp;
    count = 2;
    for (i = 0; i < count; i++) {
        if (hp > 0) {
            hp -= amount * (i + 1);
            ((Frag79Eval *)((u32)state + side * 2 + 4))->unk16[0] += amount * (i + 1);
        } else {
            ((Frag79Eval *)((u32)state + side * 2 + 4))->unk0A[0] += amount * (i + 1);
        }
    }
}

/* Stores clamped fractional HP recovery (maxHp >> shift) for Rest, Recover, Softboiled, Milk Drink, and weather heals. */
void BattleCom_PlanFractionRecovery(u8 *arg0, u8 arg1, u8 arg2) {
    unk_func_84154C10 *value;
    value = BattleCom_GetSimActiveMon(arg1);
    ((Frag79Entry *)arg0)->eval.unk12[arg1] =
        BattleCom_CalcClampedHealAmount(value->hp, value->maxHp, arg2);
}

/* Simulates Pain Split (effect 91) HP averaging into recovery and damage slots for both sides. */
void BattleEffects_PlanSharedHP(void *state, u8 side) {
    s32 own_hp;
    s32 other_hp;
    unk_func_84154C10 *opponent;
    unk_func_84154C10 *mon;
    Frag79Eval *view;
    s32 average;
    s32 target;
    s32 own_delta;
    s32 other_delta;

    mon = BattleCom_GetSimActiveMon(side);
    opponent = BattleCom_GetSimActiveMon((u8)(1 - side));
    view = &((Frag79Entry *)state)->eval;
    own_hp = mon->hp;
    other_hp = opponent->hp;
    average = (own_hp + other_hp) >> 1;
    if (average < mon->maxHp) {
        target = average;
    } else {
        target = mon->maxHp;
    }
    own_delta = target - own_hp;
    if (average < opponent->maxHp) {
        target = average;
    } else {
        target = opponent->maxHp;
    }
    other_delta = target - other_hp;
    if (own_delta > 0) {
        view->unk12[side] = own_delta;
    } else {
        view->unk1A[side] = -own_delta;
    }
    if (other_delta > 0) {
        view->unk0E[side] = other_delta;
    } else {
        view->unk0A[side] = -other_delta;
    }
}

/* Simulates Jump Kick / Hi Jump Kick (effect 45) damage and 1/8 miss-crash recoil penalty. */
void BattleCom_PlanCrashRecoilDamage(s32 arg0, u8 arg1, u8 arg2) {
    Fragment79DamageContext rec;
    Frag79Eval *value;

    BattleCom_InitDamageContext(&rec, arg1, arg2);
    BattleCom_EstimateMoveDamage(&rec);
    value = (Frag79Eval *)((u8 *)(u32)arg0 + arg1 * 2 + 4);
    if (rec.defender->substituteHp > 0) {
        value->unk16[0] = rec.damage;
    } else {
        value->unk0A[0] = rec.damage;
    }
    value->unk1E[0] = rec.damage >> 3;
}

/* Simulates standard 1/4 recoil moves (Take Down, Double-Edge, Submission, Struggle; effect 48). */
void BattleCom_PlanRecoilMoveDamage(s32 arg0, u8 arg1, u8 arg2) {
    Fragment79DamageContext rec;
    Frag79Eval *value;

    BattleCom_InitDamageContext(&rec, arg1, arg2);
    BattleCom_EstimateMoveDamage(&rec);
    value = (Frag79Eval *)((u8 *)(u32)arg0 + arg1 * 2 + 4);
    if (rec.defender->substituteHp > 0) {
        value->unk16[0] = rec.damage;
    } else {
        value->unk0A[0] = rec.damage;
    }
    value->unk1A[0] = rec.damage >> 2;
}
extern void BattleCom_LoadSimSwitchInMon(unk_func_84154C10 *, u8, u8);

// state is a Frag79Entry. The Frag79Eval pointer below is offset by side * 2 so that
// unk16[0] and unk0A[0] are the side's own entries of those arrays.
void BattleCom_PlanBeatUpDamage(void *state, u8 side, u8 move) {
    s32 hp;
    struct {
        Fragment79DamageContext context;
        s32 unk_20;
        s32 unk_24;
    } calc;
    s32 amount;
    u8 inner[0x48]; // an unk_func_84154C10 filled by BattleCom_LoadSimSwitchInMon; 0x48 keeps the frame size
    s32 i;

    BattleCom_InitDamageContext(&calc.context, side, move);
    if (calc.context.attacker->statusCondition == 0) {
        BattleCom_EstimateMoveDamage(&calc);
        // The cast keeps this a fresh load into hp's own register.
        hp = *(s32 *)&calc.unk_24;
        amount = calc.context.damage;
        if (hp > 0) {
            ((Frag79Eval *)((u32)state + side * 2 + 4))->unk16[0] += hp;
            hp -= amount;
            calc.unk_24 = hp;
        } else {
            ((Frag79Eval *)((u32)state + side * 2 + 4))->unk0A[0] += amount;
        }
    }
    hp = calc.unk_24;
    for (i = calc.context.unk_18->unk_00; i >= 0; i--) {
        if (i != calc.context.unk_18->unk_01 && sBattleTeams[side]->party[i].statusCondition == 0) {
            BattleCom_LoadSimSwitchInMon((unk_func_84154C10 *)inner, side, i);
            calc.context.attacker = (unk_func_84154C10 *)inner;
            BattleCom_EstimateMoveDamage(&calc);
            amount = calc.context.damage;
            if (hp > 0) {
                ((Frag79Eval *)((u32)state + side * 2 + 4))->unk16[0] += hp;
                hp -= amount;
            } else {
                ((Frag79Eval *)((u32)state + side * 2 + 4))->unk0A[0] += amount;
            }
        }
    }
}
/* mkdraft:BattleCom_PlanMoveDamageAndHeal begin */

/* Dispatches simulated damage and HP-recovery calculation by move effect ID for one side. */
void BattleCom_PlanMoveDamageAndHeal(void *state, u8 side) {
    u8 move;
    u8 weather;
    s32 effect;

    move = ((Frag79Entry *)state)->eval.moves[side];
    if (move != 0) {
        effect = Move_GetEffect(move);
        switch (effect) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 6:
        case 17:
        case 26:
        case 27:
        case 31:
        case 34:
        case 36:
        case 38:
        case 39:
        case 40:
        case 41:
        case 42:
        case 68:
        case 69:
        case 70:
        case 71:
        case 72:
        case 73:
        case 74:
        case 75:
        case 76:
        case 80:
        case 81:
        case 87:
        case 88:
        case 92:
        case 99:
        case 101:
        case 103:
        case 105:
        case 108:
        case 117:
        case 119:
        case 121:
        case 122:
        case 123:
        case 125:
        case 126:
        case 128:
        case 129:
        case 135:
        case 138:
        case 139:
        case 140:
        case 145:
        case 146:
        case 147:
        case 149:
        case 150:
        case 151:
        case 152:
        case 155:
            BattleCom_PlanStandardDamage((s32)state, side, move);
            break;
        case 3:
        case 8:
            BattleEffects_PlanCalculatedRecovery(state, side, move);
            break;
        case 7:
            BattleCom_PlanStandardDamage((s32)state, side, move);
            BattleCom_PlanBoomSelfKo(state, side, move);
            break;
        case 29:
        case 44:
        case 77:
            BattleCom_PlanMultiHitDamage((s32)state, side, move);
            break;
        case 104:
            BattleCom_PlanTripleKickDamage(state, side, move);
            break;
        case 32:
            if (move == REST) {
                BattleCom_PlanFractionRecovery((u8 *)state, side, 0);
            } else {
                BattleCom_PlanFractionRecovery((u8 *)state, side, 1);
            }
            break;
        case 132:
        case 133:
        case 134:
            // Byte 408 of the BattleCom_GetSimBattleState() base; the BattlePlan_AddRainDanceBonus and
            // BattlePlan_AddSunnyDayBonus planners read it as 1 (rain) and 2 (sun).
            //@src/fragments/79/fragment79_3BF4C0.c
            weather = BattleCom_GetSimBattleState()->unk_198;
            if (weather != 1) {
                if (weather == 2) {
                    BattleCom_PlanFractionRecovery((u8 *)state, side, 0);
                } else {
                    BattleCom_PlanFractionRecovery((u8 *)state, side, 1);
                }
            } else {
                BattleCom_PlanFractionRecovery((u8 *)state, side, 2);
            }
            break;
        case 91:
            BattleEffects_PlanSharedHP(state, side);
            break;
        case 45:
            BattleCom_PlanCrashRecoilDamage((s32)state, side, move);
            break;
        case 48:
            BattleCom_PlanRecoilMoveDamage((s32)state, side, move);
            break;
        case 154:
            BattleCom_PlanBeatUpDamage(state, side, move);
            break;
        }
    }
}
/* mkdraft:BattleCom_PlanMoveDamageAndHeal end */

/* mkdraft:BattleCom_SimulateSwitchCandidate begin */
void BattleEffects_PlanResidualDamage(void *state, u8 side) {
    unk_func_84154C10 *opponent;
    unk_func_84154C10 *mon;
    s32 status;
    Frag79Eval *view;

    mon = BattleCom_GetSimActiveMon(side);
    opponent = BattleCom_GetSimActiveMon((u8)(1 - side));
    view = &((Frag79Entry *)state)->eval;
    status = mon->statusCondition;
    if (status & STATUS_POISON) {
        if (mon->subStatus5 & SUBSTATUS5_TOXIC) {
            view->unk22[side] += (mon->maxHp >> 4) * (mon->unk_1C + 1);
        } else {
            view->unk22[side] += mon->maxHp >> 3;
        }
    } else if (status & STATUS_BURN) {
        view->unk22[side] += mon->maxHp >> 3;
    }
    if (mon->subStatus4 & SUBSTATUS4_LEECH_SEED) {
        view->unk22[side] += mon->maxHp >> 3;
    }
    if (opponent->subStatus4 & SUBSTATUS4_LEECH_SEED) {
        view->unk26[side] += opponent->maxHp >> 3;
    }
    if (mon->subStatus1 & SUBSTATUS1_NIGHTMARE) {
        view->unk22[side] += mon->maxHp >> 2;
    }
    if (mon->subStatus1 & SUBSTATUS1_CURSE) {
        view->unk22[side] += mon->maxHp >> 2;
    }
    if ((mon->subStatus1 & SUBSTATUS1_PERISH_SONG) && mon->unk_1F == 1) {
        view->unk22[side] = mon->hp;
    }
}

/* Toggles simulated two-turn charging and semi-invulnerable Fly/Dig flags in mon->subStatus3. */
void BattleCom_ToggleChargeTurnFlags(s32 arg0, u8 arg1) {
    unk_func_84154C10 *value;
    u8 move;

    value = BattleCom_GetSimActiveMon(arg1);
    move = ((Frag79Entry *)arg0)->eval.moves[arg1];
    switch (Move_GetEffect(move)) {
    case 0x27:
    case 0x4B:
    case 0x97:
        if (value->subStatus3 & SUBSTATUS3_CHARGED) {
            value->subStatus3 &= ~SUBSTATUS3_CHARGED;
        } else {
            value->subStatus3 |= SUBSTATUS3_CHARGED;
        }
        break;
    case 0x9B:
        if (value->subStatus3 & SUBSTATUS3_CHARGED) {
            value->subStatus3 &= ~(SUBSTATUS3_CHARGED | SUBSTATUS3_SEMI_INVULNERABLE);
        } else {
            value->subStatus3 |= SUBSTATUS3_CHARGED;
            switch (move) {
            case FLY:
                value->subStatus3 |= SUBSTATUS3_FLYING;
                break;
            case DIG:
                value->subStatus3 |= SUBSTATUS3_UNDERGROUND;
                break;
            }
        }
        break;
    }
}

/* Deducts planned residual damage eval.unk22[side] from the simulated Pokemon's HP, clamped to [0, maxHp]. */
void BattleCom_ApplyResidualDamageToHp(s32 arg0, u8 arg1) {
    unk_func_84154C10 *value;
    s32 diff;

    value = BattleCom_GetSimActiveMon(arg1);
    diff = value->hp - ((Frag79Entry *)arg0)->eval.unk22[arg1];
    if (diff < 0) {
        value->hp = 0;
    } else if (diff > value->maxHp) {
        value->hp = value->maxHp;
    } else {
        value->hp = diff;
    }
}
s32 BattleCom_HasMonTrackedFlag(u8 arg0, u8 arg1, u8 arg2);
s32 BattleCom_HasMonTrackedFlag(u8 arg0, u8 arg1, u8 arg2);
// Same layout as fragment79_3B9B80.c's Frag79Eval (entry + 4); [2] arrays are
// indexed by side.

/* Checks if the opposing side is known to have Destiny Bond while the user is choosing a two-turn charging move. */
s32 BattleCom_IsChargingIntoDestinyBond(u8 arg0, u8 arg1) {
    s32 sp1C;
    u8 temp_v0;

    sp1C = 0;
    if (BattleCom_HasMonTrackedFlag(arg0, BattleCom_GetSimSideState(arg0)->unk_01, 0x10U) != 0) {
        temp_v0 = Move_GetEffect(arg1);
        switch (temp_v0) { /* irregular */
        case 0x27:
        case 0x4B:
        case 0x91:
            sp1C = 1;
            break;
        case 0x97:
            if (BattleCom_GetSimWeather() != 2) {
                sp1C = 1;
            }
            break;
        }
    }
    return sp1C;
}

/* Adjusts second-mover execution chance and Destiny Bond mutual KO when an attack KOs the target. */
void BattleCom_ApplyTurnOrderKoEffects(Frag79Entry *arg0, u8 arg1) {
    u8 other;
    u8 value;
    unk_func_84154C10 *mon;
    unk_func_84154C10 *opponent;
    Frag79Eval *view;

    other = 1 - arg1;
    mon = BattleCom_GetSimActiveMon(arg1);
    opponent = BattleCom_GetSimActiveMon(other);
    view = &arg0->eval;
    if (view->unk0A[arg1] >= opponent->hp) {
        if (view->unk01 == arg1) {
            if (arg1 != BattleCom_GetDecidingSide()) {
                value = (255 - (view->unk04[arg1] * view->unk06[arg1]) / 255) * view->unk04[other] / 255;
                if (view->unk04[other] != 0 && value == 0)
                    value++;
                view->unk04[other] = value;
            }
            if ((opponent->subStatus5 & SUBSTATUS5_DESTINY_BOND) || BattleCom_IsChargingIntoDestinyBond(other, view->moves[arg1])) {
                view->unk1A[arg1] = mon->hp;
            }
        } else if (BattleCom_HasMonTrackedFlag(other, BattleCom_GetSimSideState(other)->unk_01, 16)) {
            view->unk1A[arg1] = mon->hp;
        }
    }
}
extern void BattleCom_CalcMoveExecutionChance(void *, u8);
extern void func_84150268(void *, u8);
extern void BattleCom_PlanMoveDamageAndHeal(void *, u8);
extern void BattleCom_ScoreMoveSecondaryEffect(void *, u8);
/* Simulates Mirror Move (effect 9) by copying the opponent's last or planned move and re-evaluating COM turn steps. */
void BattleEffects_CopyOpposingMove(void *state) {
    u8 side;
    u8 other;
    unk_func_84154C10 *mon;
    Frag79Eval *view;

    side = BattleCom_GetDecidingSide();
    other = 1 - side;
    mon = BattleCom_GetSimActiveMon(other);
    view = &((Frag79Entry *)state)->eval;

    if (view->unk01 == side) {
        view->moves[side] = mon->unk_24;
    } else {
        view->moves[side] = view->moves[other];
    }
    BattleCom_CalcMoveExecutionChance(state, side);
    func_84150268(state, side);
    BattleCom_PlanMoveDamageAndHeal(state, side);
    BattleCom_ScoreMoveSecondaryEffect(state, side);
}

/* Doubles opponent incoming damage when COM uses a two-turn charging move (except SolarBeam in Sun). */
void BattleCom_PenalizeTwoTurnCharge(void *state) {
    u8 side;
    u8 other;
    Frag79Eval *view;

    side = BattleCom_GetDecidingSide();
    other = 1 - side;
    view = &((Frag79Entry *)state)->eval;
    switch (Move_GetEffect(((Frag79Entry *)state)->eval.moves[other])) {
    case 0x1A:
    case 0x27:
    case 0x4B:
    case 0x50:
    case 0x91:
        return;
    }
    if (view->moves[side] == SOLARBEAM && BattleCom_GetSimWeather() == 2) {
        return;
    }
    view->unk0A[other] *= 2;
}

/* Adds opponent's incoming damage to COM self-damage (capped at HP) to penalize Hyper Beam's recharge turn. */
void BattleCom_PenalizeHyperBeamRecharge(void *state) {
    u8 side;
    u8 other;
    unk_func_84154C10 *mon;
    Frag79Eval *view;

    side = BattleCom_GetDecidingSide();
    other = 1 - side;
    view = &((Frag79Entry *)state)->eval;
    mon = BattleCom_GetSimActiveMon(side);
    BattleCom_GetSimActiveMon(other);
    do { // FAKE
        Move_GetEffect(((Frag79Entry *)state)->eval.moves[other]);
    } while (0);
    view->unk1A[side] += view->unk0A[other];
    if (mon->hp < view->unk1A[side]) {
        view->unk1A[side] = mon->hp;
    }
}

extern s32 func_800630C0(u8);
/* Adds 2x reflected damage when Counter (0x44) faces a physical move or Mirror Coat (0xF3) faces a special move. */
void BattleEffects_AddMoveTypeResponse(Frag79Eval *view, u8 side) {
    u8 other;
    const u8 *selected;

    selected = (const u8 *)view + side;
    if (selected[2] == 0x44 && func_800630C0(view->moves[(u8)(1 - side)]) != 0) {
        other = 1 - side;
        if (BattleCom_SimMonHasType(BattleCom_GetSimActiveMon(other), 0x8) == 0) {
            view->unk1A[other] = view->unk0A[other] * 2 + view->unk1A[other];
            if (side == BattleCom_GetDecidingSide()) {
                view->flags |= 2;
            }
        }
    } else if (selected[2] == 0xF3 && func_800630C0(view->moves[(u8)(1 - side)]) == 0) {
        other = 1 - side;
        if (BattleCom_SimMonHasType(BattleCom_GetSimActiveMon(other), 0x1B) == 0) {
            view->unk1A[other] = view->unk0A[other] * 2 + view->unk1A[other];
            if (side == BattleCom_GetDecidingSide()) {
                view->flags |= 2;
            }
        }
    }
}

/* Evaluates Counter and Mirror Coat reflection when the user survives incoming damage and opponent isn't immune/charging. */
void BattleCom_EvalCounterMirrorCoat(s32 arg0, u8 arg1) {
    u8 other;
    unk_func_84154C10 *mon;
    unk_func_84154C10 *opponent;
    Frag79Eval *view;

    other = (1 - arg1) & 0xFF;
    mon = BattleCom_GetSimActiveMon(arg1);
    opponent = BattleCom_GetSimActiveMon(other);
    view = (Frag79Eval *)((u8 *)((u32)(arg0 & 0xFFFFFFFFu)) + 4);

    if (mon->hp >= ((Frag79Entry *)arg0)->eval.unk0A[other]) {
        switch (Move_GetEffect(view->moves[other])) {
        case 0x27:
        case 0x4B:
        case 0x91:
        case 0x97:
            if ((arg1 != BattleCom_GetDecidingSide()) || (opponent->subStatus3 & SUBSTATUS3_CHARGED)) {
                BattleEffects_AddMoveTypeResponse(view, arg1);
            }
            break;
        case 0x50:
            if (!(opponent->subStatus4 & SUBSTATUS4_RECHARGE)) {
                BattleEffects_AddMoveTypeResponse(view, arg1);
            }
            break;
        case 0x59:
        case 0x90:
            break;
        default:
            BattleEffects_AddMoveTypeResponse(view, arg1);
            break;
        }
    }
}

/* Adjusts opponent incoming damage when COM uses Fly or Dig (effect 0x9B) based on turn order and counter moves. */
void BattleCom_AdjustFlyDigTurnDamage(void *state) {
    u8 side;
    u8 other;
    s32 result;
    unk_func_84154C10 *mon;
    Frag79Eval *view;

    side = BattleCom_GetDecidingSide();
    other = 1 - side;
    BattleCom_GetSimActiveMon(side);
    mon = BattleCom_GetSimActiveMon(other);
    view = &((Frag79Entry *)state)->eval;

    if (view->unk01 == side) {
        result = Move_GetEffect(view->moves[other]);
        switch (result) {
        case 0x92:
        case 0x95:
        case 0x98:
            if (view->moves[side] == DIG) {
                view->unk0A[other] = 0;
            } else {
                view->unk0A[other] *= 2;
            }
            break;
        case 0x7E:
        case 0x93:
            if (view->moves[side] == FLY) {
                view->unk0A[other] = (u32)((f64)view->unk0A[other] * 0.5);
            } else {
                view->unk0A[other] *= 3;
            }
            break;
        case 0x26:
            if (view->moves[other] != FISSURE || view->moves[side] == DIG) {
                view->unk0A[other] = 0;
            }
            break;
        case 0x9B:
            if (mon->subStatus3 & SUBSTATUS3_CHARGED) {
                view->unk0A[other] = (u32)((f64)view->unk0A[other] * 0.5);
            }
            break;
        }
    } else {
        result = Move_GetEffect(view->moves[other]);
        switch (result) {
        case 0x92:
        case 0x95:
        case 0x98:
            if (view->moves[side] != DIG) {
                view->unk0A[other] *= 2;
            }
            break;
        case 0x7E:
        case 0x93:
            if (view->moves[side] != FLY) {
                view->unk0A[other] *= 3;
            }
            break;
        case 0x9B:
            if (!(mon->subStatus3 & SUBSTATUS3_CHARGED)) {
                view->unk0A[other] = (u32)((f64)view->unk0A[other] * 0.5);
            }
            break;
        }
    }
}

/* Simulates Destiny Bond (effect 0x62) forcing opponent mutual KO when COM moves first and would faint. */
void BattleEffects_SetOpposingAmountFromHP(void *state) {
    u8 side;
    u8 other;
    unk_func_84154C10 *mon;
    unk_func_84154C10 *opponent;
    Frag79Eval *view;

    side = BattleCom_GetDecidingSide();
    other = 1 - side;
    mon = BattleCom_GetSimActiveMon(side);
    opponent = BattleCom_GetSimActiveMon(other);
    view = &((Frag79Entry *)state)->eval;

    if (view->unk01 == side) {
        if (mon->hp < view->unk0A[other]) {
            view->unk1A[other] = opponent->hp;
        }
    }
}
extern s32 BattleCom_HasMonTrackedFlag(u8, u8, u8);
extern s32 func_800630C0(u8);

/* Overrides opponent's planned move with Counter or Mirror Coat if known and higher expected damage than their move. */
void BattleCom_PredictCounterRetaliation(u8 *arg0, u8 arg1, s32 arg2) {
    u8 other_index;
    u32 record_index;
    Frag79Eval *base;
    unk_func_84154C10 *opponent;

    other_index = 1 - arg1;
    record_index = arg1;
    BattleCom_GetSimActiveMon(record_index);
    opponent = BattleCom_GetSimActiveMon(other_index);
    base = (u32)arg0 + 4;
    if ((u32)other_index == ((Frag79Entry *)arg0)->eval.unk01) {
        if (opponent->hp < ((Frag79Entry *)arg0)->eval.unk0A[record_index]) {
            return;
        }
    }
    if (opponent->subStatus5 & SUBSTATUS5_ENCORED) {
        return;
    }
    if (func_800630C0(base->moves[record_index])) {
        if (BattleCom_GetTurnRandomByte() < 0x80 || arg2 != 0 || (arg0[1] & 2)) {
            if (BattleCom_HasMonTrackedFlag(other_index, BattleCom_GetSimSideState(other_index)->unk_01, 4)) {
                if (base->unk06[other_index] * base->unk0A[other_index] <
                    base->unk06[record_index] * base->unk0A[record_index]) {
                    base->unk01 = record_index;
                    base->moves[other_index] = 0x44;
                    base->unk08[other_index] = 0;
                }
            }
        } else if (base->moves[other_index] == 0x44) {
            base->unk01 = record_index;
            base->moves[other_index] = 0xF3;
            base->unk08[other_index] = 0;
        }
    } else {
        if (BattleCom_GetTurnRandomByte() >= 0x80 || arg2 != 0 || (arg0[1] & 2)) {
            if (BattleCom_HasMonTrackedFlag(other_index, BattleCom_GetSimSideState(other_index)->unk_01, 8)) {
                if (base->unk06[other_index] * base->unk0A[other_index] <
                    base->unk06[record_index] * base->unk0A[record_index]) {
                    base->unk01 = record_index;
                    base->moves[other_index] = 0xF3;
                    base->unk08[other_index] = 0;
                }
            }
        } else if (base->moves[other_index] == 0xF3) {
            base->unk01 = record_index;
            base->moves[other_index] = 0x44;
            base->unk08[other_index] = 0;
        }
    }
}

/* Zeroes Boom (Selfdestruct/Explosion) credit when opponent's threat does not justify self-KO. */
void BattleEffects_ClearInsufficientAmount(void *state) {
    u8 side;
    Frag79Eval *view;

    side = BattleCom_GetDecidingSide();
    view = &((Frag79Entry *)state)->eval;

    if (view->unk01 == side) {
        if (view->unk0A[(u8)(1 - side)] < view->unk1A[side]) {
            view->unk0A[side] = 0;
        }
    } else {
        if (view->unk0A[(u8)(1 - side)] * 2 < view->unk1A[side]) {
            view->unk0A[side] = 0;
        }
    }
}

/* Doubles recovery move effect score when COM moves first, avoids overhealing, and outheals incoming damage. */
void BattleEffects_DoubleConditionalScale(void *state) {
    u8 side;
    u8 other;
    unk_func_84154C10 *mon;
    Frag79Eval *view;

    side = BattleCom_GetDecidingSide();
    other = 1 - side;
    mon = BattleCom_GetSimActiveMon(side);
    BattleCom_GetSimActiveMon(other);
    view = &((Frag79Entry *)state)->eval;

    if (view->unk01 == side) {
        if (view->unk12[side] + mon->hp < mon->maxHp &&
            view->unk0A[other] < view->unk12[side]) {
            view->unk34[side] *= 2;
        }
    }
}

/* Triples Rollout (effect 0x75) planned damage when COM survives the turn and opponent lacks Protect/Detect. */
void BattleCom_TripleRolloutValue(s32 arg0) {
    struct LocalState {
        u8 pad[0xA];
        u16 amount[2];
    };
    u8 current;
    u8 other;
    unk_func_84154C10 *value;
    unk_func_84154C10 *opponent;
    struct LocalState *state;
    current = BattleCom_GetDecidingSide();
    other = 1 - current;
    value = BattleCom_GetSimActiveMon(current);
    opponent = BattleCom_GetSimActiveMon(other);
    state = (struct LocalState *)((((((u32)arg0 & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) + 4);
    if (((Frag79Entry *)arg0)->eval.unk01 == current) {
        if (state->amount[other] < value->hp) {
            if (BattleCom_SimMonHasMoveEffect(opponent, 0x6F) == 0) {
                state->amount[current] *= 3;
            }
        }
    } else if ((state->amount[other] * 2) < value->hp) {
        if (BattleCom_SimMonHasMoveEffect(opponent, 0x6F) == 0) {
            state->amount[current] *= 3;
        }
    }
}

/* Zeroes COM move accuracy on two-turn/Fly/Dig moves when opponent is known to have Protect, Detect, or Endure. */
void BattleCom_ZeroAccAgainstProtect(s32 arg0) {
    u8 side;
    u8 other;
    u8 pad[4];
    unk_func_84154C10 *rec;
    side = BattleCom_GetDecidingSide();
    other = 1 - side;
    BattleCom_GetSimActiveMon(side);
    rec = BattleCom_GetSimActiveMon(other);
    if (BattleCom_SimMonHasMoveEffect(rec, 0x6F) != 0 || BattleCom_SimMonHasMoveEffect(rec, 0x74) != 0)
        ((Frag79Entry *)arg0)->eval.unk06[side] = 0;
}

/* Doubles Baton Pass (effect 0x7F) bonus score when the opponent threatens a KO or 2HKO. */
void BattleEffects_DoubleScaleForIncomingAmount(void *state) {
    u8 side;
    u8 other;
    unk_func_84154C10 *mon;
    Frag79Eval *view;

    side = BattleCom_GetDecidingSide();
    other = 1 - side;
    mon = BattleCom_GetSimActiveMon(side);
    BattleCom_GetSimActiveMon(other);
    view = &((Frag79Entry *)state)->eval;

    if (mon->hp < view->unk0A[other] ||
        (view->unk01 == other && mon->hp < view->unk0A[other] * 2)) {
        view->unk34[side] *= 2;
    }
}
/* mkdraft:BattleCom_ApplyComTurnInteractions begin */

/* Dispatches COM-side tactical move interactions (Mirror Move, 2-turn, Hyper Beam, Counter, Recovery, Boom, Fly/Dig, Destiny Bond, Rollout, Baton Pass). */
void BattleCom_ApplyComTurnInteractions(s32 arg0) {
    u8 side;
    u8 other;
    s32 move;

    side = BattleCom_GetDecidingSide();
    other = 1 - side;
    BattleCom_GetSimActiveMon(side);
    BattleCom_GetSimActiveMon(other);
    move = Move_GetEffect(((Frag79Entry *)arg0)->eval.moves[side]);
    switch (move) {
    case 0x9:
        BattleEffects_CopyOpposingMove((void *)arg0);
        return;
    case 0x27:
    case 0x4B:
    case 0x91:
    case 0x97:
        BattleCom_PenalizeTwoTurnCharge((void *)arg0);
        BattleCom_ZeroAccAgainstProtect(arg0);
        BattleCom_PredictCounterRetaliation(arg0, side, 1);
        return;
    case 0x50:
        BattleCom_PenalizeHyperBeamRecharge((void *)arg0);
        BattleCom_PredictCounterRetaliation(arg0, side, 0);
        return;
    case 0x59:
    case 0x90:
        BattleCom_EvalCounterMirrorCoat(arg0, side);
        return;
    case 0x20:
    case 0x84:
    case 0x85:
    case 0x86:
        BattleEffects_DoubleConditionalScale((void *)arg0);
        return;
    case 0x7:
        BattleEffects_ClearInsufficientAmount((void *)arg0);
        return;
    case 0x9B:
        BattleCom_AdjustFlyDigTurnDamage(arg0);
        BattleCom_ZeroAccAgainstProtect(arg0);
        BattleCom_PredictCounterRetaliation(arg0, side, 1);
        return;
    case 0x62:
        BattleEffects_SetOpposingAmountFromHP((void *)arg0);
        return;
    case 0x75:
        BattleCom_TripleRolloutValue(arg0);
        BattleCom_PredictCounterRetaliation(arg0, side, 1);
        return;
    case 0x7F:
        BattleEffects_DoubleScaleForIncomingAmount((void *)arg0);
        return;
    default:
        BattleCom_PredictCounterRetaliation(arg0, side, 0);
        return;
    }
}
/* mkdraft:BattleCom_ApplyComTurnInteractions end */

/* mkdraft:BattleCom_ApplyOppFlyDigImmunity begin */

// Clears amount_0A of the active side when the guard bit selected by its move is set in the
// opposing side record, and clears amount_0A of the inactive side unless the guard bit is set.
// move is the byte at +2 of view + side, with view at arg0 + 4; bits 0x40, 0x20 and 0x10 of
// byte 0x17 in the record gate move groups EARTHQUAKE/FISSURE/MAGNITUDE, GUST/WHIRLWIND/THUNDER/TWISTER and all
// other moves respectively. Byte arg0 + 5 is the active side; when side differs from it,
// Move_GetEffect runs the move and the guard bit 0x10 is tested against the other side.

/* Zeroes attack damage blocked by an opposing Pokemon's Fly or Dig semi-invulnerable turn. */
void BattleCom_ApplyOppFlyDigImmunity(s32 arg0) {
    u8 side;
    u8 other;
    u8 *entry;
    unk_func_84154C10 *mon;
    Frag79Eval *view;

    side = BattleCom_GetDecidingSide();
    other = 1 - side;
    BattleCom_GetSimActiveMon(side);
    mon = BattleCom_GetSimActiveMon(other);
    // FAKE: the mask is a no-op; without it IDO rematerialises view from the stack slot after
    // the branch instead of keeping arg0 in a3 (diff score 552).
    view = (Frag79Eval *)(((u32)arg0 & 0xFFFFFFFF) + 4);
    entry = (u8 *)view + side;

    if (((Frag79Entry *)arg0)->eval.unk01 == side) {
        switch (entry[2]) {
        case EARTHQUAKE:
        case FISSURE:
        case MAGNITUDE:
            if (mon->subStatus3 & SUBSTATUS3_FLYING) {
                view->unk0A[side] = 0;
            }
            break;
        case GUST:
        case WHIRLWIND:
        case THUNDER:
        case TWISTER:
            if (mon->subStatus3 & SUBSTATUS3_UNDERGROUND) {
                view->unk0A[side] = 0;
            }
            break;
        default:
            if (mon->subStatus3 & SUBSTATUS3_CHARGED) {
                view->unk0A[side] = 0;
            }
            break;
        }
    } else {
        Move_GetEffect(entry[2]);
        if (!(mon->subStatus3 & SUBSTATUS3_CHARGED)) {
            view->unk0A[other] = 0;
        }
    }
}
/* mkdraft:BattleCom_ApplyOppFlyDigImmunity end */

/* Reduces COM move accuracy by the opponent's Protect/Detect success chance. */
void BattleEffects_ApplyOpposingByteWeight(s32 state) {
    u8 side;
    u8 other;
    s32 divisor;

    side = BattleCom_GetDecidingSide();
    other = 1 - side;
    divisor = 255;
    ((Frag79Entry *)state)->eval.unk06[side] =
        ((Frag79Entry *)state)->eval.unk06[side] * (divisor - ((Frag79Entry *)state)->eval.unk08[other]) / divisor;
}

/* Dispatches opponent-side tactical interactions (Protect/Detect, Counter/Mirror Coat, recoil ignore, Fly/Dig immunity). */
void BattleCom_ApplyOppTurnInteractions(s32 arg0) {
    u8 current;
    u8 other;

    current = BattleCom_GetDecidingSide();
    other = 1 - current;
    BattleCom_GetSimActiveMon(current);
    BattleCom_GetSimActiveMon(other);
    switch (Move_GetEffect(((Frag79Entry *)arg0)->eval.moves[other])) {
    case 0x6F:
        BattleEffects_ApplyOpposingByteWeight(arg0);
        break;
    case 0x59:
    case 0x90:
        BattleCom_EvalCounterMirrorCoat(arg0, other);
        break;
    case 0x30:
        ((Frag79Entry *)arg0)->eval.unk1A[other] = 0;
        break;
    case 0x9B:
        BattleCom_ApplyOppFlyDigImmunity(arg0);
        break;
    }
}

/* Halves COM direct and Substitute damage on switch-in turns when the opponent is asleep or frozen. */
void BattleEffects_HalveAmountsForStatus(void *state) {
    u8 side;
    u8 other;
    unk_func_84154C10 *opponent;
    Frag79Eval *view;

    side = BattleCom_GetDecidingSide();
    other = 1 - side;
    BattleCom_GetSimActiveMon(side);
    opponent = BattleCom_GetSimActiveMon(other);
    view = &((Frag79Entry *)state)->eval;
    if (opponent->statusCondition & (STATUS_SLEEP_MASK | STATUS_FREEZE)) {
        view->unk0A[side] >>= 1;
        view->unk16[side] >>= 1;
    }
}

/* Runs all cross-side interaction and KO resolution passes for a stay-in simulated turn. */
void BattleCom_ResolveStayTurnEffects(s32 arg0) {
    u8 sp1F;
    u8 sp1E;
    u8 temp_v0;

    temp_v0 = BattleCom_GetDecidingSide();
    sp1F = temp_v0;
    sp1E = 1 - temp_v0;
    BattleCom_ApplyComTurnInteractions(arg0);
    BattleCom_ApplyOppTurnInteractions(arg0);
    BattleCom_ApplyTurnOrderKoEffects(arg0, sp1F);
    BattleCom_ApplyTurnOrderKoEffects(arg0, sp1E);
}

/* Runs all cross-side interaction, status-halving, and KO resolution passes for a switch-in simulated turn. */
void BattleCom_ResolveSwitchTurnEffects(s32 arg0) {
    u8 sp27;
    u8 sp26;
    u8 temp_v0;

    temp_v0 = BattleCom_GetDecidingSide();
    sp27 = temp_v0;
    sp26 = 1 - temp_v0;
    BattleCom_ApplyComTurnInteractions(arg0);
    BattleCom_ApplyOppTurnInteractions(arg0);
    BattleEffects_HalveAmountsForStatus(arg0);
    BattleCom_ApplyTurnOrderKoEffects(arg0, sp27);
    BattleCom_ApplyTurnOrderKoEffects(arg0, sp26);
}
