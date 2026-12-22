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
void func_8414A2F0(arg0, arg1)
    u8 arg0;
    u8 arg1;
{
    u8 *buf;
    u8 *end;
    u8 scratch[0x4C];
    u32 idx = arg1;

    buf = (u8 *)((u32)scratch & ~7U);
    if (arg1 != 0xFF) {
        _bzero((u8 *) sBattleTeams[arg0] + 0x49C, 0x44);
        if (arg1 != 0) {
            Dma_ReadRomChunks(buf, (end = D_15833A0 + idx * 0x44) - 0x44, end, 0);
            _bcopy(buf, (u8 *) sBattleTeams[arg0] + 0x49C, 0x44);
        }
    }
}

u8 *func_8414A3A0(u8 arg0) {
    return (u8 *) sBattleTeams[arg0] + 0x49C;
}

s32 func_8414A3C0(u8 arg0, u32 arg1) {
    return (*(u32 *)((u8 *) sBattleTeams[arg0] + 0x49C) & arg1) != 0;
}

void func_8414A3E8(void) {
    s32 i;
    u8 **p;
    p = sBattleTeams;
    i = 0;
    do {
        func_8414A2F0(i, (*p)[0x49A]);
        i++;
        p++;
    } while (i != 2);
}

void func_8414A440(u8 *arg0, u8 arg1, u8 arg2) {
    s32 i;
    u8 *var_s0;
    u8 *temp_s2;

    *(s32 *)(arg0 + 0x10) = 0;
    *(s32 *)(arg0 + 0x14) = 0;
    *(s32 *)(arg0 + 0x18) = 0;
    *(s32 *)(arg0 + 0x0C) = 0;
    *(s32 *)(arg0 + 0x1C) = 0;
    *(s32 *)(arg0 + 0x20) = 0;
    *(s32 *)(arg0 + 0x24) = 0x80000000;
    var_s0 = arg0 + 0x28;
    i = 0;
    do {
        temp_s2 = var_s0;
        _bzero(var_s0, 0x40);
        i += 0x40;
        var_s0 += 0x40;
        temp_s2[arg1 + 6] = arg2;
    } while (i != 0x80);
}

void func_8414A4E4(u8 *arg0, u8 arg1, u8 arg2, u8 arg3) {
    s32 i;
    u8 *var_s0;
    u8 *temp_s2;

    *(s32 *)(arg0 + 0x10) = 0;
    *(s32 *)(arg0 + 0x14) = 0;
    *(s32 *)(arg0 + 0x18) = 0;
    *(s32 *)(arg0 + 0x0C) = 0;
    *(s32 *)(arg0 + 0x1C) = 0;
    *(s32 *)(arg0 + 0x20) = 0;
    *(s32 *)(arg0 + 0x24) = 0x80000000;
    var_s0 = arg0 + 0x28;
    i = 0;
    do {
        temp_s2 = var_s0;
        _bzero(var_s0, 0x40);
        i += 0x40;
        var_s0 += 0x40;
        temp_s2[arg1 + 2] = arg2;
        temp_s2[arg1 + 6] = arg3;
    } while (i != 0x80);
}

