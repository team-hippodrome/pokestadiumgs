#include "global.h"
#include "fragment79.h"
#include "638E0.h"
#include "641E0.h"
#include "63CF0.h"

/* mkdraft:BattleCom_SimSwitchSideActiveMon begin */
extern s32 BattleCom_LoadSimSwitchInMon(unk_func_84154C10 *, u8, u8);

// sComSimBattleState is an array of 0xCC-byte side records (BattleCom_GetSimSideState returns
// sComSimBattleState + arg0 * 0xCC for the same array), so a record pointer makes an
// entry index scale by 0xCC without a source-level multiply. sComSimSide1State is the
// next record (sComSimBattleState + 0xCC), so 8 - arg0 * 0xCC below addresses record
// 1 - arg0 at byte 0x1D. Writing that address as base + (8 - arg0 * 0xCC)
// computes the product a second time; reusing the entry-block product instead
// makes IDO keep the product in a word spill across the BattleCom_LoadSimSwitchInMon call,
// while the target spills only the u8 parameter (sb/lbu of its home-slot byte
// at 0x1B).
//@src/fragments/79/fragment79_3C40B0.c

// BattleCom_LoadSimSwitchInMon reads a0, a1 and a2 (its asm masks a1 and a2 and stores all
// three to their home slots), so it takes three arguments. Passing arg1 as the
// third one keeps arg1's masked value in a2 up to the call, which leaves a3 for
// the masked arg0 that survives the call.

/* Switches a side's active Pokemon in the COM simulation state and clears opposing Attract. */
void BattleCom_SimSwitchSideActiveMon(u8 arg0, u8 arg1) {
    u8 *p = (u8 *)((struct unk_D_8419E780 *)sComSimBattleState + arg0);
    if (p[0] != arg1) {
        p[1] = arg1;
        BattleCom_LoadSimSwitchInMon(p + 8, arg0, arg1);
        ((unk_func_84154C10 *)((u32)sComSimSide1State + (8 - arg0 * 0xCC)))->subStatus1 &= ~SUBSTATUS1_IN_LOVE;
    }
}
/* mkdraft:BattleCom_SimSwitchSideActiveMon end */

/* Copies team-level header fields (picked count, active slot, alive count, side flags) into sComSimBattleState. */
void BattleCom_CopySimSideHeader(u8 arg0) {
    sComSimBattleState[arg0 * 0xCC] = sBattleTeams[arg0]->pickedCount;
    sComSimBattleState[arg0 * 0xCC + 1] = sBattleTeams[arg0]->activePartyIndex;
    sComSimBattleState[arg0 * 0xCC + 2] = sBattleTeams[arg0]->unk_009;
    sComSimBattleState[arg0 * 0xCC + 3] = sBattleTeams[arg0]->sideScreens;
    sComSimBattleState[arg0 * 0xCC + 4] = sBattleTeams[arg0]->safeguardTurns;
    sComSimBattleState[arg0 * 0xCC + 5] = sBattleTeams[arg0]->lightScreenTurns;
    sComSimBattleState[arg0 * 0xCC + 6] = sBattleTeams[arg0]->reflectTurns;
}

extern void BattleCom_GetTrackedMemoryArray(void);
/* Side flags at 0x8419E918 (read back by the getters below as sComSimWeather..B).
 * A function-scope static so as1 shares the `lui $at` for its stores; the TU's
 * .bss is pinned there by datamig_bss.ld. */
void BattleCom_InitSimStateForSide(u8 arg0) {
    u32 self;
    static F79Flags sFlags;
    u8 o;
    u8 j;
    u8 *b;
    u8 *a;
    s32 other;
    s32 i;

    BattleCom_GetTrackedMemoryArray();
    _bzero(sComSimBattleState, 0x19C);
    self = arg0;
    sFlags.c = arg0;
    other = 1 - arg0;
    sFlags.d = o = other;
    self = self * 0xCC;
    BattleCom_CopySimSideHeader(0);
    BattleCom_CopySimSideHeader(1);
    a = sComSimBattleState + self;
    b = sComSimBattleState + other * 0xCC;
    for (i = 0; i < 6; i++) {
        j = i;
        BattleCom_CacheOwnPartySlot(a + 0x54 + i * 0x14, arg0, j);
        BattleCom_CacheOppPartySlot(b + 0x54 + i * 0x14, o, j);
    }
    BattleCom_LoadSimOwnActiveMon(a + 8, arg0);
    if (!o) { } // FAKE
    BattleCom_LoadSimOppActiveMon(b + 8, o, sBattleTeams[other]->activePartyIndex);
    // volatile view: retail reloads sBattleContext after the first flag store.
    sFlags.a = (*(BattleSetupContext *volatile *)&sBattleContext)->weather;
    sFlags.b = (*(BattleSetupContext *volatile *)&sBattleContext)->weatherTurns;
}

