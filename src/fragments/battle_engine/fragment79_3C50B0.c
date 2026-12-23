#include "global.h"
#include "fragment79.h"
#include "638E0.h"
#include "615D0.h"

/* Recomputes stage- and status-modified tracked active stats and observed held items for one side. */
void BattleMoveState_RefreshSelectedStats(u8 side) {
    u8 *stat_base;
    u8 selected_record;

    selected_record = sBattleTeams[side]->activePartyIndex;
    stat_base = (u8 *)(sComTrackedMoveMemory + side) + selected_record * sizeof(MoveStatRecord);
    BattleStats_ApplyStageMultiplier(&(sComTrackedMoveMemory + side)->attack, ((MoveStatSide *)stat_base)->records[0].attack, sBattleActiveMons[side]->statStages[0]);
    BattleStats_ApplyStageMultiplier(&(sComTrackedMoveMemory + side)->defense, ((MoveStatSide *)stat_base)->records[0].defense, sBattleActiveMons[side]->statStages[1]);
    BattleStats_ApplyStageMultiplier(&(sComTrackedMoveMemory + side)->speed, ((MoveStatSide *)stat_base)->records[0].speed, sBattleActiveMons[side]->statStages[2]);
    BattleStats_ApplyStageMultiplier(&(sComTrackedMoveMemory + side)->special_attack, ((MoveStatSide *)stat_base)->records[0].special_attack, sBattleActiveMons[side]->statStages[3]);
    BattleStats_ApplyStageMultiplier(&(sComTrackedMoveMemory + side)->special_defense, ((MoveStatSide *)stat_base)->records[0].special_defense, sBattleActiveMons[side]->statStages[4]);
    stat_base = (u8 *)(sComTrackedMoveMemory + side);
    if (sBattleActivePartyMons[side]->statusCondition & STATUS_PARALYSIS) {
        ((MoveStatSide *)stat_base)->speed >>= 2;
    }
    if (sBattleActivePartyMons[side]->statusCondition & STATUS_BURN) {
        ((MoveStatSide *)stat_base)->attack >>= 1;
    }
    sComTrackedMoveMemory[side].records[sBattleTeams[side]->activePartyIndex].unk_0B = sBattleActivePartyMons[side]->heldItem;
    sComTrackedMoveMemory[1 - side].records[sBattleTeams[1 - side]->activePartyIndex].unk_0B = sBattleActivePartyMons[1 - side]->heldItem;
}

/* Refreshes tracked stage/status-modified active stats for both battle sides. */
void BattleCom_RefreshAllTrackedStats(void) {
    BattleMoveState_RefreshSelectedStats(0);
    BattleMoveState_RefreshSelectedStats(1);
}

/* Copies the active party slot's 4 tracked moves into sComTrackedMoveMemory[side].moves[0..3]. */
void BattleMoveState_CopySelectedMoves(u8 side) {
    u8 *base;
    u8 *current;
    u8 *selected;
    s32 i;

    base = (u8 *) &sComTrackedMoveMemory[side];
    current = base + 2;
    selected = base;
    selected += sBattleTeams[side]->activePartyIndex * 0x18;
    selected += 0x12;
    for (i = 0; i < 4; i++) {
        current[i + 1] = selected[i + 1];
    }
}

/* Records the last standard damaging move used by a party slot against a specific opposing party slot. */
void BattleMoveState_RecordMoveAgainstSlot(u8 side, u8 selected, u8 opposing, u8 move) {
    if (Move_GetPower(move) != 0) {
        switch (Move_GetEffect(move)) {
            case 3:
            case 7:
            case 8:
            case 26:
            case 38:
            case 89:
            case 144:
            case 148:
            case 154:
                break;
            default:
                sComTrackedMoveMemory[side].records[selected].unk_05[opposing] = move;
                break;
        }
    }
}

extern void BattleCom_SetMonTrackedFlag(u8, u8, u8);
/* Sets tracked tactical flags for Counter (0x4), Mirror Coat (0x8), or Destiny Bond (0x10) and logs matchup move. */
void BattleMoveState_ApplySelectedMoveEffects(u8 side, u8 move) {
    u8 effect;
    u8 other;
    u8 selected;
    u8 opposing;

    effect = Move_GetEffect(move);
    other = 1 - side;
    selected = sBattleTeams[side]->activePartyIndex;
    opposing = sBattleTeams[other]->activePartyIndex;
    switch (effect) {
        case 0x59:
            BattleCom_SetMonTrackedFlag(side, selected, 0x4);
            break;
        case 0x90:
            BattleCom_SetMonTrackedFlag(side, selected, 0x8);
            break;
        case 0x62:
            BattleCom_SetMonTrackedFlag(side, selected, 0x10);
            break;
    }
    BattleMoveState_RecordMoveAgainstSlot(side, selected, opposing, move);
}

