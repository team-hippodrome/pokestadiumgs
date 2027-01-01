#include "global.h"
#include "fragment79.h"
#include "63CF0.h"
#include "641E0.h"
#include "36300.h"
extern void _bzero(BattleMonRuntime *, s32);

// Not referenced by code or data (debug format strings); they open this file's .rodata.
const char D_8418B780[] = "maxHitWaza = %11s\n";
const char D_8418B794[] = "now %11s atk %d dmg %d aph %d dph %d\n";
const char D_8418B7BC[] = "candidate %11s atk %d dmg %d maph %d mdph %d val %d\n";
const char D_8418B7F4[] = "change to %11s %3d\n";
/* Runs the full COM turn-decision sequence from RNG seed to command selection. */
void BattleCom_ExecuteTurnPipeline(void) {
    BattleCom_RollTurnRandomByte();
    BattleCom_MarkValidCandidates();
    BattleCom_EvaluateAllCandidates();
    func_84156814();
    BattleCom_CommitBestCommand();
}

/* Entry point that snapshots battle state and selects a COM side's turn command. */
void BattleCom_DecideSideTurn(u8 arg0) {
    BattleCom_RefreshAllTrackedStats();
    BattleCom_InitSimStateForSide(arg0);
    BattleCom_ExecuteTurnPipeline();
}

/* Initializes COM simulation state, tracked move/stat memory, and candidate table at battle start. */
void BattleCom_InitBattleState(void) {
    BattleCom_ClearSimStateAndStack();
    BattleCom_InitAllTrackedMemory();
    BattleCom_ClearCandidatePlans();
}

extern s32 BattleCom_HasMonTrackedFlag(u8, u8, u8);
extern s32 func_800630C0(u8);

/* Checks whether a move should be avoided in threat search due to opposing Counter or Mirror Coat knowledge. */
s32 BattleCom_ShouldAvoidCounterMove(u8 arg0, u8 arg1) {
    s32 v1;
    s32 p;
    s32 q;
    s32 x;

    p = BattleCom_HasMonTrackedFlag(arg0, BattleCom_GetSimSideState(arg0)->unk_01, 0x4);
    q = BattleCom_HasMonTrackedFlag(arg0, BattleCom_GetSimSideState(arg0)->unk_01, 0x8);
    x = func_800630C0(arg1);

    if (p != 0 && q != 0) {
        if (BattleCom_GetTurnRandomByte() & 1) {
            v1 = x;
        } else {
            v1 = x == 0;
        }
    } else if (p != 0) {
        v1 = x && (BattleCom_GetTurnRandomByte() & 1);
    } else if (q != 0) {
        v1 = (x == 0) && (BattleCom_GetTurnRandomByte() & 1);
    } else {
        v1 = 0;
    }
    return v1;
}
extern void BattleCom_InitAccuracyContext(Fragment79AccuracyContext *, u8, u8);
/* Evaluates a single candidate attack move and updates best raw and accuracy-weighted expected damage. */
void BattleCom_EvalThreatMoveCandidate(u8 *arg0) {
    u8 side;
    u8 other;
    u8 move;
    Fragment79DamageContext calc;
    u8 info[0xC];
    unk_func_84154C10 *rec;
    unk_func_84154C10 *otherRec;
    s32 v;

    side = arg0[0];
    move = arg0[1];
    other = 1 - side;
    rec = BattleCom_GetSimActiveMon(side);
    otherRec = BattleCom_GetSimActiveMon(other);

    if (arg0[1] == 0) {
        return;
    }
    BattleCom_InitDamageContext(&calc, side, move);
    BattleCom_InitAccuracyContext(info, side, move);
    switch (calc.effect) {
        case 0x07:
            return;
        case 0x26:
            if (!(otherRec->subStatus5 & SUBSTATUS5_LOCK_ON)) {
                return;
            }
            break;
        case 0x5C:
            if (rec->statusCondition & STATUS_FREEZE) {
                return;
            }
            break;
        case 0x6C:
        case 0x7D:
            if ((rec->statusCondition & STATUS_SLEEP_MASK) && !BattleRecord_HasMove(rec, 0xD6)) {
                return;
            }
            break;
        default:
            if (rec->statusCondition & STATUS_FREEZE) {
                return;
            }
            if ((rec->statusCondition & STATUS_SLEEP_MASK) && !BattleRecord_HasMove(rec, 0xD6)) {
                return;
            }
            if (calc.power == 0) {
                return;
            }
            break;
    }
    if (BattleCom_ShouldAvoidCounterMove(other, arg0[1]) != 0) {
        return;
    }
    BattleCom_EstimateMoveDamage(&calc);
    BattleCom_EvaluateMoveAccuracy(info);
    switch (calc.effect) {
        case 0x27:
        case 0x4B:
        case 0x50:
        case 0x91:
            calc.damage = calc.damage * 0.4;
            break;
        case 0x97:
            if (BattleCom_GetSimBattleState()->unk_198 != 2) {
                calc.damage = calc.damage * 0.4;
            }
            break;
        case 0x9B:
            calc.damage = calc.damage * 0.65;
            break;
    }
    if (*(u16 *)(arg0 + 4) < calc.damage) {
        arg0[2] = move;
        *(u16 *)(arg0 + 4) = calc.damage;
    }
    v = info[2] * calc.damage / 255;
    if (arg0 == 0) {} // FAKE
    if (*(u16 *)(arg0 + 6) < v) {
        arg0[3] = move;
        *(u16 *)(arg0 + 6) = v;
    }
}