/* Zeroes both the COM simulation state sComSimBattleState and its snapshot stack sComSimSnapshotStack. */
void BattleCom_ClearSimStateAndStack(void) {
    _bzero(sComSimBattleState, 0x19C);
    _bzero(sComSimSnapshotStack, 0x4D8);
}

/* Returns pointer to the root COM simulated battle state sComSimBattleState. */
unk_func_84154B0C *BattleCom_GetSimBattleState(void) {
    return (unk_func_84154B0C *)sComSimBattleState;
}

/* Returns the simulated current weather byte stored at sComSimWeather. */
u8 BattleCom_GetSimWeather(void) {
    return sComSimWeather;
}

/* Returns the battle side index (0 or 1) currently making a COM decision from sComSimDecidingSide. */
u8 BattleCom_GetDecidingSide(void) {
    return sComSimDecidingSide;
}

/* Returns pointer to side arg0's 0xCC-byte simulated side state in sComSimBattleState. */
unk_D_8419E780 *BattleCom_GetSimSideState(u8 arg0) {
    return sComSimBattleState + arg0 * 0xCC;
}

/* Returns pointer to side arg0's simulated active Pokemon record in sComSimBattleState. */
unk_func_84154C10 *BattleCom_GetSimActiveMon(u8 arg0) {
    return sComSimBattleState + arg0 * 0xCC + 8;
}

/* Checks whether any alive picked Pokemon on side arg0 has a status matching bitmask arg1. */
s32 BattleCom_TeamHasAliveStatusMask(u8 arg0, u16 arg1) {
    s32 i = 0;
    BattleTeam *record = sBattleTeams[arg0];

    for (; i < record->pickedCount; i++) {
        if ((record->party[i].hp != 0) && (record->party[i].statusCondition & arg1)) {
            return 1;
        }
    }
    return 0;
}

/* Loads COM's own active Pokemon's full live runtime and party fields into a simulated mon record. */
void BattleCom_LoadSimOwnActiveMon(unk_func_84154C10 *arg0, u8 arg1) {
    BattleMonRuntime *value = sBattleActiveMons[arg1];
    BattleMon *aux = sBattleActivePartyMons[arg1];
    arg0->species = value->species;
    arg0->heldItem = aux->heldItem;
    arg0->statusCondition = aux->statusCondition;
    arg0->type1 = value->type1;
    arg0->type2 = value->type2;
    arg0->moves[0] = value->moves[0];
    arg0->moves[1] = value->moves[1];
    arg0->moves[2] = value->moves[2];
    arg0->moves[3] = value->moves[3];
    arg0->pp[0] = value->pp[0];
    arg0->pp[1] = value->pp[1];
    arg0->pp[2] = value->pp[2];
    arg0->pp[3] = value->pp[3];
    arg0->level = aux->level;
    arg0->hp = aux->hp;
    arg0->maxHp = aux->maxHp;
    arg0->unmodifiedAttack = value->unmodifiedAttack;
    arg0->unmodifiedDefense = value->unmodifiedDefense;
    arg0->unmodifiedSpeed = value->unmodifiedSpeed;
    arg0->unmodifiedSpecialAttack = value->unmodifiedSpecialAttack;
    arg0->unmodifiedSpecialDefense = value->unmodifiedSpecialDefense;
    arg0->modifiedAttack = value->modifiedAttack;
    arg0->modifiedDefense = value->modifiedDefense;
    arg0->modifiedSpeed = value->modifiedSpeed;
    arg0->modifiedSpecialAttack = value->modifiedSpecialAttack;
    arg0->modifiedSpecialDefense = value->modifiedSpecialDefense;
    arg0->statStages[0] = value->statStages[0];
    arg0->statStages[1] = value->statStages[1];
    arg0->statStages[2] = value->statStages[2];
    arg0->statStages[3] = value->statStages[3];
    arg0->statStages[4] = value->statStages[4];
    arg0->statStages[5] = value->statStages[5];
    arg0->statStages[6] = value->statStages[6];
    arg0->friendship = aux->friendship;
    arg0->dvs = value->dvs;
    arg0->substituteHp = value->substituteHp;
    arg0->subStatus1 = value->subStatus1;
    arg0->subStatus2 = value->subStatus2;
    arg0->subStatus3 = value->subStatus3;
    arg0->subStatus4 = value->subStatus4;
    arg0->subStatus5 = value->subStatus5;
    arg0->unk_1A = value->unk_12;
    arg0->unk_1B = value->unk_13[0];
    arg0->unk_1C = value->unk_13[1];
    arg0->unk_1D = value->unk_13[2];
    arg0->unk_1E = value->unk_13[3];
    arg0->unk_1F = value->unk_13[4];
    arg0->unk_20 = value->unk_13[5];
    arg0->unk_21 = value->unk_13[6];
    arg0->unk_23 = value->unk_1B;
    arg0->unk_24 = value->unk_26[0];
    arg0->unk_25 = value->unk_26[1];
    arg0->unk_44 = value->effectCounter;

    arg0->unk_22 = value->unk_13[7];
    arg0->unk_46 = value->unk_30;
    arg0->minimized = value->minimized;
}