extern u8 *func_8414A3A0(u8);
#define rec ((A59CRec *)recp)
void func_8414A59C(u8 *recp, u8 side) {
    u8 *fp;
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

    fp = func_8414A3A0(side);
    rec->w10 = 0;
    rec->w14 = 0;
    rec->u2 = 0;
    rec->u4 = 0;
    sum160 = 0;
    sum15C = 0;
    flag = 0;
    adj = (fp[5] - 0x80) * 0.6;
    other = 1 - side;
    for (i = 0; i < rec->count; i++) {
        ent = &rec->ent[i];
        sub = &ent->eval;
        hp[side] = sBattleTeams[side]->party[ent->unk02[side]].hp;
        hp[other] = sBattleTeams[other]->party[ent->unk02[other]].hp;
        hq[side] = sBattleTeams[side]->party[ent->unk02[side]].maxHp;
        hq[other] = sBattleTeams[other]->party[ent->unk02[other]].maxHp;
        hr[side] = sBattleActiveMons[side]->substituteHp;
        hr[other] = sBattleActiveMons[other]->substituteHp;

        hs[side] = ((hp[other] < rec->ent[i].eval.unk0A[side]) ? hp[other] : sub->unk0A[side]) + ((hr[other] < sub->unk16[side]) ? hr[other] : sub->unk16[side]);
        hs[other] = ((hp[side] < sub->unk0A[other]) ? hp[side] : sub->unk0A[other]) + ((hr[side] < sub->unk16[other]) ? hr[side] : sub->unk16[other]);

        func_841485A4(&a144[side], hs[side], hp[other]);
        func_841485A4(&a144[other], hs[other], hq[side]);
        func_841485A4(&a140[side], sub->unk12[side], hq[side]);
        func_841485A4(&a140[other], sub->unk12[other], hq[other]);
        func_841485A4(&a13C[side], sub->unk1A[side], hp[side]);
        func_841485A4(&a13C[other], sub->unk1A[other], hp[other]);
        func_841485A4(&a138[side], sub->unk1E[side], hp[side]);
        func_841485A4(&a138[other], sub->unk1E[other], hp[other]);
        func_841485A4(&a134[side], sub->unk22[side], hp[side]);
        func_841485A4(&a134[other], sub->unk22[other], hp[other]);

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
            rec->u2 = A[0] * sub->unk06[0] * f;
        }
        if (sub->unk0A[1] >= hp[0]) {
            rec->u4 = A[1] * sub->unk06[1] * f;
        }
        if (Move_GetEffect(sub->moves[0]) == 7) {
            rec->u4 = 0xFF;
        }
        if (Move_GetEffect(sub->moves[1]) == 7) {
            rec->u2 = 0xFF;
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

        r0 *= func_8414A240();
        r1 *= func_8414A24C();
        r2 *= func_8414A240();
        r3 *= func_8414A24C();
        if (ent->unk01 & 1) {
            r1 <<= 2;
        }
        if (func_84154B64(other)->unk_19 & 0x40) {
            r0 >>= 2;
        }
        if ((rec->flags & 2) && !(rec->flags & 4)) {
            r0 = r0 * sBattleActivePartyMons[side]->hp / sBattleActivePartyMons[side]->maxHp;
            r2 = r2 * sBattleActivePartyMons[side]->hp / sBattleActivePartyMons[side]->maxHp;
        }
        sub->unk2C[side] = r0;
        sub->unk2C[other] = r1;
        rec->w10 += r0 * f * fp[8] + sub->unk0A[side] + sub->unk16[side];
        rec->w10 -= r1 * f * fp[9];
        rec->w1C += r2 * f * fp[8] + sub->unk0A[side] + sub->unk16[side];
        rec->w1C -= r3 * f * fp[9];

        v1 = sub->unk34[side] * f;
        if (rec->flags & 2) {
            v1 = fp[7] * v1 / 0x9F6;
        }
        v0 = v1;
        v1 = (v1 * A[side]) * B[side];
        v0 = B[side] * v0;
        rec->w14 += v1 * fp[10];
        rec->w20 += v0 * fp[10];
    }
    rec->u6 = sum160 / 255;
    rec->u8_ = sum15C / 255;
    if (flag == 0) {
        rec->flags |= 0x10;
    }
}
#undef rec

/* mkdraft:func_8414B574 begin */
extern s32 func_8414A3C0(u8, u32);

// 0x58-byte record stride: the target indexes the same base with a
// /4 quotient (record) and a %4 remainder (byte within the record).


