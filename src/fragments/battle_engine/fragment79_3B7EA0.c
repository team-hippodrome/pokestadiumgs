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
void func_84148610(void) {
    func_84149400();
    func_8414C18C();
    func_8414BEB0();
    func_84156814();
    func_8414C4AC();
}

void func_84148650(u8 arg0) {
    func_84155A1C();
    func_84154948(arg0);
    func_84148610();
}

void func_84148680(void) {
    func_84154AD4();
    func_84156510();
    func_8414BEE8();
}

extern s32 func_84156618(u8, u8, u8);
extern s32 func_800630C0(u8);

s32 func_841486B0(u8 arg0, u8 arg1) {
    s32 v1;
    s32 p;
    s32 q;
    s32 x;

    p = func_84156618(arg0, func_84154B30(arg0)->unk_01, 0x4);
    q = func_84156618(arg0, func_84154B30(arg0)->unk_01, 0x8);
    x = func_800630C0(arg1);

    if (p != 0 && q != 0) {
        if (func_84149424() & 1) {
            v1 = x;
        } else {
            v1 = x == 0;
        }
    } else if (p != 0) {
        v1 = x && (func_84149424() & 1);
    } else if (q != 0) {
        v1 = (x == 0) && (func_84149424() & 1);
    } else {
        v1 = 0;
    }
    return v1;
}
extern void func_8414A180(unk_func_8414A180 *, u8, u8);
void func_841487A8(u8 *arg0) {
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
    rec = func_84154B64(side);
    otherRec = func_84154B64(other);

    if (arg0[1] == 0) {
        return;
    }
    func_84149D54(&calc, side, move);
    func_8414A180(info, side, move);
    switch (calc.effect) {
        case 0x07:
            return;
        case 0x26:
            if (!(otherRec->unk_19 & 0x20)) {
                return;
            }
            break;
        case 0x5C:
            if (rec->statusCondition & 0x20) {
                return;
            }
            break;
        case 0x6C:
        case 0x7D:
            if ((rec->statusCondition & 7) && !BattleRecord_HasMove(rec, 0xD6)) {
                return;
            }
            break;
        default:
            if (rec->statusCondition & 0x20) {
                return;
            }
            if ((rec->statusCondition & 7) && !BattleRecord_HasMove(rec, 0xD6)) {
                return;
            }
            if (calc.power == 0) {
                return;
            }
            break;
    }
    if (func_841486B0(other, arg0[1]) != 0) {
        return;
    }
    func_84149D0C(&calc);
    func_8414A144(info);
    switch (calc.effect) {
        case 0x27:
        case 0x4B:
        case 0x50:
        case 0x91:
            calc.damage = calc.damage * 0.4;
            break;
        case 0x97:
            if (func_84154B0C()[0x198] != 2) {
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

void func_84148A4C(u8 *arg0) {
    s32 i;
    unk_func_84154C10 *value;

    value = func_84154B64(arg0[0]);
    i = 1;
    do {
        arg0[1] = (u8)i;
        if (Pokemon_IsMoveLegal(value->species, i & 0xFF, value->level) != 0) {
            func_841487A8(arg0);
        }
        i += 1;
    } while (i != 0xFC);
}

void func_84148AC8(u8 *arg0) {
    s32 i;

    for (i = 0; i != 4; i++) {
        arg0[1] = sBattleActiveMons[arg0[0]]->moves[i];
        func_841487A8(arg0);
    }
}

extern u8 *func_841565E0(s32);
void func_84148B40(u8 *arg0) {
    s32 i = 0;
    while (i != 4) {
        u8 *value = func_841565E0(arg0[0]);
        arg0[1] = *(value + i + 1);
        if (arg0[1] > 0 && arg0[1] < 0xFC) {
            func_841487A8(arg0);
        }
        i += 1;
    }
}

u8 func_84148BB4(u8 arg0) {
    u8 index;
    s32 result;
    u8 *entry;
    u8 *ptr;
    entry = func_84154B0C() + arg0 * 0xCC;
    index = arg0;
    ptr = entry + 8;
    if (entry[0x21] & 0x10) {
        return ptr[0x25];
    }
    result = ptr[0x17];
    if (result & 1) {
        return 0x75;
    }
    if (ptr[0x18] & 0x20) {
        return 0;
    }
    if ((result & 0x12) || (ptr[0x15] & 0x20)) {
        return sBattleTeams[index]->unk_001;
    }
    return 0xFF;
}

/* mkdraft:func_84148C74 begin */


s32 func_84148C74(u8 arg0) {
    u8 value;
    // Candidate-search record shared with func_841487A8 and the candidate
    // enumerators above: bytes[0] is the current species and bytes[1] the
    // candidate being tried; func_841487A8 records its selections in
    // bytes[2] and bytes[3], with comparison values in bytes[4] and
    // bytes[6] (u16).
    u8 record[8];

    value = func_84148BB4(arg0);
    if (value != 0xFF) {
        return value;
    }

    _bzero(record, 8);
    record[0] = arg0;
    value = func_84155D5C(
        arg0,
        func_84154B30(arg0)->unk_01,
        func_84154B30((1 - (u32)arg0) & 0xFF)->unk_01
    );
    record[1] = value;
    if (value != 0) {
        func_841487A8(record);
        func_84148B40(record);
        return record[3];
    }
    if (func_84156618(arg0, func_84154B30(arg0)->unk_01, 2) != 0) {
        func_84148AC8(record);
        return record[3];
    }
    func_84148A4C(record);
    return record[3];
}
/* mkdraft:func_84148C74 end */

extern u8 Move_GetName(u8);
extern s32 func_84156800(u8 *, s32);
void func_84148D54(u8 arg0) {
    u8 m;
    u8 r3;
    u8 r2;
    u8 r1;
    u8 r0;
    u8 move;
    u16 hp;
    F84148D54_Rec *recs;
    u8 **pp;
    u8 **slotp;
    s32 best_idx;
    BattleMon *ent;
    s32 best_score;
    s32 i;
    s32 score;
    u8 *opp;
    u8 *own;
    u16 dmg;
    u8 other;
    F84148D54_Ctx sp70;
    u8 sp68[8];

    if (&move) {} // FAKE: keeps move in memory so m below is a real per-pass copy
    best_idx = -1;
    best_score = 0x80000000;
    other = 1 - arg0;
    recs = (F84148D54_Rec *)func_84154B0C();
    opp = recs[other].b;
    own = recs[arg0].b;
    BattleState_PushSnapshot();
    _bzero(sp68, 8);
    sp68[0] = other;
    func_84148A4C(sp68);
    move = sp68[3];
    func_84156800((u8 *)Move_GetName(sp68[3]), 0);
    func_84149D54((Fragment79DamageContext *)&sp70, other, move);
    func_84149D0C(&sp70);
    func_841485A4(&r0, sp70.dmg, *(u16 *)(sp70.unk_14 + 0x2A));
    _bzero(sp68, 8);
    sp68[0] = arg0;
    func_84148A4C(sp68);
    func_84149D54((Fragment79DamageContext *)&sp70, arg0, sp68[3]);
    func_84149D0C(&sp70);
    hp = sp70.dmg;
    func_841485A4(&r1, sp70.dmg, *(u16 *)(sp70.unk_14 + 0x2A));
    func_84156800((u8 *) sBattleActivePartyMons[arg0] + 0x34, 0);
    if (arg0 * 4) {} // FAKE: orders the arg0 * 4 spill slot
    for (i = 0; i < sBattleTeams[arg0]->pickedCount; i++) {
        ent = &sBattleTeams[arg0]->party[i];
        if (ent->hp != 0) {
            score = 0;
            if (i != own[1]) {
                m = move + (u8)i * 0; // FAKE: (u8)i * 0 computes the u8 index first
                func_84154820(arg0, i);
                func_84149D54((Fragment79DamageContext *)&sp70, other, move);
                func_84149D0C(&sp70);
                dmg = sp70.dmg * 1.5;
                if (own[3] & 1) {
                    dmg += ent->maxHp >> 3;
                }
                func_841485A4(&r2, dmg, ent->maxHp);
                _bzero(sp68, 8);
                sp68[0] = arg0;
                func_84148A4C(sp68);
                func_84149D54((Fragment79DamageContext *)&sp70, arg0, sp68[3]);
                func_84149D0C(&sp70);
                func_841485A4(&r3, sp70.dmg, *(u16 *)(sp70.unk_14 + 0x2A));
                if (!(dmg < ent->hp)) {
                    score = -200;
                }
                if (m != 0 && r0 > 0 && dmg == 0) {
                    score += Math_NextLcg() % 41 + 40;
                }
                if (r3 >= 0xB3 && r1 < 0x80) {
                    score += Math_NextLcg() % 41;
                    score += 10;
                    if (*(u16 *)(opp + 0x42) < ent->speed) {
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
                func_84156800((u8 *) ent + 0x34, 0);
            }
        }
    }
    func_841557B0();
    if (best_idx != -1) {
        if (best_score < 0) {
            best_score = 0;
        }
        if (best_score >= 0xDA) {
            best_score = 0xD9;
        }
        D_8419D7B0[0] = best_idx;
        D_8419D7B0[1] = best_score;
    }
}


/* mkdraft:func_84149294 begin */
// The definition takes a u8 battler index (//@src/fragments/79/fragment79_3B9B80.c),
// but this prototype is s32 so that IDO passes the index through instead of
// masking it with andi at each call site.
extern s32 func_8414A3C0(s32, u32);
extern s32 func_84156800(u8 *, s32);


void func_84149294(u8 arg0) {
    // IDO assigns spill slots in declaration order: idx -> 0x20(sp),
    // add -> 0x28(sp), ptr -> 0x1c(sp). Declaring add after ptr moves it to
    // 0x24(sp) and no longer matches.
    s32 idx;
    s32 add;
    u8 **ptr;

    // (1 - arg0) selects the other battler's entry; sBattleTeams is a
    // two-element table (func_8414A3E8 walks both entries).
    idx = (1 - arg0) & 0xFF;
    add = 0;
    D_8419D7B0[0] = 0;
    D_8419D7B0[1] = 0;
    if (func_8414A3C0(idx, 4) == 0) {
        ptr = &sBattleTeams[arg0];
        if (!(sBattleActiveMons[idx]->unk_11 & 0x80) && ((*ptr)[9] >= 2)) {
            func_84148D54(arg0);
            if ((sBattleActiveMons[arg0]->unk_0D & 0x10) && (sBattleActiveMons[arg0]->unk_13[4] == 1)) {
                add = 80;
            }
            D_8419D7B0[1] = (D_8419D7B0[1] + add >= 0x100) ? 0xFF : D_8419D7B0[1] + add;
            func_84156800(D_8419D7B0[0] * sizeof(BattleMon) + *ptr + 76, 0);
        }
    }
}
/* mkdraft:func_84149294 end */

u8 *func_841493DC(void) {
    return D_8419D7B0;
}

u8 func_841493E8(void) {
    return D_8419D7B0[0];
}

u8 func_841493F4(void) { return D_8419D7B1; }

void func_84149400(void) {
    D_8419D7B2 = Math_NextLcg();
}

u8 func_84149424(void) { return D_8419D7B2; }


// Loads the attack and defense stats for the damage formula: types below 20 use the
// Attack/Defense words at attacker + 0x36 and defender + 0x38, the others the Special
// words at + 0x3C and + 0x3E. Doubles defense when the matching flag in unk_1C[3] is set,
// and applies the held-item doublers checked by species/item byte pairs: Cubone (104) or
// Marowak (105) with Thick Club (118), Pikachu (25) with Light Ball (163), and Ditto (132)
// with Metal Powder (35), which raises defense by half.
void func_84149430(Fragment79DamageContext *arg0) {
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

void func_841496C0(Fragment79DamageContext *arg0) {
    Fragment79DamageContext *ctx = arg0;

    if (ctx->unk_01 == 0xA5) {
        return;
    }
    if (ctx->attacker->type1 == ctx->type || ctx->attacker->type2 == ctx->type) {
        ctx->damage += ctx->damage >> 1;
    }
    func_84124360(&ctx->damage, ctx->unk_06, ctx->type);
    if (ctx->effect == 0x97 && ctx->unk_06 == 1) {
        ctx->damage >>= 1;
    }
    Type_ApplyEffectiveness(&ctx->damage, ctx->type, ctx->defender->type1, ctx->defender->type2, (ctx->defender->unk_15 & 8) != 0);
}

void func_8414978C(Fragment79DamageContext *arg0) {
    Fragment79DamageContext *ptr;
    if (arg0->unk_01 == 0xA5) {
        return;
    }
    ptr = arg0;
    if (Type_GetEffectiveness(ptr->type, ptr->defender->type1, ptr->defender->type2,
                       (ptr->defender->unk_15 & 8) != 0) == 0) {
        ptr->damage = 0;
    }
}

void func_841497E8(Fragment79DamageContext *arg0) {
    Fragment79DamageContext *state = arg0;

    switch (state->effect) {
        case 99:
            state->power = Audio_LookupScaledRatio_fragment79(state->attacker->hp,
                                                          state->attacker->maxHp);
            func_84149430(state);
            break;
        case 121:
            func_84149430(state);
            state->power = state->attacker->friendship * 10 / 25;
            break;
        case 122:
            func_84149430(state);
            state->power = 52;
            break;
        case 123:
            func_84149430(state);
            state->power = (-state->attacker->friendship * 10 + 2550) / 25;
            break;
        case 126:
            func_84149430(state);
            state->power = 64;
            break;
        case 135:
            state->type = func_84126EDC(state->attacker->dvs);
            state->power = func_84126E88(state->attacker->dvs);
            func_84149430(state);
            break;
        default:
            func_84149430(state);
            break;
    }
}



// Same code as fragment80's MoveDamage_ApplyEffect_fragment80; GS reads the level at
// 0xC and HP at 0x28 of the Pokemon records, and effect 41 deals the move's power only
// while bit 27 of the word at (sBattleContext + 0x9D4)->0x40 is set (0 damage otherwise).
//@src/fragments/80/fragment80_41A5F0.c
void func_84149928(void *arg0) {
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

void func_84149A50(Fragment79DamageContext *arg0) {
    Fragment79DamageContext *value;
    value = arg0;
    if (value->unk_00 & 1) {
        return;
    }
    if (value->effect == 0x26 || value->effect == 0x28 || value->effect == 0x29 || value->effect == 0x57 || value->effect == 0x58 || value->effect == 0x94) {
        func_8414978C(value);
    } else {
        func_841496C0(value);
    }
}

/* mkdraft:func_84149AC8 begin */


void func_84149AC8(Fragment79DamageContext *arg0) {
    s32 mask;

    if (arg0->unk_00 & 2) {
        return;
    }
    switch (arg0->effect) {
    case 92:
        if ((arg0->attacker->statusCondition & 7) == 0) {
            arg0->damage = 0;
        }
        break;
    case 101:
        if (arg0->damage >= arg0->defender->hp) {
            arg0->damage = arg0->defender->hp - 1;
        }
        break;
    case 117:
        mask = (arg0->attacker->unk_16 & 1) ? 1 : 0;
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
        if (arg0->defender->unk_17 & 0x20) {
            arg0->damage <<= 1;
            if (arg0->damage >= 0x10000) {
                arg0->damage = 0xFFFF;
            }
        }
        break;
    case 146:
    case 149:
        if (arg0->defender->unk_17 & 0x40) {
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
/* mkdraft:func_84149AC8 end */

void func_84149C70(void *arg0) {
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

void func_84149D0C(void *arg0) {
    func_841497E8(arg0);
    func_84149928(arg0);
    func_84149A50(arg0);
    func_84149C70(arg0);
    func_84149AC8(arg0);
}

/* mkdraft:func_84149D54 begin */
extern s32 *func_8414A3A0(u8);
extern s8 Move_GetEffect(u8);
extern s8 Move_GetPower(u8);
extern u8 Move_GetType(u8);


void func_84149D54(Fragment79DamageContext *arg0, u8 arg1, u8 arg2) {
    u8 *records;
    s32 *info;
    u8 *defender;
    u8 *attacker;
    s32 record_offset;
    s32 negated_offset;

    records = func_84154B0C();
    info = func_8414A3A0(arg1);
    _bzero(arg0, 0x20);
    if (*info & 1) {
        *(u8 *)((u8 *)arg0 + 0) = (u8)(*(u8 *)((u8 *)arg0 + 0) | 1);
    }
    *(u8 *)((u8 *)arg0 + 1) = arg2;
    *(s8 *)((u8 *)arg0 + 2) = Move_GetEffect(arg2);
    *(s8 *)((u8 *)arg0 + 3) = Move_GetPower(arg2);
    *(u8 *)((u8 *)arg0 + 4) = Move_GetType(arg2);
    *(u8 *)((u8 *)arg0 + 6) = *(u8 *)(records + 0x198);
    // One 0xCC-byte record per side: the attacker at arg1, the defender at
    // 1 - arg1, i.e. -(arg1 * 0xCC) + 0xCC from the base. The typed index gives
    // the attacker pointer a multiply chain separate from the negated one.
    attacker = ((u8 (*)[0xCC])records)[arg1];
    record_offset = arg1 * 0xCC;
    negated_offset = record_offset * -1;
    defender = &records[negated_offset];
    defender += 0xCC;
    *(u8 **)((u8 *)arg0 + 0x18) = attacker;
    *(u8 **)((u8 *)arg0 + 0x1C) = defender;
    *(u8 **)((u8 *)arg0 + 0x10) = attacker + 8;
    *(u8 **)((u8 *)arg0 + 0x14) = defender + 8;
}
/* mkdraft:func_84149D54 end */

u8 func_84149E58(unk_func_8414A180 *arg0) {
    if (arg0->effect == 8) {
        if ((arg0->defender->statusCondition & 7) == 0) {
            return 1;
        }
    }
    if (arg0->defender->unk_18 & 0x10) {
        if (arg0->effect == 3) {
            return 1;
        }
        if (arg0->effect == 8) {
            return 1;
        }
    }
    return 0;
}

s32 func_84149EC8(unk_func_8414A180 *arg0) {
    unk_func_84154C10 *value;
    value = arg0->defender;
    if (value->unk_19 & 0x20) {
        if (value->unk_17 & 0x40) {
            if (arg0->unk_00 == 0x59 || arg0->unk_00 == 0x5A || arg0->unk_00 == 0xDE) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
void func_84149EC8_padding(void) {}

u8 func_84149F30(unk_func_8414A180 *arg0) {
    if (arg0->unk_00 == 0x57) {
        if (arg0->unk_03 == 1) {
            return 1;
        }
        if (arg0->unk_03 == 2) {
            arg0->accuracy = 0x80;
        }
    }
    return 0;
}

extern void func_84124410(u8 *, u8, u8, u8 *);
void func_84149F74(unk_func_8414A180 *arg0) {
    unk_func_84154C10 *value = arg0->defender;
    if (!(value->unk_15 & 8)) {
        func_84124410(&arg0->accuracy, arg0->attacker->statStages[5], value->statStages[6], arg0);
    }
}

/* mkdraft:func_84149FB8 begin */


void func_84149FB8(unk_func_8414A180 *arg0) {
    s32 temp_v0_2;
    s32 temp_v1;
    u8 temp_v1_2;
    unk_func_84154C10 *temp_v0;

    if (func_84149E58(arg0) != 0) {
        arg0->accuracy = 0;
        return;
    }
    if (func_84149EC8(arg0) != 0) {
        arg0->accuracy = 0xFF;
        return;
    }
    if (func_84149F30(arg0) != 0) {
        arg0->accuracy = 0xFF;
        return;
    }
    temp_v0 = arg0->attacker;
    if (temp_v0->unk_18 & 1) {
        arg0->accuracy = 0xFF;
        return;
    }
    temp_v1 = arg0->effect;
    if (temp_v1 == 0x11) {
        arg0->accuracy = 0xFF;
        return;
    }
    if (temp_v1 == 0x5C) {
        if (!(temp_v0->statusCondition & 7)) {
            arg0->accuracy = 0;
            return;
        }
    }
    func_84149F74(arg0);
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
/* mkdraft:func_84149FB8 end */

extern u8 Move_GetType(u8);
extern s32 func_84155574(unk_func_84154C10 *, u8);
void func_8414A0C8(u8 *arg0) {
    s32 difference;
    s32 result;
    difference = (*(u8 **)(arg0 + 4))[0xC] - (*(u8 **)(arg0 + 8))[0xC];
    result = func_84155574(*(u8 **)(arg0 + 8), Move_GetType(arg0[0]));
    if (result != 0 && difference >= 0) {
        arg0[2] += difference * 2;
    } else {
        arg0[2] = 0;
    }
}

void func_8414A144(u8 *arg0) {
    if (arg0[1] == 0x26) {
        func_8414A0C8(arg0);
    }
    func_84149FB8(arg0);
}

/* mkdraft:func_8414A180 begin */
extern s8 Move_GetEffect(u8);
extern s8 Move_GetAccuracy(u8);

void func_8414A180(unk_func_8414A180 *arg0, unsigned char arg1, u8 arg2)
{
  u8 *sp24;
  int new_var2;
  unsigned char new_var;
  sp24 = func_84154B0C();
  _bzero(arg0, 0xC);
  *((u8 *) (((u8 *) arg0) + 0)) = arg2;
  new_var = arg1;
  *((s8 *) (((u8 *) arg0) + 1)) = Move_GetEffect(arg2);
  *((s8 *) (((u8 *) arg0) + 2)) = Move_GetAccuracy(arg2);
  *((u8 *) (((u8 *) arg0) + 3)) = sp24[0x198];
  new_var2 = new_var * 0xCC;
  *((void **) (((u8 *) arg0) + 4)) = (&sp24[new_var2]) + 8;
  *((void **) (((u8 *) arg0) + 8)) = (&sp24[((s32) arg1) * (-((0, 0xCC)))]) + ((0, 0xD4));
}
/* mkdraft:func_8414A180 end */

u8 func_8414A240(void) { return D_84187030; }

u8 func_8414A24C(void) {
    return D_84187034;
}

u16 func_8414A258(void) { return D_84187038; }

u8 func_8414A264(void) {
    return D_84187040;
}

u8 func_8414A270(u8 arg0) {
    return D_84187044[arg0];
}

u8 func_8414A288(void) {
    return D_8418704C;
}

u8 func_8414A294(void) {
    return D_84187054;
}

u8 func_8414A2A0(void) {
    return D_84187058;
}

u8 func_8414A2AC(void) {
    return D_84187050;
}

u8 func_8414A2B8(void) {
    return D_8418705C;
}

u8 func_8414A2C4(void) {
    return D_8418703C;
}

u8 func_8414A2D0(void) {
    return D_84187060;
}

u8 func_8414A2DC(void) {
    return D_84187064;
}
