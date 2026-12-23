#include "global.h"
#include "fragment79.h"
#include "638E0.h"
#include "36300.h"
#include "4420.h"
extern void _bzero(BattleMonRuntime *, s32);

extern void _bcopy(void *, void *, s32);

// Copies the 0x44-byte record arg1 (1-based) of D_15833A0 into this side's
// block at +0x49C, after clearing it.  arg1 == 0xFF leaves the block alone,
// arg1 == 0 only clears it.
void BattleCom_LoadTrainerProfile(arg0, arg1)
    u8 arg0;
    u8 arg1;
{
    u8 *buf;
    u8 *end;
    u8 scratch[0x4C];
    u32 idx = arg1;

    buf = (u8 *)((u32)scratch & ~7U);
    if (arg1 != 0xFF) {
        _bzero(&sBattleTeams[arg0]->unk_49C, 0x44);
        if (arg1 != 0) {
            Dma_ReadRomChunks(buf, (end = D_15833A0 + idx * 0x44) - 0x44, end, 0);
            _bcopy(buf, &sBattleTeams[arg0]->unk_49C, 0x44);
        }
    }
}

/* Returns pointer to side arg0's 0x44-byte COM trainer profile block. */
unk_BattleTeam_49C *BattleCom_GetTrainerProfile(u8 arg0) {
    return &sBattleTeams[arg0]->unk_49C;
}

/* mkdraft:BattleCom_SimulateAllCandidates begin */
s32 BattleCom_HasTrainerProfileFlag(u8 arg0, u32 arg1) {
    return (sBattleTeams[arg0]->unk_49C.unk_00 & arg1) != 0;
}

/* Loads COM trainer profiles for both battle sides using each team's comProfileId. */
void BattleCom_LoadBothTrainerProfiles(void) {
    s32 i;
    BattleTeam **p;
    p = sBattleTeams;
    i = 0;
    do {
        BattleCom_LoadTrainerProfile(i, (*p)->comProfileId);
        i++;
        p++;
    } while (i != 2);
}

/* Resets a candidate plan record's score fields and two branch slots for a stay-in move. */
void BattleCom_ResetStayPlanRecord(unk_D_8419D7C0 *arg0, u8 arg1, u8 arg2) {
    s32 i;
    Frag79Entry *var_s0;
    Frag79Entry *temp_s2;

    arg0->unk_10 = 0;
    arg0->unk_14 = 0;
    arg0->unk_18 = 0;
    arg0->unk_0C = 0;
    arg0->unk_1C = 0;
    arg0->unk_20 = 0;
    arg0->unk_24 = 0x80000000;
    var_s0 = arg0->unk_28;
    i = 0;
    do {
        temp_s2 = var_s0;
        _bzero(var_s0, sizeof(Frag79Entry));
        i += 0x40;
        var_s0++;
        temp_s2->eval.moves[arg1] = arg2;
    } while (i != 0x80);
}

/* Resets a candidate plan record's score fields and two branch slots for a switch-in plus follow-up move. */
void BattleCom_ResetSwitchPlanRecord(unk_D_8419D7C0 *arg0, u8 arg1, u8 arg2, u8 arg3) {
    s32 i;
    Frag79Entry *var_s0;
    Frag79Entry *temp_s2;

    arg0->unk_10 = 0;
    arg0->unk_14 = 0;
    arg0->unk_18 = 0;
    arg0->unk_0C = 0;
    arg0->unk_1C = 0;
    arg0->unk_20 = 0;
    arg0->unk_24 = 0x80000000;
    var_s0 = arg0->unk_28;
    i = 0;
    do {
        temp_s2 = var_s0;
        _bzero(var_s0, sizeof(Frag79Entry));
        i += 0x40;
        var_s0++;
        temp_s2->unk02[arg1] = arg2;
        temp_s2->eval.moves[arg1] = arg3;
    } while (i != 0x80);
}