/* Scans all moves 1..251 legal for a species and level to find its highest-threat attack. */
void BattleCom_ScanLegalThreatMoves(u8 *arg0) {
    s32 i;
    unk_func_84154C10 *value;

    value = BattleCom_GetSimActiveMon(arg0[0]);
    i = 1;
    do {
        arg0[1] = (u8)i;
        if (Pokemon_IsMoveLegal(value->species, i & 0xFF, value->level) != 0) {
            BattleCom_EvalThreatMoveCandidate(arg0);
        }
        i += 1;
    } while (i != 0xFC);
}

/* Evaluates all four active runtime moves of a side to find its highest-threat attack. */
void BattleCom_ScanActiveThreatMoves(u8 *arg0) {
    s32 i;

    for (i = 0; i != 4; i++) {
        arg0[1] = sBattleActiveMons[arg0[0]]->moves[i];
        BattleCom_EvalThreatMoveCandidate(arg0);
    }
}

extern MoveStatSelected *BattleCom_GetActiveTrackedMoves(s32);
/* Evaluates the four observed/tracked moves of a side to find its highest-threat attack. */
void BattleCom_ScanKnownThreatMoves(u8 *arg0) {
    s32 i = 0;
    while (i != 4) {
        MoveStatSelected *value = BattleCom_GetActiveTrackedMoves(arg0[0]);
        arg0[1] = value->moves[i];
        if (arg0[1] > 0 && arg0[1] < 0xFC) {
            BattleCom_EvalThreatMoveCandidate(arg0);
        }
        i += 1;
    }
}

/* Returns a side's forced move if locked by Encore, Bide, recharge, rampage, charging, or Rollout, else 0xFF. */
u8 BattleCom_GetForcedLockedMove(u8 arg0) {
    u8 index;
    s32 result;
    unk_D_8419E780 *entry;
    unk_func_84154C10 *ptr;
    entry = &BattleCom_GetSimBattleState()->sides[arg0];
    index = arg0;
    ptr = &entry->mon;
    if (entry->mon.subStatus5 & SUBSTATUS5_ENCORED) {
        return ptr->unk_25;
    }
    result = ptr->subStatus3;
    if (result & 1) {
        return 0x75;
    }
    if (ptr->subStatus4 & SUBSTATUS4_RECHARGE) {
        return 0;
    }
    if ((result & SUBSTATUS3_ACTION_LOCKED) || (ptr->subStatus1 & SUBSTATUS1_ENDURE)) {
        return sBattleTeams[index]->unk_001;
    }
    return 0xFF;
}

/* mkdraft:BattleCom_PredictBestAttackMove begin */

/* mkdraft:BattleCom_SimulateStayBranches begin */
s32 BattleCom_PredictBestAttackMove(u8 arg0) {
    u8 value;
    // Candidate-search record shared with BattleCom_EvalThreatMoveCandidate and the candidate
    // enumerators above: bytes[0] is the current species and bytes[1] the
    // candidate being tried; BattleCom_EvalThreatMoveCandidate records its selections in
    // bytes[2] and bytes[3], with comparison values in bytes[4] and
    // bytes[6] (u16).
    u8 record[8];

    value = BattleCom_GetForcedLockedMove(arg0);
    if (value != 0xFF) {
        return value;
    }

    _bzero(record, 8);
    record[0] = arg0;
    value = BattleCom_GetRecordedMatchupMove(
        arg0,
        BattleCom_GetSimSideState(arg0)->unk_01,
        BattleCom_GetSimSideState((1 - (u32)arg0) & 0xFF)->unk_01
    );
    record[1] = value;
    if (value != 0) {
        BattleCom_EvalThreatMoveCandidate(record);
        BattleCom_ScanKnownThreatMoves(record);
        return record[3];
    }
    if (BattleCom_HasMonTrackedFlag(arg0, BattleCom_GetSimSideState(arg0)->unk_01, 2) != 0) {
        BattleCom_ScanActiveThreatMoves(record);
        return record[3];
    }
    BattleCom_ScanLegalThreatMoves(record);
    return record[3];
}
/* mkdraft:BattleCom_PredictBestAttackMove end */