/* Populates a simulated Pokemon record directly from sBattleTeams[side]->party[slot] with neutral stages. */
void BattleCom_LoadSimPartyMonDirect(unk_func_84154C10 *arg0, u8 arg1, u8 arg2) {
    BattleMon *p;
    p = &sBattleTeams[arg1]->party[arg2];
    arg0->species = p->species;
    arg0->heldItem = p->heldItem;
    arg0->statusCondition = p->statusCondition;
    arg0->type1 = Pokemon_GetType1(p->species);
    arg0->type2 = Pokemon_GetType2(p->species);
    arg0->moves[0] = p->moves[0];
    arg0->moves[1] = p->moves[1];
    arg0->moves[2] = p->moves[2];
    arg0->moves[3] = p->moves[3];
    arg0->pp[0] = p->pp[0];
    arg0->pp[1] = p->pp[1];
    arg0->pp[2] = p->pp[2];
    arg0->pp[3] = p->pp[3];
    arg0->level = p->level;
    arg0->hp = p->hp;
    arg0->maxHp = p->maxHp;
    arg0->unmodifiedAttack = p->attack;
    arg0->unmodifiedDefense = p->defense;
    arg0->unmodifiedSpeed = p->speed;
    arg0->unmodifiedSpecialAttack = p->specialAttack;
    arg0->unmodifiedSpecialDefense = p->specialDefense;
    arg0->modifiedAttack = p->attack;
    arg0->modifiedDefense = p->defense;
    arg0->modifiedSpeed = p->speed;
    arg0->modifiedSpecialAttack = p->specialAttack;
    arg0->modifiedSpecialDefense = p->specialDefense;
    arg0->statStages[0] = 7;
    arg0->statStages[1] = 7;
    arg0->statStages[2] = 7;
    arg0->statStages[3] = 7;
    arg0->statStages[4] = 7;
    arg0->statStages[5] = 7;
    arg0->statStages[6] = 7;
    arg0->friendship = p->friendship;
    arg0->dvs = p->dvs;
    arg0->substituteHp = 0;
    arg0->subStatus1 = 0;
    arg0->subStatus2 = 0;
    arg0->subStatus3 = 0;
    arg0->subStatus4 = 0;
    arg0->subStatus5 = 0;
    arg0->unk_1A = 0;
    arg0->unk_1B = 0;
    arg0->unk_1C = 0;
    arg0->unk_1D = 0;
    arg0->unk_1E = 0;
    arg0->unk_1F = 0;
    arg0->unk_20 = 0;
    arg0->unk_21 = 0;
    arg0->unk_23 = 0;
    arg0->unk_24 = 0;
    arg0->unk_25 = 0;
    arg0->unk_44 = 0;
    arg0->unk_22 = 0;
    arg0->unk_46 = 0;
    arg0->minimized = 0;
}