/* Aggregates simulated turn branch outcomes into KO odds, expected damages, and weighted damage/effect scores. */
void BattleCom_AggregatePlanBranches(unk_D_8419D7C0 *rec, u8 side) {
    unk_BattleTeam_49C *fp;
    s32 i;
    Frag79Entry *ent;
    Frag79Eval *sub;
    u8 other;
    s32 v;
    s32 v0, v1;
    s32 r0, r1, r2, r3;
    f32 f;
    s32 sum160;
    s32 sum15C;
    s32 adj;
    u16 hp[2];
    u16 hq[2];
    u16 hr[2];
    u16 hs[2];
    u8 a144[4];
    u8 a140[4];
    u8 a13C[4];
    u8 a138[4];
    u8 a134[4];
    s32 flag;
    s32 pad;
    f32 A[2];
    f32 B[2];
    s32 pad2[3];

    fp = BattleCom_GetTrainerProfile(side);
    rec->unk_10 = 0;
    rec->unk_14 = 0;
    rec->unk_02[0] = 0;
    rec->unk_02[1] = 0;
    sum160 = 0;
    sum15C = 0;
    flag = 0;
    adj = (fp->unk_05 - 0x80) * 0.6;
    other = 1 - side;
    for (i = 0; i < rec->unk_01; i++) {
        ent = &rec->unk_28[i];
        sub = &ent->eval;
        hp[side] = sBattleTeams[side]->party[ent->unk02[side]].hp;
        hp[other] = sBattleTeams[other]->party[ent->unk02[other]].hp;
        hq[side] = sBattleTeams[side]->party[ent->unk02[side]].maxHp;
        hq[other] = sBattleTeams[other]->party[ent->unk02[other]].maxHp;
        hr[side] = sBattleActiveMons[side]->substituteHp;
        hr[other] = sBattleActiveMons[other]->substituteHp;

        hs[side] = ((hp[other] < rec->unk_28[i].eval.unk0A[side]) ? hp[other] : sub->unk0A[side]) + ((hr[other] < sub->unk16[side]) ? hr[other] : sub->unk16[side]);
        hs[other] = ((hp[side] < sub->unk0A[other]) ? hp[side] : sub->unk0A[other]) + ((hr[side] < sub->unk16[other]) ? hr[side] : sub->unk16[other]);

        BattleCom_CalcScaledRatioByte(&a144[side], hs[side], hp[other]);
        BattleCom_CalcScaledRatioByte(&a144[other], hs[other], hq[side]);
        BattleCom_CalcScaledRatioByte(&a140[side], sub->unk12[side], hq[side]);
        BattleCom_CalcScaledRatioByte(&a140[other], sub->unk12[other], hq[other]);
        BattleCom_CalcScaledRatioByte(&a13C[side], sub->unk1A[side], hp[side]);
        BattleCom_CalcScaledRatioByte(&a13C[other], sub->unk1A[other], hp[other]);
        BattleCom_CalcScaledRatioByte(&a138[side], sub->unk1E[side], hp[side]);
        BattleCom_CalcScaledRatioByte(&a138[other], sub->unk1E[other], hp[other]);
        BattleCom_CalcScaledRatioByte(&a134[side], sub->unk22[side], hp[side]);
        BattleCom_CalcScaledRatioByte(&a134[other], sub->unk22[other], hp[other]);

        if (sub->unk06[side] + adj > 255) {
            sub->unk06[side] = 255;
        }
        if (sub->unk06[side] + adj < 0) {
            sub->unk06[side] = 0;
        }
        if (sub->unk06[other] - adj > 255) {
            sub->unk06[other] = 255;
        }
        if (sub->unk06[other] - adj < 0) {
            sub->unk06[other] = 0;
        }

        f = ent->unk00 / 255.0f;
        A[0] = sub->unk04[0] / 255.0f;
        A[1] = sub->unk04[1] / 255.0f;
        B[0] = sub->unk06[0] / 255.0f;
        B[1] = sub->unk06[1] / 255.0f;

        if (sub->unk0A[0] >= hp[1]) {
            rec->unk_02[0] = A[0] * sub->unk06[0] * f;
        }
        if (sub->unk0A[1] >= hp[0]) {
            rec->unk_02[1] = A[1] * sub->unk06[1] * f;
        }
        if (Move_GetEffect(sub->moves[0]) == 7) {
            rec->unk_02[1] = 0xFF;
        }
        if (Move_GetEffect(sub->moves[1]) == 7) {
            rec->unk_02[0] = 0xFF;
        }

        if (!(ent->unk01 & 4) && sub->unk04[side] > 0) {
            if (sub->unk0A[side] > 0) {
                flag = 1;
            }
            if (sub->unk16[side] > 0) {
                flag = 1;
            }
            if (sub->flags & 2) {
                flag = 1;
            }
        }

        v0 = ((sub->unk0A[side] + sub->unk16[side]) * A[side]) * sub->unk06[side];
        v1 = ((sub->unk0A[other] + sub->unk16[other]) * A[other]) * sub->unk06[other];
        sum160 += v0 * f;
        sum15C += v1 * f;

        v0 = a144[side] * B[side];
        v1 = (a13C[side] - a140[side]) * B[side];
        v1 += a138[side] * (1.0 - B[side]);
        r0 = A[side] * v0;
        r1 = v1 * A[side] + a134[side];
        r2 = v0;
        r3 = v1;
        v1 = a144[other] * B[other];
        v0 = (a13C[other] - a140[other]) * B[other];
        v0 += a138[other] * (1.0 - B[other]);
        r0 += v0 * A[other];
        r1 += v1 * A[other];
        r2 += v0 * A[other];
        r3 += v1 * A[other];

        r0 *= BattleCom_GetOffenseScoreWeight();
        r1 *= BattleCom_GetDefenseScoreWeight();
        r2 *= BattleCom_GetOffenseScoreWeight();
        r3 *= BattleCom_GetDefenseScoreWeight();
        if (ent->unk01 & 1) {
            r1 <<= 2;
        }
        if (BattleCom_GetSimActiveMon(other)->subStatus5 & SUBSTATUS5_DESTINY_BOND) {
            r0 >>= 2;
        }
        if ((rec->unk_00 & 2) && !(rec->unk_00 & 4)) {
            r0 = r0 * sBattleActivePartyMons[side]->hp / sBattleActivePartyMons[side]->maxHp;
            r2 = r2 * sBattleActivePartyMons[side]->hp / sBattleActivePartyMons[side]->maxHp;
        }
        sub->unk2C[side] = r0;
        sub->unk2C[other] = r1;
        rec->unk_10 += r0 * f * fp->unk_08 + sub->unk0A[side] + sub->unk16[side];
        rec->unk_10 -= r1 * f * fp->unk_09;
        rec->unk_1C += r2 * f * fp->unk_08 + sub->unk0A[side] + sub->unk16[side];
        rec->unk_1C -= r3 * f * fp->unk_09;

        v1 = sub->unk34[side] * f;
        if (rec->unk_00 & 2) {
            v1 = fp->unk_07 * v1 / 0x9F6;
        }
        v0 = v1;
        v1 = (v1 * A[side]) * B[side];
        v0 = B[side] * v0;
        rec->unk_14 += v1 * fp->unk_0A;
        rec->unk_20 += v0 * fp->unk_0A;
    }
    rec->unk_06 = sum160 / 255;
    rec->unk_08 = sum15C / 255;
    if (flag == 0) {
        rec->unk_00 |= 0x10;
    }
}