extern u8 Move_GetName(u8);
extern s32 BattleCom_PassDebugNameStub(u8 *, s32);
/* Evaluates alive bench Pokemon for a side and stores the best switch index and switch score in sComPredictedSwitchPair. */
void BattleCom_EvalOpponentSwitchTarget(u8 arg0) {
    u8 m;
    u8 r3;
    u8 r2;
    u8 r1;
    u8 r0;
    u8 move;
    u16 hp;
    unk_func_84154B0C *recs;
    u8 **pp;
    u8 **slotp;
    s32 best_idx;
    BattleMon *ent;
    s32 best_score;
    s32 i;
    s32 score;
    unk_D_8419E780 *opp;
    unk_D_8419E780 *own;
    u16 dmg;
    u8 other;
    F84148D54_Ctx sp70;
    u8 sp68[8];

    if (&move) {} // FAKE: keeps move in memory so m below is a real per-pass copy
    best_idx = -1;
    best_score = 0x80000000;
    other = 1 - arg0;
    recs = BattleCom_GetSimBattleState();
    opp = &recs->sides[other];
    own = &recs->sides[arg0];
    BattleState_PushSnapshot();
    _bzero(sp68, 8);
    sp68[0] = other;
    BattleCom_ScanLegalThreatMoves(sp68);
    move = sp68[3];
    BattleCom_PassDebugNameStub((u8 *)Move_GetName(sp68[3]), 0);
    BattleCom_InitDamageContext((Fragment79DamageContext *)&sp70, other, move);
    BattleCom_EstimateMoveDamage(&sp70);
    BattleCom_CalcScaledRatioByte(&r0, sp70.damage, sp70.defender->maxHp);
    _bzero(sp68, 8);
    sp68[0] = arg0;
    BattleCom_ScanLegalThreatMoves(sp68);
    BattleCom_InitDamageContext((Fragment79DamageContext *)&sp70, arg0, sp68[3]);
    BattleCom_EstimateMoveDamage(&sp70);
    hp = sp70.damage;
    BattleCom_CalcScaledRatioByte(&r1, sp70.damage, sp70.defender->maxHp);
    BattleCom_PassDebugNameStub((u8 *) sBattleActivePartyMons[arg0] + 0x34, 0);
    if (arg0 * 4) {} // FAKE: orders the arg0 * 4 spill slot
    for (i = 0; i < sBattleTeams[arg0]->pickedCount; i++) {
        ent = &sBattleTeams[arg0]->party[i];
        if (ent->hp != 0) {
            score = 0;
            if (i != own->unk_01) {
                m = move + (u8)i * 0; // FAKE: (u8)i * 0 computes the u8 index first
                BattleCom_SimSwitchSideActiveMon(arg0, i);
                BattleCom_InitDamageContext((Fragment79DamageContext *)&sp70, other, move);
                BattleCom_EstimateMoveDamage(&sp70);
                dmg = sp70.damage * 1.5;
                if (own->unk_03 & 1) {
                    dmg += ent->maxHp >> 3;
                }
                BattleCom_CalcScaledRatioByte(&r2, dmg, ent->maxHp);
                _bzero(sp68, 8);
                sp68[0] = arg0;
                BattleCom_ScanLegalThreatMoves(sp68);
                BattleCom_InitDamageContext((Fragment79DamageContext *)&sp70, arg0, sp68[3]);
                BattleCom_EstimateMoveDamage(&sp70);
                BattleCom_CalcScaledRatioByte(&r3, sp70.damage, sp70.defender->maxHp);
                if (!(dmg < ent->hp)) {
                    score = -200;
                }
                if (m != 0 && r0 > 0 && dmg == 0) {
                    score += Math_NextLcg() % 41 + 40;
                }
                if (r3 >= 0xB3 && r1 < 0x80) {
                    score += Math_NextLcg() % 41;
                    score += 10;
                    if (opp->mon.modifiedSpeed < ent->speed) {
                        score += 20;
                    }
                }
                if (r2 >= 0xB3) {
                    score -= Math_NextLcg() % 41 + 10;
                }
                if (r2 < 0x80 && r0 >= 0xB3) {
                    score += Math_NextLcg() % 41 + 10;
                }
                if (sBattleActivePartyMons[other]->hp < hp) {
                    score -= 0x50;
                }
                if (best_score < score || (score == best_score && (best_idx == -1 || (Math_NextLcg() & 1)))) {
                    best_idx = i;
                    best_score = score;
                }
                BattleCom_PassDebugNameStub((u8 *) ent + 0x34, 0);
            }
        }
    }
    BattleCom_PopSimSnapshot();
    if (best_idx != -1) {
        if (best_score < 0) {
            best_score = 0;
        }
        if (best_score >= 0xDA) {
            best_score = 0xD9;
        }
        sComPredictedSwitchPair[0] = best_idx;
        sComPredictedSwitchPair[1] = best_score;
    }
}

/* mkdraft:BattleCom_PredictOpponentSwitch begin */
// The definition takes a u8 battler index (//@src/fragments/79/fragment79_3B9B80.c),
// but this prototype is s32 so that IDO passes the index through instead of
// masking it with andi at each call site.
extern s32 BattleCom_HasTrainerProfileFlag(s32, u32);
extern s32 BattleCom_PassDebugNameStub(u8 *, s32);

