#include "global.h"
#include "fragment79.h"
#include "638E0.h"
#include "615D0.h"

void BattleMoveState_RefreshSelectedStats(u8 side) {
    u8 *stat_base;
    u8 selected_record;

    selected_record = sBattleTeams[side]->activePartyIndex;
    stat_base = (u8 *)(D_8419EE00 + side) + selected_record * sizeof(MoveStatRecord);
    func_84125508((u8 *)&(D_8419EE00 + side)->attack, ((MoveStatSide *)stat_base)->records[0].attack, sBattleActiveMons[side]->statStages[0]);
    func_84125508((u8 *)&(D_8419EE00 + side)->defense, ((MoveStatSide *)stat_base)->records[0].defense, sBattleActiveMons[side]->statStages[1]);
    func_84125508((u8 *)&(D_8419EE00 + side)->speed, ((MoveStatSide *)stat_base)->records[0].speed, sBattleActiveMons[side]->statStages[2]);
    func_84125508((u8 *)&(D_8419EE00 + side)->special_attack, ((MoveStatSide *)stat_base)->records[0].special_attack, sBattleActiveMons[side]->statStages[3]);
    func_84125508((u8 *)&(D_8419EE00 + side)->special_defense, ((MoveStatSide *)stat_base)->records[0].special_defense, sBattleActiveMons[side]->statStages[4]);
    stat_base = (u8 *)(D_8419EE00 + side);
    if (sBattleActivePartyMons[side]->statusCondition & 0x40) {
        ((MoveStatSide *)stat_base)->speed >>= 2;
    }
    if (sBattleActivePartyMons[side]->statusCondition & 0x10) {
        ((MoveStatSide *)stat_base)->attack >>= 1;
    }
    D_8419EE00[side].records[sBattleTeams[side]->activePartyIndex].unk_0B = sBattleActivePartyMons[side]->heldItem;
    D_8419EE00[1 - side].records[sBattleTeams[1 - side]->activePartyIndex].unk_0B = sBattleActivePartyMons[1 - side]->heldItem;
}

void func_84155A1C(void) {
    BattleMoveState_RefreshSelectedStats(0);
    BattleMoveState_RefreshSelectedStats(1);
}

void BattleMoveState_CopySelectedMoves(u8 side) {
    u8 *base;
    u8 *current;
    u8 *selected;
    s32 i;

    base = (u8 *) &D_8419EE00[side];
    current = base + 2;
    selected = base;
    selected += sBattleTeams[side]->activePartyIndex * 0x18;
    selected += 0x12;
    for (i = 0; i < 4; i++) {
        current[i + 1] = selected[i + 1];
    }
}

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
                D_8419EE00[side].records[selected].unk_05[opposing] = move;
                break;
        }
    }
}

extern void func_84156674(u8, u8, u8);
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
            func_84156674(side, selected, 0x4);
            break;
        case 0x90:
            func_84156674(side, selected, 0x8);
            break;
        case 0x62:
            func_84156674(side, selected, 0x10);
            break;
    }
    BattleMoveState_RecordMoveAgainstSlot(side, selected, opposing, move);
}

void BattleMoveState_UpdateMoveSlot(u8 side, u8 slot) {
    u8 selected;
    u8 move;

    selected = sBattleTeams[side]->activePartyIndex;
    if (slot < 4) {
        move = sBattleActiveMons[side]->moves[(u32)slot];
        D_8419EE00[side].records[selected].moves[(u32)slot] = move;
        D_8419EE00[side].moves[(u32)slot] = move;
        BattleMoveState_ApplySelectedMoveEffects(side, move);
    }
}

u8 func_84155D5C(u8 arg0, u8 arg1, u8 arg2) {
    return D_8419EE00[arg0].records[arg1].unk_05[arg2];
}