/* mkdraft:BattleCom_SimulateAllCandidates begin */
extern s32 BattleCom_HasTrainerProfileFlag(u8, u32);

// 0x58-byte record stride: the target indexes the same base with a
// /4 quotient (record) and a %4 remainder (byte within the record).

/* Predicts opponent switching and simulates all valid stay-in and switch candidates in sComCandidatePlans[0..23]. */
void BattleCom_SimulateAllCandidates(void)
{
  s32 temp_v0;
  s32 var_s2;
  unk_D_8419D7C0 *var_s0;
  TeamRecord *temp_t0;
  u8 **slot;
  temp_v0 = BattleCom_GetDecidingSide();
  if (BattleCom_HasTrainerProfileFlag((u8) temp_v0, 4) == 0)
  {
    BattleCom_PredictOpponentSwitch(1 - temp_v0);
  }
  // The side's record pointer is re-read on every pass; the calls below can replace it.
  slot = &sBattleTeams[temp_v0];
  // Comma init/incr keeps both walkers in one for-clause; this is what lets the
  // loop-invariant &sBattleTeams / &sBattleActiveMons bases materialize before the
  // var_s0 / var_s2 initializations in the target's prologue.
  for (var_s0 = sComCandidatePlans, var_s2 = 0; var_s2 != 0x18; var_s2++, var_s0++)
  {
    if (var_s0->unk_00 & 1)
    {
      temp_t0 = *slot;
      if ((var_s2 / 4) == temp_t0->unk00[10])
      {
        if ((sBattleActiveMons[temp_v0]->pp[var_s2 % 4] & 0x3F) > 0)
        {
          BattleCom_ResetStayPlanRecord(var_s0, temp_v0, sBattleActiveMons[temp_v0]->moves[var_s2 % 4]);
        }
        else
        {
          BattleCom_ResetStayPlanRecord(var_s0, temp_v0, 0xA5);
        }
        BattleCom_SimulateStayCandidate(var_s0);
        BattleCom_AggregatePlanBranches(var_s0, temp_v0);
      }
      else
      {
        BattleCom_ResetSwitchPlanRecord(var_s0, temp_v0, var_s2 / 4, temp_t0[var_s2 / 4].unk00[var_s2 % 4 + 26]);
        if ((BattleCom_HasTrainerProfileFlag(temp_v0, 2) == 0) || (BattleCom_HasCandidateFlag(var_s2, 4) != 0))
        {
          BattleCom_SimulateSwitchCandidate(var_s0);
          BattleCom_AggregatePlanBranches(var_s0, temp_v0);
        }
      }
    }
  }
}
/* mkdraft:BattleCom_SimulateAllCandidates end */