/* Predicts whether the opposing side will switch out this turn and caches target index and likelihood. */
void BattleCom_PredictOpponentSwitch(u8 arg0) {
    // IDO assigns spill slots in declaration order: idx -> 0x20(sp),
    // add -> 0x28(sp), ptr -> 0x1c(sp). Declaring add after ptr moves it to
    // 0x24(sp) and no longer matches.
    s32 idx;
    s32 add;
    u8 **ptr;

    // (1 - arg0) selects the other battler's entry; sBattleTeams is a
    // two-element table (BattleCom_LoadBothTrainerProfiles walks both entries).
    idx = (1 - arg0) & 0xFF;
    add = 0;
    sComPredictedSwitchPair[0] = 0;
    sComPredictedSwitchPair[1] = 0;
    if (BattleCom_HasTrainerProfileFlag(idx, 4) == 0) {
        ptr = &sBattleTeams[arg0];
        if (!(sBattleActiveMons[idx]->subStatus5 & SUBSTATUS5_CANT_ESCAPE) && ((*ptr)[9] >= 2)) {
            BattleCom_EvalOpponentSwitchTarget(arg0);
            if ((sBattleActiveMons[arg0]->subStatus1 & SUBSTATUS1_PERISH_SONG) && (sBattleActiveMons[arg0]->unk_13[4] == 1)) {
                add = 80;
            }
            sComPredictedSwitchPair[1] = (sComPredictedSwitchPair[1] + add >= 0x100) ? 0xFF : sComPredictedSwitchPair[1] + add;
            BattleCom_PassDebugNameStub(sComPredictedSwitchPair[0] * sizeof(BattleMon) + *ptr + 76, 0);
        }
    }
}
/* mkdraft:BattleCom_PredictOpponentSwitch end */

/* Returns pointer to the cached predicted-switch result pair sComPredictedSwitchPair. */
u8 *BattleCom_GetPredictedSwitchPair(void) {
    return sComPredictedSwitchPair;
}

/* Returns the predicted opposing switch-in party slot index from sComPredictedSwitchPair[0]. */
u8 BattleCom_GetPredictedSwitchSlot(void) {
    return sComPredictedSwitchPair[0];
}

/* Returns the predicted opposing switch likelihood score (0..255) from sComPredictedSwitchScore. */
u8 BattleCom_GetPredictedSwitchScore(void) { return sComPredictedSwitchScore; }

/* Rolls and caches a fresh LCG random byte in sComTurnRandomByte for the current COM turn. */
void BattleCom_RollTurnRandomByte(void) {
    sComTurnRandomByte = Math_NextLcg();
}

/* Returns the cached per-turn COM random byte sComTurnRandomByte. */
u8 BattleCom_GetTurnRandomByte(void) { return sComTurnRandomByte; }

// Loads the attack and defense stats for the damage formula: types below 20 use the
// Attack/Defense words at attacker + 0x36 and defender + 0x38, the others the Special
// words at + 0x3C and + 0x3E. Doubles defense when the matching flag in unk_1C[3] is set,
// and applies the held-item doublers checked by species/item byte pairs: Cubone (104) or
// Marowak (105) with Thick Club (118), Pikachu (25) with Light Ball (163), and Ditto (132)
// with Metal Powder (35), which raises defense by half.
void BattleCom_LoadDamageCalcStats(Fragment79DamageContext *arg0) {
    if (arg0->power != 0) {
        if (arg0->type < 20) {
            arg0->attack = arg0->attacker->modifiedAttack;
            arg0->defense = arg0->defender->modifiedDefense;
            if (arg0->unk_1C->unk_03 & 0x10) {
                arg0->defense <<= 1;
            }
            if (arg0->attacker->heldItem == 118 && (arg0->attacker->species == 104 || arg0->attacker->species == 105)) {
                arg0->attack <<= 1;
            }
        } else {
            arg0->attack = arg0->attacker->modifiedSpecialAttack;
            arg0->defense = arg0->defender->modifiedSpecialDefense;
            if (arg0->unk_1C->unk_03 & 8) {
                arg0->defense <<= 1;
            }
            if (arg0->attacker->heldItem == 163 && arg0->attacker->species == 25) {
                arg0->attack <<= 1;
            }
        }
        if (arg0->defender->heldItem == 35 && arg0->defender->species == 132) {
            arg0->defense += arg0->defense >> 1;
        }
        arg0->level = arg0->attacker->level;
    }
}

/* mkdraft:MoveDamage_ComputeBase_fragment79 begin */

