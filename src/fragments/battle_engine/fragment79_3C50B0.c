#include "global.h"
#include "fragment79.h"
#include "638E0.h"
#include "615D0.h"


void BattleMoveState_RefreshSelectedStats(u8 side) {
    u8 *stat_base;
    u8 selected_record;

    selected_record = sBattleTeams[side]->activePartyIndex;
    stat_base = (u8 *)((MoveStatSide *)D_8419EE00 + side) + selected_record * sizeof(MoveStatRecord);
    func_84125508((u8 *)&((MoveStatSide *)D_8419EE00 + side)->attack, *(u16 *)(stat_base + 32), sBattleActiveMons[side]->statStages[0]);
    func_84125508((u8 *)&((MoveStatSide *)D_8419EE00 + side)->defense, *(u16 *)(stat_base + 34), sBattleActiveMons[side]->statStages[1]);
    func_84125508((u8 *)&((MoveStatSide *)D_8419EE00 + side)->speed, *(u16 *)(stat_base + 36), sBattleActiveMons[side]->statStages[2]);
    func_84125508((u8 *)&((MoveStatSide *)D_8419EE00 + side)->special_attack, *(u16 *)(stat_base + 38), sBattleActiveMons[side]->statStages[3]);
    func_84125508((u8 *)&((MoveStatSide *)D_8419EE00 + side)->special_defense, *(u16 *)(stat_base + 40), sBattleActiveMons[side]->statStages[4]);
    stat_base = (u8 *)((MoveStatSide *)D_8419EE00 + side);
    if (sBattleActivePartyMons[side]->statusCondition & 0x40) {
        *(u16 *)(stat_base + 12) >>= 2;
    }
    if (sBattleActivePartyMons[side]->statusCondition & 0x10) {
        *(u16 *)(stat_base + 8) >>= 1;
    }
    ((MoveStatSide *)D_8419EE00)[side].records[sBattleTeams[side]->activePartyIndex].unk_0B = sBattleActivePartyMons[side]->heldItem;
    ((MoveStatSide *)D_8419EE00)[1 - side].records[sBattleTeams[1 - side]->activePartyIndex].unk_0B = sBattleActivePartyMons[1 - side]->heldItem;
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

    base = D_8419EE00 + side * 0x132;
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
                D_8419EE17[side * 306 + selected * 24 + opposing] = move;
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
        ((MoveStatSide *)D_8419EE00)[side].records[selected].moves[(u32)slot] = move;
        ((MoveStatSide *)D_8419EE00)[side].moves[(u32)slot] = move;
        BattleMoveState_ApplySelectedMoveEffects(side, move);
    }
}