// sComCandidatePlans holds 24 0xA8-byte records; BattleCom_ClearCandidatePlans clears all 0xFC0 bytes.
void BattleCom_ApplyAllEffectAdjustments(void) {
    s32 var_s1;
    s32 i;
    unk_D_8419D7C0 *entry;

    var_s1 = BattleCom_GetDecidingSide();
    for (i = 0; i < 24; i++) {
        entry = &sComCandidatePlans[i];
        if (entry->unk_00 & 1) {
            if (!(entry->unk_00 & 2) || BattleCom_HasTrainerProfileFlag(var_s1, 2) == 0) {
                BattleCom_AdjustCandidateByEffect(entry);
            }
        }
    }
}

extern u32 BattleCom_GetSwitchBaseWeight(void);
/* Computes a stay-in score bias for the active Pokemon's Freeze, Sleep, or Toxic counter status. */
s32 BattleCom_CalcStatusStayBias(u8 side) {
    s32 result;

    result = 0;
    if (sBattleActivePartyMons[side]->statusCondition & STATUS_FREEZE) {
        result = BattleCom_GetSwitchBaseWeight() * 255;
    } else if (sBattleActivePartyMons[side]->statusCondition & STATUS_SLEEP_MASK) {
        result = BattleCom_GetSwitchBaseWeight() * 128;
    } else if (sBattleActivePartyMons[side]->statusCondition & STATUS_POISON) {
        if (sBattleActiveMons[side]->subStatus5 & SUBSTATUS5_TOXIC) {
            result = -(sBattleActiveMons[side]->unk_13[1] * BattleCom_GetSwitchBaseWeight() * 32);
        }
    }
    return result;
}

extern u32 BattleCom_GetSwitchBaseWeight(void);
/* Computes a stay-in score adjustment based on Perish Song countdown and Mean Look trapping. */
s32 BattleCom_CalcPerishSongStayBias(u8 side) {
    u8 other;
    s32 result = 0;

    if (sBattleActiveMons[side]->subStatus1 & SUBSTATUS1_PERISH_SONG) {
        if ((sBattleActiveMons[side]->subStatus5 & SUBSTATUS5_CANT_ESCAPE) && (sBattleActiveMons[other = 1 - side]->subStatus1 & SUBSTATUS1_PERISH_SONG)) {
            if (sBattleActiveMons[side]->unk_13[4] == 1) {
                result = -(BattleCom_GetSwitchBaseWeight() << 9);
            } else {
                result = BattleCom_GetSwitchBaseWeight() << 9;
            }
        } else {
            result = -((4 - sBattleActiveMons[side]->unk_13[4]) * (BattleCom_GetSwitchBaseWeight() << 7));
        }
    }
    return result;
}

/* mkdraft:BattleCom_CalcEvasionStayBonus begin */
extern u32 BattleCom_GetSwitchBaseWeight(void);

/* Computes a stay-in bonus proportional to positive evasion boosts so COM keeps evasion setups. */
s32 BattleCom_CalcEvasionStayBonus(u8 arg0) {
    u32 factor;
    s32 ret;

    ret = 0;
    if (sBattleActiveMons[arg0]->statStages[6] >= 8) {
        factor = BattleCom_GetSwitchBaseWeight();
        ret = ((sBattleActiveMons[arg0]->statStages[6] << 6) - 0x1C0) * factor;
    }
    return ret;
}
/* mkdraft:BattleCom_CalcEvasionStayBonus end */