/* Computes base Gen 2 move damage from level, power, attack, defense, and type-boosting held items. */
void MoveDamage_ComputeBase_fragment79(void *arg0) {
    Fragment79DamageContext *ctx = arg0;
    if (ctx->power != 0) {
        if (ctx->effect == 7) {
            ctx->defense >>= 1;
        }
        if (ctx->defense == 0) {
            ctx->defense++;
        }
        ctx->damage = (((ctx->level * 2 / 5 + 2) * ctx->power * ctx->attack) / ctx->defense) / 50;
        if (Item_BoostsType(ctx->attacker->heldItem, ctx->type)) {
            ctx->damage *= Item_GetEffectParam(ctx->attacker->heldItem) + 100;
            ctx->damage /= 100;
        }
        if (ctx->damage >= 999) {
            ctx->damage = 996;
        }
        ctx->damage += 2;
    }
}
/* mkdraft:MoveDamage_ComputeBase_fragment79 end */

/* Applies STAB, weather multiplier, SolarBeam rain penalty, and type effectiveness to estimated damage. */
void BattleCom_ApplyStabWeatherAndType(Fragment79DamageContext *arg0) {
    Fragment79DamageContext *ctx = arg0;

    if (ctx->unk_01 == 0xA5) {
        return;
    }
    if (ctx->attacker->type1 == ctx->type || ctx->attacker->type2 == ctx->type) {
        ctx->damage += ctx->damage >> 1;
    }
    BattleDamage_ApplyWeatherModifier(&ctx->damage, ctx->unk_06, ctx->type);
    if (ctx->effect == 0x97 && ctx->unk_06 == 1) {
        ctx->damage >>= 1;
    }
    Type_ApplyEffectiveness(&ctx->damage, ctx->type, ctx->defender->type1, ctx->defender->type2, (ctx->defender->subStatus1 & SUBSTATUS1_IDENTIFIED) != 0);
}

/* Zeroes damage if the defender is type-immune to a fixed-damage, OHKO, or Future Sight move. */
void BattleCom_ApplyFixedMoveImmunity(Fragment79DamageContext *arg0) {
    Fragment79DamageContext *ptr;
    if (arg0->unk_01 == 0xA5) {
        return;
    }
    ptr = arg0;
    if (Type_GetEffectiveness(ptr->type, ptr->defender->type1, ptr->defender->type2,
                       (ptr->defender->subStatus1 & SUBSTATUS1_IDENTIFIED) != 0) == 0) {
        ptr->damage = 0;
    }
}

/* Resolves variable move power/type (Flail, Reversal, Return, Frustration, Present, Magnitude, Hidden Power) and loads stats. */
void BattleCom_ResolveDynamicMovePower(Fragment79DamageContext *arg0) {
    Fragment79DamageContext *state = arg0;

    switch (state->effect) {
        case 99:
            state->power = BattleDamage_ComputeFlailReversalPower(state->attacker->hp,
                                                          state->attacker->maxHp);
            BattleCom_LoadDamageCalcStats(state);
            break;
        case 121:
            BattleCom_LoadDamageCalcStats(state);
            state->power = state->attacker->friendship * 10 / 25;
            break;
        case 122:
            BattleCom_LoadDamageCalcStats(state);
            state->power = 52;
            break;
        case 123:
            BattleCom_LoadDamageCalcStats(state);
            state->power = (-state->attacker->friendship * 10 + 2550) / 25;
            break;
        case 126:
            BattleCom_LoadDamageCalcStats(state);
            state->power = 64;
            break;
        case 135:
            state->type = BattleDamage_CalcHiddenPowerType(state->attacker->dvs);
            state->power = BattleDamage_CalcHiddenPowerPower(state->attacker->dvs);
            BattleCom_LoadDamageCalcStats(state);
            break;
        default:
            BattleCom_LoadDamageCalcStats(state);
            break;
    }
}

// Same code as fragment80's MoveDamage_ApplyEffect_fragment80; GS reads the level at
// 0xC and HP at 0x28 of the Pokemon records, and effect 41 deals the move's power only
// while bit 27 of the word at (sBattleContext + 0x9D4)->0x40 is set (0 damage otherwise).
//@src/fragments/80/fragment80_41A5F0.c
void BattleCom_ComputeEffectDamage(void *arg0) {
    Fragment79DamageContext *ctx = arg0;
    switch (ctx->effect) {
    case 38:
        if (ctx->attacker->level >= ctx->defender->level) {
            ctx->damage = 65535;
        }
        return;
    case 40:
        ctx->damage = ctx->defender->hp >> 1;
        if (!ctx->damage) {
            ctx->damage++;
        }
        return;
    case 41:
        if ((((unk_D_841951F0_9D4 *)sBattleContext->rules))->unk_40_27) {
            ctx->damage = ctx->power;
        } else {
            ctx->damage = 0;
        }
        return;
    case 87:
        ctx->damage = ctx->attacker->level;
        return;
    case 88:
        ctx->damage = ctx->attacker->level * 0.75;
        return;
    default:
        MoveDamage_ComputeBase_fragment79(ctx);
        return;
    }
}