u8 func_84155D5C(u8 arg0, u8 arg1, u8 arg2) {
    return D_8419EE17[arg0 * 0x132 + arg1 * 0x18 + arg2];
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
            move = ((MoveStatSide *)D_8419EE00)[side].moves[slot];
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

extern u8 *func_8414A3A0(u8);



void func_84155F28(u8 arg0, u8 arg1) {
    MoveStatRecord *record;
    u8 *context;
    s32 i;
    u8 *party;
    context = func_8414A3A0(1 - arg0);
    party = (u8 *) sBattleTeams[arg0] + arg1 * 88 + 24;
    if (party[0] == 202) {
        record = &((MoveStatSide *)D_8419EE00)[arg0].records[arg1];
        for (i = 0; i < 4; i++) {
            record->moves[i] = party[i + 2];
        }
        record->flags |= 0x1E;
    } else if (*(u32 *)context & 0x8000) {
        record = &((MoveStatSide *)D_8419EE00)[arg0].records[arg1];
        for (i = 0; i < 4; i++) {
            record->moves[i] = (i == 0 ? (record->flags |= 2, party[i + 2]) : party[i + 2]);
        }
    } else {
        record = &((MoveStatSide *)D_8419EE00)[arg0].records[arg1];
        i = 0;
        do {
            record->moves[i] = 255;
            i++;
        } while (i < 4);
    }
    for (i = 0; i < 6; i++) {
        record->unk_05[i] = 0;
    }
    record->unk_0B = party[1] ? 255 : 0;
    record->unk_0C[0] = 70;
    record->attack = Pokemon_CalculateStat(1, party[0], ((0U - context[4]) << 8) + 0xFF00, party[29], *(u16 *)(party + 22));
    record->defense = Pokemon_CalculateStat(2, party[0], ((0U - context[4]) << 8) + 0xFF00, party[29], *(u16 *)(party + 22));
    record->speed = *(u16 *)(party + 46);
    record->special_attack = Pokemon_CalculateStat(4, party[0], ((0U - context[4]) << 8) + 0xFF00, party[29], *(u16 *)(party + 22));
    record->special_defense = Pokemon_CalculateStat(5, party[0], ((0U - context[4]) << 8) + 0xFF00, party[29], *(u16 *)(party + 22));
}

void BattleMoveState_RefreshSelectedMoves(u8 side) {
    u8 *base;
    u8 *current;
    u8 *selected;
    s32 i;

    base = D_8419EE00 + side * 0x132;
    current = base + 2;
    selected = base;
    selected += sBattleTeams[side]->activePartyIndex * 0x18;
    selected += 0x12;
    for (i = 0; i < 4; i++) {
        current[i + 1] = selected[i + 1];
    }
}

void BattleMoveState_CopyPartyStatToRecord(u8 side, u8 slot, u8 stat) {
    u8 *party;

    party = (u8 *) sBattleTeams[side] + slot * 88 + 24;
    switch (stat) {
        case 0:
            ((MoveStatSide *)D_8419EE00)[side].records[slot].attack = *(u16 *)(party + 42);
            break;
        case 1:
            ((MoveStatSide *)D_8419EE00)[side].records[slot].defense = *(u16 *)(party + 44);
            break;
        case 2:
            ((MoveStatSide *)D_8419EE00)[side].records[slot].speed = *(u16 *)(party + 46);
            break;
        case 3:
            ((MoveStatSide *)D_8419EE00)[side].records[slot].special_attack = *(u16 *)(party + 48);
            break;
        case 4:
            ((MoveStatSide *)D_8419EE00)[side].records[slot].special_defense = *(u16 *)(party + 50);
            break;
    }
}

void func_84156464(u8 arg0) {
    s32 i;
    D_8419EE01[arg0 * 0x132] = 1;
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
    return D_8419EE00;
}

u8 *func_8415655C(u8 arg0) {
    return D_8419EE00 + arg0 * 0x132;
}

u8 *func_84156590(u8 arg0, u8 arg1) {
    return D_8419EE00 + arg0 * 0x132 + arg1 * 0x18 + 0x12;
}

u8 *func_841565E0(u8 arg0) {
    return D_8419EE00 + arg0 * 0x132 + 2;
}

s32 func_84156618(u8 arg0, u8 arg1, u8 arg2) {
    return (D_8419EE12[arg0 * 0x132 + arg1 * 0x18] & arg2) != 0;
}

void func_84156674(u8 arg0, u8 arg1, u8 arg2) {
    D_8419EE00[arg0 * 0x132 + arg1 * 0x18 + 0x12] |= arg2;
}

void func_841566D0(u8 arg0, u8 arg1, u8 arg2) {
    D_8419EE00[arg0 * 0x132 + arg1 * 0x18 + 0x12] &= ~arg2;
}

void func_84156730(u8 arg0, u8 arg1) {
    D_8419EE00[arg0 * 0x132] |= arg1;
}

s32 func_84156774(u8 arg0, u8 arg1) {
    return (D_8419EE00[arg0 * 0x132] & arg1) != 0;
}

void func_841567B8(u8 arg0, u8 arg1) {
    D_8419EE00[arg0 * 0x132] &= ~arg1;
}

s32 func_84156800(s32 arg0, s32 arg1) {
    return arg0;
}

void func_8415680C(void) {
}

void func_84156814(void) {}