/* Adds KO-finish, switch-safety, and active-status/Perish/evasion stay-in adjustments to unk_0C of all candidates. */
void BattleCom_ScoreSwitchAndStayBiases(void) {
    s32 side;
    BattleTeam *party;
    unk_D_8419D7C0 *e;
    s32 i;
    s32 val;
    u8 dmg;
    u8 best;
    u8 inv;
    u8 hp;
    s32 lo;
    BattleMon *mon;
    s32 a;
    u8 b;

    side = BattleCom_GetDecidingSide();
    best = 0xFF;
    inv = 0xFF - BattleCom_GetTrainerProfile(side)->unk_06;
    party = sBattleTeams[side];
    lo = party->activePartyIndex * 4;
    for (i = lo; i < lo + 4; i++) {
        e = &sComCandidatePlans[i];
        if (e->unk_00 & 1) {
            BattleCom_CalcScaledRatioByte(&dmg, e->unk_08, sBattleActivePartyMons[side]->maxHp);
            if (dmg < best) {
                best = dmg;
            }
            e->unk_0C += (inv * e->unk_02[side] * (s32)BattleCom_GetSwitchBaseWeight()) / 0xFF;
        }
    }
    party = sBattleTeams[side];
    hp = (sBattleActivePartyMons[side]->hp * 0xFF) / sBattleActivePartyMons[side]->maxHp;
    for (i = 0; i < party->pickedCount * 4; i++) {
        e = &sComCandidatePlans[i];
        if ((i & 3) == 0) {
            val = 0x80000000;
        }
        if (e->unk_00 & 1) {
            if (val == 0x80000000) {
                val = (i / 4) * sizeof(BattleMon);
                if (e->unk_00 & 2) {
                    mon = (BattleMon *)((u8 *)party + val); mon = (BattleMon *)((u8 *)mon + 0x18);
                    party = sBattleTeams[side];
                    BattleCom_CalcScaledRatioByte(&dmg, e->unk_08, mon->maxHp);
                    do {
                        b = (mon->hp * 0xFF) / mon->maxHp;
                        val = BattleCom_GetSwitchBaseWeight();
                    } while (0);
                    val = (best - dmg - inv - 0x7F) * val;

                    val = ((0xFF - hp) / 128) * val * ((0xFF - b) / 64);
                    party = sBattleTeams[side];
                } else {
                    val = BattleCom_CalcStatusStayBias(side);
                    val += BattleCom_CalcPerishSongStayBias(side);
                    val += BattleCom_CalcEvasionStayBonus(side);
                    party = sBattleTeams[side];
                }

            }
            e->unk_0C += val;
        }
    }
}

/* Sums all four component scores (unk_10 + unk_14 + unk_0C + unk_18) into final score unk_24 for valid candidates. */
void BattleCom_FinalizeCandidateScores(void) {
    s32 i;
    unk_D_8419D7C0 *entry;

    BattleCom_GetTrainerProfile(BattleCom_GetDecidingSide());
    for (i = 0; i < 24; i++) {
        entry = &sComCandidatePlans[i];
        if (entry->unk_00 & 1) {
            entry->unk_24 = entry->unk_10 + entry->unk_14 + entry->unk_0C + entry->unk_18;
        }
    }
}

/* Runs all four COM candidate evaluation stages in sequence. */
void BattleCom_EvaluateAllCandidates(void) {
    BattleCom_SimulateAllCandidates();
    BattleCom_ApplyAllEffectAdjustments();
    BattleCom_ScoreSwitchAndStayBiases();
    BattleCom_FinalizeCandidateScores();
}

/* Zeroes all 24 candidate action plan records in sComCandidatePlans. */
void BattleCom_ClearCandidatePlans(void) {
    _bzero(sComCandidatePlans, 24 * sizeof(unk_D_8419D7C0));
}

/* Checks whether a move is permitted when the side has only one remaining Pokemon (blocks self-sacrifice moves). */
s32 BattleCom_IsMoveAllowedOnLastMon(u8 arg0, u8 arg1) {
    u8 temp_v0;

    temp_v0 = Move_GetEffect(arg1);
    if (sBattleTeams[arg0]->unk_009 < 2) {
        if (temp_v0 == 7) return 0;
        if (temp_v0 == 0x62) return 0;
        if (temp_v0 == 0x72) return 0;
    }
    return 1;
}