/* Populates a simulated Pokemon record on switch-in from party data and the COM side's cached party-slot knowledge. */
s32 BattleCom_LoadSimSwitchInMon(unk_func_84154C10 *arg0, u8 arg1, u8 arg2) {
    u8 *side;
    u8 *state;

    state = (u8 *) sBattleTeams[arg1] + arg2 * sizeof(BattleMon);
    side = sComSimBattleState + (u32)arg1 * 0xCC + (u32)arg2 * 0x14;

    arg0->species = ((BattleTeam *)state)->party[0].species;
    arg0->heldItem = side[0x5C];
    side += 0x54;
    state += 0x18;
    arg0->statusCondition = ((BattleMon *)state)->statusCondition;
    arg0->type1 = Pokemon_GetType1(((BattleMon *)state)->species);
    arg0->type2 = Pokemon_GetType2(((BattleMon *)state)->species);
    arg0->moves[0] = side[0];
    arg0->moves[1] = side[1];
    arg0->moves[2] = side[2];
    arg0->moves[3] = side[3];
    arg0->pp[0] = side[4];
    arg0->pp[1] = side[5];
    arg0->pp[2] = side[6];
    arg0->pp[3] = side[7];
    arg0->level = ((BattleMon *)state)->level;
    arg0->hp = ((BattleMon *)state)->hp;
    arg0->maxHp = ((BattleMon *)state)->maxHp;
    arg0->unmodifiedAttack = ((unk_func_8415541C *)side)->attack;
    arg0->unmodifiedDefense = ((unk_func_8415541C *)side)->defense;
    arg0->unmodifiedSpeed = ((unk_func_8415541C *)side)->speed;
    arg0->unmodifiedSpecialAttack = ((unk_func_8415541C *)side)->specialAttack;
    arg0->unmodifiedSpecialDefense = ((unk_func_8415541C *)side)->specialDefense;
    arg0->modifiedAttack = ((unk_func_8415541C *)side)->attack;
    arg0->modifiedDefense = ((unk_func_8415541C *)side)->defense;
    arg0->modifiedSpeed = ((unk_func_8415541C *)side)->speed;
    arg0->modifiedSpecialAttack = ((unk_func_8415541C *)side)->specialAttack;
    arg0->modifiedSpecialDefense = ((unk_func_8415541C *)side)->specialDefense;
    arg0->statStages[0] = 7;
    arg0->statStages[1] = 7;
    arg0->statStages[2] = 7;
    arg0->statStages[3] = 7;
    arg0->statStages[4] = 7;
    arg0->statStages[5] = 7;
    arg0->statStages[6] = 7;
    arg0->friendship = side[9];
    arg0->dvs = ((BattleMon *)state)->dvs;
    arg0->substituteHp = 0;
    arg0->subStatus1 = 0;
    arg0->subStatus2 = 0;
    arg0->subStatus3 = 0;
    arg0->subStatus4 = 0;
    arg0->subStatus5 = 0;
    arg0->unk_1A = 0;
    arg0->unk_1B = 0;
    arg0->unk_1C = 0;
    arg0->unk_1D = 0;
    arg0->unk_1E = 0;
    arg0->unk_1F = 0;
    arg0->unk_20 = 0;
    arg0->unk_21 = 0;
    arg0->unk_23 = 0;
    arg0->unk_24 = 0;
    arg0->unk_25 = 0;
    arg0->unk_44 = 0;
    arg0->unk_22 = 0;
    arg0->unk_46 = 0;
    arg0->minimized = 0;
}

/* mkdraft:BattleCom_LoadSimOppActiveMon begin */
extern MoveStatRecord *BattleCom_GetMonTrackedRecord(u8, u8);
extern MoveStatSelected *BattleCom_GetActiveTrackedMoves(u8 arg0);