extern s32 func_800630C0(u8);
u8 BattleMoveState_FindStrongestMove(u8 side, u8 category) {
    u8 active_side;
    u16 best_power;
    u8 best_move;
    s32 slot;
    u8 move;

    active_side = func_84154B24();
    best_move = 0;
    best_power = 1;
    for (slot = 0; slot < 4; slot++) {
        if (active_side == side) {
            move = sBattleActiveMons[active_side]->moves[slot];
        } else {
            move = D_8419EE00[side].moves[slot];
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


void func_84155F28(u8 arg0, u8 arg1) {
    MoveStatRecord *record;
    unk_BattleTeam_49C *context;
    s32 i;
    BattleMon *party;
    context = func_8414A3A0(1 - arg0);
    party = &sBattleTeams[arg0]->party[arg1];
    if (party->species == 202) {
        record = &D_8419EE00[arg0].records[arg1];
        for (i = 0; i < 4; i++) {
            record->moves[i] = party->moves[i];
        }
        record->flags |= 0x1E;
    } else if (*(u32 *)context & 0x8000) {
        record = &D_8419EE00[arg0].records[arg1];
        for (i = 0; i < 4; i++) {
            record->moves[i] = (i == 0 ? (record->flags |= 2, party->moves[i]) : party->moves[i]);
        }
    } else {
        record = &D_8419EE00[arg0].records[arg1];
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

void BattleMoveState_RefreshSelectedMoves(u8 side) {
    u8 *base;
    u8 *current;
    u8 *selected;
    s32 i;

    base = (u8 *) &D_8419EE00[side];
    current = base + 2;
    selected = base;
    selected += sBattleTeams[side]->activePartyIndex * 0x18;
    selected += 0x12;
    for (i = 0; i < 4; i++) {
        current[i + 1] = selected[i + 1];
    }
}

void BattleMoveState_CopyPartyStatToRecord(u8 side, u8 slot, u8 stat) {
    BattleMon *party;

    party = &sBattleTeams[side]->party[slot];
    switch (stat) {
        case 0:
            D_8419EE00[side].records[slot].attack = party->attack;
            break;
        case 1:
            D_8419EE00[side].records[slot].defense = party->defense;
            break;
        case 2:
            D_8419EE00[side].records[slot].speed = party->speed;
            break;
        case 3:
            D_8419EE00[side].records[slot].special_attack = party->specialAttack;
            break;
        case 4:
            D_8419EE00[side].records[slot].special_defense = party->specialDefense;
            break;
    }
}

void func_84156464(u8 arg0) {
    s32 i;
    D_8419EE00[arg0].phase = 1;
    i = 0;
    while (i < sBattleTeams[arg0]->broughtCount) {
        func_84155F28(arg0, i);
        i++;
    }
    BattleMoveState_RefreshSelectedMoves(arg0);
}

void func_84156510(void) {
    s32 i;
    i = 0;
    while (i != 2) {
        func_84156464(i);
        i += 1;
    }
}

u8 *func_84156550(void) {
    return (u8 *) D_8419EE00;
}

u8 *func_8415655C(u8 arg0) {
    return (u8 *) &D_8419EE00[arg0];
}

u8 *func_84156590(u8 arg0, u8 arg1) {
    return (u8 *) &D_8419EE00[arg0].records[arg1];
}

MoveStatSelected *func_841565E0(u8 arg0) {
    return (MoveStatSelected *)&D_8419EE00[arg0].unk_02;
}

s32 func_84156618(u8 arg0, u8 arg1, u8 arg2) {
    return (D_8419EE00[arg0].records[arg1].flags & arg2) != 0;
}

void func_84156674(u8 arg0, u8 arg1, u8 arg2) {
    D_8419EE00[arg0].records[arg1].flags |= arg2;
}

void func_841566D0(u8 arg0, u8 arg1, u8 arg2) {
    D_8419EE00[arg0].records[arg1].flags &= ~arg2;
}

void func_84156730(u8 arg0, u8 arg1) {
    D_8419EE00[arg0].flags |= arg1;
}

s32 func_84156774(u8 arg0, u8 arg1) {
    return (D_8419EE00[arg0].flags & arg1) != 0;
}

void func_841567B8(u8 arg0, u8 arg1) {
    D_8419EE00[arg0].flags &= ~arg1;
}

s32 func_84156800(s32 arg0, s32 arg1) {
    return arg0;
}

void func_8415680C(void) {
}

void func_84156814(void) {}