/* Checks whether active move slot 0..3 can legally be chosen this turn. */
s32 BattleCom_IsActiveMoveSelectable(u8 side, u8 slot) {
    s32 status;
    BattleMonRuntime *mon;
    u8 *move;

    status = Battle_HasMoveWithPp(side);
    if (sSideSelectionStates[side].rootMenuKind == 5) {
        return 0;
    }
    mon = sBattleActiveMons[side];
    move = (u8 *)((u32)mon + slot);
    if (move[5] == 0) {
        return 0;
    }
    if (move[9] == 0 && status != 0) {
        return 0;
    }
    if (move[5] == mon[0].disabledMove) {
        return 0;
    }
    return 1;
}

/* mkdraft:BattleCom_IsSwitchCandidateSelectable begin */

// Selectability test for one party slot of side arg0. Returns 0 when the side is
// in state 2, when arg1 is outside the party (bound test against party[8]), when
// the slot's u16 at 0x3E is zero, or when byte 0x1A + arg2 of its 0x58-byte
// record is zero. Unless the side is in state 5, the choice is also rejected by
// slot 1 of the sBattleActiveMon1 record table carrying flag 0x80 in byte 0x11, by
// sBattleActiveMons[arg0][27] being nonzero, and by BattleCom_HasTrainerProfileFlag(arg0, 2) being
// nonzero.

/* Checks whether switching to party slot arg1 with follow-up move arg2 is legal for side arg0. */
s32 BattleCom_IsSwitchCandidateSelectable(u8 arg0, u8 arg1, u8 arg2) {
    BattleTeam *side;

    if (sSideSelectionStates[arg0].rootMenuKind == 2) {
        return 0;
    }
    side = ((BattleTeam **)sBattleTeams)[arg0];
    if (arg1 >= side->pickedCount) {
        return 0;
    }
    if (side->party[arg1].hp == 0) {
        return 0;
    }
    if (side->party[arg1].moves[arg2] == 0) {
        return 0;
    }
    if (sSideSelectionStates[arg0].rootMenuKind != 5) {
        if (sBattleActiveMons[1 - arg0]->subStatus5 & SUBSTATUS5_CANT_ESCAPE) {
            return 0;
        }
        if (sBattleActiveMons[arg0]->unk_1B > 0) {
            return 0;
        }
        if (BattleCom_HasTrainerProfileFlag(arg0, 2) != 0) {
            return 0;
        }
    }
    return 1;
}
/* mkdraft:BattleCom_IsSwitchCandidateSelectable end */


/* Populates validity and switch/forced-switch flags across all 24 candidate slots in sComCandidatePlans. */
void BattleCom_MarkValidCandidates(void)
{
  u8 target_state;
  s32 num_moves;
  s32 row_size;
  s32 sp48;
  s32 sp44;
  s32 i;
  s32 flag;
  s32 idx;
  unk_D_8419D7C0 *p;
  target_state = 5;
  num_moves = 4;
  row_size = 24;
  sp48 = BattleCom_GetDecidingSide();
  sp44 = 1 - sp48;
  flag = 1;
  for (i = 0; i < 0x18; i++) {
    p = &sComCandidatePlans[i];
    p->unk_00 = 0;
    idx = i / num_moves;
    if (idx == sBattleTeams[sp48]->activePartyIndex)
    {
      if (BattleCom_IsActiveMoveSelectable(sp48, i % num_moves) && BattleCom_IsMoveAllowedOnLastMon(sp48, i % num_moves))
      {
        flag = 0;
        p->unk_00 |= 1;
      }
    }
    else
      if (BattleCom_IsSwitchCandidateSelectable(sp48, idx, i % num_moves))
    {
      flag = 0;
      p->unk_00 |= 3;
      if (sSideSelectionStates[sp48].rootMenuKind == target_state)
      {
        p->unk_00 |= 4;
        if (sSideSelectionStates[sp44].rootMenuKind == target_state)
        {
          p->unk_00 |= 8;
        }
      }
    }
  }

  if (flag != 0)
  {
    for (i = 0; i != 0x18; i++)
    {
      idx = i / num_moves;
      if ((idx == sBattleTeams[sp48]->activePartyIndex) && BattleCom_IsActiveMoveSelectable(sp48, i % num_moves))
      {
        p = &sComCandidatePlans[i];
        p->unk_00 |= 1;
      }
    }
  }
}

/* mkdraft:BattleCom_PickRandomActiveMove begin */