/* Populates the opposing active Pokemon's simulated record using COM's tracked opponent knowledge plus public battle state. */
void BattleCom_LoadSimOppActiveMon(unk_func_84154C10 *arg0, u8 arg1, u8 arg2) {
    MoveStatSelected *sp1C;
    MoveStatRecord *temp_v0;
    BattleMonRuntime *temp_v1;
    BattleMon *temp_a1;

    sp1C = BattleCom_GetActiveTrackedMoves(arg1);
    temp_v0 = BattleCom_GetMonTrackedRecord(arg1, arg2);
    temp_v1 = sBattleActiveMons[arg1];
    temp_a1 = &sBattleTeams[arg1]->party[arg2];
    arg0->species = temp_v1->species;
    arg0->heldItem = temp_v0->unk_0B;
    arg0->statusCondition = temp_a1->statusCondition;
    arg0->type1 = temp_v1->type1;
    arg0->type2 = temp_v1->type2;
    arg0->moves[0] = sp1C->moves[0];
    arg0->moves[1] = sp1C->moves[1];
    arg0->moves[2] = sp1C->moves[2];
    arg0->moves[3] = sp1C->moves[3];
    arg0->pp[0] = temp_v1->pp[0];
    arg0->pp[1] = temp_v1->pp[1];
    arg0->pp[2] = temp_v1->pp[2];
    arg0->pp[3] = temp_v1->pp[3];
    arg0->level = temp_a1->level;
    arg0->hp = temp_a1->hp;
    arg0->maxHp = temp_a1->maxHp;
    arg0->unmodifiedAttack = temp_v0->attack;
    arg0->unmodifiedDefense = temp_v0->defense;
    arg0->unmodifiedSpeed = temp_v0->speed;
    arg0->unmodifiedSpecialAttack = temp_v0->special_attack;
    arg0->unmodifiedSpecialDefense = temp_v0->special_defense;
    arg0->modifiedAttack = sp1C->attack;
    arg0->modifiedDefense = sp1C->defense;
    arg0->modifiedSpeed = sp1C->speed;
    arg0->modifiedSpecialAttack = sp1C->special_attack;
    arg0->modifiedSpecialDefense = sp1C->special_defense;
    arg0->statStages[0] = temp_v1->statStages[0];
    arg0->statStages[1] = temp_v1->statStages[1];
    arg0->statStages[2] = temp_v1->statStages[2];
    arg0->statStages[3] = temp_v1->statStages[3];
    arg0->statStages[4] = temp_v1->statStages[4];
    arg0->statStages[5] = temp_v1->statStages[5];
    arg0->statStages[6] = temp_v1->statStages[6];
    arg0->friendship = temp_v0->unk_0C[0];
    arg0->dvs = temp_a1->dvs;
    arg0->substituteHp = temp_v1->substituteHp;
    arg0->subStatus1 = temp_v1->subStatus1;
    arg0->subStatus2 = temp_v1->subStatus2;
    arg0->subStatus3 = temp_v1->subStatus3;
    arg0->subStatus4 = temp_v1->subStatus4;
    arg0->subStatus5 = temp_v1->subStatus5;
    arg0->unk_1A = temp_v1->unk_12;
    arg0->unk_1B = temp_v1->unk_13[0];
    arg0->unk_1C = temp_v1->unk_13[1];
    arg0->unk_1D = temp_v1->unk_13[2];
    arg0->unk_1E = temp_v1->unk_13[3];
    arg0->unk_1F = temp_v1->unk_13[4];
    arg0->unk_20 = temp_v1->unk_13[5];
    arg0->unk_21 = temp_v1->unk_13[6];
    arg0->unk_23 = temp_v1->unk_1B;
    arg0->unk_24 = temp_v1->unk_26[0];
    arg0->unk_25 = temp_v1->unk_26[1];
    arg0->unk_44 = temp_v1->effectCounter;
    arg0->unk_22 = temp_v1->unk_13[7];
    arg0->unk_46 = temp_v1->unk_30;
    arg0->minimized = temp_v1->minimized;
}
/* mkdraft:BattleCom_LoadSimOppActiveMon end */

/* Copies a COM party Pokemon's true moves, held item, friendship, and stats into the simulation party cache. */
void BattleCom_CacheOwnPartySlot(unk_func_8415541C *arg0, u8 arg1, u8 arg2) {
    BattleMon *mon;

    mon = &sBattleTeams[arg1]->party[arg2];
    arg0->moves[0] = mon->moves[0];
    arg0->moves[1] = mon->moves[1];
    arg0->moves[2] = mon->moves[2];
    arg0->moves[3] = mon->moves[3];
    arg0->heldItem = mon->heldItem;
    arg0->friendship = mon->friendship;
    arg0->attack = mon->attack;
    arg0->defense = mon->defense;
    arg0->speed = mon->speed;
    arg0->specialAttack = mon->specialAttack;
    arg0->specialDefense = mon->specialDefense;
}