void func_8414B574(void)
{
  s32 temp_v0;
  s32 var_s2;
  u8 *var_s0;
  u8 *temp_t0;
  u8 **slot;
  temp_v0 = func_84154B24();
  if (func_8414A3C0((u8) temp_v0, 4) == 0)
  {
    func_84149294(1 - temp_v0);
  }
  // The side's record pointer is re-read on every pass; the calls below can replace it.
  slot = &sBattleTeams[temp_v0];
  // Comma init/incr keeps both walkers in one for-clause; this is what lets the
  // loop-invariant &sBattleTeams / &sBattleActiveMons bases materialize before the
  // var_s0 / var_s2 initializations in the target's prologue.
  for (var_s0 = D_8419D7C0, var_s2 = 0; var_s2 != 0x18; var_s2++, var_s0 += 0xA8)
  {
    if ((*var_s0) & 1)
    {
      temp_t0 = *slot;
      if ((var_s2 / 4) == temp_t0[0xA])
      {
        if ((sBattleActiveMons[temp_v0]->pp[var_s2 % 4] & 0x3F) > 0)
        {
          func_8414A440(var_s0, temp_v0, sBattleActiveMons[temp_v0]->moves[var_s2 % 4]);
        }
        else
        {
          func_8414A440(var_s0, temp_v0, 0xA5);
        }
        func_8414EFD0(var_s0);
        func_8414A59C(var_s0, temp_v0);
      }
      else
      {
        func_8414A4E4(var_s0, temp_v0, var_s2 / 4, ((TeamRecord *) temp_t0)[var_s2 / 4].unk00[(var_s2 % 4) + 0x1A]);
        if ((func_8414A3C0(temp_v0, 2) == 0) || (func_8414C924(var_s2, 4) != 0))
        {
          func_8414EFF0(var_s0);
          func_8414A59C(var_s0, temp_v0);
        }
      }
    }
  }
}
/* mkdraft:func_8414B574 end */

// D_8419D7C0 holds 24 0xA8-byte records; func_8414BEE8 clears all 0xFC0 bytes.
void func_8414B73C(void) {
    s32 var_s1;
    s32 i;
    u8 *entry;

    var_s1 = func_84154B24();
    for (i = 0; i < 24; i++) {
        entry = &D_8419D7C0[i * 0xA8];
        if (entry[0] & 1) {
            if (!(entry[0] & 2) || func_8414A3C0(var_s1, 2) == 0) {
                func_8414FB24(entry);
            }
        }
    }
}

extern u32 func_8414A258(void);
s32 func_8414B7BC(u8 side) {
    s32 result;

    result = 0;
    if (sBattleActivePartyMons[side]->statusCondition & 0x20) {
        result = func_8414A258() * 255;
    } else if (sBattleActivePartyMons[side]->statusCondition & 7) {
        result = func_8414A258() * 128;
    } else if (sBattleActivePartyMons[side]->statusCondition & 8) {
        if (sBattleActiveMons[side]->unk_11 & 1) {
            result = -(sBattleActiveMons[side]->unk_13[1] * func_8414A258() * 32);
        }
    }
    return result;
}

extern u32 func_8414A258(void);
s32 func_8414B878(u8 side) {
    u8 other;
    s32 result = 0;

    if (sBattleActiveMons[side]->unk_0D & 0x10) {
        if ((sBattleActiveMons[side]->unk_11 & 0x80) && (sBattleActiveMons[other = 1 - side]->unk_0D & 0x10)) {
            if (sBattleActiveMons[side]->unk_13[4] == 1) {
                result = -(func_8414A258() << 9);
            } else {
                result = func_8414A258() << 9;
            }
        } else {
            result = -((4 - sBattleActiveMons[side]->unk_13[4]) * (func_8414A258() << 7));
        }
    }
    return result;
}

/* mkdraft:func_8414B958 begin */
extern u32 func_8414A258(void);

s32 func_8414B958(u8 arg0) {
    u32 factor;
    s32 ret;

    ret = 0;
    if (sBattleActiveMons[arg0]->statStages[6] >= 8) {
        factor = func_8414A258();
        ret = ((sBattleActiveMons[arg0]->statStages[6] << 6) - 0x1C0) * factor;
    }
    return ret;
}
/* mkdraft:func_8414B958 end */