/* Selects a random valid non-switch active move candidate, preferring non-deprioritized (flag 0x10 clear) moves. */
u8 BattleCom_PickRandomActiveMove(void) {
    s32 i;
    s32 best;
    u32 bestVal;
    unk_D_8419D7C0 *entry;

    best = -1;
    bestVal = 0;
    entry = sComCandidatePlans;
    for (i = 0; i != 24; i++, entry++) {
        u8 flag = entry->unk_00;
        if ((flag & 1) != 0 && (flag & 2) == 0) {
            if ((flag & 0x10) == 0) {
                u32 val = Math_NextLcg();
                if (bestVal < val) {
                    bestVal = val;
                    best = i;
                } else if (bestVal == val) {
                    if (best == -1 || (Math_NextLcg() & 1) != 0) {
                        best = i;
                    }
                }
            } else {
                if (best == -1) {
                    best = i;
                }
            }
        }
    }
    if (best < 0) {
        best = 0;
    }
    return best;
}
/* mkdraft:BattleCom_PickRandomActiveMove end */

/* mkdraft:BattleCom_CommitBestCommand begin */
extern s32 BattleCom_PassDebugNameStub(s32, s32);

// Chooses this side's command for the turn and stores it in sSideSelectionStates[side].
// Two scans over the 24 sComCandidatePlans records keep the highest priority entry
// (record word 0x24) among records with and without flag bit 0x10; the
// non-0x10 pick is preferred, with the 0x10 pick used when none qualified.

/* Selects the winning move or switch candidate from sComCandidatePlans and writes COM menu commands to sSideSelectionStates. */
void BattleCom_CommitBestCommand(void) {
    s32 num_entries;
    s32 entry_size;
    s32 no_index;
    s32 lowest_score;
    s32 moves_per_slot;
    s32 side;
    s32 side_offset;
    s32 party_slot;
    s32 move_slot;
    s32 base_index;
    s32 i;
    s32 best_value;
    s32 best_value_flag10;
    s32 best_index_flag10;
    s32 best_index;
    BattleTeam **record_ptr;
    BattleTeam *record;
    unk_D_8419D7C0 *entry;
    u8 flag;
    s32 roll;
    num_entries = 24;
    entry_size = 0xA8;
    no_index = -1;
    lowest_score = 0x80000000;
    moves_per_slot = 4;
    best_value = lowest_score;
    best_value_flag10 = lowest_score;
    best_index = no_index;
    best_index_flag10 = no_index;
    side = BattleCom_GetDecidingSide();
    entry = sComCandidatePlans;
    i = 0;
    for (;;) {
        flag = entry->unk_00;
        if (flag & 1) {
            if (flag & 0x10) {
                if (best_value_flag10 < entry->unk_24) {
                    goto accept_entry_flag10;
                }
                if (best_value_flag10 != entry->unk_24) {
                    goto skip_entry_flag10;
                }
                if (best_index_flag10 == no_index) {
                    goto accept_entry_flag10;
                }
                if (!(Math_NextLcg() & 1)) {
                    goto skip_entry_flag10;
                }
                accept_entry_flag10:
                best_value_flag10 = entry->unk_24;

                best_index_flag10 = i;
                skip_entry_flag10:
                ;
            } else {
                if (best_value < entry->unk_24) {
                    goto accept_entry;
                }
                if (best_value != entry->unk_24) {
                    goto skip_entry;
                }
                if (best_index == no_index) {
                    goto accept_entry;
                }
                if (!(Math_NextLcg() & 1)) {
                    goto skip_entry;
                }
                accept_entry:
                best_value = entry->unk_24;

                best_index = i;
                skip_entry:
                ;
            }
        }
        i += 1;
        entry++;
        if (i < num_entries) { continue; }
        break;
    }
    if ((best_index == no_index) && (best_index_flag10 != no_index)) {
        best_index = best_index_flag10;
    }
    side_offset = side * 4;
    record_ptr = (BattleTeam **) (((u8 *) sBattleTeams) + side_offset);
    record = *record_ptr;
    party_slot = best_index / moves_per_slot;
    if (party_slot == record->activePartyIndex) {
        if (BattleCom_HasTrainerProfileFlag(side, 0x400U) != 0) {
            base_index = (*record_ptr)->activePartyIndex * moves_per_slot;
            if ((sComCandidatePlans[base_index].unk_00 & 1) && (BattleCom_HasSideTrackedFlag(side, 1) == 0)) {
                best_index = base_index;
                BattleCom_SetSideTrackedFlag(side, 1);
            }
        } else if (BattleCom_HasTrainerProfileFlag(side, 0x200U) != 0) {
            // FAKE: empty if; keeps best_index_flag10 live across the 0x200
            // check so IDO assigns it $s5 and the -1 constant to $s4 (score 68
            // without it).
            if (best_index_flag10) {
            }
            best_index = BattleCom_PickRandomActiveMove();
        }
        move_slot = best_index % moves_per_slot;
        BattleCom_PassDebugNameStub((s32) Move_GetName((*((BattleMonRuntime **) (((u8 *) sBattleActiveMons) + side_offset)))->moves[move_slot]), 0);
        roll = Math_NextLcg();
        sSideSelectionStates[side].comStep1Cmd = (s8) ((roll & 7) | 0x20);
        sSideSelectionStates[side].comStep2Cmd = (s8) ((Math_NextLcg() & 7) | (move_slot * 0x10));
        return;
    }
    BattleCom_PassDebugNameStub((s32) record->party[party_slot].nickname, 0);
    BattleCom_PassDebugNameStub((s32) Move_GetName((*record_ptr)->party[party_slot].moves[best_index % moves_per_slot]), 0);
    roll = Math_NextLcg();
    sSideSelectionStates[side].comStep1Cmd = (s8) ((roll & 7) | 0x50);
    sSideSelectionStates[side].comStep2Cmd = (s8) ((Math_NextLcg() & 7) | (party_slot * 0x10));
}
/* mkdraft:BattleCom_CommitBestCommand end */