/* Applies type-chart and STAB/weather modifiers unless disabled by COM profile flag unk_00 & 1. */
void BattleCom_ApplyDamageTypeModifiers(Fragment79DamageContext *arg0) {
    Fragment79DamageContext *value;
    value = arg0;
    if (value->unk_00 & 1) {
        return;
    }
    if (value->effect == 0x26 || value->effect == 0x28 || value->effect == 0x29 || value->effect == 0x57 || value->effect == 0x58 || value->effect == 0x94) {
        BattleCom_ApplyFixedMoveImmunity(value);
    } else {
        BattleCom_ApplyStabWeatherAndType(value);
    }
}

/* mkdraft:BattleCom_ApplyPostDamageEffects begin */

/* Applies move-specific post-damage adjustments (Snore, False Swipe, Rollout, Fury Cutter, Fly/Dig/Minimize 2x). */
void BattleCom_ApplyPostDamageEffects(Fragment79DamageContext *arg0) {
    s32 mask;

    if (arg0->unk_00 & 2) {
        return;
    }
    switch (arg0->effect) {
    case 92:
        if ((arg0->attacker->statusCondition & STATUS_SLEEP_MASK) == 0) {
            arg0->damage = 0;
        }
        break;
    case 101:
        if (arg0->damage >= arg0->defender->hp) {
            arg0->damage = arg0->defender->hp - 1;
        }
        break;
    case 117:
        mask = (arg0->attacker->subStatus2 & SUBSTATUS2_CURLED) ? 1 : 0;
        arg0->damage <<= arg0->attacker->unk_1A + mask;
        if (arg0->damage >= 0x10000) {
            arg0->damage = 0xFFFF;
        }
        break;
    case 119:
        if (arg0->attacker->unk_20 != 0) {
            arg0->damage <<= arg0->attacker->unk_20 + 0x1F;
        }
        if (arg0->damage >= 0x10000) {
            arg0->damage = 0xFFFF;
        }
        break;
    case 126:
    case 147:
        if (arg0->defender->subStatus3 & SUBSTATUS3_UNDERGROUND) {
            arg0->damage <<= 1;
            if (arg0->damage >= 0x10000) {
                arg0->damage = 0xFFFF;
            }
        }
        break;
    case 146:
    case 149:
        if (arg0->defender->subStatus3 & SUBSTATUS3_FLYING) {
            arg0->damage <<= 1;
            if (arg0->damage >= 0x10000) {
                arg0->damage = 0xFFFF;
            }
        }
        break;
    case 150:
        if (arg0->defender->minimized != 0) {
            arg0->damage <<= 1;
            if (arg0->damage >= 0x10000) {
                arg0->damage = 0xFFFF;
            }
        }
        break;
    }
}
/* mkdraft:BattleCom_ApplyPostDamageEffects end */

/* Scales estimated damage by 0.93 (average Gen 2 random factor) except for fixed-damage and high-crit moves. */
void BattleCom_ApplyAverageDamageRoll(void *arg0) {
    u8 *value;
    value = arg0;
    if (value[2] == 0x26 || value[2] == 0x28 || value[2] == 0x29 || value[2] == 0x57 || value[2] == 0x58) {
        return;
    }
    if (value[1] == 2 || value[1] == 0xD || value[1] == 0x4B || value[1] == 0x98 || value[1] == 0xA3 || value[1] == 0xB1 || value[1] == 0xEE) {
        return;
    }
    *(s32 *)(value + 0xC) = (s32)((f64)*(s32 *)(value + 0xC) * D_8418B9A0);
}

/* Runs the full COM damage estimation pipeline on an initialized Fragment79DamageContext. */
void BattleCom_EstimateMoveDamage(void *arg0) {
    BattleCom_ResolveDynamicMovePower(arg0);
    BattleCom_ComputeEffectDamage(arg0);
    BattleCom_ApplyDamageTypeModifiers(arg0);
    BattleCom_ApplyAverageDamageRoll(arg0);
    BattleCom_ApplyPostDamageEffects(arg0);
}

/* mkdraft:BattleCom_InitDamageContext begin */
extern s8 Move_GetEffect(u8);
extern s8 Move_GetPower(u8);
extern u8 Move_GetType(u8);

/* Initializes a Fragment79DamageContext for an attacking side and move ID from simulated battle state. */
void BattleCom_InitDamageContext(Fragment79DamageContext *arg0, u8 arg1, u8 arg2) {
    unk_func_84154B0C *records;
    unk_BattleTeam_49C *info;
    u8 *defender;
    unk_D_8419E780 *attacker;
    s32 record_offset;
    s32 negated_offset;

    records = BattleCom_GetSimBattleState();
    info = BattleCom_GetTrainerProfile(arg1);
    _bzero(arg0, 0x20);
    if (info->unk_00 & 1) {
        arg0->unk_00 |= 1;
    }
    arg0->unk_01 = arg2;
    arg0->effect = Move_GetEffect(arg2);
    arg0->power = Move_GetPower(arg2);
    arg0->type = Move_GetType(arg2);
    arg0->unk_06 = records->unk_198;
    // One 0xCC-byte record per side: the attacker at arg1, the defender at
    // 1 - arg1, i.e. -(arg1 * 0xCC) + 0xCC from the base. The typed index gives
    // the attacker pointer a multiply chain separate from the negated one.
    attacker = &records->sides[arg1];
    record_offset = arg1 * 0xCC;
    negated_offset = record_offset * -1;
    defender = (u8 *)records + negated_offset;
    defender += sizeof(unk_D_8419E780);
    arg0->unk_18 = attacker;
    arg0->unk_1C = (unk_D_8419E780 *)defender;
    arg0->attacker = &attacker->mon;
    arg0->defender = &((unk_D_8419E780 *)defender)->mon;
}
/* mkdraft:BattleCom_InitDamageContext end */