extern MoveStatRecord *BattleCom_GetMonTrackedRecord(u8, u8);
/* Copies an opposing party Pokemon's tracked moves, item, friendship, and estimated stats into the simulation party cache. */
void BattleCom_CacheOppPartySlot(unk_func_8415541C *arg0, u8 arg1, u8 arg2) {
    MoveStatRecord *value;
    value = BattleCom_GetMonTrackedRecord(arg1, arg2);
    arg0->moves[0] = value->moves[0];
    arg0->moves[1] = value->moves[1];
    arg0->moves[2] = value->moves[2];
    arg0->moves[3] = value->moves[3];
    arg0->heldItem = value->unk_0B;
    arg0->friendship = value->unk_0C[0];
    arg0->attack = value->attack;
    arg0->defense = value->defense;
    arg0->speed = value->speed;
    arg0->specialAttack = value->special_attack;
    arg0->specialDefense = value->special_defense;
}

/* Returns 1 if the simulated Pokemon's type1 or type2 equals arg1. */
s32 BattleCom_SimMonHasType(unk_func_84154C10 *arg0, u8 arg1) {
    s32 result;
    result = (arg0->type1 == arg1);
    if (result == 0) {
        result = (arg0->type2 == arg1);
    }
    return result;
}

/* Computes type effectiveness of move type arg1 against simulated defender arg0 (respecting Foresight). */
void BattleCom_GetSimTypeEffectiveness(unk_func_84154C10 *arg0, u8 arg1) {
    Type_GetEffectiveness(arg1, arg0->type1, arg0->type2, (arg0->subStatus1 & SUBSTATUS1_IDENTIFIED) != 0);
}

extern void _bcopy(void *source, u8 *destination, s32 size);
/* Checks whether a simulated Pokemon knows a damaging move (power >= 2) of the specified type. */
s32 BattleRecord_HasPoweredMoveOfType(unk_func_84154C10 *record, u8 type) {
    s32 i;
    const u8 *cursor;
    u8 move;

    i = 0;
    cursor = record;
    for (; i != 4; i++, cursor++) {
        move = cursor[4];
        if (move == 0) {
            return 0;
        }
        if (type == Move_GetType((u8)move) && Move_GetPower((u8)move) >= 2) {
            return 1;
        }
    }
    return 0;
}

/* Checks whether a simulated Pokemon's moves[0..3] contains the given move ID. */
s32 BattleRecord_HasMove(unk_func_84154C10 *record, u8 move) {
    s32 i;
    u8 current;

    for (i = 0; i < 4; i++) {
        current = record->moves[i];
        if (current == move) {
            return 1;
        }
    }
    return 0;
}

/* Checks whether a simulated Pokemon has any known move (stopping at 0xFF) with move effect arg1. */
s32 BattleCom_SimMonHasMoveEffect(unk_func_84154C10 *arg0, u8 arg1)
{
    s32 var_s0;
    u8 *var_s1;
    u8 var_s3;
    s32 var_s4;
    s32 var_s5;
    u8 temp_a0;

    var_s3 = arg1;
    var_s0 = 0;
    var_s1 = arg0;
    var_s4 = 0xFF;
    var_s5 = 4;
loop_1:
    temp_a0 = var_s1[4];
    if (temp_a0 != var_s4) {
        if (var_s3 == Move_GetEffect(temp_a0)) {
            return 1;
        }
        var_s0 += 1;
        var_s1 += 1;
        if (var_s0 == var_s5) {
            goto block_5;
        }
        goto loop_1;
    }
block_5:
    return 0;
}

/* Pushes a 0x19C-byte copy of COM simulation state sComSimBattleState onto snapshot stack sComSimSnapshotStack. */
void BattleState_PushSnapshot(void) {
    _bcopy(sComSimBattleState, &sComSimSnapshotStack[sComSimSnapshotStack[0]++ * 0x19C + 4], 0x19C);
}

/* Pops and restores the top 0x19C-byte COM simulation snapshot from sComSimSnapshotStack into sComSimBattleState. */
void BattleCom_PopSimSnapshot(void)
{
  u8 temp_v0;
  temp_v0 = ((*sComSimSnapshotStack) - 1) & 0xFF;
 *sComSimSnapshotStack = temp_v0; _bcopy((sComSimSnapshotStack + (temp_v0 * 0x19C)) + 4, sComSimBattleState, 0x19C);
}