/* Returns a move's priority bracket (0..3) for simulated turn-order comparison. */
s32 BattleCom_GetMovePriorityTier(u8 arg0) {
    switch (Move_GetEffect(arg0)) {
        case 111:
        case 116:
            return 3;
        case 103:
            return 2;
        case 28:
        case 89:
        case 144:
            return 0;
        default:
            if (arg0 == 233) {
                return 0;
            }
            return 1;
    }
}

// Comparator over the two record indices stored at bytes 0x19A/0x19B of BattleCom_GetSimBattleState's base:
// ranks each by BattleCom_GetMovePriorityTier(arg0[6 + index]) and returns 1 when the second ranks below the first,
// 0 when it ranks above; on a tie, returns whether the second record's speed is below the first's.
s32 BattleCom_DoesComActFirst(u8 *arg0) {
    unk_func_84154B0C *records = BattleCom_GetSimBattleState();
    u8 first_index = records->unk_19A;
    u8 second_index = records->unk_19B;
    u8 first;
    s32 second; // FAKE: s32 and narrowed only for the second comparison; diff score 120 without it.

    first = BattleCom_GetMovePriorityTier((arg0 + 6)[first_index]);
    second = BattleCom_GetMovePriorityTier((arg0 + 6)[second_index]);
    if (second < first) {
        return 1;
    }
    if (first < (u8)second) {
        return 0;
    }
    if (records->sides[second_index].mon.modifiedSpeed < records->sides[first_index].mon.modifiedSpeed) {
        return 1;
    }
    return 0;
}

/* Tests whether bitmask arg1 is set in candidate plan sComCandidatePlans[arg0].unk_00. */
s32 BattleCom_HasCandidateFlag(u8 arg0, u8 arg1) {
    return (sComCandidatePlans[arg0].unk_00 & arg1) != 0;
}

/* Returns pointer to candidate action plan record sComCandidatePlans[arg0]. */
unk_D_8419D7C0 *BattleCom_GetCandidatePlan(u8 arg0) {
    return &sComCandidatePlans[arg0];
}

// Returns the next free 0x40-byte slot of the array at +0x28 in a 0xA8-byte
// sComCandidatePlans record and increments the record's slot count at +1.
u8 *BattleCom_AllocPlanBranch(unk_D_8419D7C0 *record) {
    u8 *slot = (u8 *)&record->unk_28[record->unk_01];

    record->unk_01++;
    if (0) {} // FAKE: diff score 200 without it.
    return slot;
}

/* Stores a simulation branch's probability weight and both sides' current party indices. */
void BattleCom_InitPlanBranchHeader(u8 *arg0, u8 arg1) {
    arg0[0] = arg1;
    arg0[2] = BattleCom_GetSimSideState(0)->unk_01;
    arg0[3] = BattleCom_GetSimSideState(1)->unk_01;
}