/* Reveals a move used from slot 0..3 into COM's tracked move memory and applies tracked tactical flags. */
void BattleMoveState_UpdateMoveSlot(u8 side, u8 slot) {
    u8 selected;
    u8 move;

    selected = sBattleTeams[side]->activePartyIndex;
    if (slot < 4) {
        move = sBattleActiveMons[side]->moves[(u32)slot];
        sComTrackedMoveMemory[side].records[selected].moves[(u32)slot] = move;
        sComTrackedMoveMemory[side].moves[(u32)slot] = move;
        BattleMoveState_ApplySelectedMoveEffects(side, move);
    }
}

/* Returns the last damaging move recorded by side arg0's party slot arg1 against opposing party slot arg2. */
u8 BattleCom_GetRecordedMatchupMove(u8 arg0, u8 arg1, u8 arg2) {
    return sComTrackedMoveMemory[arg0].records[arg1].unk_05[arg2];
}

extern s32 func_800630C0(u8);
/* Finds the highest-power physical (category 0) or special (category 1) move among a side's active or tracked moves. */
u8 BattleMoveState_FindStrongestMove(u8 side, u8 category) {
    u8 active_side;
    u16 best_power;
    u8 best_move;
    s32 slot;
    u8 move;

    active_side = BattleCom_GetDecidingSide();
    best_move = 0;
    best_power = 1;
    for (slot = 0; slot < 4; slot++) {
        if (active_side == side) {
            move = sBattleActiveMons[active_side]->moves[slot];
        } else {
            move = sComTrackedMoveMemory[side].moves[slot];
        }
        if (move != 0xFF) {
            switch (category) {
                case 0:
                    if (func_800630C0(move) && best_power < Move_GetPower(move)) {
                        best_power = Move_GetPower(move);
                        best_move = move;
                    }
                    break;
                case 1:
                    if (!func_800630C0(move) && best_power < Move_GetPower(move)) {
                        best_power = Move_GetPower(move);
                        best_move = move;
                    }
                    break;
            }
        }
    }
    return best_move;
}


/* Initializes one party Pokemon's COM tracking record with moves, item presence, default friendship, and estimated stats. */
void BattleCom_InitTrackedMonRecord(u8 arg0, u8 arg1) {
    MoveStatRecord *record;
    unk_BattleTeam_49C *context;
    s32 i;
    BattleMon *party;
    context = BattleCom_GetTrainerProfile(1 - arg0);
    party = &sBattleTeams[arg0]->party[arg1];
    if (party->species == 202) {
        record = &sComTrackedMoveMemory[arg0].records[arg1];
        for (i = 0; i < 4; i++) {
            record->moves[i] = party->moves[i];
        }
        record->flags |= 0x1E;
    } else if (*(u32 *)context & 0x8000) {
        record = &sComTrackedMoveMemory[arg0].records[arg1];
        for (i = 0; i < 4; i++) {
            record->moves[i] = (i == 0 ? (record->flags |= 2, party->moves[i]) : party->moves[i]);
        }
    } else {
        record = &sComTrackedMoveMemory[arg0].records[arg1];
        i = 0;
        do {
            record->moves[i] = 255;
            i++;
        } while (i < 4);
    }
    for (i = 0; i < 6; i++) {
        record->unk_05[i] = 0;
    }
    record->unk_0B = party->heldItem ? 255 : 0;
    record->unk_0C[0] = 70;
    record->attack = Pokemon_CalculateStat(1, party->species, ((0U - context->unk_04) << 8) + 0xFF00, party->level, party->dvs);
    record->defense = Pokemon_CalculateStat(2, party->species, ((0U - context->unk_04) << 8) + 0xFF00, party->level, party->dvs);
    record->speed = party->speed;
    record->special_attack = Pokemon_CalculateStat(4, party->species, ((0U - context->unk_04) << 8) + 0xFF00, party->level, party->dvs);
    record->special_defense = Pokemon_CalculateStat(5, party->species, ((0U - context->unk_04) << 8) + 0xFF00, party->level, party->dvs);
}

/* Copies the active party slot's 4 tracked moves into sComTrackedMoveMemory[side].moves[0..3] after tracking initialization. */
void BattleMoveState_RefreshSelectedMoves(u8 side) {
    u8 *base;
    u8 *current;
    u8 *selected;
    s32 i;

    base = (u8 *) &sComTrackedMoveMemory[side];
    current = base + 2;
    selected = base;
    selected += sBattleTeams[side]->activePartyIndex * 0x18;
    selected += 0x12;
    for (i = 0; i < 4; i++) {
        current[i + 1] = selected[i + 1];
    }
}