void func_8414B9D0(void) {
    s32 side;
    BattleTeam *party;
    u8 *e;
    s32 i;
    s32 val;
    u8 dmg;
    u8 best;
    u8 inv;
    u8 hp;
    s32 lo;
    u8 *mon;
    s32 a;
    u8 b;

    side = func_84154B24();
    best = 0xFF;
    inv = 0xFF - func_8414A3A0(side)[6];
    party = sBattleTeams[side];
    lo = party->activePartyIndex * 4;
    for (i = lo; i < lo + 4; i++) {
        e = &D_8419D7C0[i * 0xA8];
        if (e[0] & 1) {
            func_841485A4(&dmg, *(u16 *)(e + 8), sBattleActivePartyMons[side]->maxHp);
            if (dmg < best) {
                best = dmg;
            }
            *(s32 *)(e + 0xC) += (inv * *(u16 *)(e + side * 2 + 2) * (s32)func_8414A258()) / 0xFF;
        }
    }
    party = sBattleTeams[side];
    hp = (sBattleActivePartyMons[side]->hp * 0xFF) / sBattleActivePartyMons[side]->maxHp;
    for (i = 0; i < party->pickedCount * 4; i++) {
        e = &D_8419D7C0[i * 0xA8];
        if ((i & 3) == 0) {
            val = 0x80000000;
        }
        if (e[0] & 1) {
            if (val == 0x80000000) {
                val = (i / 4) * 0x58;
                if (e[0] & 2) {
                    mon = (u8 *) party + val; mon += 0x18;
                    party = sBattleTeams[side];
                    func_841485A4(&dmg, *(u16 *)(e + 8), *(u16 *)(mon + 0x28));
                    do {
                        b = (*(u16 *)(mon + 0x26) * 0xFF) / *(u16 *)(mon + 0x28);
                        val = func_8414A258();
                    } while (0);
                    val = (best - dmg - inv - 0x7F) * val;

                    val = ((0xFF - hp) / 128) * val * ((0xFF - b) / 64);
                    party = sBattleTeams[side];
                } else {
                    val = func_8414B7BC(side);
                    val += func_8414B878(side);
                    val += func_8414B958(side);
                    party = sBattleTeams[side];
                }

            }
            *(s32 *)(e + 0xC) += val;
        }
    }
}

void func_8414BDA0(void) {
    s32 i;
    u8 *entry;

    func_8414A3A0(func_84154B24());
    for (i = 0; i < 24; i++) {
        entry = D_8419D7C0 + i * 168;
        if (entry[0] & 1) {
            *(u32 *)(entry + 36) = *(u32 *)(entry + 20) + *(u32 *)(entry + 12) +
                                   *(u32 *)(entry + 24) + *(u32 *)(entry + 16);
        }
    }
}

void func_8414BEB0(void) {
    func_8414B574();
    func_8414B73C();
    func_8414B9D0();
    func_8414BDA0();
}

void func_8414BEE8(void) {
    _bzero(D_8419D7C0, 0xFC0);
}

s32 func_8414BF10(u8 arg0, u8 arg1) {
    u8 temp_v0;

    temp_v0 = Move_GetEffect(arg1);
    if (sBattleTeams[arg0]->unk_009 < 2) {
        if (temp_v0 == 7) return 0;
        if (temp_v0 == 0x62) return 0;
        if (temp_v0 == 0x72) return 0;
    }
    return 1;
}