/* Checks if a move automatically fails against the defender (Dream Eater on awake target or drain vs Substitute). */
u8 BattleCom_CheckAutoMissCondition(Fragment79AccuracyContext *arg0) {
    if (arg0->effect == 8) {
        if ((arg0->defender->statusCondition & STATUS_SLEEP_MASK) == 0) {
            return 1;
        }
    }
    if (arg0->defender->subStatus4 & SUBSTATUS4_SUBSTITUTE) {
        if (arg0->effect == 3) {
            return 1;
        }
        if (arg0->effect == 8) {
            return 1;
        }
    }
    return 0;
}

/* Checks whether Lock-On/Mind Reader grants guaranteed hit on the defender, excluding ground moves vs Fly. */
s32 BattleCom_CheckLockOnAutoHit(Fragment79AccuracyContext *arg0) {
    unk_func_84154C10 *value;
    value = arg0->defender;
    if (value->subStatus5 & SUBSTATUS5_LOCK_ON) {
        if (value->subStatus3 & SUBSTATUS3_FLYING) {
            if (arg0->move == 0x59 || arg0->move == 0x5A || arg0->move == 0xDE) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
/* Empty padding stub immediately following BattleCom_CheckLockOnAutoHit. */
void func_84149EC8_padding(void) {}

/* Applies Rain (auto-hit) and Sun (50% accuracy) overrides for Thunder (0x57). */
u8 BattleCom_ApplyThunderWeatherAcc(Fragment79AccuracyContext *arg0) {
    if (arg0->move == 0x57) {
        if (arg0->weather == 1) {
            return 1;
        }
        if (arg0->weather == 2) {
            arg0->accuracy = 0x80;
        }
    }
    return 0;
}

extern void func_84124410(u8 *, u8, u8, u8 *);
/* Applies attacker accuracy stage and defender evasion stage multipliers unless defender is Foresighted. */
void BattleCom_ApplyAccuracyStages(Fragment79AccuracyContext *arg0) {
    unk_func_84154C10 *value = arg0->defender;
    if (!(value->subStatus1 & SUBSTATUS1_IDENTIFIED)) {
        func_84124410(&arg0->accuracy, arg0->attacker->statStages[5], value->statStages[6], arg0);
    }
}

/* mkdraft:BattleCom_ComputeEffectiveAccuracy begin */

/* Computes final effective move accuracy including auto-miss, Lock-On, Thunder weather, Swift, Snore, stages, and BrightPowder. */
void BattleCom_ComputeEffectiveAccuracy(Fragment79AccuracyContext *arg0) {
    s32 temp_v0_2;
    s32 temp_v1;
    u8 temp_v1_2;
    unk_func_84154C10 *temp_v0;

    if (BattleCom_CheckAutoMissCondition(arg0) != 0) {
        arg0->accuracy = 0;
        return;
    }
    if (BattleCom_CheckLockOnAutoHit(arg0) != 0) {
        arg0->accuracy = 0xFF;
        return;
    }
    if (BattleCom_ApplyThunderWeatherAcc(arg0) != 0) {
        arg0->accuracy = 0xFF;
        return;
    }
    temp_v0 = arg0->attacker;
    if (temp_v0->subStatus4 & SUBSTATUS4_X_ACCURACY) {
        arg0->accuracy = 0xFF;
        return;
    }
    temp_v1 = arg0->effect;
    if (temp_v1 == 0x11) {
        arg0->accuracy = 0xFF;
        return;
    }
    if (temp_v1 == 0x5C) {
        if (!(temp_v0->statusCondition & STATUS_SLEEP_MASK)) {
            arg0->accuracy = 0;
            return;
        }
    }
    BattleCom_ApplyAccuracyStages(arg0);
    if (Item_GetEffect(arg0->defender->heldItem) == 0x4D) {
        temp_v0_2 = Item_GetEffectParam(arg0->defender->heldItem);
        temp_v1_2 = arg0->accuracy;
        if ((s32)temp_v1_2 >= temp_v0_2) {
            arg0->accuracy = (temp_v1_2 - temp_v0_2) & 0xFF;
        } else {
            arg0->accuracy = 0;
        }
    }
}
/* mkdraft:BattleCom_ComputeEffectiveAccuracy end */

extern u8 Move_GetType(u8);
extern s32 BattleCom_GetSimTypeEffectiveness(unk_func_84154C10 *, u8);
/* Computes OHKO move accuracy from level difference and type immunity. */
void BattleCom_CalcOhkoMoveAccuracy(u8 *arg0) {
    s32 difference;
    s32 result;
    difference = (*(u8 **)(arg0 + 4))[0xC] - (*(u8 **)(arg0 + 8))[0xC];
    result = BattleCom_GetSimTypeEffectiveness(*(u8 **)(arg0 + 8), Move_GetType(arg0[0]));
    if (result != 0 && difference >= 0) {
        arg0[2] += difference * 2;
    } else {
        arg0[2] = 0;
    }
}

/* Runs full COM move accuracy evaluation, applying OHKO level scaling before general accuracy modifiers. */
void BattleCom_EvaluateMoveAccuracy(u8 *arg0) {
    if (arg0[1] == 0x26) {
        BattleCom_CalcOhkoMoveAccuracy(arg0);
    }
    BattleCom_ComputeEffectiveAccuracy(arg0);
}

/* mkdraft:BattleCom_InitAccuracyContext begin */
extern s8 Move_GetEffect(u8);
extern s8 Move_GetAccuracy(u8);

/* Initializes a COM accuracy-calculation context for an attacking side and move ID. */
void BattleCom_InitAccuracyContext(Fragment79AccuracyContext *arg0, unsigned char arg1, u8 arg2)
{
  unk_func_84154B0C *sp24;
  int new_var2;
  unsigned char new_var;
  sp24 = BattleCom_GetSimBattleState();
  _bzero(arg0, 0xC);
  arg0->move = arg2;
  new_var = arg1;
  arg0->effect = Move_GetEffect(arg2);
  arg0->accuracy = Move_GetAccuracy(arg2);
  arg0->weather = sp24->unk_198;
  new_var2 = new_var * 0xCC;
  arg0->attacker = (unk_func_84154C10 *)(((u8 *)sp24 + new_var2) + 8);
  arg0->defender = (unk_func_84154C10 *)(((u8 *)sp24 + ((s32) arg1) * (-((0, 0xCC)))) + ((0, 0xD4)));
}
/* mkdraft:BattleCom_InitAccuracyContext end */

/* Returns COM offensive damage-benefit scoring weight sComOffenseScoreWeight (0x62). */
u8 BattleCom_GetOffenseScoreWeight(void) { return sComOffenseScoreWeight; }

/* Returns COM incoming-damage penalty scoring weight sComDefenseScoreWeight (0x3A). */
u8 BattleCom_GetDefenseScoreWeight(void) {
    return sComDefenseScoreWeight;
}

/* mkdraft:BattleCom_CalcEvasionStayBonus begin */
u16 BattleCom_GetSwitchBaseWeight(void) { return sComSwitchBaseWeight; }

/* Returns COM primary status-infliction scoring weight sComMajorStatusWeight (0x26). */
u8 BattleCom_GetMajorStatusWeight(void) {
    return sComMajorStatusWeight;
}

/* Returns COM stat-stage scoring weight sComStatStageWeights[stage] ({3,3,2,3,3,5,5}). */
u8 BattleCom_GetStatStageWeight(u8 arg0) {
    return sComStatStageWeights[arg0];
}

/* Returns COM flinch-effect scoring weight sComFlinchScoreWeight (0x24). */
u8 BattleCom_GetFlinchScoreWeight(void) {
    return sComFlinchScoreWeight;
}

/* Returns unused COM scoring weight constant sComUnusedScoreWeight (0x30); unreferenced by any caller. */
u8 func_8414A294(void) {
    return sComUnusedScoreWeight;
}

/* Returns COM volatile-status scoring weight sComVolatileStatusWeight (0x30). */
u8 BattleCom_GetVolatileStatusWeight(void) {
    return sComVolatileStatusWeight;
}

/* Returns COM secondary/field utility effect scoring weight sComUtilityEffectWeight (0x30). */
u8 BattleCom_GetUtilityEffectWeight(void) {
    return sComUtilityEffectWeight;
}

/* Returns COM weather-move scoring weight sComWeatherScoreWeight (0x26). */
u8 BattleCom_GetWeatherScoreWeight(void) {
    return sComWeatherScoreWeight;
}

/* Returns COM move-synergy combo bonus weight sComMoveComboWeight (0x14). */
u8 BattleCom_GetMoveComboWeight(void) {
    return sComMoveComboWeight;
}

/* Returns COM Spite/Future Sight effect scoring weight sComDelayedMoveWeight (0x12). */
u8 BattleCom_GetDelayedMoveWeight(void) {
    return sComDelayedMoveWeight;
}

/* Returns COM HP-recovery move bonus weight sComRecoveryBonusWeight (0x0A). */
u8 BattleCom_GetRecoveryBonusWeight(void) {
    return sComRecoveryBonusWeight;
}