/* Copies one true base stat (0..4 = Atk/Def/Spd/SpA/SpD) from party data into COM's tracked MoveStatRecord. */
void BattleMoveState_CopyPartyStatToRecord(u8 side, u8 slot, u8 stat) {
    BattleMon *party;

    party = &sBattleTeams[side]->party[slot];
    switch (stat) {
        case 0:
            sComTrackedMoveMemory[side].records[slot].attack = party->attack;
            break;
        case 1:
            sComTrackedMoveMemory[side].records[slot].defense = party->defense;
            break;
        case 2:
            sComTrackedMoveMemory[side].records[slot].speed = party->speed;
            break;
        case 3:
            sComTrackedMoveMemory[side].records[slot].special_attack = party->specialAttack;
            break;
        case 4:
            sComTrackedMoveMemory[side].records[slot].special_defense = party->specialDefense;
            break;
    }
}

/* Initializes COM tracked move/stat memory for all brought Pokemon on one side. */
void BattleCom_InitSideTrackedMemory(u8 arg0) {
    s32 i;
    sComTrackedMoveMemory[arg0].phase = 1;
    i = 0;
    while (i < sBattleTeams[arg0]->broughtCount) {
        BattleCom_InitTrackedMonRecord(arg0, i);
        i++;
    }
    BattleMoveState_RefreshSelectedMoves(arg0);
}

/* Initializes COM tracked move/stat memory for both battle sides at battle start. */
void BattleCom_InitAllTrackedMemory(void) {
    s32 i;
    i = 0;
    while (i != 2) {
        BattleCom_InitSideTrackedMemory(i);
        i += 1;
    }
}

/* Returns pointer to the root sComTrackedMoveMemory tracked move/stat memory array. */
u8 *BattleCom_GetTrackedMemoryArray(void) {
    return (u8 *) sComTrackedMoveMemory;
}

/* Returns pointer to side arg0's MoveStatSide tracking struct in sComTrackedMoveMemory. */
u8 *BattleCom_GetSideTrackedMemory(u8 arg0) {
    return (u8 *) &sComTrackedMoveMemory[arg0];
}

/* Returns pointer to party slot arg1's MoveStatRecord on side arg0. */
MoveStatRecord *BattleCom_GetMonTrackedRecord(u8 arg0, u8 arg1) {
    return &sComTrackedMoveMemory[arg0].records[arg1];
}

/* Returns pointer to side arg0's active MoveStatSelected sub-struct (tracked active moves and modified stats). */
MoveStatSelected *BattleCom_GetActiveTrackedMoves(u8 arg0) {
    return (MoveStatSelected *)&sComTrackedMoveMemory[arg0].unk_02;
}

/* Tests whether bitmask arg2 is set on party slot arg1's tracked MoveStatRecord flags. */
s32 BattleCom_HasMonTrackedFlag(u8 arg0, u8 arg1, u8 arg2) {
    return (sComTrackedMoveMemory[arg0].records[arg1].flags & arg2) != 0;
}

/* Sets bitmask arg2 on party slot arg1's tracked MoveStatRecord flags. */
void BattleCom_SetMonTrackedFlag(u8 arg0, u8 arg1, u8 arg2) {
    sComTrackedMoveMemory[arg0].records[arg1].flags |= arg2;
}

/* Clears bitmask arg2 on party slot arg1's tracked MoveStatRecord flags. */
void BattleCom_ClearMonTrackedFlag(u8 arg0, u8 arg1, u8 arg2) {
    sComTrackedMoveMemory[arg0].records[arg1].flags &= ~arg2;
}

/* Sets bitmask arg1 on side-level sComTrackedMoveMemory[arg0].flags. */
void BattleCom_SetSideTrackedFlag(u8 arg0, u8 arg1) {
    sComTrackedMoveMemory[arg0].flags |= arg1;
}

/* Tests whether bitmask arg1 is set on side-level sComTrackedMoveMemory[arg0].flags. */
s32 BattleCom_HasSideTrackedFlag(u8 arg0, u8 arg1) {
    return (sComTrackedMoveMemory[arg0].flags & arg1) != 0;
}

/* Clears bitmask arg1 on side-level sComTrackedMoveMemory[arg0].flags. */
void BattleCom_ClearSideTrackedFlag(u8 arg0, u8 arg1) {
    sComTrackedMoveMemory[arg0].flags &= ~arg1;
}

/* Returns arg0 unchanged; debug-logging string passthrough stub left over from stripped COM printouts. */
s32 BattleCom_PassDebugNameStub(s32 arg0, s32 arg1) {
    return arg0;
}

/* Empty stub with no callers in fragment79_3C50B0.c. */
void func_8415680C(void) {
}

/* Empty stub called in BattleCom_ExecuteTurnPipeline between candidate evaluation and final command selection. */
void func_84156814(void) {}