s32 func_8414BF94(u8 side, u8 slot) {
    s32 status;
    BattleMonRuntime *mon;
    u8 *move;

    status = Battle_HasMoveWithPp(side);
    if (sSide0RootMenuKind[side * 0x18] == 5) {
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

/* mkdraft:func_8414C048 begin */

// Selectability test for one party slot of side arg0. Returns 0 when the side is
// in state 2, when arg1 is outside the party (bound test against party[8]), when
// the slot's u16 at 0x3E is zero, or when byte 0x1A + arg2 of its 0x58-byte
// record is zero. Unless the side is in state 5, the choice is also rejected by
// slot 1 of the sBattleActiveMon1 record table carrying flag 0x80 in byte 0x11, by
// sBattleActiveMons[arg0][27] being nonzero, and by func_8414A3C0(arg0, 2) being
// nonzero.


s32 func_8414C048(u8 arg0, u8 arg1, u8 arg2) {
    BattleTeam *side;

    if (sSide0RootMenuKind[(u32)arg0 * 24] == 2) {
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
    if (sSide0RootMenuKind[(u32)arg0 * 24] != 5) {
        /* sBattleActiveMon1 names slot 1 of the two-pointer record table. */
        if ((*(u8 **)((u8 *)sBattleActiveMon1 + -((s32)arg0 * (s32)sizeof(sBattleActiveMon1[0]))))[17] & 0x80) {
            return 0;
        }
        if (sBattleActiveMons[arg0]->unk_1B > 0) {
            return 0;
        }
        if (func_8414A3C0(arg0, 2) != 0) {
            return 0;
        }
    }
    return 1;
}
/* mkdraft:func_8414C048 end */

extern u8 sSideSelectionStates[];


void func_8414C18C(void)
{
  u8 target_state;
  s32 num_moves;
  s32 row_size;
  s32 sp48;
  s32 sp44;
  s32 i;
  s32 flag;
  s32 idx;
  u8 *p;
  target_state = 5;
  num_moves = 4;
  row_size = 24;
  sp48 = func_84154B24();
  sp44 = 1 - sp48;
  flag = 1;
  for (i = 0; i < 0x18; i++) {
    p = D_8419D7C0 + i * 0xA8;
    *p = 0;
    idx = i / num_moves;
    if (idx == sBattleTeams[sp48]->activePartyIndex)
    {
      if (func_8414BF94(sp48, i % num_moves) && func_8414BF10(sp48, i % num_moves))
      {
        flag = 0;
        *p |= 1;
      }
    }
    else
      if (func_8414C048(sp48, idx, i % num_moves))
    {
      flag = 0;
      *p |= 3;
      if (sSideSelectionStates[(sp48 * row_size) + 0xE] == target_state)
      {
        *p |= 4;
        if (sSideSelectionStates[(sp44 * row_size) + 0xE] == target_state)
        {
          *p |= 8;
        }
      }
    }
  }

  if (flag != 0)
  {
    for (i = 0; i != 0x18; i++)
    {
      idx = i / num_moves;
      if ((idx == sBattleTeams[sp48]->activePartyIndex) && func_8414BF94(sp48, i % num_moves))
      {
        p = D_8419D7C0 + i * 0xA8;
        *p |= 1;
      }
    }
  }
}

/* mkdraft:func_8414C3BC begin */

u8 func_8414C3BC(void) {
    s32 i;
    s32 best;
    u32 bestVal;
    u8 *entry;

    best = -1;
    bestVal = 0;
    entry = D_8419D7C0;
    for (i = 0; i != 24; i++, entry += 0xA8) {
        u8 flag = *entry;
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
/* mkdraft:func_8414C3BC end */

/* mkdraft:func_8414C4AC begin */
extern u8 sSideSelectionStates[];
extern s32 func_84156800(s32, s32);

// Chooses this side's command for the turn and stores it in sSideSelectionStates[side].
// Two scans over the 24 D_8419D7C0 records keep the highest priority entry
// (record word 0x24) among records with and without flag bit 0x10; the
// non-0x10 pick is preferred, with the 0x10 pick used when none qualified.


void func_8414C4AC(void) {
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
    u8 **record_ptr;
    u8 *record;
    u8 *entry;
    u8 flag;
    u8 *command;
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
    side = func_84154B24();
    entry = D_8419D7C0;
    i = 0;
    for (;;) {
        flag = *((u8 *) (((u8 *) entry) + 0));
        if (flag & 1) {
            if (flag & 0x10) {
                if (best_value_flag10 < (*((s32 *) (((u8 *) entry) + 0x24)))) {
                    goto accept_entry_flag10;
                }
                if (best_value_flag10 != (*((s32 *) (((u8 *) entry) + 0x24)))) {
                    goto skip_entry_flag10;
                }
                if (best_index_flag10 == no_index) {
                    goto accept_entry_flag10;
                }
                if (!(Math_NextLcg() & 1)) {
                    goto skip_entry_flag10;
                }
                accept_entry_flag10:
                best_value_flag10 = *((s32 *) (((u8 *) entry) + 0x24));

                best_index_flag10 = i;
                skip_entry_flag10:
                ;
            } else {
                if (best_value < (*((s32 *) (((u8 *) entry) + 0x24)))) {
                    goto accept_entry;
                }
                if (best_value != (*((s32 *) (((u8 *) entry) + 0x24)))) {
                    goto skip_entry;
                }
                if (best_index == no_index) {
                    goto accept_entry;
                }
                if (!(Math_NextLcg() & 1)) {
                    goto skip_entry;
                }
                accept_entry:
                best_value = *((s32 *) (((u8 *) entry) + 0x24));

                best_index = i;
                skip_entry:
                ;
            }
        }
        i += 1;
        entry += entry_size;
        if (i < num_entries) { continue; }
        break;
    }
    if ((best_index == no_index) && (best_index_flag10 != no_index)) {
        best_index = best_index_flag10;
    }
    side_offset = side * 4;
    record_ptr = (u8 **) (((u8 *) sBattleTeams) + side_offset);
    record = *record_ptr;
    party_slot = best_index / moves_per_slot;
    if (party_slot == (*((u8 *) (((u8 *) record) + 0xA)))) {
        if (func_8414A3C0(side, 0x400U) != 0) {
            base_index = (*((u8 *) (((u8 *) (*record_ptr)) + 0xA))) * moves_per_slot;
            if (((*((u8 *) (((u8 *) D_8419D7C0) + (base_index * entry_size)))) & 1) && (func_84156774(side, 1) == 0)) {
                best_index = base_index;
                func_84156730(side, 1);
            }
        } else if (func_8414A3C0(side, 0x200U) != 0) {
            // FAKE: empty if; keeps best_index_flag10 live across the 0x200
            // check so IDO assigns it $s5 and the -1 constant to $s4 (score 68
            // without it).
            if (best_index_flag10) {
            }
            best_index = func_8414C3BC();
        }
        move_slot = best_index % moves_per_slot;
        func_84156800((s32) Move_GetName(*((u8 *) (((u8 *) ((*((u8 **) (((u8 *) sBattleActiveMons) + side_offset))) + move_slot)) + 5))), 0);
        roll = Math_NextLcg();
        command = sSideSelectionStates + (side * 0x18);
        *((s8 *) (((u8 *) command) + 0x12)) = (s8) ((roll & 7) | 0x20);
        *((s8 *) (((u8 *) command) + 0x13)) = (s8) ((Math_NextLcg() & 7) | (move_slot * 0x10));
        return;
    }
    func_84156800((s32) ((u8 *) (&((u8 (*)[0x58]) record)[party_slot][0x4C])), 0);
    func_84156800((s32) Move_GetName(((u8 *) (&((u8 (*)[0x58]) (*record_ptr))[party_slot][(best_index % moves_per_slot) + 0x1A]))[0]), 0);
    roll = Math_NextLcg();
    command = sSideSelectionStates + (side * 0x18);
    *((s8 *) (((u8 *) command) + 0x12)) = (s8) ((roll & 7) | 0x50);
    *((s8 *) (((u8 *) command) + 0x13)) = (s8) ((Math_NextLcg() & 7) | (party_slot * 0x10));
}
/* mkdraft:func_8414C4AC end */

s32 func_8414C7D4(u8 arg0) {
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


// 0xCC-byte records at the base returned by func_84154B0C.

// Comparator over the two record indices stored at bytes 0x19A/0x19B of func_84154B0C's base:
// ranks each by func_8414C7D4(arg0[6 + index]) and returns 1 when the second ranks below the first,
// 0 when it ranks above; on a tie, returns whether the second record's unk_42 is below the first's.
s32 func_8414C858(u8 *arg0) {
    u8 *records = func_84154B0C();
    u8 first_index = records[0x19A];
    u8 second_index = records[0x19B];
    u8 first;
    s32 second; // FAKE: s32 and narrowed only for the second comparison; diff score 120 without it.

    first = func_8414C7D4((arg0 + 6)[first_index]);
    second = func_8414C7D4((arg0 + 6)[second_index]);
    if (second < first) {
        return 1;
    }
    if (first < (u8)second) {
        return 0;
    }
    if (((unk_func_84154B0C *)records)[second_index].unk_42 < ((unk_func_84154B0C *)records)[first_index].unk_42) {
        return 1;
    }
    return 0;
}

s32 func_8414C924(u8 arg0, u8 arg1) {
    return (D_8419D7C0[arg0 * 0xA8] & arg1) != 0;
}

u8 *func_8414C960(u8 arg0) {
    return D_8419D7C0 + arg0 * 0xA8;
}

// Returns the next free 0x40-byte slot of the array at +0x28 in a 0xA8-byte
// D_8419D7C0 record and increments the record's slot count at +1.
u8 *func_8414C98C(u8 *record) {
    u8 *slot = record;

    slot += record[1] * 0x40;
    slot += 0x28;
    record[1]++;
    if (0) {} // FAKE: diff score 200 without it.
    return slot;
}

void func_8414C9AC(u8 *arg0, u8 arg1) {
    arg0[0] = arg1;
    arg0[2] = func_84154B30(0)->unk_01;
    arg0[3] = func_84154B30(1)->unk_01;
}
