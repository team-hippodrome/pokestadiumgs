#include "global.h"
#include "fragment79.h"
#include "4CC20.h"
#include "638E0.h"
#include "63CF0.h"
#include "641E0.h"
#include "6AA80.h"

/* Existing retail debug literal immediately preceding this TU's early tables. */
const char D_8418AD80[] = "SendFightThread\n";


extern StatStageMultiplier D_8418542C[];
// Apply accuracy and inverse evasion stages, flooring each result at one.
// The u16 working value preserves the retail product and quotient truncations.
void Battle_ApplyAccuracyEvasionStages(u8 *accuracy, u8 accuracy_stage, u8 evasion_stage) {
    u16 scaled_accuracy;

    scaled_accuracy = *accuracy;
    scaled_accuracy *= D_8418542C[(u8)(accuracy_stage - 1)].multiplier;
    scaled_accuracy /= D_8418542C[(u8)(accuracy_stage - 1)].divisor;
    if (scaled_accuracy == 0) {
        scaled_accuracy = 1;
    }
    scaled_accuracy *= D_8418542C[(u8)(13 - evasion_stage)].multiplier;
    scaled_accuracy /= D_8418542C[(u8)(13 - evasion_stage)].divisor;
    if (scaled_accuracy == 0) {
        scaled_accuracy = 1;
    }
    if (scaled_accuracy >= 256) {
        scaled_accuracy = 255;
    }
    *accuracy = scaled_accuracy;
}

/* mkdraft:Audio_LookupScaledRatio_fragment79 begin */

u8 Audio_LookupScaledRatio_fragment79(u16 numerator, u16 denominator) {
    s32 scaled = (numerator * 48) / denominator;
    s32 index = 0;
    do {
        if (D_84185448[index * 2] >= scaled) {
            break;
        }
        index++;
    } while (D_84185454 != &D_84185448[index * 2]);
    return D_84185448[index * 2 + 1];
}
/* mkdraft:Audio_LookupScaledRatio_fragment79 end */

extern void BattleSnapshot_InitCurrentHeader(u8, u8);
void func_84124594(u8 arg0) {
    if (sBattleActivePartyMons[arg0][0x24] & 7) {
        BattleSnapshot_InitCurrentHeader(arg0, 4);
    } else if (sBattleActivePartyMons[arg0][0x24] & 0x20) {
        BattleSnapshot_InitCurrentHeader(arg0, 2);
    } else {
        BattleSnapshot_InitCurrentHeader(arg0, 3);
    }
}

extern void BattleSnapshot_SetCurrentSideFlags(u8, u8);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
void func_84124604(u8 arg0, u8 arg1) {
    BattleSnapshot_SetCurrentMoveId(arg1);
    if (sBattleActivePartyMons[arg0][0x24] & 7) {
        BattleSnapshot_InitCurrentHeader(arg0, 0xB);
    } else if (sBattleActivePartyMons[arg0][0x24] & 0x20) {
        BattleSnapshot_InitCurrentHeader(arg0, 0xD);
    } else {
        BattleSnapshot_InitCurrentHeader(arg0, 0xA);
    }
    if (D_841951E6 != 0) {
        BattleSnapshot_SetCurrentSideFlags(arg0, BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE);
    }
}

extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void BattleSnapshot_SetCurrentHitTier(s32 arg0);
extern void BattleSnapshot_SetCurrentSideFlags(u8 arg0, u8 arg1);
void func_841246AC(u8 arg0, u8 arg1) {
    BattleSnapshot_SetCurrentMoveId(arg1);
    BattleSnapshot_SetCurrentHitTier(1);
    BattleSnapshot_SetBookmarkedHitTier(0, 1);
    if (sBattleActivePartyMons[arg0][0x24] & 7) {
        BattleSnapshot_InitCurrentHeader(arg0, 0x13);
    } else if (sBattleActivePartyMons[arg0][0x24] & 0x20) {
        BattleSnapshot_InitCurrentHeader(arg0, 0x12);
    } else {
        BattleSnapshot_InitCurrentHeader(arg0, 0x11);
    }
    if (D_841951E6 != 0) {
        BattleSnapshot_SetCurrentSideFlags(arg0, BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE);
    }
}

extern void BattleSnapshot_SetCurrentMoveId(u8);
void func_84124768(u8 arg0) {
    BattleSnapshot_SetCurrentMoveId(0xC2);
    BattleSnapshot_InitCurrentHeader(arg0, 0x55);
}

extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleDialogue_ArmEvent(u8, u8);
extern s32 BattleSnapshot_TryQueueCurrentDialogue(u8, s16, u16, u8, u8);
extern s32 func_8004C54C(s32, s32);
void func_84124798(u8 arg0) {
    u8 other = 1 - arg0;

    switch (D_841951E4) {
    case 1:
        BattleSnapshot_SetCurrentTextMeta(arg0, -1);
        BattleSnapshot_AppendCurrentText(41);
        BattleDialogue_ArmEvent(arg0, 4);
        BattleDialogue_ArmEvent(other, 3);
        if (BattleSnapshot_TryQueueCurrentDialogue(other, -1, 60, 3, 0) == 0) {
            func_8004C54C(26, (s32)(sBattleActivePartyMons[arg0] + 0x34));
            func_8004C54C(28, (s32)(sBattleActivePartyMons[other] + 0x34));
            BattleSnapshot_TryQueueCurrentDialogue(arg0, -1, 60, 4, 0);
            func_8004C54C(26, (s32)(sBattleActivePartyMons[other] + 0x34));
            func_8004C54C(28, (s32)(sBattleActivePartyMons[arg0] + 0x34));
        }
        break;
    case 2:
        BattleSnapshot_SetCurrentTextMeta(arg0, -1);
        BattleSnapshot_AppendCurrentText(62);
        break;
    }
}

extern u8 D_841951E4, D_841951E5;
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_AppendCurrentText(u16);
void func_841248DC(u8 arg0) {
    if (D_841951E4 != 2) {
        if (D_841951E5 >= 0xB) {
            BattleSnapshot_SetCurrentTextMeta(arg0, -1);
            BattleSnapshot_AppendCurrentText(0x25);
        } else if (D_841951E5 < 0xA) {
            BattleSnapshot_SetCurrentTextMeta(arg0, -1);
            BattleSnapshot_AppendCurrentText(0x44);
        }
    }
}

extern s32 func_8004C54C(s32, s32);
void func_84124954(u8 arg0) {
    switch (D_841951E7) {
    case 1:
        BattleSnapshot_SetCurrentTextMeta(arg0, -1);
        BattleSnapshot_AppendCurrentText(0x62);
        break;
    case 2:
        BattleSnapshot_SetCurrentTextMeta(arg0, -1);
        func_8004C54C(0x2A, Item_GetName(D_841951C6));
        BattleSnapshot_AppendCurrentText(0x86);
        break;
    }
}

void func_841249D8(u8 arg0) {
    if (D_841951E6 == 0) return;
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    BattleSnapshot_AppendCurrentText(0x7D);
}

extern void BattleSnapshot_BookmarkWriteSlot(u8);
extern void func_84136CA8(void);
void func_84124A14(u8 arg0) {
    if (D_841951E6 == 2) {
        BattleSnapshot_SetCurrentTextMeta(arg0, -1);
        BattleSnapshot_AppendCurrentText(0x7B);
        BattleSnapshot_SetCurrentMoveId(D_841951BF);
        BattleSnapshot_InitCurrentHeader(arg0, 0x27);
        BattleSnapshot_BookmarkWriteSlot(3);
        func_84136CA8();
    }
}

extern void BattleSnapshot_SetCurrentHitTier(s32 arg0);
void func_84124A7C(void) {
    if (D_841951E4 == 1 || D_841951E4 == 2) { BattleSnapshot_SetCurrentHitTier(4); BattleSnapshot_SetBookmarkedHitTier(0, 4); }
    else if (D_841951E5 >= 0xB) { BattleSnapshot_SetCurrentHitTier(3); BattleSnapshot_SetBookmarkedHitTier(0, 3); }
    else if (D_841951E5 < 0xA) { BattleSnapshot_SetCurrentHitTier(2); BattleSnapshot_SetBookmarkedHitTier(0, 2); }
    else { BattleSnapshot_SetCurrentHitTier(0); BattleSnapshot_SetBookmarkedHitTier(0, 0); }
    if (D_841951BF == 0x14 || D_841951BF == 0x23 || D_841951BF == 0x84) { BattleSnapshot_SetCurrentHitTier(5); BattleSnapshot_SetBookmarkedHitTier(0, 5); }
    if (Move_GetEffect(D_841951BF) == 0x75) { BattleSnapshot_SetCurrentHitTier(5); BattleSnapshot_SetBookmarkedHitTier(0, 5); }
}

void func_84124BA0(u8 arg0) {
    if (sBattleActivePartyMons[arg0][0x24] & 7) {
        BattleSnapshot_InitCurrentHeader(arg0, 8);
    } else if (sBattleActivePartyMons[arg0][0x24] & 0x20) {
        BattleSnapshot_InitCurrentHeader(arg0, 9);
    } else {
        BattleSnapshot_InitCurrentHeader(arg0, 7);
    }
}

extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
void func_84124C10(u8 arg0) {
    u8 *ptr = sBattleActivePartyMons[arg0];
    if (*(u16 *)(ptr + 0x26) == 0) {
        BattleSnapshot_InitCurrentHeader(arg0, 0x37);
    } else if (ptr[0x24] & 7) {
        BattleSnapshot_InitCurrentHeader(arg0, 0x1F);
    } else if (ptr[0x24] & 0x20) {
        BattleSnapshot_InitCurrentHeader(arg0, 0x20);
    } else {
        BattleSnapshot_InitCurrentHeader(arg0, 0x1E);
    }
    BattleSnapshot_SetCurrentSideChange(arg0, -1, 0, 5);
}

extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
void func_84124CC4(u8 arg0, s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        if (sBattleActivePartyMons[arg0][0x24] & 7) {
            BattleSnapshot_InitCurrentHeader(arg0, 0x2A);
        } else if (sBattleActivePartyMons[arg0][0x24] & 0x20) {
            BattleSnapshot_InitCurrentHeader(arg0, 0x2B);
        } else {
            BattleSnapshot_InitCurrentHeader(arg0, 0x29);
        }
    } else if (arg2 != 0) {
        if (sBattleActivePartyMons[arg0][0x24] & 7) {
            BattleSnapshot_InitCurrentHeader(arg0, 0x39);
        } else if (sBattleActivePartyMons[arg0][0x24] & 0x20) {
            BattleSnapshot_InitCurrentHeader(arg0, 0x3A);
        } else {
            BattleSnapshot_InitCurrentHeader(arg0, 0x38);
        }
    } else {
        if (sBattleActivePartyMons[arg0][0x24] & 7) {
            BattleSnapshot_InitCurrentHeader(arg0, 0x23);
        } else if (sBattleActivePartyMons[arg0][0x24] & 0x20) {
            BattleSnapshot_InitCurrentHeader(arg0, 0x24);
        } else {
            BattleSnapshot_InitCurrentHeader(arg0, 0x21);
        }
    }
}

extern void BattleSnapshot_SetCurrentHitTier(s32); extern void BattleSnapshot_OrCurrentAnimFlags(u8);
extern void func_84124604(u8 arg0, u8 arg1);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
void func_84124DEC(u8 arg0) {
    if (arg0 == D_841951BC) {
        BattleSnapshot_InitCurrentHeader(arg0, 0x41);
    } else {
        func_84124604(arg0, D_841951BF);
        BattleSnapshot_OrCurrentAnimFlags(8);
        BattleSnapshot_SetCurrentHitTier(5);
    }
}

extern s32 Species_GetName(s32);
extern s32 func_8004C54C(s32, s32);
void func_84124E44(u8 arg0) {
    u8 other;

    func_8004C54C(0x19, Species_GetName(sBattleActiveMons[arg0][0]));
    func_8004C54C(0x1A, (s32)(sBattleActivePartyMons[arg0] + 0x34));
    other = 1 - arg0;
    func_8004C54C(0x1B, Species_GetName(sBattleActiveMons[other][0]));
    func_8004C54C(0x1C, (s32)(sBattleActivePartyMons[other] + 0x34));
}

s32 func_84124EFC(u8 arg0, u8 *arg1) {
    while (*arg1 != 0xFF) {
        if (*arg1 == arg0) {
            return 1;
        }
        arg1++;
    }
    return 0;
}

static u8 D_84195188[10];
extern void Math_SeedLcg(u32);
extern u32 Math_NextLcg(void);
void Battle_SeedRandomByteBuffer(u32 seed) {
    s32 i;
    const f32 byte_scale = 255.0f;

    osSetIntMask(1);
    Math_SeedLcg(((seed & 0xFFFF0000) >> 16) | ((seed & 0xFFFF) << 16));

    for (i = 0; i < 10; i++) {
        D_84195188[i] = (u32)(((f32)Math_NextLcg() / 4294967296.0f) * byte_scale);
    }

    osSetIntMask(0x3FFF01);
}


u8 func_84125080(void) {
    s32 i;

    if (D_84195180 >= 10) {
        for (i = 0; i < 10; i++) {
            D_84195188[i] = D_84195188[i] * 5 + 1;
        }
        D_84195180 = 0;
    }
    return D_84195188[D_84195180++];
}

extern u8 D_84195188[];
u8 func_84125158(u8 arg0) {
    return D_84195188[arg0];
}

u8 func_84125170(void) {
    return D_84195180;
}

extern u8 Item_GetEffect(u8);
extern s32 func_84124EFC(u8, u8 *);
s32 func_8412517C(u8 arg0) {
    return func_84124EFC((u8)Item_GetEffect(arg0), D_8418549C);
}

u8 func_841251B0(u8 arg0) {
    return (arg0 << 4) | (arg0 >> 4);
}

s32 func_841251CC(u8 arg0) {
    if (Move_GetType(arg0) < 0x14) return 0;
    return 1;
}

extern u8 D_841951D1, D_841951BC, D_841951BD;
s32 func_84125200(u8 arg0) {
    if (D_841951D1 == 0) return 1;
    if (arg0 == 0) {
        if (sBattleActiveMons[D_841951BD][0x1F] < sBattleActiveMons[D_841951BC][0x1E]) return 1;
        return 0;
    }
    if (sBattleActiveMons[D_841951BD][0x22] < sBattleActiveMons[D_841951BC][0x21]) return 1;
    return 0;
}

extern s32 func_8004C54C(s32, s32);
// Loads move metadata, records its move slot, and selects its effect command stream.
// The copy includes the 0xFF terminator and is limited to the 30-byte command buffer.
void Battle_LoadMoveCommandStream(u8 move_id) {
    u8 *source;
    u8 *destination;
    u8 slot_move;
    s32 i;
    D_841951BF = move_id;
    D_841951C0 = 0;
    D_841951C1 = Move_GetType(D_841951BF);
    D_841951C2 = Move_GetPower(D_841951BF);
    D_841951C4 = Move_GetAccuracy(D_841951BF);
    D_841951C3 = Move_GetEffect(D_841951BF);
    func_8004C54C(29, (s32)Move_GetName(D_841951BF));
    i = 0;
    source = sBattleActiveMons[D_841951BC];
    do {
        slot_move = source[5];
        if (slot_move != 0 && slot_move == D_841951BF) {
            D_841951C0 = i;
            break;
        }
        source++;
    } while ((s32)++i < 4);
    for (destination = D_84195198, source = D_84185C3C[D_841951C3], i = 0xFF;;) {
        ++destination;
        destination[-1] = *source;
        if (destination[-1] == i) {
            break;
        }
        source++;
        if (destination == D_841951B6) {
            break;
        }
    }
}

void func_841253F4(void) {
    sBattleActiveMons[D_841951BC][0x29] = 1;
    D_841951B8 = -1;
}

void func_84125424(u8 arg0) {
    while ((D_84195198[D_841951B8] != 0xFF) && (D_84195198[D_841951B8] != arg0)) {
        D_841951B8++;
    }
}

void func_84125484(u8 arg0) {
    while ((D_841951B8 > 0) && (arg0 != D_84195198[D_841951B8])) {
        D_841951B8--;
    }
    D_841951B8--;
}

void func_841254E0(void) {
    D_84195198[D_841951B8 + 1] = 0xFF;
    D_84195198[D_841951B8 + 2] = 0xFF;
    D_84195198[D_841951B8 + 3] = 0xFF;
}

void func_84125508(u8 *arg0, u16 arg1, u8 arg2) {
    if (arg2 != 0) {
        *(u16 *)arg0 = (arg1 * D_84185410[(arg2 - 1) * 2]) / D_84185410[(arg2 - 1) * 2 + 1];
        if (*(u16 *)arg0 == 0) {
            *(u16 *)arg0 = 1;
        }
        if (*(u16 *)arg0 >= 1000) {
            *(u16 *)arg0 = 999;
        }
    }
}

void func_841255AC(u8 *arg0, u16 arg1, u8 arg2) {
    if (arg2 != 0) {
        *(u16 *)arg0 = (arg1 * D_84185410[(arg2 - 1) * 2 + 1]) / D_84185410[(arg2 - 1) * 2];
        if (*(u16 *)arg0 == 0) {
            *(u16 *)arg0 = 1;
        }
        if (*(u16 *)arg0 >= 1000) {
            *(u16 *)arg0 = 999;
        }
    }
}

extern void func_84125508(u8 *, u16, u8);
void func_84125650(u8 *arg0, u8 arg1) {
    u16 flags;
    s32 i;

    i = 0;
    do {
        func_84125508((u8 *)((u32)arg0 + (i << 1) + 0x3C), *(u16 *)((u32)arg0 + (i << 1) + 0x32), *(u8 *)((u32)arg0 + i + 0x1E));
        i = (i + 1) & 0xFF;
    } while (i < 5);
    flags = *(u16 *)((u8 *)&arg1 - 1);
    if (!arg0) {
    }
    if (flags & 0x40) {
        *(u16 *)((u32)arg0 + 0x40) >>= 2;
    }
    if (flags & 0x10) {
        *(u16 *)((u32)arg0 + 0x3C) >>= 1;
    }
}

extern void func_84125508(u8 *arg0, u16 arg1, u8 arg2);
void func_841256E0(u8 arg0, u8 arg1) {
    u8 *base;
    u16 *entry;

    base = sBattleActiveMons[arg0];
    entry = (u16 *)base + arg1;
    func_84125508((u8 *)(entry + 0x1E), entry[0x19], (base + 0x1E)[arg1]);
}

extern void *sBattleTeams[];
extern void func_84125650(u8 *, u8);
extern void Battle_QueueHpLossFeedback(u8);
extern void Battle_RefreshSideAfterSwitch(u8);
void func_84125734(u8 arg0) {
    func_84125650(sBattleActiveMons[arg0], sBattleActivePartyMons[arg0][0x24]);
}

extern void BattleSnapshot_SetCurrentSideStatus(u8, s16, u16);
extern void func_841566D0(u8, u8, u8);
extern s32 func_84125778(u8);
extern void * sBattleTeams[];
s32 func_84125778(u8 arg0) {
    s32 kind;
    u8 flags;

    kind = Item_GetEffect(sBattleActivePartyMons[arg0][1]);
    flags = sBattleActivePartyMons[arg0][0x24];
    switch (kind) {
    case 10:
        if ((flags & 0x8) == 0) {
            return 0;
        }
        break;
    case 11:
        if ((flags & 0x20) == 0) {
            return 0;
        }
        break;
    case 12:
        if ((flags & 0x10) == 0) {
            return 0;
        }
        break;
    case 13:
        if ((flags & 0x7) == 0) {
            return 0;
        }
        break;
    case 14:
        if ((flags & 0x40) == 0) {
            return 0;
        }
        break;
    case 15:
        if ((flags & 0x7F) == 0) {
            return 0;
        }
        break;
    default:
        return 0;
    }
    BattleSnapshot_SetCurrentSideStatus(arg0, -1, 0);
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    BattleSnapshot_AppendCurrentText(72);
    BattleSnapshot_SetCurrentMoveId(D_841951BF);
    if (flags & 0x20) {
        BattleSnapshot_InitCurrentHeader(arg0, 44);
    } else if (flags & 7) {
        BattleSnapshot_InitCurrentHeader(arg0, 29);
        func_841566D0(D_841951BC, ((u8 *)sBattleTeams[D_841951BC])[0xA], 0x20);
    } else {
        BattleSnapshot_InitCurrentHeader(arg0, 86);
    }
    BattleRecord_AdvanceWriteSlot();
    sBattleActivePartyMons[arg0][0x24] = 0;
    sBattleActiveMons[arg0][0x14] = 0;
    sBattleActiveMons[arg0][0x11] &= 0xFFFE;
    sBattleActiveMons[arg0][0xD] &= 0xFFFE;
    if (kind == 15) {
        sBattleActiveMons[arg0][0xF] &= 0xFF7F;
    }
    func_84125734(arg0);
    if (func_8412517C(sBattleActivePartyMons[arg0][1])) {
        sBattleActivePartyMons[arg0][1] = 0;
    }
    return 1;
}

void func_841259D4(u8 arg0) {
    s32 result;

    if (sBattleActiveMons[arg0][0xF] & 0x80) {
        result = Item_GetEffect(sBattleActivePartyMons[arg0][1]);
        if (result == 16 || result == 15) {
            sBattleActiveMons[arg0][0xF] &= ~0x80;
            BattleSnapshot_SetCurrentTextMeta(arg0, -1);
            func_8004C54C(28, (s32)sBattleActivePartyMons[arg0] + 0x34);
            func_8004C54C(42, Item_GetName(sBattleActivePartyMons[arg0][1]));
            BattleSnapshot_AppendCurrentText(95);
            BattleSnapshot_InitCurrentHeader(arg0, 86);
            BattleRecord_AdvanceWriteSlot();
            sBattleActivePartyMons[arg0][1] = 0;
        }
    }
}

s32 func_84125AB8(u8 arg0) {
    if ((s32) D_841951C3 < 0x12) {
        return 0;
    }
    if ((s32) D_841951C3 < 0x19) {
        return ((*(u8 *)((u8 *)(sBattleActiveMons[arg0]) + (0x10))) & 2) != 0;
    }
    if ((s32) D_841951C3 < 0x3A) {
        return 0;
    }
    if ((s32) D_841951C3 < 0x41) {
        return ((*(u8 *)((u8 *)(sBattleActiveMons[arg0]) + (0x10))) & 2) != 0;
    }
    if ((s32) D_841951C3 < 0x44) {
        return 0;
    }
    if ((s32) D_841951C3 < 0x4B) {
        return ((*(u8 *)((u8 *)(sBattleActiveMons[arg0]) + (0x10))) & 2) != 0;
    }
    return 0;
}

s32 func_84125B88(u8 arg0, u8 arg1, u8 arg2) {
    if (arg2 == 0) {
        if (*(sBattleActiveMons[arg0] + arg1 + 0x1E) >= 0xD) return 0;
        if (arg1 != 5 && arg1 != 6 && *(u16 *)(sBattleActiveMons[arg0] + 0x3C + arg1 * 2) >= 0x3E7) return 0;
    } else {
        if (*(sBattleActiveMons[arg0] + arg1 + 0x1E) < 2) return 0;
        if (arg1 != 5 && arg1 != 6 && *(u16 *)(sBattleActiveMons[arg0] + 0x3C + arg1 * 2) < 2) return 0;
    }
    return 1;
}

s32 func_84125C68(u8 arg0, u8 arg1) {
    if (D_841951D2 != 0) {
        return 0;
    }
    if (D_841951D3 != 0) {
        return 0;
    }
    if (arg1 == 1) {
        if (sBattleActiveMons[arg0][0x10] & 0x10) {
            return 0;
        }
        if (sBattleActiveMons[arg0][0xF] & 0x60) {
            return 0;
        }
    }
    return 1;
}

extern s32 func_84125B88(u8 arg0, u8 arg1, u8 arg2);
void BattleStats_ApplyGuardedStageChange(u8 side, u8 stat, u8 amount, u8 lower) {
    D_841951D9 = stat | ((amount - 1) << 4);
    if (func_84125C68(side, lower) == 0) {
        D_841951D8 = 1;
        D_841951D2 = 1;
        return;
    }
    if (lower == 1 && func_84125AB8(side) != 0) {
        D_841951D8 = 3;
        D_841951D2 = 1;
        return;
    }
    if (func_84125B88(side, stat, lower) != 0) {
        *(sBattleActiveMons[side] + stat + 0x1E) += (1 - lower * 2) * amount;
        if (*(sBattleActiveMons[side] + stat + 0x1E) >= 0xE) {
            *(sBattleActiveMons[side] + stat + 0x1E) = 0xD;
            }
        if (*(sBattleActiveMons[side] + stat + 0x1E) <= 0) {
            *(sBattleActiveMons[side] + stat + 0x1E) = 1;
        }
        if (stat < 5) {
            func_841256E0(side, stat);
        }
        if (stat == 6 && D_841951BF == 0x6B) {
            sBattleActiveMons[side][0x2A] = 1;
        }
        D_841951D8 = 0;
        return;
    }
    D_841951D8 = 2;
    D_841951D2 = 1;
}

extern s32 func_84125B88(u8 arg0, u8 arg1, u8 arg2);
void func_84125EC0(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    arg1 = arg1 & 0xFF;
    D_841951D9 = arg1 | ((arg2 - 1) << 4);
    if (arg3 == 1 && func_84125AB8(arg0) != 0) {
        D_841951D8 = 3;
        return;
    }
    if (func_84125B88(arg0, arg1, arg3) != 0) {
        *(sBattleActiveMons[arg0] + arg1 + 0x1E) += (1 - arg3 * 2) * arg2;
        if (*(sBattleActiveMons[arg0] + arg1 + 0x1E) >= 0xE) {
            *(sBattleActiveMons[arg0] + arg1 + 0x1E) = 0xD;
            }
        if (*(sBattleActiveMons[arg0] + arg1 + 0x1E) <= 0) {
            *(sBattleActiveMons[arg0] + arg1 + 0x1E) = 1;
        }
        if (arg1 < 4) {
            func_841256E0(arg0, arg1);
        }
        if (arg1 == 6 && D_841951BF == 0x6B) {
            sBattleActiveMons[arg0][0x2A] = 1;
        }
        D_841951D8 = 0;
        return;
    }
    D_841951D8 = 2;
}

/* mkdraft:func_84126064 begin */
extern void * sBattleTeams[];


s32 func_84126064(u8 arg0) {
    u8 count = 0;
    u8 *ptr = sBattleTeams[arg0];
    s32 i = 0;

    if (ptr[8] > 0) {
        do {
            if (*(u16 *)(ptr + i + 0x3E) > 0) {
                count++;
            }
            i += 0x58;
        } while (i < ptr[8] * 0x58);
    }
    ptr[9] = count;
    return count;
}
/* mkdraft:func_84126064 end */

extern void * sBattleTeams[];
s32 func_841260D4(u8 arg0, u8 arg1, u8 arg2) {
    u8 count = 0;
    s32 i;

    for (i = arg1; i < arg2; i++) {
        if (*(u16 *)((u8 *)sBattleTeams[arg0] + i * 0x58 + 0x3E) > 0) {
            count++;
        }
    }
    return count;
}

extern void func_84126200(u8); extern s32 func_84126260(u8); extern s32 func_84126064(u8); extern s32 func_841260D4(u8, u8, u8); extern s32 func_84129C8C(u8);
extern void * sBattleTeams[];
void func_84126200(u8 arg0) {
    u8 *ptr = sBattleTeams[arg0];

    if (ptr[0xA] < ptr[3]) {
        func_841260D4(arg0, 0, ptr[3]);
    } else {
        func_841260D4(arg0, ptr[3], ptr[8]);
    }
}

extern void * sBattleTeams[];
s32 func_84126260(u8 arg0) {
    u8 *ptr = sBattleTeams[arg0];

    if (ptr[0xA] < ptr[3]) {
        func_841260D4(arg0, ptr[3], ptr[8]);
    } else {
        func_841260D4(arg0, 0, ptr[3]);
    }
}

extern void * sBattleTeams[];
extern s32 func_84126260(u8);
extern s32 func_84126064(u8);
s32 func_841262C4(u8 arg0) {
    if (((u8 *) sBattleTeams[arg0])[0x12] != 0) {
        return 0 < func_84126260(arg0);
    } else {
        return func_84126064(arg0) >= 2;
    }
}

extern void BattleSnapshot_SetCurrentHitTier(s32); extern u8 sActiveSnapshotFlags; extern u8 D_8418548C[];
extern s32 func_84126064(u8);
extern void * sBattleTeams[];
s32 func_84126320(u8 arg0) {
    if (((u8 *) sBattleTeams[arg0])[0x12] != 0) {
        func_84126200(arg0);
    } else {
        return func_84126064(arg0);
    }
}

s32 func_84126374(void) {
    return D_841951BC == D_841951BE;
}

s32 func_84126390(u8 arg0, u8 arg1)
{
  s32 result = arg1 == sBattleActiveMons[arg0][1];
  u8 *ptr = sBattleActiveMons[arg0];
  if (result == 0)
  {
    result = arg1 == ptr[2];
  }
  return result;
}

s32 func_841263D8(u8 arg0, u8 arg1) {
    u8 *ptr;
    s32 i;
    u8 value;
    arg1 &= 0xFF;
    ptr = sBattleActiveMons[arg0];
    i = 0;
    while (1) {
        value = *(u8 *)((unsigned long)ptr + (unsigned long)i + 5);
        if (value != 0) {
            if (value == arg1) {
                return (i + 1) & 0xFF;
            }
            i = (i + 1) & 0xFF;
            if (i < 4) {
                continue;
            }
        }
        return 0;
    }
}

s32 func_84126440(u8 arg0) {
    switch (Move_GetEffect(arg0)) {
    case 0x91:
        return 1;
    case 0x27:
        return 1;
    case 0x4B:
        return 1;
    case 0x97:
        return 1;
    case 0x9B:
        return 1;
    case 0x1A:
        return 1;
    }
    return 0;
}

extern s32 func_84126440(u8);
s32 BattleMove_IsSleepTalkEffectExcluded(u8 move) {
    return func_84126440(move);
}

extern void * sBattleTeams[];
void func_841264F0(u8 arg0) {
    sBattleActiveMons[arg0][0xD] &= 0xFFBF;
    sBattleActiveMons[arg0][0xF] &= 0xFFEC;
    if (((u8 *)sBattleTeams[arg0])[1] == 0x13 || ((u8 *)sBattleTeams[arg0])[1] == 0x5B) {
        sBattleActiveMons[arg0][0xF] &= 0xFF9F;
    }
    sBattleActiveMons[arg0][0x18] = 0;
}

s32 func_84126568(u8 arg0) {
    u8 *ptr = sBattleActiveMons[arg0];
    if (ptr[0x10] & 0x20) {
        return 1;
    }
    if (ptr[0xF] & 0x13) {
        return 1;
    }
    if (ptr[0xD] & 0x40) {
        return 1;
    }
    return 0;
}

void func_841265D4(void) {
    D_841951D6 = 1;
    sBattleCurrentDamage = 0;
}

extern u16 D_841951CC, D_841951CE;
extern void * sBattleTeams[];
void func_841265EC(void) {
    s32 offset = D_841951BC * 4;
    u8 *src = *(u8 **)((u8 *)sBattleActiveMons + offset);
    sBattleCurrentDamage = 0;
    D_841951CC = *(u16 *)(src + 0x3C);
    D_841951CE = *(u16 *)(src + 0x3E);
    if (((u8 *)*(void **)((u8 *)sBattleTeams + offset))[0xB] & 0x10)
        D_841951CE = D_841951CE << 1;
    if (D_841951CC >= 0x100 || D_841951CE >= 0x100) {
        D_841951CC >>= 2;
        if (!D_841951CC)
            D_841951CC = 1;
        D_841951CE >>= 2;
        if (!D_841951CE)
            D_841951CE = 1;
    }
    D_841951C2 = 0x28;
    D_841951D0 = (*(u8 **)((u8 *)sBattleActivePartyMons + offset))[0x1D];
}

extern void Battle_LoadMoveCommandStream(u8);
extern void * sBattleTeams[];
void func_841266C4(void) {
    s32 result;

    sBattleActiveMons[D_841951BC][3] = ((u8 *)sBattleTeams[D_841951BC])[1];
    result = func_841263D8(D_841951BC, sBattleActiveMons[D_841951BC][3]);
    if (result != 0) {
        sBattleActiveMons[D_841951BC][4] = result - 1;
    }
    Battle_LoadMoveCommandStream(sBattleActiveMons[D_841951BC][3]);
}

s32 func_8412676C(u8 arg0, u8 arg1) {
    u16 *ptr = (u16 *)sBattleActivePartyMons[arg0];
    s32 result;
    u16 limit;
    result = (u16)(ptr[0x14] >> arg1);
    limit = ptr[0x13];
    if (result > limit) {
        result = limit & 0xFFFF;
    }
    return result;
}

s32 func_841267B4(u8 arg0, u8 arg1) {
    struct Record {
        u8 pad[0x26];
        u16 b;
        u16 a;
    };
    struct Record *record = (struct Record *)sBattleActivePartyMons[arg0];
    s32 result = (record->a >> arg1) & 0xFFFF;
    if (record->a < record->b + result)
        result = (record->a - record->b) & 0xFFFF;
    return result;
}

/* mkdraft:func_84126804 begin */
extern float sqrtf(float value);

u16 func_84126804(u8 arg0, u16 arg1)
{
  u8 *ptr = sBattleActivePartyMons[arg0];
  u16 take = arg1;
  arg0 = 0;
  if ((*((u16 *) (ptr + 0x26))) < arg1)
  {
    arg1 = *((u16 *) (ptr + 0x26));
    take = arg1;
  }
  *((u16 *) (ptr + 0x26)) = (*((u16 *) (ptr + 0x26))) - take;
  return arg1;
}
/* mkdraft:func_84126804 end */

u16 func_84126850(u8 arg0, u16 arg1) {
    u8 *ptr = sBattleActivePartyMons[arg0];

    if (*(u16 *)(ptr + 0x28) < *(u16 *)(ptr + 0x26) + arg1) {
        arg1 = *(u16 *)(ptr + 0x28) - *(u16 *)(ptr + 0x26);
    }
    *(u16 *)(ptr + 0x26) += arg1;
    return arg1;
}

extern u16 func_84126804(u8, u16);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void func_84136CA8(void);
void func_841268A0(void) {
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(0x5C);
    BattleSnapshot_InitCurrentHeader(D_841951BC, 1);
    func_84136CA8();
    D_841951D1 = 0;
    func_841265EC();
    BattleDamage_AccumulateBaseDamage();
    sBattleCurrentDamage = func_84126804(D_841951BC, D_841951CA);
    BattleSnapshot_SetCurrentSideChange(D_841951BC, -1, -sBattleCurrentDamage, 1);
}

void func_8412693C(u8 arg0) {
    sBattleActiveMons[arg0][0x1E] = 7;
    sBattleActiveMons[arg0][0x1F] = 7;
    sBattleActiveMons[arg0][0x20] = 7;
    sBattleActiveMons[arg0][0x21] = 7;
    sBattleActiveMons[arg0][0x22] = 7;
    sBattleActiveMons[arg0][0x23] = 7;
    sBattleActiveMons[arg0][0x24] = 7;
}

extern void * sBattleTeams[];
void func_84126994(u8 arg0) {
    s32 offset;
    u8 **other;
    sBattleActiveMons[arg0][0x26] = 0;
    sBattleActiveMons[arg0][0x27] = 0;
    sBattleActiveMons[arg0][0x0D] = 0;
    sBattleActiveMons[arg0][0x0E] = 0;
    sBattleActiveMons[arg0][0x0F] = 0;
    sBattleActiveMons[arg0][0x10] = 0;
    sBattleActiveMons[arg0][0x11] = 0;
    sBattleActiveMons[arg0][0x15] = 0;
    offset = arg0 << 2;
    offset = -offset;
    other = (u8 **)((u8 *)sBattleActiveMon1 + offset);
    sBattleActiveMons[arg0][0x18] = 0;
    sBattleActiveMons[arg0][0x19] = 0;
    sBattleActiveMons[arg0][0x1D] = 0;
    sBattleActiveMons[arg0][0x25] = 0;
    sBattleActiveMons[arg0][0x2A] = 0;
    sBattleActiveMons[arg0][0x1B] = 0;
    (*other)[0x26] = 0;
    (*other)[0x1B] = 0;
    (*other)[0x11] &= 0xFF7F;
    ((u8 *)sBattleTeams[arg0])[6] = 0;
}

void func_84126A64(void) {
    sBattleActiveMons[0][0xD] &= 0xFF7F;
    sBattleActiveMons[1][0xD] &= 0xFF7F;
}

extern void func_841246AC(u8, u8);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void func_84136CA8(void);
void func_84126A90(u8 arg0, u8 arg1, u8 arg2) {
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    if ((arg2 != 0) && (sBattleActiveMons[arg1][0xD] & 4)) {
        BattleSnapshot_AppendCurrentText(0xA5);
    } else {
        BattleSnapshot_AppendCurrentText(0xA4);
    }
    func_841246AC(arg1, D_841951BF);
    func_84136CA8();
}

void func_84126B1C(u8 arg0, u8 arg1, u8 arg2) {
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    if ((arg2 != 0) && (sBattleActiveMons[arg1][0xD] & 4)) {
        BattleSnapshot_AppendCurrentText(0x56);
    } else {
        BattleSnapshot_AppendCurrentText(0x55);
    }
    func_841246AC(arg1, D_841951BF);
    func_84136CA8();
}

extern void func_841246AC(u8, u8);
void func_84126BA8(u8 arg0) {
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    BattleSnapshot_AppendCurrentText(0xB5U);
    func_841246AC((1 - arg0) & 0xFF, D_841951BF);
    func_84136CA8();
}

void func_84126BFC(u8 arg0) {
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    BattleSnapshot_AppendCurrentText(0xB5U);
    func_84124594(arg0);
    func_84136CA8();
}

extern void func_841246AC(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
extern void func_84136CA8(void);
void func_84126C3C(u8 arg0) {
    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    if ((*(u8 **)((u8 *)sBattleActiveMon1 + -(arg0 << 2)))[0xD] & 4) {
        BattleSnapshot_AppendCurrentText(0xB6);
    } else {
        BattleSnapshot_AppendCurrentText(0xB5);
    }
    func_841246AC((1 - arg0) & 0xFF, D_841951BF);
    func_84136CA8();
}

extern void Announcer_SetSelectedMove(s32, s32);
extern void * sBattleTeams[];
void BattleMove_ResolveSelectedMoves(void) {
    s32 side;
    u8 effect;
    for (side = 0; side < 2; side = (u8)(side + 1)) {
        if (((u8 *)sBattleTeams[side])[0] != 255) {
            if (((u8 *)sBattleTeams[side])[0] < 4) {
                if (sBattleActiveMons[side][17] & 0x10) {
                    ((u8 *)sBattleTeams[side])[1] = sBattleActiveMons[side][39];
                } else if (sBattleActiveMons[side][15] & 1) {
                    ((u8 *)sBattleTeams[side])[1] = 117;
                } else if ((*(((u8 *)sBattleTeams[side])[0] + sBattleActiveMons[side] + 9) & 0x3F) > 0) {
                    ((u8 *)sBattleTeams[side])[1] = *(((u8 *)sBattleTeams[side])[0] + sBattleActiveMons[side] + 5);
                } else {
                    ((u8 *)sBattleTeams[side])[1] = 165;
                }
            } else {
                ((u8 *)sBattleTeams[side])[1] = 0;
            }
        }
        if (func_84126568(side) == 0) sBattleActiveMons[side][41] = 0;
        effect = Move_GetEffect(((u8 *)sBattleTeams[side])[1]);
        if (effect != 119) sBattleActiveMons[side][24] = 0;
        if ((u8)effect != 81) {
            sBattleActiveMons[side][16] &= ~0x40;
            sBattleActiveMons[side][29] = 0;
        }
        if ((u8)effect != 111 && (u8)effect != 116) sBattleActiveMons[side][25] = 0;
        Announcer_SetSelectedMove(side & 0xFF, ((u8 *)sBattleTeams[side])[1] > 0 ? ((u8 *)sBattleTeams[side])[1] : -1);
    }
}

// Hidden Power base power from a packed DV word (attack, defense, speed and special
// nibbles from high to low): (5 * (top bit of each DV) + (special DV & 3)) / 2 + 31.
s32 func_84126E88(u16 dvs) {
    u16 power = ((dvs & 0x8000) >> 12) | ((dvs & 0x800) >> 9) | ((dvs & 0x80) >> 6) | ((dvs & 8) >> 3);

    power *= 5;
    power += dvs & 3;
    power >>= 1;
    power += 31;
    return power;
}

s32 func_84126EDC(u16 arg0) {
    u8 value;

    value = (((arg0 & 0x3000) >> 10) | ((arg0 & 0x300) >> 8)) + 1;
    if (value >= 6) {
        value++;
        if (value >= 10) {
            value += 10;
        }
    }
    return value;
}

extern void *sBattleTeams[];

s32 func_84126F2C(u8 arg0, u16 arg1) {
    s32 i = 0;
    u8 *ptr = sBattleTeams[arg0];

    for (; i < ptr[8]; i++) {
        if ((*(u16 *)(ptr + i * 0x58 + 0x3E) != 0) && (*(u8 *)(ptr + i * 0x58 + 0x3C) & arg1)) {
            return 1;
        }
    }
    return 0;
}

void func_84126FA0(u8 arg0) {
    switch (arg0) {
    case 0:
        func_8004C54C(43, (s32)Text_GetString(16, 9));
        break;
    case 1:
        func_8004C54C(43, (s32)Text_GetString(16, 11));
        break;
    case 2:
        func_8004C54C(43, (s32)Text_GetString(16, 13));
        break;
    case 3:
        func_8004C54C(43, (s32)Text_GetString(16, 14));
        break;
    case 4:
        func_8004C54C(43, (s32)Text_GetString(16, 15));
        break;
    case 5:
        func_8004C54C(43, (s32)Text_GetString(16, 12));
        break;
    case 6:
        func_8004C54C(43, (s32)Text_GetString(16, 10));
        break;
    case 7:
        func_8004C54C(43, (s32)Text_GetString(16, 8));
        break;
    }
}


// Stores (arg0 & 1) << 4 | (arg1 & 0xF) into the first 0xFF byte of the
// 12-byte table at sBattleContext + 0x9C8; when no slot is free it overwrites
// the last one.
void func_841270D8(u8 arg0, u8 arg1) {
    s32 slot = 0;

    while (sBattleContext->faintOrder[slot] != 0xFF && slot != 11) {
        slot++;
    }
    sBattleContext->faintOrder[slot] = ((arg0 & 1) << 4) | (arg1 & 0xF);
}


extern void *sBattleTeams[];
s32 func_84127140(u8 arg0) {
    u8 x = ((u8 *)sBattleTeams[arg0])[0x49A];

    if (((u8 *)sBattleTeams[arg0])[0x11] != 0) {
        return 0;
    }
    if (x > 0 && x < 0xFF) {
        return 1;
    }
    return 0;
}


extern void *func_84156590(u8, u8);
extern void func_841566D0(u8, u8, u8);
extern void BattleSnapshot_SetCurrentSideStatus(u8, s16, u16);
extern s32 func_8004C54C(s32, s32);
extern void func_84124E44(u8 arg0);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16 arg0);
extern s32 BattleSnapshot_TryQueueCurrentDialogue(u8 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4);
extern void BattleDialogue_ArmEvent(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
extern void * sBattleTeams[];
void BattleTurn_CheckMoveStatus(void) {
    if (((u8 *)sBattleTeams[D_841951BC])[1] == 0) {
        func_841265D4();
        return;
    }
    D_841951D2 = 0;
    D_841951D3 = 0;
    D_841951D7 = 0;
    D_841951D5 = 10;
    D_841951E5 = 10;
    D_841951E4 = 0;
    D_841951E6 = 0;
    D_841951E7 = 0;
    D_841951E8 = 0;
    D_841951EA = 0;
    if (sBattleActiveMons[D_841951BC][16] & 0x20) {
        sBattleActiveMons[D_841951BC][16] &= ~0x20;
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(84);
        BattleRecord_AdvanceWriteSlot();
        func_84124594(D_841951BC);
        BattleRecord_AdvanceWriteSlot();
        func_841264F0(D_841951BC);
        func_841265D4();
        return;
    }
    if (sBattleActivePartyMons[D_841951BC][36] & 7) {
        ((u8 *)func_84156590(D_841951BC, ((u8 *)sBattleTeams[D_841951BC])[10]))[13]++;
        sBattleActivePartyMons[D_841951BC][36]--;
        if (sBattleActivePartyMons[D_841951BC][36] > 0) {
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            BattleSnapshot_AppendCurrentText(168);
            BattleRecord_AdvanceWriteSlot();
            BattleSnapshot_InitCurrentHeader(D_841951BC, 4);
            if (((u8 *)sBattleTeams[D_841951BC])[1] != 173 && ((u8 *)sBattleTeams[D_841951BC])[1] != 214) {
                BattleRecord_AdvanceWriteSlot();
                func_841264F0(D_841951BC);
                func_841265D4();
                return;
            }
        } else {
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            BattleSnapshot_AppendCurrentText(169);
            BattleRecord_AdvanceWriteSlot();
            BattleSnapshot_SetCurrentSideStatus(D_841951BC, -1, 0);
            BattleSnapshot_InitCurrentHeader(D_841951BC, 29);
            func_841264F0(D_841951BC);
            sBattleActiveMons[D_841951BC][13] &= ~1;
            func_841566D0(D_841951BC, ((u8 *)sBattleTeams[D_841951BC])[10], 0x20);
        }
    }
    if (sBattleActivePartyMons[D_841951BC][36] & 0x20) {
        BattleRecord_AdvanceWriteSlot();
        if (((u8 *)sBattleTeams[D_841951BC])[1] != 172 && ((u8 *)sBattleTeams[D_841951BC])[1] != 221) {
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            BattleSnapshot_AppendCurrentText(66);
            BattleSnapshot_InitCurrentHeader(D_841951BC, 2);
            BattleRecord_AdvanceWriteSlot();
            func_841264F0(D_841951BC);
            func_841265D4();
            return;
        } else {
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            BattleSnapshot_SetCurrentSideStatus(D_841951BC, -1, 0);
            BattleSnapshot_AppendCurrentText(77);
            BattleSnapshot_InitCurrentHeader(D_841951BC, 44);
            sBattleActivePartyMons[D_841951BC][36] &= ~0x20;
        }
    }
    if (sBattleActiveMons[D_841951BC][15] & 8) {
        BattleRecord_AdvanceWriteSlot();
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(90);
        func_84124E44(D_841951BD);
        BattleDialogue_ArmEvent(D_841951BD, 6);
        BattleSnapshot_TryQueueCurrentDialogue(D_841951BD, -2, 60, 6, 7);
        func_84124594(D_841951BC);
        BattleRecord_AdvanceWriteSlot();
        sBattleActiveMons[D_841951BC][15] &= ~8;
        func_841264F0(D_841951BC);
        func_841265D4();
        return;
    }
    if (sBattleActiveMons[D_841951BC][21] > 0) {
        sBattleActiveMons[D_841951BC][21]--;
        sBattleActiveMons[D_841951BC][21] &= 0xF;
        if (sBattleActiveMons[D_841951BC][21] == 0) {
            sBattleActiveMons[D_841951BC][37] = 0;
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            BattleSnapshot_AppendCurrentText(159);
        }
    }
    if (sBattleActiveMons[D_841951BC][15] & 0x80) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        sBattleActiveMons[D_841951BC][19]--;
        if (sBattleActiveMons[D_841951BC][19] == 0) {
            sBattleActiveMons[D_841951BC][15] &= ~0x80;
            BattleSnapshot_AppendCurrentText(93);
        } else {
            BattleSnapshot_AppendCurrentText(91);
            BattleRecord_AdvanceWriteSlot();
            BattleSnapshot_InitCurrentHeader(D_841951BC, 38);
            if (func_84125080() < 128) {
                BattleRecord_AdvanceWriteSlot();
                sBattleActiveMons[D_841951BC][15] &= 0x80;
                func_841268A0();
                BattleSnapshot_InitCurrentHeader(D_841951BC, 16);
                BattleRecord_AdvanceWriteSlot();
                func_841264F0(D_841951BC);
                func_841265D4();
                return;
            }
        }
    }
    if (sBattleActiveMons[D_841951BC][13] & 0x80) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(120);
        BattleRecord_AdvanceWriteSlot();
        if (func_84125080() >= 128) {
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            BattleSnapshot_AppendCurrentText(121);
            func_841264F0(D_841951BC);
            func_841265D4();
            BattleSnapshot_InitCurrentHeader(D_841951BC, 6);
            BattleRecord_AdvanceWriteSlot();
            return;
        } else {
            BattleSnapshot_InitCurrentHeader(D_841951BC, 6);
        }
    }
    if (((u8 *)sBattleTeams[D_841951BC])[1] != 0 && ((u8 *)sBattleTeams[D_841951BC])[1] == sBattleActiveMons[D_841951BC][37]) {
        sBattleActiveMons[D_841951BC][15] &= ~0x10;
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        func_8004C54C(29, (s32)Move_GetName(((u8 *)sBattleTeams[D_841951BC])[1]));
        BattleSnapshot_AppendCurrentText(42);
        BattleRecord_AdvanceWriteSlot();
        func_841264F0(D_841951BC);
        func_841265D4();
        func_84124594(D_841951BC);
        BattleRecord_AdvanceWriteSlot();
        return;
    }
    if (sBattleActivePartyMons[D_841951BC][36] & 0x40) {
        if (func_84125080() < 63) {
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            BattleSnapshot_AppendCurrentText(109);
            BattleRecord_AdvanceWriteSlot();
            func_841264F0(D_841951BC);
            func_841265D4();
            BattleSnapshot_InitCurrentHeader(D_841951BC, 54);
            BattleRecord_AdvanceWriteSlot();
        }
    }
}

extern void BattleMoveState_UpdateMoveSlot(u8, u8);
extern s32 func_8004C54C(s32, s32);
extern s32 func_84124EFC(u8 arg0, u8 *arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_AppendPrevText(u16 arg0);
extern s32 BattleSnapshot_TryQueueCurrentDialogue(u8, s16, u16, u8, u8);
extern void BattleDialogue_ArmEvent(u8, u8);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetPrevTextMeta(u8 arg0, s16 arg1);
extern void * sBattleTeams[];
void BattleMove_AnnounceUse(void) {
    u16 message;
    if (sBattleActiveMons[D_841951BC][41] == 0) {
        sBattleActiveMons[D_841951BC][38] = D_841951BF;
        sBattleActiveMons[D_841951BC][39] = D_841951BF;
    }
    if (func_84124EFC(D_841951BF, D_841854B4)) message = 185;
    else if (func_84124EFC(D_841951BF, D_841854D4)) message = 166;
    else if (func_84124EFC(D_841951BF, D_841854DC)) message = 184;
    else if (func_84124EFC(D_841951BF, D_841854E8)) message = 101;
    else message = 43;
    func_8004C54C(29, (s32)Move_GetName(D_841951BF));
    if (sBattleActiveMons[D_841951BC][41] != 0) {
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendPrevText(message);
    } else {
    BattleMoveState_UpdateMoveSlot(D_841951BC, ((u8 *)sBattleTeams[D_841951BC])[0]);
    BattleDialogue_ArmEvent(D_841951BC, 8);
    BattleDialogue_ArmEvent(D_841951BC, 12);
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(message);
    if (BattleSnapshot_TryQueueCurrentDialogue(D_841951BC, -1, 60, 8, D_841951BF) == 0) {
        BattleSnapshot_TryQueueCurrentDialogue(D_841951BC, -1, 60, 12, D_841951C3);
    }
    if (D_841951BF != 228 || BattleSnapshot_GetCurrentCommand() != 0) BattleRecord_AdvanceWriteSlot();
    }
}


void func_84127B00(void) {
    if (sBattleActiveMons[D_841951BC][0x29] != 0) {
        return;
    }
    if (D_841951BF == 0xA5) {
        return;
    }
    if (sBattleActiveMons[D_841951BC][0xF] & 7) {
        return;
    }
    if ((sBattleActiveMons[D_841951BC][D_841951C0 + 9] & 0x3F) > 0) {
        sBattleActiveMons[D_841951BC][D_841951C0 + 9]--;
        if (sBattleActiveMons[D_841951BC][0x11] & 8) {
            return;
        }
        if (sBattleActivePartyMons[D_841951BC][D_841951C0 + 2] == 0x66) {
            if (sBattleActiveMons[D_841951BC][D_841951C0 + 5] != 0x66) {
                return;
            }
        }
        sBattleActivePartyMons[D_841951BC][D_841951C0 + 0x18]--;
        return;
    }
    D_841951D2 = 1;
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    if ((D_841951C3 == 0x1A) || (D_841951C3 == 0x1B) || (D_841951C3 == 0x27) || (D_841951C3 == 0x4B) || (D_841951C3 == 0x75) || (D_841951C3 == 0x91) || (D_841951C3 == 0x97) || (D_841951C3 == 0x9B)) {
        BattleSnapshot_AppendCurrentText(0x93);
    } else {
        BattleSnapshot_AppendCurrentText(0x92);
    }
    BattleSnapshot_InitCurrentHeader(D_841951BC, 5);
    func_84136CA8();
    func_841254E0();
}

extern u8 Item_GetEffect(u8);
extern s32 func_84124EFC(u8 arg0, u8 *arg1);
void BattleDamage_RollCriticalHit(void) {
    u8 stage;
    D_841951D1 = 0;
    D_841951E4 = 0;
    if ((u8)D_841951C2 != 0) {
        stage = 0;
        switch (sBattleActiveMons[D_841951BC][0]) {
        case 113:
            if (D_841951C5 == 30) {
                stage = 2;
            }
            break;
        case 83:
            if (D_841951C5 == 105) {
                stage = 2;
            }
            break;
        default:
            if (sBattleActiveMons[D_841951BC][16] & 4) {
                stage = 1;
            }
            if (func_84124EFC(D_841951BF, D_8418547C)) {
                stage += 2;
            }
            if (Item_GetEffect(D_841951C5) == 73) {
                stage++;
            }
            break;
        }
        if (func_84125080() < D_84185484[stage]) {
            D_841951D1 = 1;
            D_841951E4 = 1;
        }
    }
}

extern void * sBattleTeams[];
void BattleDamage_PrepareAttackDefense(void) {
    sBattleCurrentDamage = 0;
    if ((u8)D_841951C2 == 0) return;
    if ((u8)D_841951C1 < 20) {
        if (func_84125200(0)) {
            D_841951CC = ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->modifiedAttack;
            D_841951CE = ((BattleMonRuntime *)sBattleActiveMons[D_841951BD])->modifiedDefense;
            if (((u8 *)sBattleTeams[D_841951BD])[11] & 16) D_841951CE <<= 1;
        } else {
            D_841951CC = ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->unmodifiedAttack;
            D_841951CE = ((BattleMonRuntime *)sBattleActiveMons[D_841951BD])->unmodifiedDefense;
        }
        if (D_841951C5 == 118 && (sBattleActiveMons[D_841951BC][0] == 104 || sBattleActiveMons[D_841951BC][0] == 105)) D_841951CC <<= 1;
    } else {
        if (func_84125200(1)) {
            D_841951CC = ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->modifiedSpecialAttack;
            D_841951CE = ((BattleMonRuntime *)sBattleActiveMons[D_841951BD])->modifiedSpecialDefense;
            if (((u8 *)sBattleTeams[D_841951BD])[11] & 8) D_841951CE <<= 1;
        } else {
            D_841951CC = ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->unmodifiedSpecialAttack;
            D_841951CE = ((BattleMonRuntime *)sBattleActiveMons[D_841951BD])->unmodifiedSpecialDefense;
        }
        if (D_841951C5 == 163 && sBattleActiveMons[D_841951BC][0] == 25) D_841951CC <<= 1;
    }
    if (D_841951CC >= 256 || D_841951CE >= 256) {
        D_841951CC >>= 2;
        if (D_841951CC == 0) D_841951CC = 1;
        D_841951CE >>= 2;
        if (D_841951CE == 0) D_841951CE = 1;
    }
    if (D_841951C6 == 35 && sBattleActiveMons[D_841951BD][0] == 132) {
        D_841951CE = D_841951CE + (D_841951CE >> 1);
        if (D_841951CE >= 256) {
            D_841951CC >>= 1;
            if (D_841951CC == 0) D_841951CC = 1;
            D_841951CE >>= 1;
        }
    }
    D_841951D0 = sBattleActivePartyMons[D_841951BC][29];
}

extern void func_84124360(s32 *, u8, u8);
extern s32 func_84126390(u8 arg0, u8 arg1);
void BattleDamage_ApplyTypeAndWeather(void) {
    u8 result;
    if (D_841951BF != 165) {
    if (func_84126390(D_841951BC, D_841951C1) != 0) {
            sBattleCurrentDamage += sBattleCurrentDamage >> 1;
            D_841951D5 |= 0x80;
        }
        func_84124360(&sBattleCurrentDamage, sBattleContext->weather, D_841951C1);
        if (D_841951C3 == 151 && sBattleContext->weather == 1) {
            sBattleCurrentDamage >>= 1;
        }
        result = Type_ApplyEffectiveness(&sBattleCurrentDamage, D_841951C1, sBattleActiveMons[D_841951BD][1], sBattleActiveMons[D_841951BD][2], (sBattleActiveMons[D_841951BD][13] & 8) != 0);
        if (result == 0) D_841951D2 = 1;
        D_841951D5 = (D_841951D5 & 0x80) | result;
    }
}


// Scales the damage at sBattleCurrentDamage by a random 217..255 out of 255, then raises a
// zero result to 1. //@pokestadium0/src/fragments/battle/turn_order.c Battle_RandomizeDamage
void func_84128204(void) {
    u8 r;

    if (sBattleCurrentDamage >= 2) {
        r = func_84125080();
        while (r < 217) {
            r = func_84125080();
        }
        sBattleCurrentDamage = (s32)(sBattleCurrentDamage * r) / 255;
        if (sBattleCurrentDamage == 0) {
            sBattleCurrentDamage++;
        }
    }
}

extern u8 D_841951C3; extern u8 D_841951D2;
void func_84128298(void) { if (D_841951C3 != 0x2D) sBattleCurrentDamage = 0; D_841951D2 = 1; }

s32 func_841282C0(void)
{
  u8 *temp_v0;
  u8 temp_v1;
  temp_v0 = sBattleActiveMons[D_841951BD];
  if ((*((u8 *) (((u8 *) temp_v0) + 0x11))) & 0x20)
  {
    *((u8 *) (((u8 *) temp_v0) + 0x11)) = (u8) ((*((u8 *) (((u8 *) temp_v0) + 0x11))) & 0xFFDF);
    if (((*((u8 *) (((u8 *) sBattleActiveMons[D_841951BD]) + 0xF))) & 0x40) && (((D_841951BF == 0x59) || (D_841951BF == 0x5A)) || (D_841951BF == 0xDE)))
    {
      return 0;
    }
    return 1;
  }
  return 0;
}

s32 func_84128354(void) {
    s32 state;
    state = sBattleActiveMons[D_841951BD][0xF];
    if ((state & 0x60) == 0) {
        return 0;
    }
    if (state & 0x40) {
        if (D_841951BF == 0x10 || D_841951BF == 0x12 || D_841951BF == 0x57 || D_841951BF == 0xEF) {
            return 0;
        }
        return 1;
    }
    if (D_841951BF == 0x59 || D_841951BF == 0x5A || D_841951BF == 0xDE) {
        return 0;
    }
    return 1;
}


s32 func_841283FC(void) {
    if ((D_841951BF == 0x57) && ((sBattleContext->weather) == 1)) {
        return 1;
    }
    return 0;
}

void func_84128438(void) {
    u8 *temp_v0;
    temp_v0 = sBattleActiveMons[D_841951BD];
    if (!(temp_v0[0xD] & 8)) {
        Battle_ApplyAccuracyEvasionStages(&D_841951C4, sBattleActiveMons[D_841951BC][0x23], temp_v0[0x24]);
    }
}

extern u8 Item_GetEffect(u8);
void func_841284A4(void) {
    unsigned short value;
    if ((D_841951C3 == 8 && !(sBattleActivePartyMons[D_841951BD][0x24] & 7)) || (sBattleActiveMons[D_841951BD][0xD] & 4) ||
        ((sBattleActiveMons[D_841951BD][0x10] & 0x10) && (D_841951C3 == 3 || D_841951C3 == 8))) {
        func_84128298();
        return;
    }
    if (func_841282C0() != 0)
        return;
    if (func_84128354() != 0) {
        func_84128298();
        return;
    }
    if (func_841283FC() != 0 || (sBattleActiveMons[D_841951BC][0x10] & 1) || D_841951C3 == 0x11 || sBattleDemoTeamsGenerated != 0)
        return;
    func_84128438();
    if (Item_GetEffect(D_841951C6) == 0x4D) {
        value = Item_GetEffectParam(D_841951C6);
        if (D_841951C4 >= value)
            D_841951C4 -= value;
        else
            D_841951C4 = 0;
    }
    if (D_841951C4 != 0xFF && func_84125080() >= D_841951C4)
        func_84128298();
}

void BattleCommand_008(void) {
    if (D_841951D2 != 0) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        if ((D_841951D5 & 0x7F) == 0) {
            BattleSnapshot_AppendCurrentText(102);
        } else if (D_841951C3 == 148) {
            BattleSnapshot_AppendCurrentText(129);
            if (sBattleActiveMons[D_841951BD][13] & 0x4) BattleSnapshot_AppendCurrentText(182);
            else BattleSnapshot_AppendCurrentText(181);
        } else if (D_841951D1 != 255) {
            if (sBattleActiveMons[D_841951BD][13] & 0x4) BattleSnapshot_AppendCurrentText(86);
            else BattleSnapshot_AppendCurrentText(85);
        } else {
            BattleSnapshot_AppendCurrentText(191);
        }
        func_841246AC(D_841951BD, D_841951BF);
        BattleRecord_AdvanceWriteSlot();
        D_841951D1 = 0;
        if (D_841951C3 == 45 && (D_841951D5 & 0x7F)) {
            sBattleCurrentDamage >>= 3;
            if (sBattleCurrentDamage == 0) sBattleCurrentDamage = 1;
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            BattleSnapshot_AppendCurrentText(38);
            if (((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26 < sBattleCurrentDamage) sBattleCurrentDamage = ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26;
            BattleSnapshot_SetCurrentSideChange(D_841951BC, -1, (s16)-func_84126804(D_841951BC, (u16)sBattleCurrentDamage), 2);
            BattleSnapshot_InitCurrentHeader(D_841951BC, 20);
            BattleRecord_AdvanceWriteSlot();
        }
        if (D_841951BF == 251) {
            BattleSnapshot_InitCurrentHeader(D_841951BC, 40);
            BattleSnapshot_SetCurrentMoveId(D_841951BF);
            BattleRecord_AdvanceWriteSlot();
            sBattleActiveMons[D_841951BC][15] &= 0xFFFB;
        }
        func_841254E0();
    }
}

extern void func_84125424(u8);
void func_841288DC(void) {
    u8 *temp_v0;

    temp_v0 = sBattleActiveMons[D_841951BD];
    if (!((*(u8 *)((u8 *)temp_v0 + 0x10)) & 0x10)) {
        *(s32 *)((u8 *)temp_v0 + 0x4C) += sBattleCurrentDamage;
        temp_v0 = sBattleActiveMons[D_841951BD];
        if ((u32)(*(s32 *)((u8 *)temp_v0 + 0x4C)) >= 0x10000U) {
            *(s32 *)((u8 *)temp_v0 + 0x4C) = 0xFFFF;
        }
    }
}

extern void func_8412D8C8(void);
extern u8 Item_GetEffect(u8);
void func_84128954(void) {
    u8 chance;

    D_841951E7 = 0;
    if (sBattleActiveMons[D_841951BD][0xD] & 0x20) {
        func_8412D8C8();
        if (D_841951D4 == 1) {
            D_841951E7 = 1;
        }
    } else if (Item_GetEffect(D_841951C6) == 0x4F) {
        chance = Item_GetEffectParam(D_841951C6);
        if (func_84125080() < chance) {
            func_8412D8C8();
            if (D_841951D4 == 1) {
                D_841951E7 = 2;
            }
        }
    }
    func_841288DC();
    if (sBattleCurrentDamage != 0) {
        D_841951E6 = 0;
        if (sBattleActiveMons[D_841951BD][0x10] & 0x10) {
            D_841951E6 = 1;
            if (sBattleCurrentDamage >= ((BattleMonRuntime *)sBattleActiveMons[D_841951BD])->substituteHp) {
                sBattleActiveMons[D_841951BD][0x10] &= ~0x10;
                ((BattleMonRuntime *)sBattleActiveMons[D_841951BD])->substituteHp = 0;
                D_841951E6 = 2;
            } else {
                ((BattleMonRuntime *)sBattleActiveMons[D_841951BD])->substituteHp -= sBattleCurrentDamage;
            }
            sBattleCurrentDamage = 0;
        } else {
            if (((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_26 < sBattleCurrentDamage) {
                sBattleCurrentDamage = ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_26;
            }
            ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_26 -= sBattleCurrentDamage;
        }
        D_841951E8 = sBattleCurrentDamage;
    }
}

extern u8 D_841951D1;


void func_84128B04(void) {
    switch (D_841951D1) {
    case 0:
        return;
    case 1:
        break;
    case 2:
        break;
    }
    D_841951D1 = 0;
}

/* mkdraft:func_84128B30 begin */


void func_84128B30(void) {
    s32 c, v;
    // FAKE: c is always 0, so uopt deletes the branch but keeps its join label
    // before the jr. as1 declines to move the store into the delay slot across
    // that label, which is what leaves the trailing nop. Without it: score 325.
    c = D_841951D5 & 0;
    v = D_841951D5 & 0x7F;
    if (c) {
    } else {
        D_841951E5 = v;
    }
}
/* mkdraft:func_84128B30 end */

extern s32 func_8004C54C(s32, s32);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void func_84136CA8(void);
void func_84128B4C(void) {
    s16 *status = &D_841951EC;
    *status = 0;
    if (((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_26 <= 0) {
        if (sBattleActiveMons[D_841951BD][0x11] & 0x40) {
            if (((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26 > 0) {
                func_8004C54C(0x1A, sBattleActivePartyMons[D_841951BC] + 0x34);
                func_8004C54C(0x1C, sBattleActivePartyMons[D_841951BD] + 0x34);
                BattleSnapshot_SetCurrentSideChange(D_841951BC, -1, -(s32)((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26, 2);
                BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
                BattleSnapshot_AppendCurrentText(0x83);
                func_84124768(D_841951BC);
                func_84136CA8();
            }
            ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26 = 0;
        }
        if (D_841951BF == 0xFB) {
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x28);
            BattleSnapshot_SetCurrentMoveId(D_841951BF);
            func_84136CA8();
        }
        func_841254E0();
    }
}

extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
void func_84128CB8(void) {
    if (D_841951D2 == 0) {
        u8 *ptr = sBattleActiveMons[D_841951BD];
        if (ptr[0x10] & 0x40) {
            if (ptr[0x1D] < 0xFF) {
                ptr[0x1D]++;
                BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
                BattleSnapshot_AppendCurrentText(0x43);
                BattleSnapshot_InitCurrentHeader(D_841951BD, 0x41);
                func_84136CA8();
            }
        }
    }
}

extern s32 func_84125778(u8);
extern void BattleSnapshot_SetPrevSideStatus(u8, u16, u16);
extern void BattleSnapshot_AppendPrevText(u16 arg0);
extern s32 BattleSnapshot_TryQueuePrevDialogue(u8 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4);
extern void BattleSnapshot_SetPrevTextMeta(u8 arg0, s16 arg1);
void BattleCommand_014(void) {
    if ((sBattleActiveMons[D_841951BD][16] & 0x10) != 0) {
        return;
    }
    if (sBattleActivePartyMons[D_841951BD][36] != 0) {
        return;
    }
    if ((D_841951D5 & 0x7F) == 0) {
        return;
    }
    if (func_84126390(D_841951BD, 3) != 0) {
        return;
    }
    if (Item_GetEffect(D_841951C6) == 20) {
        return;
    }
    if (D_841951D3 != 0) {
        return;
    }
    if ((((u8 *)sBattleTeams[D_841951BD])[11] & 0x4) != 0) {
        return;
    }
    sBattleActivePartyMons[D_841951BD][36] |= 0x8;
    BattleSnapshot_SetPrevSideStatus(D_841951BD, 0xFFFF, 0x8);
    BattleDialogue_ArmEvent(D_841951BC, 6);
    BattleDialogue_ArmEvent(D_841951BD, 5);
    BattleSnapshot_SetPrevTextMeta(D_841951BD, -1);
    BattleSnapshot_AppendPrevText(148);
    if (BattleSnapshot_TryQueuePrevDialogue(D_841951BC, -2, 60, 6, 2) == 0) {
        BattleSnapshot_TryQueuePrevDialogue(D_841951BD, -2, 60, 5, 2);
    }
    func_84125778(D_841951BD);
}

extern u8 Item_GetEffect(u8);
extern void func_841246AC(u8 arg0, u8 arg1);
extern s32 func_84125778(u8 arg0);
extern void BattleSnapshot_InitCurrentHeader(u8, u8);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void BattleSnapshot_SetCurrentHitTier(s32 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern s32 BattleSnapshot_TryQueueCurrentDialogue(u8, s16, u16, u8, u8);
extern void BattleDialogue_ArmEvent(u8, u8);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideStatus(u8, s16, u16);
extern void * func_84156590(u8, u8);
extern void * sBattleTeams[];
void BattleEffect_ApplySleep(void) {
    u8 choice;
    u8 next;

    if (Item_GetEffect(D_841951C6) == 23) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(71);
        func_841246AC(D_841951BD, D_841951BF);
        BattleRecord_AdvanceWriteSlot();
        return;
    }
    if (sBattleActivePartyMons[D_841951BD][36] & 7) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(32);
        func_841246AC(D_841951BD, D_841951BF);
        BattleRecord_AdvanceWriteSlot();
        return;
    }
    if (sBattleActivePartyMons[D_841951BD][36] || func_84126F2C(D_841951BD, 7) ||
        (sBattleActiveMons[D_841951BD][16] & 0x10)) {
        func_84126A90(D_841951BC, D_841951BD, 0);
        return;
    }
    if (D_841951D2) {
        func_84126B1C(D_841951BC, D_841951BD, 1);
        return;
    }
    for (;;) {
        choice = func_84125080() & 7;
        next = choice;
        if (choice == 1) {
            next = func_84125080() & 7;
        }
        if (next > 0 && next < 4) break;
    }
    sBattleActivePartyMons[D_841951BD][36] = next + 1;
    BattleDialogue_ArmEvent(D_841951BC, 6);
    BattleDialogue_ArmEvent(D_841951BD, 5);
    BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
    BattleSnapshot_AppendCurrentText(167);
    if (BattleSnapshot_TryQueueCurrentDialogue(D_841951BC, -2, 60, 6, 1) == 0)
        BattleSnapshot_TryQueueCurrentDialogue(D_841951BD, -2, 60, 5, 1);
    BattleSnapshot_SetCurrentSideStatus(D_841951BD, -1, 7);
    BattleSnapshot_InitCurrentHeader(D_841951BD, 12);
    BattleSnapshot_SetCurrentMoveId(D_841951BF);
    if (D_841951BF == 142) BattleSnapshot_SetCurrentHitTier(5);
    BattleRecord_AdvanceWriteSlot();
    if (!func_84125778(D_841951BD)) func_841264F0(D_841951BD);
    ((u8 *)func_84156590(D_841951BD, ((u8 *)sBattleTeams[D_841951BD])[10]))[13] = 0;
}

extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void func_84136CA8(void);
void func_84129180(void) {
    u16 amount;

    amount = sBattleCurrentDamage >> 1;
    if (amount == 0) {
        amount++;
    }
    if (((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26 + amount > ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_28) {
        amount = ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_28 - ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26;
    }
    ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26 += amount;
    BattleSnapshot_SetCurrentSideChange(D_841951BC, -1, amount, 1);
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(0xAF);
    switch (D_841951BF) {
        case 0x8D:
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x51);
            break;
        case 0x47:
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x54);
            break;
        case 0x48:
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x52);
            break;
        case 0xCA:
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x53);
            break;
        default:
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x4A);
            break;
    }
    func_84136CA8();
}

extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void func_84136CA8(void);
void func_841292C4(void) {
    u16 delta = (u16)(sBattleCurrentDamage >> 1);
    u16 old_value = ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26;
    u16 limit = ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_28;
    if (limit < old_value + delta) { delta = limit - old_value; }
    ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26 = old_value + delta;
    BattleSnapshot_SetCurrentSideChange(D_841951BC, -1, (s16)delta, 1);
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(0xBE);
    BattleSnapshot_InitCurrentHeader(D_841951BC, 0x4A);
    func_84136CA8();
}

void BattleCommand_018(void) {
    if ((sBattleActiveMons[D_841951BD][16] & 0x10) == 0) {
        if (sBattleActivePartyMons[D_841951BD][36] != 0) {
            if ((sBattleActivePartyMons[D_841951BD][36] & 0x20) != 0) {
                BattleSnapshot_SetPrevSideStatus(D_841951BD, 0xFFFF, 0);
                BattleSnapshot_SetPrevTextMeta(D_841951BD, -1);
                BattleSnapshot_AppendPrevText(119);
                BattleSnapshot_InitPrevHeader(D_841951BD, 15);
                sBattleActivePartyMons[D_841951BD][36] = 0;
            }
        } else {
            if ((D_841951D5 & 0x7F) != 0 &&
                ((u8)D_841951C1 == 0 || func_84126390(D_841951BD, (u8)D_841951C1) == 0) &&
                Item_GetEffect(D_841951C6) != 21 &&
                D_841951D3 == 0 &&
                (((u8 *)sBattleTeams[D_841951BD])[11] & 0x4) == 0) {
                ((BattleMonRuntime *)sBattleActiveMons[D_841951BD])->modifiedAttack >>= 1;
                sBattleActivePartyMons[D_841951BD][36] |= 0x10;
                BattleSnapshot_SetPrevSideStatus(D_841951BD, 0xFFFF, 0x10);
                BattleSnapshot_SetPrevTextMeta(D_841951BD, -1);
                BattleSnapshot_AppendPrevText(188);
                BattleDialogue_ArmEvent(D_841951BC, 6);
                BattleDialogue_ArmEvent(D_841951BD, 5);
                if (BattleSnapshot_TryQueuePrevDialogue(D_841951BC, -2, 60, 6, 4) == 0) {
                    BattleSnapshot_TryQueuePrevDialogue(D_841951BD, -2, 60, 5, 4);
                }
                func_84125778(D_841951BD);
            }
        }
    }
}

extern void BattleSnapshot_ClearCurrentSideFlags(u8, u8);
extern void BattleSnapshot_InitBookmarkedHeader(u8, u8, u8);
void BattleCommand_019(void) {
    u16 saved;

    if ((sBattleActiveMons[D_841951BD][0x10] & 0x10) != 0) {
        return;
    }
    if (sBattleActivePartyMons[D_841951BD][0x24] != 0) {
        return;
    }
    if ((D_841951D5 & 0x7F) == 0) {
        return;
    }
    if (sBattleContext->weather == 2) {
        return;
    }
    if ((u8)D_841951C1 != 0 && func_84126390(D_841951BD, (u8)D_841951C1) != 0) {
        return;
    }
    if (Item_GetEffect(D_841951C6) == 22) {
        return;
    }
    if (D_841951D3 != 0) {
        return;
    }
    if (func_84126F2C(D_841951BD, 0x20) != 0) {
        return;
    }
    if (((u8 *)sBattleTeams[D_841951BD])[0xB] & 4) {
        return;
    }
    sBattleActivePartyMons[D_841951BD][0x24] |= 0x20;
    BattleDialogue_ArmEvent(D_841951BC, 6);
    BattleDialogue_ArmEvent(D_841951BD, 5);
    if (D_841951E6 == 2) {
        BattleSnapshot_SetCurrentSideStatus(D_841951BD, -1, 0x20);
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(65);
        BattleSnapshot_SetCurrentMoveId(D_841951BF);
        BattleSnapshot_InitCurrentHeader(D_841951BD, 59);
        BattleSnapshot_ClearCurrentSideFlags(D_841951BD, BATTLE_SNAPSHOT_SIDE_FLAG_FLYING | BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND);
        if (BattleSnapshot_TryQueueCurrentDialogue(D_841951BC, -2, 60, 6, 5) == 0) {
            BattleSnapshot_TryQueueCurrentDialogue(D_841951BD, -2, 60, 5, 5);
        }
        BattleRecord_AdvanceWriteSlot();
    } else {
        BattleSnapshot_SetPrevSideStatus(D_841951BD, 65535, 0x20);
        BattleSnapshot_SetPrevTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendPrevText(65);
        BattleSnapshot_InitPrevHeader(D_841951BD, 14);
        if (BattleSnapshot_TryQueuePrevDialogue(D_841951BC, -2, 60, 6, 5) == 0) {
            BattleSnapshot_TryQueuePrevDialogue(D_841951BD, -2, 60, 5, 5);
        }
    }
    if (func_84125778(D_841951BD) == 0) {
        sBattleActiveMons[D_841951BD][0xD] &= ~0x20;
        sBattleActiveMons[D_841951BD][0xF] &= ~0x13;
        sBattleActiveMons[D_841951BD][0x18] = 0;
        if (sBattleActiveMons[D_841951BD][3] == 19 || sBattleActiveMons[D_841951BD][3] == 91) {
            sBattleActiveMons[D_841951BD][0xF] &= ~0x60;
        }
        sBattleActiveMons[D_841951BD][0x10] &= ~0x20;
        sBattleActiveMons[D_841951BD][0x28] = 1;
    }
    if (D_841951E6 == 2 && (sBattleActiveMons[D_841951BD][3] == 19 || sBattleActiveMons[D_841951BD][3] == 91)) {
        saved = sBattleActivePartyMons[D_841951BD][0x24];
        sBattleActivePartyMons[D_841951BD][0x24] = 0;
        BattleSnapshot_InitBookmarkedHeader(3, D_841951BD, 39);
        sBattleActivePartyMons[D_841951BD][0x24] = saved;
    }
}

void BattleCommand_020(void) {
    if ((sBattleActiveMons[D_841951BD][16] & 0x10) == 0 &&
        sBattleActivePartyMons[D_841951BD][36] == 0 &&
        (D_841951D5 & 0x7F) != 0 &&
        Item_GetEffect(D_841951C6) != 24 &&
        D_841951D3 == 0 &&
        (((u8 *)sBattleTeams[D_841951BD])[11] & 0x4) == 0) {
        sBattleActivePartyMons[D_841951BD][36] |= 0x40;
        BattleSnapshot_SetPrevSideStatus(D_841951BD, 0xFFFF, 0x40);
        BattleSnapshot_SetPrevTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendPrevText(108);
        BattleDialogue_ArmEvent(D_841951BC, 6);
        BattleDialogue_ArmEvent(D_841951BD, 5);
        if (BattleSnapshot_TryQueuePrevDialogue(D_841951BC, -2, 60, 6, 6) == 0) {
            BattleSnapshot_TryQueuePrevDialogue(D_841951BD, -2, 60, 5, 6);
        }
        ((BattleMonRuntime *)sBattleActiveMons[D_841951BD])->modifiedSpeed >>= 2;
        func_84125778(D_841951BD);
    }
}

extern void BattleSnapshot_SetCurrentSideChange(u8, s16, s16, u8);
extern void BattleSnapshot_SetCurrentSideStatus(u8, s16, u16);
void func_84129A80(void) {
    BattleSnapshot_SetCurrentSideChange(D_841951BC, -1, (s16)(-*(u16 *)((u8 *)(sBattleActivePartyMons[D_841951BC]) + 0x26)), 3);
    BattleSnapshot_SetCurrentSideStatus(D_841951BC, -1, 0);
    *(u8 *)((u8 *)(sBattleActivePartyMons[D_841951BC]) + 0x24) = 0;
    *(u16 *)((u8 *)(sBattleActivePartyMons[D_841951BC]) + 0x26) = 0;
    sBattleActiveMons[D_841951BC][0x10] &= 0xFF7F;
    sBattleActiveMons[D_841951BC][0x11] &= 0xFFBF;
}

extern void Battle_LoadMoveCommandStream(u8);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
extern void * sBattleTeams[];
void func_84129B60(void) {
    u8 a2;

    sBattleActiveMons[D_841951BC][0x26] = 0;
    sBattleActiveMons[D_841951BC][0x27] = 0;

    a2 = sBattleActiveMons[D_841951BD][0x26];

    if (a2 == 0 || a2 == sBattleActiveMons[D_841951BC][5] || a2 == sBattleActiveMons[D_841951BC][6] || a2 == sBattleActiveMons[D_841951BC][7] || a2 == sBattleActiveMons[D_841951BC][8]) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x8C);
        func_84124594(D_841951BC);
        func_84136CA8();
        func_841254E0();
    } else {
        ((u8 *)sBattleTeams[D_841951BC])[0] = 0xFF;
        ((u8 *)sBattleTeams[D_841951BC])[1] = a2;
        Battle_LoadMoveCommandStream(a2);
        func_841253F4();
    }
}
void func_84129B60_padding1(void) {}

s32 func_84129C8C(u8 arg0) {
    u8 value;
    value = sBattleActiveMons[D_841951BC][arg0 + 5];
    if (value == 0) {
        return 0;
    }
    value = Move_GetType(value);
    if (value == 0x13) {
        return 0;
    }
    if (value == sBattleActiveMons[D_841951BC][1]) {
        return 0;
    }
    if (value == sBattleActiveMons[D_841951BC][2]) {
        return 0;
    }
    return 1;
}

s32 func_84129D3C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (func_84129C8C((u8) i) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 Type_GetName(u8);
extern s32 func_8004C54C(s32, s32);
extern s32 func_84129C8C(u8);
extern void BattleSnapshot_AppendPrevText(u16);
extern void BattleSnapshot_SetPrevTextMeta(u8, s16);
void BattleAnim_Table_84185F10_000(void) {
    u8 var;

    if (func_84129D3C() != 0) {
        do {
            var = func_84125080() & 3;
        } while (func_84129C8C(var) == 0);

        var = Move_GetType(sBattleActiveMons[D_841951BC][var + 5]);
        sBattleActiveMons[D_841951BC][1] = var;
        sBattleActiveMons[D_841951BC][2] = var;
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        func_8004C54C(0x2F, Type_GetName(var));
        BattleSnapshot_AppendPrevText(0x3C);
    } else {
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendPrevText(0xB5);
    }
}

extern u8 D_841951BC, D_841951BD;
// Resets all seven stat stages (bytes 0x1E-0x24, 7 = neutral; func_84125B88 bounds them to
// 1-13) of both active Pokemon, then has func_84125734 recompute the five stats at 0x3C
// from those stages.
void func_84129E84(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        sBattleActiveMons[D_841951BC][i + 0x1E] = 7;
        sBattleActiveMons[D_841951BD][i + 0x1E] = 7;
    }
    func_84125734(D_841951BC);
    func_84125734(D_841951BD);
    BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendPrevText(104);
}

extern void func_84125424(u8 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
extern void func_84136CA8(void);
void func_8412A028(void) {
    if (sBattleActiveMons[D_841951BC][0xF] & 1) {
        sBattleActiveMons[D_841951BC][0x12]--;
        if (sBattleActiveMons[D_841951BC][0x12] > 0) {
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            BattleSnapshot_AppendCurrentText(0x35);
            func_84124594(D_841951BC);
            func_84136CA8();
            func_841254E0();
        } else {
            sBattleActiveMons[D_841951BC][0xF] &= ~1;
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            BattleSnapshot_AppendCurrentText(0x36);
            *(u8 *)&D_841951C2 = 1;
            sBattleCurrentDamage = ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->effectCounter * 2;
            ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->effectCounter = 0;
            sBattleActiveMons[D_841951BC][0x29] = 0;
            D_841951BF = 0x75;
            if (sBattleCurrentDamage >= 0x10000) {
                sBattleCurrentDamage = 0xFFFF;
            }
            if (sBattleCurrentDamage == 0) {
                D_841951D2 = 1;
            }
            func_84125424(0x1B);
        }
    }
}

void BattleAnim_Table_84185F10_003(void) {
    u8 *temp_v0;

    ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->unk_0F |= 1;
    ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->effectCounter = 0;
    ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->unk_12 = (func_84125080() & 1) + 2;
    func_841254E0();
}

s32 func_841262C4(u8);

s32 func_8412A200(u8 arg0) {
    s32 var_a0;

    var_a0 = func_84126374() == 0;
    if (var_a0 != 0) {
        var_a0 = func_841262C4(arg0) != 0;
    }
    return var_a0;
}

extern void * sBattleTeams[];
s32 func_8412A23C(u8 arg0, u8 arg1) {
    s32 result = arg1;
    u8 *ptr = sBattleTeams[arg0];
    u8 *record = ptr;
    record += (u32)arg1 * 0x58;
    if (result == ptr[0xA])
        return 1;
    if (result >= ptr[8])
        return 1;
    if (*(u16 *)(record + 0x3E) == 0)
        return 1;
    if (ptr[0x12] != 0) {
        if (ptr[0xA] < ptr[3]) {
            if (result < ptr[3])
                return 1;
        } else if (result >= ptr[3])
            return 1;
    }
    return 0;
}

extern s32 func_8412A23C(u8, u8);
extern s32 func_8004C54C(s32, s32);
extern void func_84124604(u8 arg0, u8 arg1);
extern void func_84126BA8(u8 arg0);
extern void func_84131EAC(u8 arg0);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
void BattleAnim_Table_84185F10_004(void) {
    if (func_8412A200(D_841951BD) != 0) {
        if (D_841951D2 != 0)
            func_84126B1C(D_841951BC, D_841951BD, 1);
        else {
            u8 value;
            do {
                value = func_84125080() & 7;
            } while (func_8412A23C(D_841951BD, value) != 0);
            func_84124604(D_841951BD, D_841951BF);
            func_84136CA8();
            func_84133984(D_841951BD, value);
            BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
            func_8004C54C(0x1C, sBattleActivePartyMons[D_841951BD] + 0x34);
            BattleSnapshot_AppendCurrentText(0x45);
            if (sBattleActivePartyMons[D_841951BD][0x24] & 7)
                BattleSnapshot_InitCurrentHeader(D_841951BD, 0x2F);
            else if (sBattleActivePartyMons[D_841951BD][0x24] & 0x20)
                BattleSnapshot_InitCurrentHeader(D_841951BD, 0x2E);
            else
                BattleSnapshot_InitCurrentHeader(D_841951BD, 0x2D);
            func_84136CA8();
            func_84131EAC(D_841951BD);
        }
    } else
        func_84126BA8(D_841951BC);
}

extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void func_84136CA8(void);
extern void * sBattleTeams[];
void func_8412A454(void) {
    u8 choice;
    u8 timer;
    if (sBattleActiveMons[D_841951BC][0xF] & 4) {
        sBattleActiveMons[D_841951BC][0x12]--;
        if (sBattleActiveMons[D_841951BC][0x12] != 0) goto update;
        sBattleActiveMons[D_841951BC][0xF] &= ~4;
        ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->effectCounter = 0;
        if (D_841951BF == 0xFB) {
            BattleSnapshot_SetPrevAnimParams(0, 0);
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x28);
            BattleSnapshot_SetCurrentMoveId(D_841951BF);
            func_84136CA8();
        }
        return;
    }
    sBattleActiveMons[D_841951BC][0xF] |= 4;
    switch (D_841951C3) {
    case 0x2C:
    case 0x4D:
        sBattleActiveMons[D_841951BC][0x12] = 1;
        ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->effectCounter = 2;
        break;
    case 0x68:
        do { choice = func_84125080() & 3; } while (choice == 0);
        choice = (u8)(choice - 1);
        if (choice > 0) {
            sBattleActiveMons[D_841951BC][0x12] = choice;
            choice = (u8)(choice + 1);
            ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->effectCounter = choice;
        } else {
            sBattleActiveMons[D_841951BC][0xF] &= ~4;
            ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->effectCounter = 1;
            BattleSnapshot_SetBookmarkedAnimParams(1, 0, 0);
            return;
        }
        break;
    case 0x9A:
        if (((u8 *)sBattleTeams[D_841951BC])[8] < 2) {
            sBattleActiveMons[D_841951BC][0xF] &= ~4;
            BattleSnapshot_SetPrevAnimParams(0, 0);
            BattleAnim_Table_84186004_070();
            func_841254E0();
            return;
        }
        sBattleActiveMons[D_841951BC][0x12] = ((u8 *)sBattleTeams[D_841951BC])[8] - 1;
        ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->effectCounter = ((u8 *)sBattleTeams[D_841951BC])[9];
        break;
    default:
        choice = func_84125080() & 3;
        if (choice >= 2) choice = func_84125080() & 3;
        choice += 1;
        sBattleActiveMons[D_841951BC][0x12] = choice;
        choice = (u8)(choice + 1);
        ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->effectCounter = choice;
    }
update:
    func_84125484(3);
}

void BattleAnim_Table_84185F10_006(void) {
    if (!(((u8 *)sBattleActiveMons[D_841951BD])[0x10] & 0x10) &&
        !(((u8 *)sBattleActivePartyMons[D_841951BD])[0x24] & 0x27) &&
        (func_84126374() != 0) &&
        (D_841951D3 == 0)) {
        ((u8 *)sBattleActiveMons[D_841951BD])[0xF] |= 8;
        ((u8 *)sBattleActiveMons[D_841951BD])[0x10] &= 0xFFDF;
    }
}

void BattleCommand_031(void) {
    sBattleCurrentDamage = 0;
    if (!(D_841951D5 & 0x7F) || sBattleActivePartyMons[D_841951BC][29] < sBattleActivePartyMons[D_841951BD][29]) {
        D_841951D1 = 255;
        D_841951E4 = 255;
        D_841951D2 = 1;
    } else {
        u16 result = Move_GetAccuracy(D_841951BF);
        result += (sBattleActivePartyMons[D_841951BC][29] - sBattleActivePartyMons[D_841951BD][29]) * 2;
        if (result >= 256) {
            result = 255;
        }
        D_841951C4 = result;
        func_841284A4();
        if (D_841951D2 == 0) {
            sBattleCurrentDamage = 65535;
            D_841951D1 = 2;
            D_841951E4 = 2;
        }
    }
}

extern s32 func_84126320(u8 arg0);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void func_84136CA8(void);
void BattleAnim_Table_84185F10_008(void) {
    s32 amount;
    s32 value;
    if (func_84126320(D_841951BD) > 0) {
        amount = sBattleCurrentDamage >> 2;
        if (amount == 0) amount++;
        value = ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26;
        if (value < amount) amount = value;
        ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26 = value - amount;
        BattleSnapshot_SetCurrentSideChange(D_841951BC, -1, (s16)(-amount), 2);
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x38);
        BattleSnapshot_InitCurrentHeader(D_841951BC, 0x14);
        func_84136CA8();
    }
}

extern void BattleSnapshot_AppendPrevText(u16);
extern void BattleSnapshot_SetPrevTextMeta(u8, s16);
void BattleAnim_Table_84185F10_009(void) {
    u8 *ptr = sBattleActiveMons[D_841951BC];
    if (ptr[0x10] & 2) {
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendPrevText(0xB5);
    } else {
        ptr[0x10] |= 2;
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendPrevText(0x2F);
    }
}

extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
void BattleAnim_Table_84185F10_010(void) {
    u8 *ptr = sBattleActiveMons[D_841951BC];
    if (ptr[0x10] & 4) {
        func_84126BFC(D_841951BC);
        return;
    }
    ptr[0x10] |= 4;
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(0x58);
    func_84124594(D_841951BC);
    func_84136CA8();
}

void BattleCommand_035(void) {
    u8 type;
    if (Item_GetEffect(D_841951C6) == 25) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(71);
        func_841246AC(D_841951BD, D_841951BF);
        BattleRecord_AdvanceWriteSlot();
    } else {
        if ((sBattleActiveMons[D_841951BD][15] & 0x80) != 0) {
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            BattleSnapshot_AppendCurrentText(96);
            func_841246AC(D_841951BD, D_841951BF);
            BattleRecord_AdvanceWriteSlot();
        } else if ((sBattleActiveMons[D_841951BD][16] & 0x10) != 0) {
            if (D_841951C3 != 76 && D_841951C3 != 92 && D_841951C3 != 118) {
                func_84126A90(D_841951BC, D_841951BD, 1);
            }
        } else if (D_841951D2 != 0) {
            if (D_841951C3 != 76 && D_841951C3 != 92 && D_841951C3 != 118) {
                func_84126B1C(D_841951BC, D_841951BD, 1);
            }
        } else {
            sBattleActiveMons[D_841951BD][19] = (func_84125080() & 0x3) + 2;
            sBattleActiveMons[D_841951BD][15] |= 0x80;
            BattleDialogue_ArmEvent(D_841951BC, 6);
            BattleDialogue_ArmEvent(D_841951BD, 5);
            BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
            BattleSnapshot_AppendCurrentText(94);
            if (BattleSnapshot_TryQueueCurrentDialogue(D_841951BC, -2, 60, 6, 9) == 0) {
                BattleSnapshot_TryQueueCurrentDialogue(D_841951BD, -2, 60, 5, 9);
            }
            func_84124604(D_841951BD, D_841951BF);
            if (D_841951BF == 186) {
                BattleSnapshot_SetCurrentHitTier(5);
            } else {
                BattleSnapshot_SetCurrentHitTier(0);
            }
            BattleRecord_AdvanceWriteSlot();
            type = Item_GetEffect(D_841951C6);
            if (type == 15 || type == 16) {
                sBattleActivePartyMons[D_841951BD][1] = 0;
                D_841951C6 = 0;
                sBattleActiveMons[D_841951BD][15] &= ~0x80;
                BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
                BattleSnapshot_AppendCurrentText(95);
                BattleSnapshot_InitCurrentHeader(D_841951BD, 86);
                BattleSnapshot_SetCurrentMoveId(D_841951BF);
                BattleRecord_AdvanceWriteSlot();
            }
        }
    }
}

extern u8 Item_GetEffect(u8);
extern void BattleSnapshot_InitCurrentHeader(u8, u8);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_AppendPrevText(u16 arg0);
extern s32 BattleSnapshot_TryQueuePrevDialogue(u8 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4);
extern void BattleDialogue_ArmEvent(u8, u8);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetPrevTextMeta(u8 arg0, s16 arg1);
extern void * sBattleTeams[];
void BattleEffect_ApplySecondaryConfusion(void) {
    u8 type;
    if (Item_GetEffect(D_841951C6) != 25 && D_841951D3 == 0 && !(((u8 *)sBattleTeams[D_841951BD])[11] & 4) && !(sBattleActiveMons[D_841951BD][16] & 16) && !(sBattleActiveMons[D_841951BD][15] & 0x80)) {
        sBattleActiveMons[D_841951BD][19] = (func_84125080() & 3) + 2;
        sBattleActiveMons[D_841951BD][15] |= 0x80;
        BattleDialogue_ArmEvent(D_841951BC, 6);
        BattleDialogue_ArmEvent(D_841951BD, 5);
        BattleSnapshot_SetPrevTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendPrevText(94);
        if (BattleSnapshot_TryQueuePrevDialogue(D_841951BC, -2, 60, 6, 9) == 0) {
            BattleSnapshot_TryQueuePrevDialogue(D_841951BD, -2, 60, 5, 9);
        }
        type = Item_GetEffect(D_841951C6);
        if (type == 15 || type == 16) {
            sBattleActivePartyMons[D_841951BD][1] = 0;
            D_841951C6 = 0;
            sBattleActiveMons[D_841951BD][15] &= ~0x80;
            BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
            BattleSnapshot_AppendCurrentText(95);
            BattleSnapshot_InitCurrentHeader(D_841951BD, 86);
            BattleSnapshot_SetCurrentMoveId(D_841951BF);
            BattleRecord_AdvanceWriteSlot();
        }
    }
}

extern void *func_84156590(u8, u8);
extern s32 func_84156674(u8, u8, s32);
extern void *sBattleTeams[];

void func_8412AFE0(void) {
    if (((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26 >= ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_28) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x76);
        func_84124594(D_841951BC);
        func_84136CA8();
        return;
    }
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    if (D_841951BF == 0x9C) {
        sBattleActiveMons[D_841951BC][0x11] &= 0xFFFE;
        func_84156674(D_841951BC, ((u8 *)sBattleTeams[D_841951BC])[0xA], 0x20);
        ((u8 *)func_84156590(D_841951BC, ((u8 *)sBattleTeams[D_841951BC])[0xA]))[0xD] = 0;
        if (sBattleActivePartyMons[D_841951BC][0x24] != 0) {
            BattleSnapshot_AppendCurrentText(0x4F);
        } else {
            BattleSnapshot_AppendCurrentText(0x4E);
        }
        sBattleActivePartyMons[D_841951BC][0x24] = 3;
        func_84125734(D_841951BC);
        BattleSnapshot_SetCurrentSideChange(D_841951BC, -1, (s16)func_84126850(D_841951BC, ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_28), 1);
        BattleSnapshot_SetCurrentSideStatus(D_841951BC, -1, 7);
    } else {
        BattleSnapshot_SetCurrentSideChange(D_841951BC, -1, (s16)func_84126850(D_841951BC, (u16)func_841267B4(D_841951BC, 1)), 1);
    }
    BattleSnapshot_AppendCurrentText(0x50);
    BattleSnapshot_InitCurrentHeader(D_841951BC, 0);
    BattleSnapshot_SetCurrentMoveId(D_841951BF);
    func_84136CA8();
}

void _bcopy(void *, void *, s32);
#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

M2C_UNK Model_ComputeNicknameColorForSpecies(u8 *, u8 *, u8);              /* extern */

void func_8412B1D4(void) {
    s32 var_a1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 temp_a0;

    M2C_FIELD(sBattleActiveMons[D_841951BC], s8 *, 0x26) = 0;
    M2C_FIELD(sBattleActiveMons[D_841951BC], s8 *, 0x27) = 0;
    temp_v0 = sBattleActiveMons[D_841951BD];
    if ((M2C_FIELD(temp_v0, u8 *, 0x11) & 8) || (M2C_FIELD(temp_v0, u8 *, 0xF) & 0x60)) {
        BattleSnapshot_SetBookmarkedHitTier(0U, 1U);
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendPrevText(0xB5U);
        return;
    }
    temp_v0_2 = sBattleActiveMons[D_841951BC];
    M2C_FIELD(temp_v0_2, u8 *, 0x11) = (u8) (M2C_FIELD(temp_v0_2, u8 *, 0x11) | 8);
    M2C_FIELD(sBattleActiveMons[D_841951BC], s8 *, 0x15) = 0;
    M2C_FIELD(sBattleActiveMons[D_841951BC], s8 *, 0x25) = 0;
    *sBattleActiveMons[D_841951BC] = *sBattleActiveMons[D_841951BD];
    M2C_FIELD(sBattleActiveMons[D_841951BC], u16 *, 0x2C) = (u16) M2C_FIELD(sBattleActiveMons[D_841951BD], u16 *, 0x2C);
    M2C_FIELD(sBattleActiveMons[D_841951BC], u16 *, 0x2E) = (u16) M2C_FIELD(sBattleActiveMons[D_841951BD], u16 *, 0x2E);
    M2C_FIELD(sBattleActiveMons[D_841951BC], u8 *, 0x2A) = (u8) M2C_FIELD(sBattleActiveMons[D_841951BD], u8 *, 0x2A);
    _bcopy(sBattleActiveMons[D_841951BD] + 5, sBattleActiveMons[D_841951BC] + 5, 4);
    _bcopy(sBattleActiveMons[D_841951BD] + 1, sBattleActiveMons[D_841951BC] + 1, 2);
    _bcopy(sBattleActiveMons[D_841951BD] + 0x32, sBattleActiveMons[D_841951BC] + 0x32, 0xA);
    _bcopy(sBattleActiveMons[D_841951BD] + 0x3C, sBattleActiveMons[D_841951BC] + 0x3C, 0xA);
    _bcopy(sBattleActiveMons[D_841951BD] + 0x1E, sBattleActiveMons[D_841951BC] + 0x1E, 7);
    Model_ComputeNicknameColorForSpecies(sBattleActiveMons[D_841951BC] + 0x50, sBattleActivePartyMons[D_841951BC], *sBattleActiveMons[D_841951BD]);
    var_a1 = 0;
    do {
        temp_v0_3 = &sBattleActiveMons[D_841951BC][var_a1];
        temp_a0 = M2C_FIELD(temp_v0_3, u8 *, 5);
        var_a1 = (var_a1 + 1) & 0xFF;
        if (temp_a0 == 0) {
            M2C_FIELD(temp_v0_3, s8 *, 9) = 0;
        } else if (temp_a0 == 0xA6) {
            M2C_FIELD(temp_v0_3, s8 *, 9) = 1;
        } else {
            M2C_FIELD(temp_v0_3, s8 *, 9) = 5;
        }
    } while (var_a1 < 4);
    BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendPrevText(0x3DU);
    BattleSnapshot_SetPrevSideAppearance(D_841951BC);
}

extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
extern void * sBattleTeams[];
void BattleAnim_Table_84185F10_015(void) {
    u8 *ptr;
    u8 flags;
    if (D_841951C3 == 0x23) {
        ptr = (u8 *)sBattleTeams[D_841951BC];
        flags = ptr[0xB];
        if (flags & 8) {
            func_84126BFC(D_841951BC);
            return;
        }
        ptr[0xB] = flags | 8;
        ((u8 *)sBattleTeams[D_841951BC])[0xD] = 5;
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x4B);
        func_84124594(D_841951BC);
        func_84136CA8();
    } else if (D_841951C3 == 0x41) {
        ptr = (u8 *)sBattleTeams[D_841951BC];
        flags = ptr[0xB];
        if (flags & 0x10) {
            func_84126BFC(D_841951BC);
            return;
        }
        ptr[0xB] = flags | 0x10;
        ((u8 *)sBattleTeams[D_841951BC])[0xE] = 5;
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x4C);
        func_84124594(D_841951BC);
        func_84136CA8();
    }
}

void BattleCommand_040(void) {
    if ((D_841951D5 & 0x7F) == 0 || func_84126390(D_841951BD, 3) != 0) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(102);
        func_841246AC(D_841951BD, D_841951BF);
        BattleRecord_AdvanceWriteSlot();
    } else if ((sBattleActivePartyMons[D_841951BD][36] & 0x8) != 0) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(150);
        func_841246AC(D_841951BD, D_841951BF);
        BattleRecord_AdvanceWriteSlot();
    } else if (Item_GetEffect(D_841951C6) == 20) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(71);
        func_841246AC(D_841951BD, D_841951BF);
        BattleRecord_AdvanceWriteSlot();
    } else {
        if (sBattleActivePartyMons[D_841951BD][36] != 0 || (sBattleActiveMons[D_841951BD][16] & 0x10) != 0) {
            func_84126A90(D_841951BC, D_841951BD, 0);
        } else if (D_841951D2 != 0) {
            func_84126B1C(D_841951BC, D_841951BD, 1);
        } else {
            sBattleActivePartyMons[D_841951BD][36] = sBattleActivePartyMons[D_841951BD][36] | 0x8;
            BattleSnapshot_SetCurrentSideStatus(D_841951BD, -1, 0x8);
            BattleDialogue_ArmEvent(D_841951BC, 6);
            BattleDialogue_ArmEvent(D_841951BD, 5);
            if (D_841951C3 == 33) {
                sBattleActiveMons[D_841951BD][17] |= 0x1;
                sBattleActiveMons[D_841951BD][20] = 0;
                BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
                BattleSnapshot_AppendCurrentText(149);
                if (BattleSnapshot_TryQueueCurrentDialogue(D_841951BC, -2, 60, 6, 3) == 0) {
                    BattleSnapshot_TryQueueCurrentDialogue(D_841951BD, -2, 60, 5, 3);
                }
            } else {
                BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
                BattleSnapshot_AppendCurrentText(148);
                if (BattleSnapshot_TryQueueCurrentDialogue(D_841951BC, -2, 60, 6, 2) == 0) {
                    BattleSnapshot_TryQueueCurrentDialogue(D_841951BD, -2, 60, 5, 2);
                }
            }
            func_84124604(D_841951BD, D_841951BF);
            BattleRecord_AdvanceWriteSlot();
            func_84125778(D_841951BD);
        }
    }
}

void BattleCommand_041(void) {
    if ((D_841951D5 & 0x7F) == 0) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(102);
        func_841246AC(D_841951BD, D_841951BF);
        BattleRecord_AdvanceWriteSlot();
    } else if ((sBattleActivePartyMons[D_841951BD][36] & 0x40) != 0) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(110);
        func_841246AC(D_841951BD, D_841951BF);
        BattleRecord_AdvanceWriteSlot();
    } else if (Item_GetEffect(D_841951C6) == 24) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(71);
        func_841246AC(D_841951BD, D_841951BF);
        BattleRecord_AdvanceWriteSlot();
    } else {
        if (sBattleActivePartyMons[D_841951BD][36] != 0 || (sBattleActiveMons[D_841951BD][16] & 0x10) != 0) {
            func_84126A90(D_841951BC, D_841951BD, 0);
        } else if (D_841951D2 != 0) {
            func_84126B1C(D_841951BC, D_841951BD, 1);
        } else {
            sBattleActivePartyMons[D_841951BD][36] = sBattleActivePartyMons[D_841951BD][36] | 0x40;
            func_84125734(D_841951BD);
            BattleSnapshot_SetCurrentSideStatus(D_841951BD, -1, 0x40);
            BattleDialogue_ArmEvent(D_841951BC, 6);
            BattleDialogue_ArmEvent(D_841951BD, 5);
            if (BattleSnapshot_TryQueueCurrentDialogue(D_841951BC, -2, 60, 6, 6) == 0) {
                BattleSnapshot_TryQueueCurrentDialogue(D_841951BD, -2, 60, 5, 6);
            }
            BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
            BattleSnapshot_AppendCurrentText(108);
            func_84124604(D_841951BD, D_841951BF);
            BattleRecord_AdvanceWriteSlot();
            func_84125778(D_841951BD);
        }
    }
}

extern s32 func_8412676C(u8 arg0, u8 arg1);
extern u16 func_84126804(u8, u16);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void func_84136CA8(void);
void func_8412BB9C(void) {
    u8 *resource;
    u8 flags;
    u16 value;
    flags = sBattleActiveMons[D_841951BC][0x10];
    if (0x10 & flags) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x7E);
        func_84124594(D_841951BC);
        func_84136CA8();
        return;
    }
    resource = sBattleActivePartyMons[D_841951BC];
    if (((*(u16 *)(resource + 0x28)) >> 2) >= *(u16 *)(resource + 0x26)) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x7F);
        func_84124594(D_841951BC);
        func_84136CA8();
        return;
    }
    sBattleActiveMons[D_841951BC][0x10] = flags | 0x10;
    value = (u8)func_8412676C(D_841951BC, 2);
    ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->substituteHp = value;
    sBattleActiveMons[D_841951BC][0x1B] = 0;
    sBattleActiveMons[D_841951BC][0x1C] = 0;
    BattleSnapshot_SetCurrentSideChange(D_841951BC, -1, (s16)(-func_84126804(D_841951BC, value)), 1);
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(0x7C);
    BattleSnapshot_InitCurrentHeader(D_841951BC, 0);
    BattleSnapshot_SetCurrentMoveId(D_841951BF);
    func_84136CA8();
}

extern u8 D_841951BC;  void BattleAnim_Table_84185F10_019(void) { sBattleActiveMons[D_841951BC][0x10] |= 0x20; }

s32 func_8412BD3C(void) {
    u8 value; u8 i;
    if (D_841951D2 != 0) return 0;
    if ((sBattleActiveMons[D_841951BD][0xF] & 0x60) != 0) return 0;
    value = sBattleActiveMons[D_841951BD][0x26];
    if (value == 0 || value == 0xA5) return 0;
    for (i = 0; i < 4; i++) if (sBattleActiveMons[D_841951BC][((unsigned long)i) + 5] == value) return 0;
    return 1;
}

#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

s32 *Move_GetName(u8);                              /* extern */

void func_8412BDF0(void) {
    M2C_FIELD(sBattleActiveMons[D_841951BC], s8 *, 0x26) = 0;
    M2C_FIELD(sBattleActiveMons[D_841951BC], s8 *, 0x27) = 0;
    if (func_8412BD3C() != 0) {
        M2C_FIELD(&sBattleActiveMons[D_841951BC][D_841951C0], u8 *, 5) = (u8) M2C_FIELD(sBattleActiveMons[D_841951BD], u8 *, 0x26);
        M2C_FIELD(&sBattleActiveMons[D_841951BC][D_841951C0], s8 *, 9) = 5;
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        func_8004C54C(0x1EU, (s32)Move_GetName(M2C_FIELD(sBattleActiveMons[D_841951BD], u8 *, 0x26)));
        BattleSnapshot_AppendCurrentText(0x85U);
    } else {
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        if (M2C_FIELD(sBattleActiveMons[D_841951BD], u8 *, 0xD) & 4) {
            BattleSnapshot_AppendCurrentText(0xB6U);
        } else {
            BattleSnapshot_AppendCurrentText(0xB5U);
        }
    }
    func_84124594(D_841951BC);
    func_84136CA8();
}

extern u8 D_8418548C[]; extern s32 func_84124EFC(u8, u8 *);
s32 func_8412BF4C(u8 arg0) {
    u8 i;

    if (arg0 == 0 || arg0 >= 0xFC) {
        return 1;
    }
    if (func_84124EFC(arg0, D_8418548C) != 0) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (sBattleActiveMons[D_841951BC][((unsigned long) i) + 5] == arg0) {
            return 1;
        }
    }
    return 0;
}

extern void Battle_LoadMoveCommandStream(u8);
extern void * sBattleTeams[];
void BattleAnim_Table_84185F10_021(void) {
    u8 value;
    sBattleActiveMons[D_841951BC][0x26] = 0;
    sBattleActiveMons[D_841951BC][0x27] = 0;
    do {
        value = func_84125080() & 0xFF;
    } while (func_8412BF4C(value));
    ((u8 *)sBattleTeams[D_841951BC])[0] = 0xFF;
    ((u8 *)sBattleTeams[D_841951BC])[1] = value;
    Battle_LoadMoveCommandStream(value);
    func_841253F4();
}

/* mkdraft:func_8412C0AC begin */
extern void BattleDialogue_ArmEvent(u8, u8);
extern s32 BattleSnapshot_TryQueueCurrentDialogue(u8, s16, u16, u8, u8);

void func_8412C0AC(void) {
    s32 id;

    if (func_84126390(D_841951BD, 22) != 0) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(102);
        func_841246AC(D_841951BD, D_841951BF);
        func_84136CA8();
    } else {
        id = D_841951BD;
        if ((sBattleActiveMons[id][0x10] & 0x10) || (sBattleActiveMons[id][0x10] & 0x80)) {
            BattleSnapshot_SetCurrentTextMeta(id, -1);
            BattleSnapshot_AppendCurrentText(87);
            func_841246AC(D_841951BD, D_841951BF);
            func_84136CA8();
        } else if (D_841951D2 != 0) {
            func_84126B1C(D_841951BC, id, 1);
        } else {
            sBattleActiveMons[id][0x10] |= 0x80;
            BattleDialogue_ArmEvent(D_841951BC, 6);
            BattleDialogue_ArmEvent(D_841951BD, 5);
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            BattleSnapshot_AppendCurrentText(186);
            if (BattleSnapshot_TryQueueCurrentDialogue(D_841951BC, -2, 60, 6, 13) == 0) {
                BattleSnapshot_TryQueueCurrentDialogue(D_841951BD, -2, 60, 5, 13);
            }
            func_84124604(D_841951BD, D_841951BF);
            func_84136CA8();
        }
    }
}
/* mkdraft:func_8412C0AC end */

void BattleAnim_Table_84185F10_023(void) {
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(0x87U);
    BattleSnapshot_InitCurrentHeader(D_841951BC, 0U);
    BattleSnapshot_SetCurrentMoveId(D_841951BF);
    func_84136CA8();
}

void BattleCommand_048(void) {
    u8 turns;
    u8 move;
    move = sBattleActiveMons[D_841951BD][38];
    if (sBattleActiveMons[D_841951BD][21] > 0 || move == 0 || move == 165 || (*(sBattleActiveMons[D_841951BD][4] + (sBattleActiveMons[D_841951BD] + 9)) & 0x3F) == 0) {
        func_84126C3C(D_841951BC);
    } else if (D_841951D2 != 0) {
        func_84126B1C(D_841951BC, D_841951BD, 1);
    } else {
        do {
            turns = func_84125080() & 0x7;
        } while (turns == 0);
        turns++;
        turns += func_841251B0(sBattleActiveMons[D_841951BD][4] + 1);
        sBattleActiveMons[D_841951BD][21] = turns;
        sBattleActiveMons[D_841951BD][37] = move;
        func_8004C54C(30, (s32)Move_GetName(move));
        BattleDialogue_ArmEvent(D_841951BC, 6);
        BattleDialogue_ArmEvent(D_841951BD, 5);
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(82);
        if (BattleSnapshot_TryQueueCurrentDialogue(D_841951BC, -2, 60, 6, 8) == 0) {
            BattleSnapshot_TryQueueCurrentDialogue(D_841951BD, -2, 60, 5, 8);
        }
        func_84124604(D_841951BD, D_841951BF);
        BattleSnapshot_SetCurrentHitTier(5);
        BattleRecord_AdvanceWriteSlot();
    }
}

extern void func_84125424(u8 arg0);
extern void func_84126BA8(u8 arg0);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
void func_8412C47C(void) {
    if (sBattleActivePartyMons[D_841951BC][0x24] & 7) {
        func_84126BA8(D_841951BC);
        func_841254E0();
        return;
    }
    if (sBattleActiveMons[D_841951BC][0x29] == 0) {
        sBattleActiveMons[D_841951BC][0x26] = D_841951BF;
        sBattleActiveMons[D_841951BC][0x27] = D_841951BF;
        func_84136CA8();
    }
    sBattleCurrentDamage = 0;
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_SetCurrentMoveId(D_841951BF);
    switch (D_841951BF) {
        case 0xD:
            BattleSnapshot_AppendCurrentText(0x51);
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x16);
            break;
        case 0x4C:
            BattleSnapshot_AppendCurrentText(0xAA);
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x17);
            break;
        case 0x82:
            BattleSnapshot_AppendCurrentText(0x9E);
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x18);
            break;
        case 0x8F:
            BattleSnapshot_AppendCurrentText(0x37);
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x19);
            break;
        case 0x13:
            BattleSnapshot_AppendCurrentText(0x69);
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x1A);
            break;
        case 0x5B:
            BattleSnapshot_AppendCurrentText(0x24);
            BattleSnapshot_InitCurrentHeader(D_841951BC, 0x1B);
            break;
    }
    sBattleActiveMons[D_841951BC][0xF] |= 0x10;
    switch (D_841951BF) {
        case 0x13:
            sBattleActiveMons[D_841951BC][0xF] |= 0x40;
            break;
        case 0x5B:
            sBattleActiveMons[D_841951BC][0xF] |= 0x20;
            break;
    }
    func_84136CA8();
    if (D_841951C3 == 0x91)
        func_84125424(0xFE);
    else
        func_841254E0();
}

extern void func_84125424(u8);
void BattleAnim_Table_84185F10_026(void) {
    u8 *rec = sBattleActiveMons[D_841951BC];
    if (rec[0xF] & 0x10) {
        rec[0xF] &= 0xFF8F;
        func_84125424(0x31);
    }
}

void BattleAnim_Table_84185F10_027(void) {
    u8 *temp_v0;
    temp_v0 = sBattleActiveMons[D_841951BD];
    if ((temp_v0[0x1B] <= 0) && !(temp_v0[0x10] & 0x10)) {
        ((BattleMonRuntime *)sBattleActiveMons[D_841951BD])->unk_1B =
            (func_84125080() & 3) + 3;
        ((BattleMonRuntime *)sBattleActiveMons[D_841951BD])->unk_1C = D_841951BF;
    }
}

void BattleAnim_Table_84185F10_028(void) {
    u8 *temp_v0;

    if (!((*(u8 *)((u8 *)(sBattleActivePartyMons[D_841951BC]) + (0x24))) & 7)) {
        temp_v0 = sBattleActiveMons[D_841951BC];
        (*(u8 *)((u8 *)(temp_v0) + (0xF))) = (u8) ((*(u8 *)((u8 *)(temp_v0) + (0xF))) | 2);
        (*(s8 *)((u8 *)(sBattleActiveMons[D_841951BC]) + (0x12))) = (s8) ((func_84125080() & 1) + 1);
    }
}

extern void func_84125424(u8);
extern void * sBattleTeams[];
void BattleAnim_Table_84185F10_029(void) {
    if ((sBattleActiveMons[D_841951BC][0xF] & 2) == 0) {
        return;
    }
    sBattleActiveMons[D_841951BC][0x12]--;
    if (sBattleActiveMons[D_841951BC][0x12] == 0) {
        sBattleActiveMons[D_841951BC][0xF] &= 0xFFFD;
        if ((((u8 *)sBattleTeams[D_841951BC])[0xB] & 4) == 0) {
            sBattleActiveMons[D_841951BC][0xF] |= 0x80;
            sBattleActiveMons[D_841951BC][0x13] = (func_84125080() & 1) + 2;
        }
    }
    func_84125424(0x34);
}

void BattleDamage_ApplySpecialFormula(void) {
    s32 limit;
    s32 roll;
    u8 bounded_roll;
    s32 level;
    switch (D_841951C3) {
    case 87:
        sBattleCurrentDamage = sBattleActivePartyMons[D_841951BC][29];
        break;
    case 88:
        level = sBattleActivePartyMons[D_841951BC][29];
        limit = (level >> 1) + level;
        do {
            roll = func_84125080();
            bounded_roll = (u8)roll;
        } while (roll == 0 || bounded_roll > limit);
        sBattleCurrentDamage = roll;
        break;
    case 40:
        limit = ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_26 >> 1;
        if (limit == 0) limit++;
        sBattleCurrentDamage = limit;
        break;
    case 99:
        D_841951C2 = Audio_LookupScaledRatio_fragment79(((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26, ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_28);
        BattleDamage_PrepareAttackDefense();
        BattleDamage_AccumulateBaseDamage();
        D_841951C2 = 1;
        break;
    default:
        if ((D_841951BF == 49 || D_841951BF == 82) && ((((SpecialDamageBits *)*(void **)((u8 *)sBattleContext + 2516))->fixed_damage) == 0)) {
            sBattleCurrentDamage = 0;
            D_841951D2 = 1;
        } else {
            sBattleCurrentDamage = (u8)D_841951C2;
        }
        break;
    }
}

extern s32 func_841251CC(u8 arg0);
void BattleAnim_Table_84185F10_031(void) {
    u8 field = sBattleActiveMons[D_841951BD][0x26];
    D_841951D2 = 1;
    if (field != 0 && field != 0x44) {
        if (Type_GetEffectiveness(0, sBattleActiveMons[D_841951BD][1], sBattleActiveMons[D_841951BD][2],
                          (sBattleActiveMons[D_841951BD][0xD] & 8) != 0) == 0) {
            D_841951D5 = 0;
            D_841951E5 = 0;
            return;
        }
        if (func_84126374() == 0 && Move_GetPower(field) != 0 && func_841251CC(field) != 1) {
            if (sBattleCurrentDamage != 0) {
                sBattleCurrentDamage *= 2;
                if (sBattleCurrentDamage >= 0x10000)
                    sBattleCurrentDamage = 0xFFFF;
                D_841951D2 = 0;
            }
        }
    }
}

extern void func_84124604(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentHitTier(s32 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void * sBattleTeams[];
void BattleEffect_ApplyEncore(void) {
    u8 move;
    u8 slot;
    s32 raw_slot;
    move = sBattleActiveMons[D_841951BD][39];
    raw_slot = func_841263D8(D_841951BD, move);
    slot = raw_slot;
    if (move == 0 || move == 165 || move == 227 || move == 119 || raw_slot == 0 || (sBattleActiveMons[D_841951BD][raw_slot + 8] & 63) == 0 || (sBattleActiveMons[D_841951BD][17] & 16)) {
        func_84126A90(D_841951BC, D_841951BD, 0);
        return;
    }
    if (D_841951D2 != 0) {
        func_84126B1C(D_841951BC, D_841951BD, 1);
        return;
    }
    sBattleActiveMons[D_841951BD][17] |= 16;
    sBattleActiveMons[D_841951BD][22] = (func_84125080() & 3) + 3;
    if (func_84126374() != 0) {
        ((u8 *)sBattleTeams[D_841951BD])[1] = move;
        sBattleActiveMons[D_841951BD][3] = move;
        sBattleActiveMons[D_841951BD][4] = slot - 1;
    }
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(50);
    func_84124604(D_841951BD, D_841951BF);
    BattleSnapshot_SetCurrentHitTier(5);
    BattleRecord_AdvanceWriteSlot();
}

extern void BattleSnapshot_InitCurrentHeader(u8, u8);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
void BattleEffect_ApplyPainSplit(void) {
    u16 average;
    s32 changes[2];
    s32 capped;
    if (sBattleActiveMons[D_841951BD][16] & 16) {
        func_84126A90(D_841951BC, D_841951BD, 0);
        return;
    }
    if (D_841951D2) {
        func_84126B1C(D_841951BC, D_841951BD, 1);
        return;
    }
    average = ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26 + ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_26;
    average >>= 1;
    capped = average < ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_28 ? average : ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_28;
    changes[D_841951BC] = capped - ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26;
    capped = average < ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_28 ? average : ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_28;
    changes[D_841951BD] = capped - ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_26;
    ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_26 += changes[D_841951BC];
    ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_26 += changes[D_841951BD];
    BattleSnapshot_SetCurrentSideChange(D_841951BC, -1, changes[D_841951BC], 1);
    BattleSnapshot_SetCurrentSideChange(D_841951BD, -1, changes[D_841951BD], 1);
    sBattleCurrentDamage = 0;
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(70);
    BattleSnapshot_SetCurrentMoveId(D_841951BF);
    BattleSnapshot_InitCurrentHeader(D_841951BC, 0);
    BattleRecord_AdvanceWriteSlot();
}

extern void func_84126C3C(u8);
void BattleAnim_Table_84185F10_034(void) {
    if (!((*(u8 *)((u8 *)(sBattleActivePartyMons[D_841951BC]) + (0x24))) & 7)) {
        sBattleCurrentDamage = 0;
        D_841951D2 = 1;
        func_84126C3C(D_841951BC);
        func_841254E0();
    }
}

s32 func_8412CFE4(u8 arg0, u8 arg1) {
    u8 value = arg1;
    if ((value < 10) || ((value >= 20) && (value < 28))) {
        if (Type_GetEffectiveness(arg0, value, value, (sBattleActiveMons[D_841951BD][0xD] & 8) != 0) < 10) {
            return 1;
        }
    }
    return 0;
}

extern s32 func_8004C54C(s32, s32);
extern void BattleSnapshot_AppendPrevText(u16);
extern void BattleSnapshot_SetPrevTextMeta(u8, s16);
void BattleAnim_Table_84185F10_035(void) {
    u8 status = sBattleActiveMons[D_841951BD][0x26];
    u8 result = Move_GetType(status);
    if (status == 0 || result == 0x13) {
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        if (sBattleActiveMons[D_841951BD][0xD] & 4) BattleSnapshot_AppendPrevText(0xB6);
        else BattleSnapshot_AppendPrevText(0xB5);
        return;
    }
    if (D_841951D2 != 0) {
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        if (sBattleActiveMons[D_841951BD][0xD] & 4) BattleSnapshot_AppendPrevText(0x56);
        else BattleSnapshot_AppendPrevText(0x55);
        return;
    }
    for (;;) {
        u8 candidate = func_84125080() & 0x1F;
        if (func_8412CFE4(result, candidate)) {
            sBattleActiveMons[D_841951BC][1] = candidate;
            sBattleActiveMons[D_841951BC][2] = candidate;
            BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
            func_8004C54C(0x2F, Type_GetName(candidate));
            BattleSnapshot_AppendPrevText(0x3C);
            return;
        }
    }
}

extern void func_84124604(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
void BattleAnim_Table_84185F10_036(void) {
    u8 *ptr = sBattleActiveMons[D_841951BD];
    if (ptr[0x10] & 0x10) {
        func_84126A90(D_841951BC, D_841951BD, 0);
    } else if (D_841951D2 != 0) {
        func_84126B1C(D_841951BC, D_841951BD, 1);
    } else {
        ptr[0x11] |= 0x20;
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x6A);
        func_84124604(D_841951BD, D_841951BF);
        BattleSnapshot_SetCurrentHitTier(5);
        func_84136CA8();
    }
}

void BattleAnim_Table_84185F10_037(void) {
    (*(s8 *)((u8 *)(sBattleActiveMons[D_841951BC]) + (0x26))) = 0;
    (*(s8 *)((u8 *)(sBattleActiveMons[D_841951BC]) + (0x27))) = 0;
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(0x87U);
    BattleSnapshot_InitCurrentHeader(D_841951BC, 0U);
    BattleSnapshot_SetCurrentMoveId(D_841951BF);
    func_84136CA8();
}

void BattleAnim_Table_84185F10_038(void) {
    u8 *temp_v0;

    temp_v0 = sBattleActivePartyMons[D_841951BD];
    if ((*(u8 *)((u8 *)(temp_v0) + (0x24))) & 0x20) {
        (*(u8 *)((u8 *)(temp_v0) + (0x24))) = 0U;
    }
}

s32 BattleMove_HasSleepTalkChoice(void) {
    s32 slot;
    if (D_841951D2 != 0) return 0;
    if ((sBattleActivePartyMons[D_841951BC][36] & 7) == 0) return 0;
    for (slot = 0; slot < 4; slot = (u8)(slot + 1)) {
        D_841951BF = sBattleActiveMons[D_841951BC][slot + 5];
        if (D_841951BF == 0) return 0;
        if (BattleMove_IsSleepTalkEffectExcluded(D_841951BF) == 0 && D_841951BF != 214 && D_841951BF != sBattleActiveMons[D_841951BC][37]) return 1;
    }
    return 0;
}

s32 BattleMove_IsSleepTalkSlotEligible(u8 slot) {
    u8 move = sBattleActiveMons[D_841951BC][slot + 5];
    if (move == 0 || move == 214 || BattleMove_IsSleepTalkEffectExcluded(move) != 0 || move == sBattleActiveMons[D_841951BC][37]) return 0;
    return 1;
}

extern void Battle_LoadMoveCommandStream(u8);
extern void func_84126BFC(u8 arg0);
extern void * sBattleTeams[];
void func_8412D53C(void) {
    u8 choice;
    sBattleActiveMons[D_841951BC][0x26] = 0;
    sBattleActiveMons[D_841951BC][0x27] = 0;
    if (BattleMove_HasSleepTalkChoice() != 0) {
        do {
            choice = func_84125080() & 3;
        } while (BattleMove_IsSleepTalkSlotEligible(choice) == 0);
        ((u8 *)sBattleTeams[D_841951BC])[0] = 0xFF;
        ((u8 *)sBattleTeams[D_841951BC])[1] = *((u8 *)sBattleActiveMons[D_841951BC] + choice + 5);
        Battle_LoadMoveCommandStream(*((u8 *)sBattleActiveMons[D_841951BC] + choice + 5));
        func_841253F4();
    } else {
        func_84126BFC(D_841951BC);
    }
}

s32 func_84126320(u8);
extern void BattleSnapshot_AppendPrevText(u16);
extern void BattleSnapshot_SetPrevTextMeta(u8, s16);
void BattleAnim_Table_84185F10_040(void) {
    u8 *temp_v0;

    if (func_84126320(D_841951BC) >= 2) {
        temp_v0 = sBattleActiveMons[D_841951BC];
        (*(u8 *)((u8 *)(temp_v0) + (0x11))) = (u8) ((*(u8 *)((u8 *)(temp_v0) + (0x11))) | 0x40);
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendPrevText(0x82);
        return;
    }
    func_84126BA8(D_841951BC);
}

extern s32 func_8004C54C(s32, s32);
extern void func_8004C594(s32, s32);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentHitTier(s32 arg0);
extern void func_84124604(u8 arg0, u8 arg1);
void func_8412D6C0(void) {
    u8 amount;
    u8 move;
    s16 slot;
    s32 raw_slot;

    move = sBattleActiveMons[D_841951BD][0x26];
    raw_slot = func_841263D8(D_841951BD, move);
    slot = (u8)raw_slot;
    if (move == 0 || move == 0xA5 || raw_slot == 0 || !(sBattleActiveMons[D_841951BD][raw_slot + 8] & 0x3F)) {
        func_84126A90(D_841951BC, D_841951BD, 0);
        return;
    }
    if (D_841951D2 != 0) {
        func_84126B1C(D_841951BC, D_841951BD, 1);
        return;
    }
    slot = (u8)(slot - 1);
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    raw_slot = (s32)Move_GetName(sBattleActiveMons[D_841951BD][slot + 5]);
    func_8004C54C(0x1E, raw_slot);
    amount = (func_84125080() & 3) + 2;
    if ((sBattleActiveMons[D_841951BD][slot + 9] & 0x3F) < amount) {
        sBattleActiveMons[D_841951BD][slot + 9] &= 0x3F;
        amount = sBattleActiveMons[D_841951BD][slot + 9];
    }
    sBattleActiveMons[D_841951BD][slot + 9] -= amount;
    func_8004C594(1, amount);
    if (!(sBattleActiveMons[D_841951BD][0x11] & 8)) {
        sBattleActivePartyMons[D_841951BD][slot + 0x18] -= amount;
    }
    BattleSnapshot_AppendCurrentText(0x98);
    BattleSnapshot_SetCurrentHitTier(5);
    func_84124604(D_841951BD, D_841951BF);
    BattleRecord_AdvanceWriteSlot();
}

void BattleAnim_Table_84185F10_042(void) {
    if (sBattleCurrentDamage < ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_26) {
        D_841951D4 = 0;
    } else {
        D_841951D4 = 1;
        sBattleCurrentDamage = ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_26 - 1;
        D_841951E8 = sBattleCurrentDamage;
        if (D_841951D1 == 2) {
            D_841951D1 = 0;
            D_841951E4 = 0;
        }
    }
}

extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentMoveId(u8);
extern void BattleSnapshot_InitCurrentHeader(u8, u8);
extern void BattleSnapshot_SetCurrentSideStatus(u8, s16, u16);
extern void func_841566D0(u8, u8, u8);
extern void func_84125734(u8 arg0);
extern void * sBattleTeams[];
void BattleEffect_ClearPartyStatus(void) {
    u8 next_index;
    u16 previous_status;
    s32 index;
    u8 *pokemon;
    u8 *party;
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(180);
    BattleSnapshot_SetCurrentMoveId(D_841951BF);
    BattleSnapshot_InitCurrentHeader(D_841951BC, 0);
    BattleRecord_AdvanceWriteSlot();
    sBattleActiveMons[D_841951BC][13] &= ~1;
    pokemon = sBattleActivePartyMons[D_841951BC];
    previous_status = pokemon[36];
    pokemon[36] = 0;
    BattleSnapshot_SetCurrentSideStatus(D_841951BC, -1, 0);
    func_84125734(D_841951BC);
    if (previous_status & 0x20) {
        BattleSnapshot_InitCurrentHeader(D_841951BC, 44);
    } else if (previous_status & 7) {
        BattleSnapshot_InitCurrentHeader(D_841951BC, 29);
        func_841566D0(D_841951BC, ((u8 *)sBattleTeams[D_841951BC])[10], 0x20);
    } else {
        BattleSnapshot_InitCurrentHeader(D_841951BC, 86);
    }
    BattleRecord_AdvanceWriteSlot();
    index = 0;
    sBattleActiveMons[D_841951BC][20] = 0;
    party = (u8 *)sBattleTeams[D_841951BC];
    while (index < party[8]) {
        party[index * 88 + 60] = 0;
        next_index = index + 1;
        index = next_index;
        party = (u8 *)sBattleTeams[D_841951BC];
    }
}

extern u8 Item_GetEffect(u8);
void BattleAnim_Table_84185F10_044(void) {
    u8 limit;
    if ((D_841951D2 == 0) &&
        (Item_GetEffect(D_841951C5) == 0x4B) &&
        !(((u8 *)sBattleActiveMons[D_841951BD])[0x10] & 0x10)) {
        limit = Item_GetEffectParam(D_841951C5);
        if (func_84125080() < limit) {
            ((u8 *)sBattleActiveMons[D_841951BD])[0x10] &= 0xFFDF;
            ((u8 *)sBattleActiveMons[D_841951BD])[0xF] |= 8;
        }
    }
}

void BattleAnim_Table_84185F10_045(void) {
    if (D_841951D7 != 0) {
        sBattleCurrentDamage *= D_841951D7 + 1;
        if (sBattleCurrentDamage >= 0x10000) sBattleCurrentDamage = 0xFFFF;
    }
}

void BattleAnim_Table_84185F10_046(void) {
    D_841951D7 += 1;
}

extern void BattleSnapshot_AppendPrevText(u16);
extern void BattleSnapshot_SetPrevTextMeta(u8, s16);
void func_8412DC20(void) {
    u8 value;

    if (sBattleActivePartyMons[D_841951BC][1] == 0) {
        value = sBattleActivePartyMons[D_841951BD][1];
        if ((value != 0) && (Item_IsMail(value) == 0) && (D_841951D3 == 0)) {
            sBattleActivePartyMons[D_841951BC][1] = sBattleActivePartyMons[D_841951BD][1];
            sBattleActivePartyMons[D_841951BD][1] = 0;
            BattleSnapshot_SetPrevTextMeta(D_841951BD, -1);
            BattleSnapshot_AppendPrevText(0x2D);
            BattleSnapshot_OrPrevAnimFlags(0x20);
        }
    }
}

extern void func_84124604(u8 arg0, u8 arg1);
extern void func_84126BA8(u8 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
void BattleAnim_Table_84185F10_048(void) {
    if ((sBattleActiveMons[D_841951BD][0xF] & 0x60) != 0 || (sBattleActiveMons[D_841951BC][0x11] & 0x80) != 0) {
        func_84126BA8(D_841951BC);
    } else {
        sBattleActiveMons[D_841951BC][0x11] |= 0x80;
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(0xAE);
        func_84124604(D_841951BD, D_841951BF);
        func_84136CA8();
    }
}

extern void func_84124604(u8 arg0, u8 arg1);
extern void func_84126BA8(u8 arg0);
extern void BattleSnapshot_SetCurrentHitTier(s32 arg0);
extern void BattleSnapshot_AppendCurrentText(u16 arg0);
extern void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
void BattleCommand_073(void) {
    u8 *ptr = sBattleActiveMons[D_841951BD];
    if ((ptr[15] & 0x60) || (ptr[16] & 0x10) || !(sBattleActivePartyMons[D_841951BD][36] & 7) || (ptr[13] & 1)) {
        func_84126BA8(D_841951BC);
    } else {
        ptr[13] |= 1;
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(30);
        BattleSnapshot_SetCurrentHitTier(5);
        func_84124604(D_841951BD, D_841951BF);
        BattleRecord_AdvanceWriteSlot();
    }
}
void BattleCommand_NoOp074(void) {
}

extern void func_84126FA0(u8);
extern void BattleAnim_Table_84186004_018(void);
extern void BattleAnim_Table_84186004_019(void);
extern void BattleSnapshot_SetPrevSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
void BattleCommand_075(void) {
    u16 amount;
    u32 damage;
    u8 changed;
    if (func_84126390(D_841951BC, 8) != 0) {
        if ((sBattleActiveMons[D_841951BD][15] & 0x60) != 0 ||
            (sBattleActiveMons[D_841951BD][16] & 0x10) != 0 ||
            (sBattleActiveMons[D_841951BD][13] & 0x2) != 0) {
            func_84126BA8(D_841951BC);
        } else {
            BattleAnim_Table_84186004_076();
            sBattleActiveMons[D_841951BD][13] |= 0x2;
            amount = func_8412676C(D_841951BC, 1);
            damage = func_84126804(D_841951BC, amount);
            BattleSnapshot_SetPrevSideChange(D_841951BC, -1, (s16)(-damage), 1);
            BattleDialogue_ArmEvent(D_841951BC, 6);
            BattleDialogue_ArmEvent(D_841951BD, 5);
            BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
            BattleSnapshot_AppendPrevText(103);
            if (BattleSnapshot_TryQueuePrevDialogue(D_841951BC, -2, 60, 6, 11) == 0) {
                BattleSnapshot_TryQueuePrevDialogue(D_841951BD, -2, 60, 5, 11);
            }
            BattleSnapshot_OrPrevAnimFlags(0x80);
            BattleSnapshot_SetCurrentHitTier(5);
            func_84124604(D_841951BD, D_841951BF);
            BattleRecord_AdvanceWriteSlot();
        }
    } else if (func_84125B88(D_841951BC, 0, 0) != 0 || func_84125B88(D_841951BC, 1, 0) != 0) {
        D_841951D2 = 0;
        changed = 0;
        func_84125EC0(D_841951BC, 2, 1, 1);
        if (D_841951D8 == 0) {
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            func_84126FA0((u8)(D_841951D9 & 0xF));
            func_8004C54C(28, (s32)(sBattleActivePartyMons[D_841951BC] + 52));
            BattleSnapshot_AppendCurrentText(141);
            func_8004C54C(28, (s32)(sBattleActivePartyMons[D_841951BD] + 52));
            changed = 1;
        }
        D_841951D2 = 0;
        BattleAnim_Table_84186004_018();
        if (D_841951D8 == 0) {
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            func_84126FA0((u8)(D_841951D9 & 0xF));
            BattleSnapshot_AppendCurrentText(143);
        }
        D_841951D2 = 0;
        BattleAnim_Table_84186004_019();
        if (D_841951D8 == 0) {
            BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
            func_84126FA0((u8)(D_841951D9 & 0xF));
            BattleSnapshot_AppendCurrentText(143);
        }
        BattleSnapshot_SetCurrentMoveId(D_841951BF);
        if (changed != 0) {
            BattleSnapshot_InitCurrentHeader(D_841951BC, 79);
        } else {
            BattleSnapshot_InitCurrentHeader(D_841951BC, 65);
        }
        BattleRecord_AdvanceWriteSlot();
    } else {
        BattleRecord_AdvanceWriteSlot();
        D_841951D8 = 2;
        D_841951D9 = 7;
        func_84124594(D_841951BC);
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        func_84126FA0((u8)(D_841951D9 & 0xF));
        BattleSnapshot_AppendCurrentText(99);
        BattleRecord_AdvanceWriteSlot();
    }
}

s32 func_8412E220(void) {
    u8 pad[8];
    s32 count;
    u8 value;
    if (func_84126374() != 0) {
        if (!(sBattleActiveMons[D_841951BC][0x10] & 0x10)) {
            count = (0xFF >> sBattleActiveMons[D_841951BC][0x19]) & 0xFF;
            if (count > 0) {
                do {
                    value = func_84125080();
                } while (value == 0);
                value = (value - 1) & 0xFF;
                if (value < count) {
                    sBattleActiveMons[D_841951BC][0x19]++;
                    return 1;
                }
            }
        }
    }
    sBattleActiveMons[D_841951BC][0x19] = 0;
    func_84126BFC(D_841951BC);
    return 0;
}

void BattleAnim_Table_84185FDC_001(void) {
    u8 *temp_v0;

    if (func_8412E220() != 0) {
        temp_v0 = sBattleActiveMons[D_841951BC];
        (*(u8 *)((u8 *)(temp_v0) + (0xD))) = (u8) ((*(u8 *)((u8 *)(temp_v0) + (0xD))) | 4);
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x74U);
        BattleSnapshot_InitCurrentHeader(D_841951BC, 0U);
        BattleSnapshot_SetCurrentMoveId(D_841951BF);
        func_84136CA8();
    }
}

extern void func_84124604(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentHitTier(s32 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
extern void * sBattleTeams[];
void BattleAnim_Table_84185FDC_002(void) {
    u8 *ptr = (u8 *)sBattleTeams[D_841951BD];
    if (ptr[0xB] & 1) {
        func_84126C3C(D_841951BC);
        return;
    }
    ptr[0xB] |= 1;
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(0x70);
    BattleSnapshot_SetCurrentHitTier(5);
    func_84124604(D_841951BD, D_841951BF);
    func_84136CA8();
}

extern void func_84124604(u8 arg0, u8 arg1);
extern void func_84126C3C(u8);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void BattleSnapshot_SetCurrentHitTier(s32 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
void func_8412E420(void) {
    u8 *ptr;

    ptr = sBattleActiveMons[D_841951BD];
    if ((ptr[0xF] & 0x60) || (ptr[0xD] & 8)) {
        func_84126C3C(D_841951BC);
    } else if (D_841951D2 != 0) {
        func_84126B1C(D_841951BC, D_841951BD, 1);
    } else {
        ptr[0xD] |= 8;
        BattleSnapshot_InitCurrentHeader(D_841951BC, 0);
        BattleSnapshot_SetCurrentMoveId(D_841951BF);
        func_84136CA8();
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x84);
        BattleSnapshot_SetCurrentHitTier(5);
        func_84124604(D_841951BD, D_841951BF);
        func_84136CA8();
    }
}

void BattleCommand_079(void) {
    if (((sBattleActiveMons[D_841951BC][13] & 0x10) && (sBattleActiveMons[D_841951BD][13] & 0x10)) || func_84126320(D_841951BC) < 2) {
        func_84126BFC(D_841951BC);
        return;
    }
    if ((sBattleActiveMons[D_841951BC][13] & 0x10) == 0) {
        sBattleActiveMons[D_841951BC][13] |= 0x10;
        sBattleActiveMons[D_841951BC][23] = 4;
    }
    if ((sBattleActiveMons[D_841951BD][13] & 0x10) == 0) {
        sBattleActiveMons[D_841951BD][13] |= 0x10;
        sBattleActiveMons[D_841951BD][23] = 4;
    }
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(63);
    BattleSnapshot_SetCurrentHitTier(5);
    func_84124604(D_841951BD, D_841951BF);
    BattleRecord_AdvanceWriteSlot();
    BattleSnapshot_InitCurrentHeader(D_841951BC, 89);
    BattleRecord_AdvanceWriteSlot();
}

void BattleCommand_080(void) {
    if (sBattleContext->weather == 3) {
        func_84126BFC(D_841951BC);
    } else {
        sBattleContext->weather = 3;
        sBattleContext->weatherTurns = 5;
        BattleDialogue_ArmEvent(D_841951BC, 6);
        BattleDialogue_ArmEvent(D_841951BD, 5);
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendPrevText(178);
        if (BattleSnapshot_TryQueuePrevDialogue(D_841951BC, -1, 60, 6, 16) == 0) {
            BattleSnapshot_TryQueuePrevDialogue(D_841951BD, -1, 60, 5, 16);
        }
    }
}

void BattleAnim_Table_84185FDC_006(void) {
    u8 *temp_v0;

    if (func_8412E220() != 0) {
        temp_v0 = sBattleActiveMons[D_841951BC];
        (*(u8 *)((u8 *)(temp_v0) + (0xD))) = (u8) ((*(u8 *)((u8 *)(temp_v0) + (0xD))) | 0x20);
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x61U);
        BattleSnapshot_SetCurrentMoveId(D_841951BF);
        BattleSnapshot_InitCurrentHeader(D_841951BC, 0U);
        func_84136CA8();
    }
}

extern void func_84125424(u8);
void BattleAnim_Table_84185FDC_007(void) {
    u8 *temp_v0;

    temp_v0 = sBattleActiveMons[D_841951BC];
    if ((*(u8 *)((u8 *)(temp_v0) + (0xD))) & 0x40) {
        func_84125424(2);
        return;
    }
    (*(s8 *)((u8 *)(temp_v0) + (0x12))) = 0;
}

void BattleCommand_083(void) {
    u8 *ptr;
    s32 bit;
    if (!(sBattleActivePartyMons[D_841951BC][36] & 7)) {
        if (D_841951D2) {
            ptr = sBattleActiveMons[D_841951BC];
            ptr[13] &= 0xFFBF;
            return;
        }
        ptr = sBattleActiveMons[D_841951BC];
        ptr[18]++;
        ptr = sBattleActiveMons[D_841951BC];
        if (ptr[18] >= 5) {
            ptr[13] &= 0xFFBF;
        } else {
            ptr[13] |= 0x40;
        }
        ptr = sBattleActiveMons[D_841951BC];
        if (ptr[14] & 1) {
            bit = 1;
        } else {
            bit = 0;
        }
        sBattleCurrentDamage <<= ptr[18] + bit + 31;
        if (sBattleCurrentDamage >= 0x10000) {
            sBattleCurrentDamage = 0xFFFF;
        }
    }
}
void BattleCommand_NoOp084(void) {
}

void BattleAnim_Table_84186004_000(void) {
    if (D_841951D2 != 0) {
        sBattleActiveMons[D_841951BC][0x18] = 0;
        return;
    }
    sBattleActiveMons[D_841951BC][0x18]++;
    if (sBattleActiveMons[D_841951BC][0x18] >= 6) {
        sBattleActiveMons[D_841951BC][0x18] = 5;
    }
    sBattleCurrentDamage <<= sBattleActiveMons[D_841951BC][0x18] + 0x1F;
    if (sBattleCurrentDamage >= 0x10000) sBattleCurrentDamage = 0xFFFF;
}

s32 func_8412EA28(void) {
    u8 first_value;
    u8 second_value;

    if (D_841951D2 != 0) {
        return 0;
    }
    if ((sBattleActiveMons[D_841951BD][0xF] & 0x60) != 0) {
        return 0;
    }
    if (sBattleActiveMons[D_841951BD][0xD] & 0x80) {
        return 0;
    }
    first_value = func_80064474(sBattleActivePartyMons[D_841951BC][0], ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BC])->unk_16);
    second_value = func_80064474(sBattleActivePartyMons[D_841951BD][0], ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_16);
    if (first_value == 0 || second_value == 0 || first_value == second_value) {
        return 0;
    }
    return 1;
}

extern void BattleSnapshot_SetCurrentMoveId(u8);
extern void BattleSnapshot_InitCurrentHeader(u8, u8);
extern void BattleDialogue_ArmEvent(u8, u8);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_AppendCurrentText(u16);
extern s32 BattleSnapshot_TryQueueCurrentDialogue(u8, s16, u16, u8, u8);
extern void BattleSnapshot_SetCurrentHitTier(s32);
extern void func_84124604(u8, u8);
extern void func_84126C3C(u8);

void func_8412EB10(void) {
    if (func_8412EA28() != 0) {
        sBattleActiveMons[D_841951BD][0xD] |= 0x80;
        BattleSnapshot_SetCurrentMoveId(D_841951BF);
        BattleSnapshot_InitCurrentHeader(D_841951BC, 0);
        BattleRecord_AdvanceWriteSlot();
        BattleDialogue_ArmEvent(D_841951BC, 6);
        BattleDialogue_ArmEvent(D_841951BD, 5);
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(122);
        if (BattleSnapshot_TryQueueCurrentDialogue(D_841951BC, -2, 60, 6, 10) == 0) {
            BattleSnapshot_TryQueueCurrentDialogue(D_841951BD, -2, 60, 5, 10);
        }
        BattleSnapshot_SetCurrentHitTier(5);
        func_84124604(D_841951BD, D_841951BF);
        BattleRecord_AdvanceWriteSlot();
        return;
    }
    func_84126C3C(D_841951BC);
}


void BattleAnim_Table_84186004_002(void) {
    D_841951C2 = (s8) ((s32) ((*(u8 *)((u8 *)(sBattleActivePartyMons[D_841951BC]) + (0x1C))) * 0xA) / 25);
}

extern s32 func_8004C54C(s32, s32);
extern void func_84124604(u8 arg0, u8 arg1);
extern s32 func_841267B4(u8 arg0, u8 arg1);
extern u16 func_84126850(u8 arg0, u16 arg1);
extern void BattleSnapshot_InitCurrentHeader(u8, u8);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void BattleSnapshot_OrCurrentAnimFlags(u8);
extern void BattleSnapshot_SetCurrentHitTier(s32 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
void BattleEffect_ApplyPresent(void) {
    u8 random;
    u8 (*table)[2];
    u8 bucket;
    int effectiveness;
    table = (u8 (*)[2])D_84185454;
    if (D_841951D2 != 0) return;
    effectiveness = Type_GetEffectiveness((u8)D_841951C1, sBattleActiveMons[D_841951BD][1], sBattleActiveMons[D_841951BD][2], (sBattleActiveMons[D_841951BD][13] & 8) != 0);
    if (effectiveness != 0) {
        random = func_84125080();
        bucket = 0;
        do {
            if ((*table)[0] >= random) {
                D_841951D7 = bucket;
                D_841951C2 = (*table)[1];
                return;
            }
            bucket++;
            table++;
        } while ((*table)[0] != 255);
        BattleSnapshot_SetCurrentMoveId(D_841951BF);
        BattleSnapshot_InitCurrentHeader(D_841951BC, 0);
        BattleRecord_AdvanceWriteSlot();
        if (((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_26 == ((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_28) {
            BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
            BattleSnapshot_AppendCurrentText(154);
        } else {
            BattleSnapshot_SetCurrentSideChange(D_841951BD, -1, (s16)func_84126850(D_841951BD, (u16)func_841267B4(D_841951BD, 2)), 1);
            func_8004C54C(26, (s32)(sBattleActivePartyMons[D_841951BD] + 52));
            BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
            BattleSnapshot_AppendCurrentText(80);
            func_8004C54C(26, (s32)(sBattleActivePartyMons[D_841951BC] + 52));
        }
        BattleSnapshot_SetCurrentHitTier(5);
        func_84124604(D_841951BD, D_841951BF);
        BattleSnapshot_OrCurrentAnimFlags(64);
        BattleRecord_AdvanceWriteSlot();
        func_841254E0();
    }
}

void BattleDamage_AccumulateBaseDamage(void) {
    u32 damage;
    if (D_841951C3 == 7) D_841951CE >>= 1;
    if (D_841951CE == 0) D_841951CE++;
    if (((u8)D_841951C2) != 0) {
        damage = ((D_841951D0 * 2 / 5 + 2) * ((u8)D_841951C2) * D_841951CC / D_841951CE) / 50;
        if (Item_BoostsType(D_841951C5, ((u8)D_841951C1)) != 0) {
            damage *= Item_GetEffectParam(D_841951C5) + 100;
            damage /= 100;
        }
        if (D_841951D1 == 1) {
            damage <<= 1;
            if (damage >= 65536) damage = 65535;
        }
        sBattleCurrentDamage += damage;
        if (sBattleCurrentDamage >= 999) sBattleCurrentDamage = 996;
        sBattleCurrentDamage += 2;
    }
}

void BattleAnim_Table_84186004_005(void) {
    D_841951C2 = ((-(s32)sBattleActivePartyMons[D_841951BC][0x1C] * 10) + 0x9F6) / 25;
}

extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
extern void * sBattleTeams[];
void BattleAnim_Table_84186004_006(void) {
    if ((((u8 *)sBattleTeams[D_841951BC])[0xB] & 4) != 0) {
        func_84126BFC(D_841951BC);
        return;
    }
    ((u8 *)sBattleTeams[D_841951BC])[0xB] = ((u8 *)sBattleTeams[D_841951BC])[0xB] | 4;
    ((u8 *)sBattleTeams[D_841951BC])[0xC] = 5;
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(0xA3);
    BattleSnapshot_SetCurrentMoveId(D_841951BF);
    BattleSnapshot_InitCurrentHeader(D_841951BC, 0);
    func_84136CA8();
}

extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
void BattleAnim_Table_84186004_007(void) {
    if (((u8 *)sBattleTeams[D_841951BD])[0xB] & 4) {
        D_841951D2 = 1;
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        BattleSnapshot_AppendCurrentText(0x73);
        func_841246AC(D_841951BD, D_841951BF);
        func_84136CA8();
        func_841254E0();
    }
}

void BattleSnapshot_SetCurrentAnimParams(u8, u8);
extern void func_8004C594(s32, s32);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
void func_8412F170(void) {
    u8 value;
    u8 count;
    u8 (*p)[2];
    u32 raw;

    raw = func_84125080();
    value = raw;
    p = (u8 (*)[2])D_8418546C;
    count = 4;
    if ((*p)[0] < (s32)raw) {
        do {
            count++;
            p++;
        } while ((*p)[0] < value);
    }
    D_841951C2 = (*p)[1];
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    func_8004C594(1, count);
    BattleSnapshot_AppendCurrentText(0x6B);
    BattleSnapshot_SetCurrentAnimParams(count, count);
}

extern void Battle_ApplySwitchInState(u8);
extern s32 func_841262C4(u8 arg0);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_SetCurrentMoveId(u8 arg0);
extern void func_84136CA8(void);
void BattleAnim_Table_84186004_009(void) {
    u8 *record;
    if (func_841262C4(D_841951BC) != 0) {
        BattleSnapshot_SetCurrentMoveId(D_841951BF);
        BattleSnapshot_InitCurrentHeader(D_841951BC, 0);
        func_84136CA8();
        Battle_ApplySwitchInState(D_841951BC);
        if ((sBattleActivePartyMons[D_841951BC][0x24] & 7) == 0) {
            record = sBattleActiveMons[D_841951BC];
            record[0xD] &= 0xFFFE;
        }
        sBattleActiveMons[D_841951BC][0x15] = 0;
        sBattleActiveMons[D_841951BC][0x25] = 0;
        func_84126A64();
        record = sBattleActiveMons[D_841951BC];
        record[0x11] &= 0xFFE7;
        sBattleActiveMons[D_841951BC][0x27] = 0;
        sBattleActiveMons[D_841951BC][0x1B] = 0;
        sBattleActiveMons[D_841951BD][0x1B] = 0;
    } else {
        func_84126BFC(D_841951BC);
    }
}

extern void *sBattleTeams[];
void BattleAnim_Table_84186004_010(void) {
    void *rec = sBattleTeams[D_841951BD];
    u8 *flag = (u8 *) rec + 0x10;
    if (*flag != 0) {
        sBattleCurrentDamage = sBattleCurrentDamage << 1;
        if (sBattleCurrentDamage >= 0x10000) {
            sBattleCurrentDamage = 0xFFFF;
        }
    }
    *flag = 0;
}

extern void * sBattleTeams[];
void func_8412F39C(void) {
    if (sBattleActiveMons[D_841951BC][0x10] & 0x80) {
        sBattleActiveMons[D_841951BC][0x10] &= 0xFF7F;
        BattleSnapshot_SetBookmarkedTextMeta(0, D_841951BC, -1);
        BattleSnapshot_AppendBookmarkedText(0, 0xAC);
    }
    if (((u8 *)sBattleTeams[D_841951BC])[0xB] & 1) {
        ((u8 *)sBattleTeams[D_841951BC])[0xB] &= 0xFFFE;
        BattleSnapshot_SetBookmarkedTextMeta(0, D_841951BC, -1);
        BattleSnapshot_AppendBookmarkedText(0, 0xAD);
    }
    if (sBattleActiveMons[D_841951BC][0x1B] > 0) {
        sBattleActiveMons[D_841951BC][0x1B] = 0;
        BattleSnapshot_SetBookmarkedTextMeta(0, D_841951BC, -1);
        BattleSnapshot_AppendBookmarkedText(0, 0xAB);
    }
}

extern void BattleSnapshot_SetPrevTextMeta(u8, s16);
extern void BattleSnapshot_AppendPrevText(u16);
extern void BattleSnapshot_SetPrevSideChange(u8, s16, s16, u8);
void BattleEffect_HealByWeather(void) {
    u16 amount;
    u8 shift;
    s32 missing;
    s32 healing;
    u16 maximum_hp;
    u16 current_hp;
    u8 *pokemon;
    pokemon = sBattleActivePartyMons[D_841951BC];
    maximum_hp = *(u16 *)(pokemon + 40);
    current_hp = *(u16 *)(pokemon + 38);
    if (maximum_hp == current_hp) {
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendPrevText(118);
        return;
    }
    switch (sBattleContext->weather) {
    case 0:
        shift = 1;
        break;
    case 2:
        shift = 0;
        break;
    case 1:
    case 3:
        shift = 2;
        break;
    }
    missing = maximum_hp - current_hp;
    healing = maximum_hp >> shift;
    if (missing < healing) {
        amount = missing;
    } else {
        amount = healing;
    }
    *(u16 *)(pokemon + 38) = current_hp + amount;
    BattleSnapshot_SetPrevSideChange(D_841951BC, -1, amount, 1);
    BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendPrevText(80);
}

void BattleAnim_Table_84186004_012(void) {
    func_8412F49C();
}

void BattleAnim_Table_84186004_013(void) {
    func_8412F49C();
}

void BattleAnim_Table_84186004_014(void) {
    func_8412F49C();
}

extern u8 D_841951BC;  extern s8 D_841951C1; extern s8 D_841951C2; extern s32 func_84126EDC(u16); extern s32 func_84126E88(u16); extern void BattleDamage_PrepareAttackDefense(void);
void BattleAnim_Table_84186004_015(void) {
    u16 val = ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->dvs;
    D_841951C1 = func_84126EDC(val);
    D_841951C2 = func_84126E88(val);
    BattleDamage_PrepareAttackDefense();
}

extern void BattleDialogue_ArmEvent(u8, u8);
extern void BattleSnapshot_SetPrevTextMeta(u8, s16);
extern void BattleSnapshot_AppendPrevText(u16);
extern s32 BattleSnapshot_TryQueuePrevDialogue(u8, s16, u16, u8, u8);
void BattleAnim_Table_84186004_016(void) {
    (*(u8 *)((u8 *)sBattleContext + 0x9C4)) = 1;
    (*(u8 *)((u8 *)sBattleContext + 0x9C5)) = 5;
    BattleDialogue_ArmEvent(D_841951BC, 6);
    BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendPrevText(0x23);
    BattleSnapshot_TryQueuePrevDialogue(D_841951BC, -1, 0x3C, 6, 0xF);
}

void BattleAnim_Table_84186004_017(void) {
    (*(u8 *)((u8 *)sBattleContext + 0x9C4)) = 2;
    (*(u8 *)((u8 *)sBattleContext + 0x9C5)) = 5;
    BattleDialogue_ArmEvent(D_841951BC, 6);
    BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendPrevText(0x8A);
    BattleSnapshot_TryQueuePrevDialogue(D_841951BC, -1, 0x3C, 6, 0xE);
}

extern u8 D_841951BC; void BattleAnim_Table_84186004_018(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 0, 1, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_019(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 1, 1, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_020(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 2, 1, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_021(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 3, 1, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_022(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 4, 1, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_023(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 5, 1, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_024(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 6, 1, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_025(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 0, 2, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_026(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 1, 2, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_027(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 2, 2, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_028(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 3, 2, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_029(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 4, 2, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_030(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 5, 2, 0); }

extern u8 D_841951BC; void BattleAnim_Table_84186004_031(void) { BattleStats_ApplyGuardedStageChange(D_841951BC, 6, 2, 0); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_032(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 0, 1, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_033(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 1, 1, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_034(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 2, 1, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_035(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 3, 1, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_036(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 4, 1, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_037(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 5, 1, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_038(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 6, 1, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_039(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 0, 2, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_040(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 1, 2, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_041(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 2, 2, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_042(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 3, 2, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_043(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 4, 2, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_044(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 5, 2, 1); }

extern u8 D_841951BD; void BattleAnim_Table_84186004_045(void) { BattleStats_ApplyGuardedStageChange(D_841951BD, 6, 2, 1); }

extern void func_84124DEC(u8);
extern void func_84126FA0(u8);
void BattleAnim_Table_84186004_046(void) {
    if (D_841951D8 == 0) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        func_84126FA0(D_841951D9 & 0xF & 0xFF);
        if (D_841951D9 & 0xF0) {
            BattleSnapshot_AppendCurrentText(0x90U);
        } else {
            BattleSnapshot_AppendCurrentText(0x8FU);
        }
        func_84124DEC(D_841951BC);
        func_84136CA8();
    }
}

extern void func_84124604(u8 arg0, u8 arg1);
extern void func_84126FA0(u8);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_OrCurrentAnimFlags(u8 arg0);
extern void BattleSnapshot_SetCurrentHitTier(s32 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
extern void func_84136CA8(void);
void func_8412FD24(void) {
    if (D_841951D8 == 0) {
        func_84126FA0((u8)(D_841951D9 & 0xF));
        func_84124604(D_841951BD, D_841951BF);
        switch (D_841951BF) {
            case 0x2D:
            case 0x51:
            case 0x67:
            case 0x6C:
            case 0xB2:
            case 0xCC:
            case 0xE6:
                BattleSnapshot_SetCurrentHitTier(5);
            case 0x1C:
            case 0x94:
                func_84136CA8();
                BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
                if (D_841951D9 & 0xF0) {
                    BattleSnapshot_AppendCurrentText(0x8E);
                } else {
                    BattleSnapshot_AppendCurrentText(0x8D);
                }
                BattleSnapshot_InitCurrentHeader(D_841951BD, 0x42);
                break;
            case 0x27:
            case 0x2B:
            case 0x86:
            case 0xB8:
                BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
                if (D_841951D9 & 0xF0) {
                    BattleSnapshot_AppendCurrentText(0x8E);
                } else {
                    BattleSnapshot_AppendCurrentText(0x8D);
                }
                BattleSnapshot_SetCurrentHitTier(6);
                BattleSnapshot_OrCurrentAnimFlags(0x10);
                break;
            default:
                BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
                if (D_841951D9 & 0xF0) {
                    BattleSnapshot_AppendCurrentText(0x8E);
                } else {
                    BattleSnapshot_AppendCurrentText(0x8D);
                }
                BattleSnapshot_OrCurrentAnimFlags(0x10);
                BattleSnapshot_SetCurrentHitTier(5);
                break;
        }
        func_84136CA8();
    }
}

void BattleAnim_Table_84186004_048(void) {
    switch (D_841951D8) {                           /* irregular */
    case 1:
        func_84126BA8(D_841951BC);
        return;
    case 2:
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        func_84126FA0(D_841951D9 & 0xF & 0xFF);
        BattleSnapshot_AppendPrevText(0x63);
        /* fallthrough */
    case 0:
        return;
    }
}

extern void func_84126BA8(u8 arg0);
extern void func_84126FA0(u8);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
void func_8412FF80(void) {
    switch (D_841951D8) {
    case 1:
        func_84126BA8(D_841951BC);
        return;
    case 2:
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        func_84126FA0(D_841951D9 & 0xF & 0xFF);
        BattleSnapshot_AppendCurrentText(0x64);
        func_841246AC(D_841951BD, D_841951BF);
        func_84136CA8();
        return;
    case 3:
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x30);
        func_841246AC(D_841951BD, D_841951BF);
        func_84136CA8();
        return;
    case 0:
    default:
        return;
    }
}

void BattleAnim_Table_84186004_050(void) {
    u8 value;

    D_841951D3 = 0;
    if ((sBattleActiveMons[D_841951BD][0x10] & 0x10) ||
        (value = Move_GetEffectChance(D_841951BF), func_84125080() >= value)) {
        D_841951D3 = 1;
    }
}

extern s32 Species_GetName(s32);
extern s32 func_8004C54C(s32, s32);
void func_841300D0(void) {
    D_841951BC = 1 - D_841951BC;
    D_841951BD = 1 - D_841951BD;
    func_8004C54C(0x19, Species_GetName(sBattleActiveMons[D_841951BC][0]));
    func_8004C54C(0x1A, (s32)(sBattleActivePartyMons[D_841951BC] + 0x34));
    func_8004C54C(0x1B, Species_GetName(sBattleActiveMons[D_841951BD][0]));
    func_8004C54C(0x1C, (s32)(sBattleActivePartyMons[D_841951BD] + 0x34));
}

void BattleAnim_Table_84186004_052(void) {
    if (D_841951D2 == 0) {
        if ((((u8 *)sBattleActiveMons[D_841951BD])[0x10] & 0x10) ||
            (((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_24 & 0x27) ||
            (func_84126374() == 0)) {
            D_841951D2 = 1;
            return;
        }
        ((u8 *)sBattleActiveMons[D_841951BD])[0xF] |= 8;
        ((u8 *)sBattleActiveMons[D_841951BD])[0x10] &= 0xFFDF;
    }
}

extern s32 func_84125B88(u8, u8, u8);
extern s32 func_8412676C(u8 arg0, u8 arg1);
extern u16 func_84126804(u8, u16);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void func_84136CA8(void);
void BattleAnim_Table_84186004_053(void) {
    if (func_84125B88(D_841951BC, 0, 0) == 0 || (((u16 *)sBattleActivePartyMons[D_841951BC])[0x14] >> 1) >= ((u16 *)sBattleActivePartyMons[D_841951BC])[0x13]) {
        func_84126BFC(D_841951BC);
        return;
    }
    {
        s32 value = func_84126804(D_841951BC, (u16)func_8412676C(D_841951BC, 1));
        BattleSnapshot_SetCurrentSideChange(D_841951BC, -1, (s16)-value, 1);
        sBattleActiveMons[D_841951BC][0x1E] = 0xD;
        func_841256E0(D_841951BC, 0);
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x39);
        BattleSnapshot_InitCurrentHeader(D_841951BC, 0x41);
        func_84136CA8();
    }
}

/* mkdraft:func_84130380 begin */
extern void func_84125734(u8);
extern void BattleSnapshot_SetPrevTextMeta(u8, s16);
extern void BattleSnapshot_AppendPrevText(u16);
extern void func_84126BFC(u8);

void func_84130380(void) {
    s32 var_a1;
    s32 var_v0;
    s32 var_v0_2;

    var_a1 = 0;
    for (var_v0 = 0; var_v0 < 7; var_v0 = (var_v0 + 1) & 0xFF) {
        if (sBattleActiveMons[D_841951BD][var_v0 + 0x1E] != 7) {
            var_a1 = 1;
            break;
        }
    }
    if (var_a1 != 0) {
        for (var_v0_2 = 0; var_v0_2 < 7; var_v0_2 = (var_v0_2 + 1) & 0xFF) {
            sBattleActiveMons[D_841951BC][var_v0_2 + 0x1E] = sBattleActiveMons[D_841951BD][var_v0_2 + 0x1E];
        }
        func_84125734(D_841951BC);
        BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendPrevText(0x49);
        return;
    }
    func_84126BFC(D_841951BC);
}
/* mkdraft:func_84130380 end */

extern u8 D_841951BC;  void BattleAnim_Table_84186004_055(void) { sBattleActiveMons[D_841951BC][0x10] |= 0x40; }

void BattleAnim_Table_84186004_056(void) {
    if (sBattleActiveMons[D_841951BD][0xF] & 0x40) {
        sBattleCurrentDamage = sBattleCurrentDamage << 1;
        if (sBattleCurrentDamage >= 0x10000) {
            sBattleCurrentDamage = 0xFFFF;
        }
    }
}

void BattleAnim_Table_84186004_057(void) {
    if (sBattleActiveMons[D_841951BD][0xF] & 0x20) {
        sBattleCurrentDamage = sBattleCurrentDamage << 1;
        if (sBattleCurrentDamage >= 0x10000) {
            sBattleCurrentDamage = 0xFFFF;
        }
    }
}

extern s32 func_841251CC(u8);
void BattleAnim_Table_84186004_058(void) {
    u8 field;
    u8 *rec;

    rec = sBattleActiveMons[D_841951BD];
    field = rec[0x26];
    D_841951D2 = 1;
    if (field == 0 || field == 0xF3) {
        return;
    }
    if (Type_GetEffectiveness(0x18, rec[1], rec[2], (rec[0xD] & 8) != 0) == 0) {
        D_841951D5 = 0;
        D_841951E5 = 0;
        return;
    }
    if (func_84126374() != 0) {
        return;
    }
    if (Move_GetPower(field) == 0) {
        return;
    }
    if (func_841251CC(field) != 0) {
        if (sBattleCurrentDamage != 0) {
            sBattleCurrentDamage = sBattleCurrentDamage << 1;
            if (sBattleCurrentDamage >= 0x10000) {
                sBattleCurrentDamage = 0xFFFF;
            }
            D_841951D2 = 0;
        }
    }
}

void BattleAnim_Table_84186004_059(void) {
    u8 *temp_v0;

    temp_v0 = sBattleActiveMons[D_841951BC];
    if (*(u8 *)((u8 *)temp_v0 + 0x1A) == 1) {
        *(u8 *)((u8 *)temp_v0 + 0x1A) = 0;
        sBattleCurrentDamage = ((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->unk_30;
        func_84125424(0x91);
    }
}

extern void func_84126BA8(u8 arg0);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
void func_841306AC(void) {
    if (sBattleActiveMons[D_841951BC][0x29] == 0) {
        sBattleActiveMons[D_841951BC][0x26] = D_841951BF;
        sBattleActiveMons[D_841951BC][0x27] = D_841951BF;
    }
    if (sBattleActiveMons[D_841951BC][0x1A] != 0) {
        sBattleCurrentDamage = 0;
        func_84126BA8(D_841951BC);
    } else {
        sBattleActiveMons[D_841951BC][0x1A] = 4;
        *(s16 *)(sBattleActiveMons[D_841951BC] + 0x30) = sBattleCurrentDamage;
        sBattleCurrentDamage = 0;
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x80);
        BattleAnim_Table_84186004_076();
    }
    func_841254E0();
}

void BattleAnim_Table_84186004_061(void) {
    if (sBattleActiveMons[D_841951BD][0x2A] != 0) {
        sBattleCurrentDamage = sBattleCurrentDamage << 1;
        if (sBattleCurrentDamage >= 0x10000) {
            sBattleCurrentDamage = 0xFFFF;
        }
    }
}


void BattleAnim_Table_84186004_062(void) {
    if ((sBattleContext->weather) == 2) {
        func_84125424(0x31);
    }
}

void BattleAnim_Table_84186004_063(void) {
    u8 value = *(u8 *)((u8 *)sBattleContext + 0x9C4);
    if (value != 1) {
        if (value == 2) {
            D_841951C4 = 0x80;
        }
    } else {
        D_841951C4 = 0xFF;
    }
}

void BattleAnim_Table_84186004_064(void) {
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    BattleSnapshot_AppendCurrentText(0xB5U);
    func_84124594(D_841951BC);
    func_84136CA8();
}

extern void BattleSnapshot_SetCurrentPartyMember(u8, u8);
void BattleCommand_150(void) {
    u8 slot;
    sBattleCurrentDamage = 0;
    if ((sBattleActiveMons[D_841951BC][15] & 0x4) == 0) {
        sBattleActiveMons[D_841951BC][18] = 0;
        D_841951E0 = 0;
    }
    slot = sBattleActiveMons[D_841951BC][18];
    if (*(u16 *)(((u8 *)sBattleTeams[D_841951BC] + (u32)slot * 88) + 62) == 0 || ((u8 *)sBattleTeams[D_841951BC] + (u32)slot * 88)[60] != 0) {
        func_84125424(13);
        return;
    }
    D_841951E0 = 1;
    D_841951CC = *(u16 *)(((u8 *)sBattleTeams[D_841951BC] + (u32)slot * 88) + 66);
    D_841951CE = ((BattleMonRuntime *)sBattleActiveMons[D_841951BD])->unmodifiedDefense;
    D_841951D0 = ((u8 *)sBattleTeams[D_841951BC] + (u32)slot * 88)[53];
    BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
    func_8004C54C(26, (s32)((u8 *)sBattleTeams[D_841951BC] + (u32)slot * 88 + 76));
    BattleSnapshot_AppendCurrentText(52);
    BattleSnapshot_InitCurrentHeader(D_841951BC, 0);
    if (sBattleActiveMons[D_841951BC][15] & 0x4) {
        BattleSnapshot_SetCurrentAnimParams((u8)(((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->effectCounter - slot), (u8)(((BattleMonRuntime *)sBattleActiveMons[D_841951BC])->effectCounter - 1));
    } else {
        BattleSnapshot_SetCurrentAnimParams(0, 1);
    }
    BattleSnapshot_SetCurrentMoveId(D_841951BF);
    BattleSnapshot_SetCurrentPartyMember(D_841951BC, slot);
    BattleRecord_AdvanceWriteSlot();
}

void func_84130A74(void) {
    sBattleCurrentDamage *= sBattleActiveMons[D_841951BC][0x1D] + 1;
    if (sBattleCurrentDamage >= 0x10000) {
        sBattleCurrentDamage = 0xFFFF;
    }
}

void BattleAnim_Table_84186004_067(void) {
    u8 *temp_v0;

    temp_v0 = sBattleActiveMons[D_841951BD];
    if (Type_GetEffectiveness(D_841951C1,
                      *(u8 *)((u8 *)temp_v0 + 1),
                      *(u8 *)((u8 *)temp_v0 + 2),
                      ((*(u8 *)((u8 *)temp_v0 + 0xD) & 8) != 0)) == 0) {
        sBattleCurrentDamage = 0;
        D_841951D5 = 0;
        D_841951E5 = 0;
        D_841951D2 = 1;
    }
}

extern void func_84126FA0(u8);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
void BattleAnim_Table_84186004_068(void) {
    s32 done = 0;
    s32 i;
    for (i = 0; i < 5; i = (i + 1) & 0xFF) {
        D_841951D2 = 0;
        BattleStats_ApplyGuardedStageChange(D_841951BC, (u8)i, 1, 0);
        if (D_841951D8 == 0) done = 1;
    }
    if (done != 0) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        func_84126FA0(7);
        BattleSnapshot_AppendCurrentText(0x8F);
        BattleSnapshot_InitCurrentHeader(D_841951BC, 0x4E);
        func_84136CA8();
    }
}

extern void func_84130EA8();
extern void func_84126BA8(u8);
void BattleAnim_Table_84186004_069(void) {
    if (D_841951D2 != 0) {
        if (D_841951D5 & 0x7F) {
            func_84126BA8(D_841951BC);
            return;
        }
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x66U);
        func_841246AC((s32) D_841951BD, D_841951BF);
        func_84136CA8();
        return;
    }
    func_84130EA8();
}


void BattleAnim_Table_84186004_070(void) {
    if (D_841951E0 == 0) {
        func_84126BA8(D_841951BC);
    }
}

void BattleAnim_Table_84186004_071(void) {
    if (D_841951D2 != 0) sBattleCurrentDamage = 0;
}

void BattleAnim_Table_84186004_072(void) {
    u8 val;

    func_8413005C();
    do {
        val = func_841251B0(func_84125080()) & 3;
    } while (val == 0);
    switch (val) {
    case 1:
        BattleCommand_020();
        break;
    case 2:
        BattleCommand_019();
        break;
    case 3:
        BattleCommand_018();
        break;
    }
}

extern void func_84128B30();
void BattleAnim_Table_84186004_073(void) {
    if (!((*(u8 *)((u8 *)(sBattleActiveMons[D_841951BC]) + (0xF))) & 4)) {
        func_84128B30();
    }
}

extern u8 D_841951BC;  void BattleAnim_Table_84186004_074(void) { sBattleActiveMons[D_841951BC][0x12] = 0; }

void BattleAnim_Table_84186004_075(void) { sBattleActiveMons[D_841951BC][0xE] |= 1; }

extern void BattleSnapshot_SetCurrentHitTier(s32);
void BattleSnapshot_SetCurrentMoveId(u8 arg0);
void BattleSnapshot_BookmarkWriteSlot(u8 arg0);
void BattleAnim_Table_84186004_076(void) {
    if (D_841951D2 != 0) {
        BattleSnapshot_SetCurrentHitTier(1);
    }
    if ((D_841951BF == 0xAD) && !((*(u8 *)((u8 *)(sBattleActivePartyMons[D_841951BC]) + (0x24))) & 7)) {
        func_84124594(D_841951BC);
    } else {
        BattleSnapshot_InitCurrentHeader(D_841951BC, 0U);
    }
    BattleSnapshot_SetCurrentMoveId(D_841951BF);
    BattleSnapshot_BookmarkWriteSlot(0U);
    func_84136CA8();
}

void func_84124798(u8);
#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

s32 func_800630C0(u8);                              /* extern */
M2C_UNK func_841562BC(u8, u8, M2C_UNK);             /* extern */

void func_84130EA8(void) {
    func_84124798(D_841951BD);
    func_841248DC(D_841951BD);
    func_84124954(D_841951BD);
    func_841249D8(D_841951BD);
    if (D_841951BF == 6) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BC, -1);
        BattleSnapshot_AppendCurrentText(0x88U);
    }
    func_84124A7C();
    BattleSnapshot_SetCurrentSideChange(D_841951BD, -1, (s16) ((s16) D_841951E8 * -1), 2U);
    if ((s16) D_841951E8 == M2C_FIELD(sBattleActivePartyMons[D_841951BD], u16 *, 0x28)) {
        if (func_84127140(D_841951BD) != 0) {
            BattleDialogue_ArmEvent(D_841951BD, 1U);
        } else if (func_84127140(D_841951BC) != 0) {
            BattleDialogue_ArmEvent(D_841951BC, 2U);
        }
    }
    if ((s16) D_841951E8 > 0) {
        if (M2C_FIELD(sBattleTeams[D_841951BC], u8 *, 0x49A) != 0) {
            if (func_800630C0(D_841951BF) != 0) {
                func_841562BC(D_841951BD, M2C_FIELD(sBattleTeams[D_841951BD], u8 *, 0xA), 1);
            } else {
                func_841562BC(D_841951BD, M2C_FIELD(sBattleTeams[D_841951BD], u8 *, 0xA), 4);
            }
        }
        if (M2C_FIELD(sBattleTeams[D_841951BD], u8 *, 0x49A) != 0) {
            if (func_800630C0(D_841951BF) != 0) {
                func_841562BC(D_841951BC, M2C_FIELD(sBattleTeams[D_841951BC], u8 *, 0xA), 0);
            } else {
                func_841562BC(D_841951BC, M2C_FIELD(sBattleTeams[D_841951BC], u8 *, 0xA), 3);
            }
        }
    }
    func_84124604(D_841951BD, D_841951BF);
    BattleSnapshot_BookmarkWriteSlot(2U);
    func_84136CA8();
    func_84124A14(D_841951BD);
}

void BattleSnapshot_SetCurrentMoveId(u8 arg0);
void BattleSnapshot_SetCurrentAnimParams(u8 arg0, u8 arg1);
void BattleAnim_Table_84186004_078(void) {
    s32 temp_v1;
    u8 *temp_v0;

    if ((*(u8 *)((u8 *)(sBattleActiveMons[D_841951BC]) + (0xF))) & 4) {
        BattleSnapshot_InitCurrentHeader(D_841951BC, 0U);
        BattleSnapshot_SetCurrentMoveId(D_841951BF);
        temp_v0 = sBattleActiveMons[D_841951BC];
        temp_v1 = (*(s32 *)((u8 *)(temp_v0) + (0x4C)));
        BattleSnapshot_SetCurrentAnimParams((temp_v1 - (*(u8 *)((u8 *)(temp_v0) + (0x12)))) & 0xFF, (temp_v1 - 1) & 0xFF);
        func_84136CA8();
    }
}

void func_84124798(u8);
#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

void func_84131174(void) {
    s32 temp_v1;
    u8 *var_v0;
    u8 var_a2;

    BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
    func_84124798(D_841951BD);
    var_v0 = sBattleActiveMons[D_841951BC];
    if (!(M2C_FIELD(var_v0, u8 *, 0xF) & 4)) {
        func_841248DC(D_841951BD);
        BattleSnapshot_SetCurrentAnimParams(0U, 1U);
        BattleSnapshot_BookmarkWriteSlot(1U);
    } else {
        var_a2 = M2C_FIELD(var_v0, u8 *, 0x12);
        if (var_a2 == 1) {
            BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
            if (D_841951BF != 0xFB) {
                func_8004C594(1, M2C_FIELD(sBattleActiveMons[D_841951BC], s32 *, 0x4C));
                BattleSnapshot_AppendCurrentText(0x9CU);
            }
            func_84124954(D_841951BD);
            var_v0 = sBattleActiveMons[D_841951BC];
            var_a2 = M2C_FIELD(var_v0, u8 *, 0x12);
        }
        temp_v1 = M2C_FIELD(var_v0, s32 *, 0x4C);
        BattleSnapshot_SetCurrentAnimParams((temp_v1 - var_a2) & 0xFF, (temp_v1 - 1) & 0xFF);
    }
    func_841249D8(D_841951BD);
    func_84124A7C();
    BattleSnapshot_SetCurrentSideChange(D_841951BD, -1, (s16) ((s16) D_841951E8 * -1), 2U);
    func_84124604(D_841951BD, D_841951BF);
    func_84136CA8();
    func_84124A14(D_841951BD);
}

extern void func_84124798(u8);
extern void func_84124604(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void func_84136CA8(void);
void BattleAnim_Table_84186004_080(void) {
    func_84124798(D_841951BD);
    func_841248DC(D_841951BD);
    func_84124954(D_841951BD);
    func_841249D8(D_841951BD);
    if (sBattleActiveMons[D_841951BD][0x1B] == 0 || !(sBattleActiveMons[D_841951BD][0x10] & 0x10) ||
        *(s16 *)&D_841951E8 < ((u16 *)sBattleActivePartyMons[D_841951BD])[0x13]) {
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        switch (D_841951BF) {
            case 0x14:
                BattleSnapshot_AppendCurrentText(0xA0);
                break;
            case 0x23:
                BattleSnapshot_AppendCurrentText(0x72);
                break;
            case 0x53:
                BattleSnapshot_AppendCurrentText(0xB7);
                break;
            case 0x80:
                BattleSnapshot_AppendCurrentText(0x53);
                break;
            case 0xFA:
                BattleSnapshot_AppendCurrentText(0xB7);
                break;
        }
    }
    func_84124A7C();
    BattleSnapshot_SetCurrentSideChange(D_841951BD, -1, (s16)(-*(s16 *)&D_841951E8), 2);
    func_84124604(D_841951BD, D_841951BF);
    func_84136CA8();
    func_84124A14(D_841951BD);
}

void BattleAnim_Table_84186004_081(void) {
    u32 value;

    if (D_841951D8 == 0) {
        switch (D_841951BF) {
        case 14:
        case 96:
        case 97:
        case 104:
        case 106:
        case 107:
        case 110:
        case 111:
        case 112:
        case 133:
        case 151:
        case 159:
            BattleAnim_Table_84186004_046();
            break;
        default:
            BattleSnapshot_SetPrevTextMeta(D_841951BC, -1);
            BattleSnapshot_OrPrevAnimFlags(8);
            value = D_841951D9;
            if (value & 0xF0) {
                func_84126FA0(value & 0xF);
                BattleSnapshot_AppendPrevText(144);
            } else {
                func_84126FA0(value & 0xF);
                BattleSnapshot_AppendPrevText(143);
            }
            break;
        }
    }
}

extern void func_84126FA0(u8);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void func_84136CA8(void);
void BattleAnim_Table_84186004_082(void) {
    if (D_841951D8 == 0) {
        BattleSnapshot_InitCurrentHeader(D_841951BD, 0x42);
        BattleSnapshot_SetCurrentTextMeta(D_841951BD, -1);
        {
            int status = D_841951D9;
            u8 low = status & 0xF;
            if (status & 0xF0) {
                func_84126FA0(low);
                BattleSnapshot_AppendCurrentText(0x8E);
            } else {
                func_84126FA0(low);
                BattleSnapshot_AppendCurrentText(0x8D);
            }
        }
        func_84136CA8();
    }
}

extern void (*D_84185EB0[])(void);
void BattleCommand_RunSequence(void) {
    s32 command = D_84195198[0];
    D_841951B8 = 0;
    while (command < 254 && D_841951B8 < 27) {
        D_84185EB0[command]();
        D_841951B8++;
        command = D_84195198[D_841951B8];
    }
}

void Battle_RunSideCommandSequence(u8 arg0) {
    if (((u8 *)sBattleTeams[arg0])[16] == 0) {
        D_841951BC = arg0;
        D_841951BD = 1 - arg0;
        D_841951C5 = sBattleActivePartyMons[D_841951BC][1];
        D_841951C6 = sBattleActivePartyMons[D_841951BD][1];
        func_84124E44(D_841951BC);
        func_8004C54C(42, Item_GetName(sBattleActivePartyMons[D_841951BD][1]));
        D_841951D6 = 0;
        BattleSnapshot_ClearBookmarks();
        BattleTurn_CheckMoveStatus();
        if (D_841951D6 == 0) {
            func_841266C4();
            BattleCommand_RunSequence();
        }
    }
}

extern s32 func_8004C54C(s32, s32);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
extern void func_84136CA8(void);

void func_84131760(void) {
    s32 i;
    s32 ret;
    u8 t;

    for (i = 0; i != 2; i++) {
        if (sBattleActivePartyMons[i][1] == 152) {
            sBattleActivePartyMons[i][1] = 0;
            sBattleActiveMons[i][0xF] |= 0x80;
            ret = func_84125080();
            t = i;
            sBattleActiveMons[i][0x13] = (ret & 3) + 2;
            D_841951D2 = 0;
            D_841951D3 = 0;
            BattleStats_ApplyGuardedStageChange(t, 0, 2, 0);
            BattleSnapshot_SetCurrentTextMeta(t, -1);
            func_8004C54C(26, sBattleActivePartyMons[i] + 0x34);
            func_8004C54C(42, Text_GetString(8, 151));
            BattleSnapshot_AppendCurrentText(151);
            func_8004C54C(28, sBattleActivePartyMons[i] + 0x34);
            BattleSnapshot_AppendCurrentText(94);
            BattleSnapshot_InitCurrentHeader(t, 65);
            func_84136CA8();
        }
    }
}

#include "color_adjustment.h"
extern ColorAdjustment Model_ComputeNicknameColorVariant(u8 *);
extern void func_841567B8(u8, u8);
extern void BattleMoveState_CopySelectedMoves(u8);
extern void _bcopy(void *, void *, s32);
extern s32 Species_GetName(s32);
extern s32 func_8004C54C(s32, s32);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void * sBattleTeams[];
void Battle_InitializeActivePokemon(u8 arg0, u8 arg1) {
    u8 *base = (u8 *)sBattleTeams[arg0];
    u8 *rec = (u8 *)sBattleTeams[arg0];
    u8 *out = sBattleActiveMons[arg0];
    rec += (u32)arg1 * 0x58;
    rec += 0x18;
    base[0xA] = arg1;
    sBattleActivePartyMons[arg0] = rec;
    out[0] = rec[0];
    ((unk_D_84195200 *)out)->unk_2C = Pokemon_GetDisplaySpecies(rec);
    out[1] = Pokemon_GetType1(rec[0]);
    out[2] = Pokemon_GetType2(rec[0]);
    _bcopy(rec + 2, out + 5, 4);
    _bcopy(rec + 0x18, out + 9, 4);
    ((unk_D_84195200 *)out)->unk_2E = *(u16 *)(rec + 0x16);
    ((unk_D_84195200 *)out)->unk_32 = *(u16 *)(rec + 0x2A);
    ((unk_D_84195200 *)out)->unk_34 = *(u16 *)(rec + 0x2C);
    ((unk_D_84195200 *)out)->unk_36 = *(u16 *)(rec + 0x2E);
    ((unk_D_84195200 *)out)->unk_38 = *(u16 *)(rec + 0x30);
    ((unk_D_84195200 *)out)->unk_3A = *(u16 *)(rec + 0x32);
    ((unk_D_84195200 *)out)->unk_3C = *(u16 *)(rec + 0x2A);
    ((unk_D_84195200 *)out)->unk_3E = *(u16 *)(rec + 0x2C);
    ((unk_D_84195200 *)out)->unk_40 = *(u16 *)(rec + 0x2E);
    ((unk_D_84195200 *)out)->unk_42 = *(u16 *)(rec + 0x30);
    ((unk_D_84195200 *)out)->unk_44 = *(u16 *)(rec + 0x32);
    ((unk_D_84195200 *)out)->unk_48 = *(u16 *)(rec + 0x26);
    ((unk_D_84195200 *)out)->unk_50 = Model_ComputeNicknameColorVariant(rec);
    if (rec[0x24] & 0x40) ((unk_D_84195200 *)out)->unk_40 >>= 2;
    if (rec[0x24] & 0x10) ((unk_D_84195200 *)out)->unk_3C >>= 1;
    func_841567B8(arg0, 1);
    BattleMoveState_CopySelectedMoves(arg0);
    func_8004C54C(0x19, Species_GetName(rec[0]));
    func_8004C54C(0x1A, (s32)(rec + 0x34));
    { u8 **opponent = (u8 **)((u8 *)&sBattleActivePartyMon1 + -(arg0 * 4));
      func_8004C54C(0x1B, Species_GetName((*opponent)[0]));
      func_8004C54C(0x1C, (s32)(*opponent + 0x34)); }
    BattleSnapshot_SetCurrentSideChange(arg0, -1, (s32)arg1, 4);
}

extern void Battle_InitializeActivePokemon(u8, u8);
extern void * sBattleTeams[];
void func_84131AB8(u8 arg0) {
    Battle_InitializeActivePokemon(arg0, ((u8 *) sBattleTeams[arg0])[0] - 4);
}

extern u16 func_84126804(u8 arg0, u16 arg1);
extern void func_84124E44(u8 arg0);
extern s32 func_8412676C(u8 arg0, u8 arg1);
extern u16 func_84126850(u8 arg0, u16 arg1);
extern void BattleSnapshot_InitCurrentHeader(u8, u8);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
s32 Battle_ApplyResidualStatusDamage(u8 side) {
    u16 amount;
    if (((unk_D_84195200 *)sBattleActivePartyMons[side])->unk_26 == 0) return 0;
    func_84124E44(side);
    if (sBattleActivePartyMons[side][36] & 8) {
        BattleSnapshot_SetCurrentTextMeta(side, -1);
        BattleSnapshot_AppendCurrentText(44);
        if (sBattleActiveMons[side][17] & 1) {
            sBattleActiveMons[side][20]++;
            amount = (((unk_D_84195200 *)sBattleActivePartyMons[side])->unk_28 >> 4) * sBattleActiveMons[side][20];
            BattleSnapshot_InitCurrentHeader(side, 61);
        } else {
            amount = func_8412676C(side, 3);
            BattleSnapshot_InitCurrentHeader(side, 60);
        }
        amount = func_84126804(side, amount);
        BattleSnapshot_SetCurrentSideChange(side, -1, (s16)-amount, 1);
        BattleRecord_AdvanceWriteSlot();
    } else if (sBattleActivePartyMons[side][36] & 16) {
        BattleSnapshot_SetCurrentTextMeta(side, -1);
        BattleSnapshot_AppendCurrentText(189);
        amount = func_8412676C(side, 3);
        amount = func_84126804(side, amount);
        BattleSnapshot_SetCurrentSideChange(side, -1, (s16)-amount, 1);
        BattleSnapshot_InitCurrentHeader(side, 62);
        BattleRecord_AdvanceWriteSlot();
    }
    if (((unk_D_84195200 *)sBattleActivePartyMons[side])->unk_26 == 0) return 0;
    if (sBattleActiveMons[side][16] & 128) {
        amount = func_8412676C(side, 3);
        amount = func_84126804(side, amount);
        BattleSnapshot_SetCurrentSideChange(side, -1, (s16)-amount, 1);
        amount = func_84126850(1 - side, amount);
        BattleSnapshot_SetCurrentSideChange(1 - side, -1, (s16)amount, 1);
        BattleSnapshot_SetCurrentTextMeta(side, -1);
        BattleSnapshot_AppendCurrentText(187);
        BattleSnapshot_InitCurrentHeader(side, 63);
        BattleRecord_AdvanceWriteSlot();
    }
    if (((unk_D_84195200 *)sBattleActivePartyMons[side])->unk_26 == 0) return 0;
    if (sBattleActiveMons[side][13] & 1) {
        amount = func_8412676C(side, 2);
        amount = func_84126804(side, amount);
        BattleSnapshot_SetCurrentSideChange(side, -1, (s16)-amount, 1);
        BattleSnapshot_SetCurrentTextMeta(side, -1);
        BattleSnapshot_AppendCurrentText(31);
        BattleSnapshot_InitCurrentHeader(side, 64);
        BattleRecord_AdvanceWriteSlot();
    }
    if (((unk_D_84195200 *)sBattleActivePartyMons[side])->unk_26 == 0) return 0;
    if (sBattleActiveMons[side][13] & 2) {
        amount = func_8412676C(side, 2);
        amount = func_84126804(side, amount);
        BattleSnapshot_SetCurrentSideChange(side, -1, (s16)-amount, 1);
        BattleSnapshot_SetCurrentTextMeta(side, -1);
        BattleSnapshot_AppendCurrentText(139);
        BattleSnapshot_InitCurrentHeader(side, 67);
        BattleRecord_AdvanceWriteSlot();
    }
    if (((unk_D_84195200 *)sBattleActivePartyMons[side])->unk_26 == 0) return 0;
    return 1;
}

extern s32 func_8412676C(u8, u8);
extern u16 func_84126804(u8, u16);
extern s32 func_8004C54C(s32, s32);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void func_84136CA8(void);
extern void * sBattleTeams[];
void func_84131EAC(u8 arg0) {
    u16 v0;
    s16 result;

    if (((u8 *) sBattleTeams[arg0])[0xB] & 1) {
        if (func_84126390(arg0, 2) == 0) {
            func_8004C54C(0x1A, sBattleActivePartyMons[arg0] + 0x34);
            BattleSnapshot_SetCurrentTextMeta(arg0, -1);
            BattleSnapshot_AppendCurrentText(0x71);
            BattleSnapshot_InitCurrentHeader(arg0, 0x46);
            v0 = func_8412676C(arg0, 3);
            result = -func_84126804(arg0, v0);
            BattleSnapshot_SetCurrentSideChange(arg0, -1, result, 1);
            func_84136CA8();
        }
    }
}

u8 BattleMove_GetCurrentPriority(u8 side) {
    u8 *table = D_8418545C;
    s32 effect = Move_GetEffect(((u8 *)sBattleTeams[side])[1]);
    if (((u8 *)sBattleTeams[side])[1] == 233) return 0;
    while (table[0] != 255) {
        if (effect == table[0]) return table[1];
        table += 2;
    }
    return 1;
}

extern u8 BattleMove_GetCurrentPriority(u8);
s32 func_8413202C(void) {
    u8 first;
    s32 second;

    first = BattleMove_GetCurrentPriority(0);
    second = BattleMove_GetCurrentPriority(1);
    if (second == first) {
        return 0;
    }
    if (second < (s32)first) {
        return 1;
    }
    return 2;
}

s32 func_8413207C(void) {
    u16 y = ((BattleMonRuntime *)sBattleActiveMons[0])->modifiedSpeed;
    u16 x = ((BattleMonRuntime *)sBattleActiveMons[1])->modifiedSpeed;
    if (y == x) {
        if (func_84125080() < 0x80) {
            return 1;
        }
        return 2;
    }
    if (x < y) {
        return 1;
    }
    return 2;
}

extern u8 Item_GetEffect(u8);
extern void * sBattleTeams[];
s32 Battle_SelectTurnOrder(void) {
    s32 quick[2];
    s32 action;
    u8 chance;
    const s32 invalidAction = 255;
    action = ((u8 *)sBattleTeams[0])[0];
    if (!(action < 4 || invalidAction == action)) {
        action = ((u8 *)sBattleTeams[1])[0];
        if (!(action < 4 || invalidAction == action)) return 5;
        return 3;
    }
    action = ((u8 *)sBattleTeams[1])[0];
    if (!(action < 4 || invalidAction == action)) return 4;
    switch (func_8413202C()) {
    case 0:
        quick[0] = Item_GetEffect(sBattleActivePartyMons[0][1]) == 74;
        quick[1] = Item_GetEffect(((u8 *)sBattleActivePartyMon1)[1]) == 74;
        if (func_84125080() & 1) {
            if (quick[0]) {
                chance = Item_GetEffectParam(sBattleActivePartyMons[0][1]);
                if (func_84125080() < chance) return 1;
            }
            if (quick[1]) {
                chance = Item_GetEffectParam(((u8 *)sBattleActivePartyMon1)[1]);
                if (func_84125080() < chance) return 2;
            }
            return func_8413207C();
        } else {
            if (quick[1]) {
                chance = Item_GetEffectParam(((u8 *)sBattleActivePartyMon1)[1]);
                if (func_84125080() < chance) return 2;
            }
            if (quick[0]) {
                chance = Item_GetEffectParam(sBattleActivePartyMons[0][1]);
                if (func_84125080() < chance) return 1;
            }
            return func_8413207C();
        }
    case 1: return 1;
    case 2: return 2;
    }
}

extern void Battle_ResolveOpponentFaint(u8);
void func_84132300(void) {
    if ((*(u16 *)((u8 *)(*sBattleActivePartyMons) + (0x26))) == 0) {
        Battle_ResolveOpponentFaint(1);
    }
    if ((*(u16 *)((u8 *)(sBattleActivePartyMon1) + (0x26))) == 0) {
        Battle_ResolveOpponentFaint(0);
    }
}

extern s32 func_8004C54C(s32, s32);
extern void * sBattleTeams[];
void Battle_ResolveFutureSight(void) {
    s32 side;
    s32 other;
    u8 saved;
    for (side = 0; side < 2; side++) {
        if (sBattleActiveMons[side][26] != 0) {
            sBattleActiveMons[side][26]--;
            if (sBattleActiveMons[side][26] == 1) {
                D_841951BC = side;
                other = 1 - side;
                D_841951BD = other;
                if (((unk_D_84195200 *)sBattleActivePartyMons[D_841951BD])->unk_26 > 0) {
                    saved = ((u8 *)sBattleTeams[side])[1];
                    ((u8 *)sBattleTeams[side])[1] = 248;
                    func_8004C54C(28, (s32)(sBattleActivePartyMons[D_841951BD] + 52));
                    func_841266C4();
                    D_841951D2 = 0;
                    D_841951D5 = 10;
                    D_841951E5 = 10;
                    D_841951E4 = 0;
                    D_841951E6 = 0;
                    D_841951E7 = 0;
                    D_841951E8 = 0;
                    D_841951EA = 0;
                    BattleSnapshot_ClearBookmarks();
                    BattleCommand_RunSequence();
                    BattleSnapshot_SetBookmarkedTextMeta(2, other, -1);
                    BattleSnapshot_AppendBookmarkedText(2, 129);
                    sBattleCurrentDamage = 0;
                    ((u8 *)sBattleTeams[side])[1] = saved;
                }
            }
        }
    }
}

extern s32 func_8412676C(u8, u8);
extern u16 func_84126804(u8, u16);
extern s32 func_8004C54C(s32, s32);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void func_84136CA8(void);
void func_841324EC(void) {
    s32 i;
    if (sBattleContext->weather) {
        sBattleContext->weatherTurns = (u8)(sBattleContext->weatherTurns - 1);
        if (sBattleContext->weatherTurns > 0) {
            BattleSnapshot_SetCurrentTextMeta(0, -1);
            switch (sBattleContext->weather) {
                case 1:
                    BattleSnapshot_AppendCurrentText(0x22);
                    BattleSnapshot_InitCurrentHeader(0, 0x32);
                    break;
                case 2:
                    BattleSnapshot_AppendCurrentText(0x3B);
                    BattleSnapshot_InitCurrentHeader(0, 0x31);
                    break;
                case 3:
                    BattleSnapshot_AppendCurrentText(0xB1);
                    BattleSnapshot_InitCurrentHeader(0, 0x30);
                    break;
            }
            func_84136CA8();
            if (sBattleContext->weather == 3) {
                for (i = 0; i < 2; ++i) {
                    if (!(sBattleActiveMons[i][0xF] & 0x20) && func_84126390((u8)i, 5) == 0 && func_84126390((u8)i, 4) == 0 &&
                        func_84126390((u8)i, 9) == 0) {
                        BattleSnapshot_SetCurrentSideChange((u8)i, -1, (s16)(-func_84126804((u8)i, func_8412676C((u8)i, 3))), 1);
                        BattleSnapshot_SetCurrentTextMeta((u8)i, -1);
                        func_8004C54C(0x1A, sBattleActivePartyMons[i] + 0x34);
                        BattleSnapshot_AppendCurrentText(0xB3);
                        BattleSnapshot_InitCurrentHeader((u8)i, 0x48);
                        func_84136CA8();
                    }
                }
            }
        } else {
            BattleSnapshot_SetCurrentTextMeta(0, -1);
            switch (sBattleContext->weather) {
                case 1:
                    BattleSnapshot_AppendCurrentText(0x21);
                    BattleSnapshot_InitCurrentHeader(0, 0x35);
                    break;
                case 2:
                    BattleSnapshot_AppendCurrentText(0x3A);
                    BattleSnapshot_InitCurrentHeader(0, 0x34);
                    break;
                case 3:
                    BattleSnapshot_AppendCurrentText(0xB0);
                    BattleSnapshot_InitCurrentHeader(0, 0x33);
                    break;
            }
            func_84136CA8();
            sBattleContext->weather = 0;
        }
    }
}

extern s32 func_8004C54C(s32, s32);
extern void func_84124E44(u8 arg0);
extern s32 func_8412676C(u8 arg0, u8 arg1);
extern u16 func_84126804(u8 arg0, u16 arg1);
extern void BattleSnapshot_InitCurrentHeader(u8, u8);
extern void BattleSnapshot_AppendCurrentText(u16);
extern s32 BattleSnapshot_TryQueueCurrentDialogue(u8, s16, u16, u8, u8);
extern void BattleDialogue_ArmEvent(u8, u8);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
void Battle_ApplyTrappingDamage(void) {
    s32 i;
    u8 side;
    for (i = 0; i < 2; i++) {
        if (sBattleActiveMons[i][27] > 0 && !(sBattleActiveMons[i][16] & 16)) {
            side = i;
            func_84124E44(side);
            BattleSnapshot_SetCurrentTextMeta(side, -1);
            func_8004C54C(30, (s32)Move_GetName(sBattleActiveMons[i][28]));
            sBattleActiveMons[i][27]--;
            if (sBattleActiveMons[i][27] > 0) {
            BattleSnapshot_SetCurrentSideChange(side, -1, (s16)-func_84126804(side, func_8412676C(side, 4)), 1);
                BattleDialogue_ArmEvent(side, 7);
                BattleSnapshot_TryQueueCurrentDialogue(side, -1, 60, 7, 0);
                BattleSnapshot_AppendCurrentText(161);
                switch (sBattleActiveMons[i][28]) {
            case 250: BattleSnapshot_InitCurrentHeader(side, 80); break;
            case 83: BattleSnapshot_InitCurrentHeader(side, 76); break;
            case 128: BattleSnapshot_InitCurrentHeader(side, 88); break;
                default: BattleSnapshot_InitCurrentHeader(side, 69); break;
                }
            } else {
                BattleSnapshot_AppendCurrentText(162);
                func_84124594(side);
            }
            BattleRecord_AdvanceWriteSlot();
        }
    }
}

extern void func_8004C594(s32, s32);
extern s32 func_8004C54C(s32, s32);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
extern void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
extern void func_84136CA8(void);
void func_8413293C(void) {
    s32 i;
    u8 id;

    for (i = 0; i != 2; i++) {
        id = i;
        if (sBattleActiveMons[i][0xD] & 0x10) {
            BattleSnapshot_SetCurrentTextMeta(id, -1);
            func_8004C54C(0x1A, (s32)(sBattleActivePartyMons[i] + 0x34));
            sBattleActiveMons[i][0x17]--;
            if (sBattleActiveMons[i][0x17] == 0) {
                sBattleActiveMons[i][0xD] &= ~0x10;
                func_8004C594(1, sBattleActiveMons[i][0x17]);
                BattleSnapshot_AppendCurrentText(0x28);
                BattleSnapshot_SetCurrentSideChange(id, -1, -((unk_D_84195200 *)sBattleActivePartyMons[i])->unk_26, 1);
                ((unk_D_84195200 *)sBattleActivePartyMons[i])->unk_26 = 0;
                BattleSnapshot_InitCurrentHeader(id, 0x57);
            } else {
                func_8004C594(1, sBattleActiveMons[i][0x17]);
                BattleSnapshot_AppendCurrentText(0x28);
                BattleSnapshot_InitCurrentHeader(id, 0x49);
            }
            func_84136CA8();
        }
    }
}

/* mkdraft:func_84132A94 begin */
extern u8 Item_GetEffect(u8);
extern s32 func_841267B4(u8, u8);
extern u16 func_84126850(u8, u16);
extern void BattleSnapshot_SetCurrentSideChange(u8, s16, s16, u8);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern s32 func_8004C54C(s32, s32);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_InitCurrentHeader(u8, u8);
extern void func_84136CA8(void);

void func_84132A94(void) {
    s32 i;
    u8 player;
    s32 kind;

    kind = 3;
    for (i = 0; i < 2; i++) {
        s32 result;

        result = Item_GetEffect(sBattleActivePartyMons[i][1]);
        if (kind != result) {
            continue;
        }
        player = i;
        if (((unk_D_84195200 *)sBattleActivePartyMons[i])->unk_26 == ((unk_D_84195200 *)sBattleActivePartyMons[i])->unk_28) {
            continue;
        }
        BattleSnapshot_SetCurrentSideChange(player, -1, (s16)func_84126850(player, (u16)func_841267B4(player, 4)), 1);
        BattleSnapshot_SetCurrentTextMeta(player, -1);
        func_8004C54C(0x1C, (s32)(sBattleActivePartyMons[i] + 0x34));
        func_8004C54C(0x2A, Item_GetName(sBattleActivePartyMons[i][1]));
        BattleSnapshot_AppendCurrentText(0x40);
        BattleSnapshot_InitCurrentHeader(player, 0x4A);
        func_84136CA8();
    }
}
/* mkdraft:func_84132A94 end */

extern s32 func_8004C54C(s32, s32);
extern u8 Item_GetEffect(u8);
extern void BattleSnapshot_InitCurrentHeader(u8, u8);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
void Battle_ProcessPpRestoringHeldItems(void) {
    s32 side;
    s32 slot;
    for (side = 0; side < 2; side++) {
        if (Item_GetEffect(sBattleActivePartyMons[side][1]) == 6) {
            for (slot = 0; slot < 4; slot = (u8)(slot + 1)) {
                if (sBattleActiveMons[side][slot + 5] == 0) break;
                if ((sBattleActiveMons[side][slot + 9] & 0x3F) == 0) {
                    if (sBattleActiveMons[side][slot + 5] == 166) sBattleActiveMons[side][slot + 9] += 1;
                    else sBattleActiveMons[side][slot + 9] += 5;
                    if (sBattleActivePartyMons[side][slot + 2] == sBattleActiveMons[side][slot + 5] && !(sBattleActiveMons[side][17] & 8)) {
                        if (sBattleActiveMons[side][slot + 5] == 166) sBattleActivePartyMons[side][slot + 24] += 1;
                        else sBattleActivePartyMons[side][slot + 24] += 5;
                    }
                    BattleSnapshot_SetCurrentTextMeta(side, -1);
                    func_8004C54C(26, (s32)(sBattleActivePartyMons[side] + 52));
                    func_8004C54C(42, (s32)Item_GetName(sBattleActivePartyMons[side][1]));
                    BattleSnapshot_AppendCurrentText(153);
                    BattleSnapshot_InitCurrentHeader(side, 77);
                    BattleRecord_AdvanceWriteSlot();
                    sBattleActivePartyMons[side][1] = 0;
                }
            }
        }
    }
}

extern s32 func_8004C54C(s32, s32);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleSnapshot_SetCurrentSideStatus(u8 arg0, s16 arg1, u16 arg2);
extern void func_84136CA8(void);
void func_84132D44(void) {
    s32 count;
    s32 offset = 0;
    for (count = 0; count != 2; count++) {
        if ((sBattleActivePartyMons[count][0x24] & 0x20) != 0) {
            if (sBattleActiveMons[count][0x28] == 0) {
                if (func_84125080() < 0x19) {
                    BattleSnapshot_SetCurrentTextMeta(count, -1);
                    func_8004C54C(0x1C, sBattleActivePartyMons[count] + 0x34);
                    BattleSnapshot_SetCurrentSideStatus(count, -1, 0);
                    BattleSnapshot_AppendCurrentText(0x77);
                    BattleSnapshot_InitCurrentHeader(count, 0x2C);
                    func_84136CA8();
                    sBattleActivePartyMons[count][0x24] = 0;
                }
            }
        }
        offset += 4;
    }
}

extern s32 func_8004C54C(s32, s32);
extern void BattleSnapshot_AppendCurrentText(u16);
extern void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
extern void func_84136CA8(void);
extern void * sBattleTeams[];
void func_84132E40(void) {
    s32 i;

    for (i = 0; i != 2; i++) {
        if (((u8 *)sBattleTeams[i])[0xB] & 4) {
            ((u8 *)sBattleTeams[i])[0xC]--;
            if (((u8 *)sBattleTeams[i])[0xC] == 0) {
                ((u8 *)sBattleTeams[i])[0xB] &= ~4;
                BattleSnapshot_SetCurrentTextMeta(i, -1);
                func_8004C54C(0x1A, (s32)(sBattleActivePartyMons[i] + 0x34));
                BattleSnapshot_AppendCurrentText(0x59);
                func_84124594(i);
                func_84136CA8();
            }
        }
    }
}

void func_84132F34(void) {
    s32 i;
    u8 **record;

    for (i = 0; i < 2; i++) {
        record = &sBattleTeams[i];
        if ((*record)[0xB] & 8) {
            (*record)[0xD]--;
            if ((*record)[0xD] == 0) {
                (*record)[0xB] &= ~8;
                BattleSnapshot_SetCurrentTextMeta(i, -1);
                func_8004C54C(26, sBattleActivePartyMons[i] + 0x34);
                BattleSnapshot_AppendCurrentText(74);
                func_84124594(i);
                BattleRecord_AdvanceWriteSlot();
            }
        }
        if ((*record)[0xB] & 0x10) {
            (*record)[0xE]--;
            if ((*record)[0xE] == 0) {
                (*record)[0xB] &= ~0x10;
                BattleSnapshot_SetCurrentTextMeta(i, -1);
                func_8004C54C(26, sBattleActivePartyMons[i] + 0x34);
                BattleSnapshot_AppendCurrentText(155);
                func_84124594(i);
                BattleRecord_AdvanceWriteSlot();
            }
        }
    }
}

void func_841330B4(void) {
}

extern s32 func_84125778(u8);
void Battle_ProcessLowHpHeldItems(void) {
    s32 i;
    u8 side;
    u8 **entry;
    entry = sBattleActivePartyMons;
    i = 0;
    do {
        func_8004C54C(28, (s32)((*entry) + 52));
        func_8004C54C(42, (s32)Item_GetName((*entry)[1]));
        if (Item_GetEffect((*entry)[1]) == 1) {
            if (*(u16 *)((*entry) + 38) < (*(u16 *)((*entry) + 40) >> 1)) {
                side = i;
                BattleSnapshot_SetCurrentSideChange(side, -1, (s16)func_84126850(side, (u16)Item_GetEffectParam((*entry)[1])), 1);
                BattleSnapshot_SetCurrentTextMeta(side, -1);
                BattleSnapshot_AppendCurrentText(72);
                BattleSnapshot_InitCurrentHeader(side, 74);
                BattleRecord_AdvanceWriteSlot();
                if (func_8412517C((*entry)[1])) {
                    (*entry)[1] = 0;
                }
            }
        }
        side = i;
        func_84125778(side);
        func_841259D4(side);
        i++;
        entry++;
    } while (i < 2);
}

// Same code as func_84132E40 on sBattleActiveMons's records, with flag 0x10 at 0x11 and its
// counter at 0x16; GS also ends the effect early when the low six bits of the byte at
// 9 + record[4] are clear, and passes 0x1C to func_8004C54C and 0x31 to BattleSnapshot_AppendCurrentText.
void func_841331F8(void) {
    s32 i;

    for (i = 0; i != 2; i++) {
        if (sBattleActiveMons[i][0x11] & 0x10) {
            sBattleActiveMons[i][0x16]--;
            if (sBattleActiveMons[i][0x16] == 0 ||
                !(((BattleMonRuntime *)sBattleActiveMons[i])->pp[((BattleMonRuntime *)sBattleActiveMons[i])->selectedMoveSlot] & 0x3F)) {
                sBattleActiveMons[i][0x11] &= ~0x10;
                BattleSnapshot_SetCurrentTextMeta(i, -1);
                func_8004C54C(0x1C, (s32)(sBattleActivePartyMons[i] + 0x34));
                BattleSnapshot_AppendCurrentText(0x31);
                func_84124594(i);
                func_84136CA8();
            }
        }
    }
}

extern void func_84124E44(u8);
extern void func_841270D8(u8, u8);
extern void Battle_RunSideCommandSequence(u8);
extern void BattleSnapshot_InitCurrentHeader(u8 arg0, u8 arg1);
extern void BattleSnapshot_AppendCurrentText(u16);
extern s32 BattleSnapshot_TryQueueCurrentDialogue(u8 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4);
extern void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
extern void func_84136CA8(void);
extern void * sBattleTeams[];
s32 func_84133304(u8 arg0) {
    u8 other = 1 - arg0;

    if (((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_26 == 0) {
        return 1;
    }
    if (Move_GetEffect(((u8 *)sBattleTeams[other])[1]) == 0x80) {
        Battle_RunSideCommandSequence(other);
        ((u8 *)sBattleTeams[other])[1] = 0;
        if (((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_26 == 0) {
            func_841270D8(arg0, ((u8 *)sBattleTeams[arg0])[0xA]);
            func_84124E44(other);
            BattleSnapshot_TryQueueCurrentDialogue(other, -1, 0x3C, 2, 0);
            func_84124E44(arg0);
            BattleSnapshot_SetCurrentTextMeta(arg0, -1);
            BattleSnapshot_AppendCurrentText(0x6F);
            BattleSnapshot_InitCurrentHeader(arg0, 0x1C);
            func_84136CA8();
            return 1;
        }
    }
    return 0;
}

void func_84133440(void) {
    func_84132300();
    Battle_ResolveFutureSight();
    func_84132300();
    func_841324EC();
    func_84132300();
    Battle_ApplyTrappingDamage();
    func_84132300();
    func_8413293C();
    func_84132300();
    func_84132A94();
    Battle_ProcessPpRestoringHeldItems();
    func_84132D44();
    func_84132E40();
    func_84132F34();
    Battle_ProcessLowHpHeldItems();
    func_841331F8();
}

// Selects a message and animation from opponent HP loss, with fainting overrides.
void Battle_QueueHpLossFeedback(u8 side) {
    s32 hp_loss_percent;
    u16 animation;
    u16 message;
    s32 opponent_side;

    BattleRecord_AdvanceWriteSlot();
    func_84133304(side);
    BattleSnapshot_SetCurrentTextMeta(side, -1);
    func_8004C54C(25, Species_GetName(sBattleActiveMons[(unsigned int)side][0]));
    func_8004C54C(26, (s32)(sBattleActivePartyMons[(unsigned int)side] + 52));
    opponent_side = 1 - side;
    hp_loss_percent =
        (((BattleMonRuntime *)sBattleActiveMons[opponent_side])->turnStartHp -
         ((unk_D_84195200 *)sBattleActivePartyMons[opponent_side])->unk_26) *
        100 / ((unk_D_84195200 *)sBattleActivePartyMons[opponent_side])->unk_28;
    if (hp_loss_percent <= 0) {
        animation = 8;
        message = 20;
    } else if (hp_loss_percent < 30) {
        animation = 9;
        message = 19;
    } else if (hp_loss_percent < 70) {
        animation = 10;
        message = 17;
    } else {
        animation = 11;
        message = 21;
    }
    if (func_84127140(side)) {
        if (((unk_D_84195200 *)sBattleActivePartyMons[(unsigned int)side])->unk_26 == 0) {
            animation = 20;
            message = 21;
        }
        if (BattleSnapshot_TryQueueCurrentDialogue(side, -1, 60, 1, 0) == 0) {
            BattleSnapshot_SetCurrentDialogue(side, -1, 60, animation);
        }
        goto finish;
    }
    if (!func_84127140(opponent_side)) {
        goto finish;
    }
    if (((unk_D_84195200 *)sBattleActivePartyMons[(unsigned int)side])->unk_26 != 0) {
        goto finish;
    }
    if (func_84126320(side) > 0) {
        goto finish;
    }
    func_84124E44(opponent_side);
    BattleSnapshot_SetCurrentDialogue(opponent_side, -1, 60, 19);
    func_84124E44(side);
finish:
    BattleSnapshot_AppendCurrentText(message);
    func_84124C10(side);
    BattleRecord_AdvanceWriteSlot();
}

void Battle_QueueSwitchInHpMessage(u8 arg0, s32 arg1, s32 arg2) {
    s32 ratio;
    u16 animation;
    u16 message;

    BattleSnapshot_SetCurrentTextMeta(arg0, -1);
    func_8004C54C(25, Species_GetName(sBattleActiveMons[arg0][0]));
    func_8004C54C(26, (s32)(sBattleActivePartyMons[arg0] + 52));
    if (sBattleContext->isIntroTurn) {
        animation = 3;
        message = 22;
        BattleSnapshot_InitCurrentHeader(arg0, 34);
    } else {
        ((BattleMonRuntime *)sBattleActiveMons[1 - arg0])->turnStartHp = ((unk_D_84195200 *)sBattleActivePartyMons[1 - arg0])->unk_26;
        if (((BattleMonRuntime *)sBattleActiveMons[arg0])->turnStartHp == 0) {
            ((BattleMonRuntime *)sBattleActiveMons[arg0])->turnStartHp = ((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_26;
        }
        ratio = (*(u16 *)((*(u8 **)((u8 *)&sBattleActivePartyMon1 + -(arg0 << 2))) + 38)) * 25 / (*(u16 *)((*(u8 **)((u8 *)&sBattleActivePartyMon1 + -(arg0 << 2))) + 40) >> 2);
        if (ratio >= 70 || (*(u16 *)((*(u8 **)((u8 *)&sBattleActivePartyMon1 + -(arg0 << 2))) + 38)) == 0) {
            animation = 4;
            message = 22;
        } else if (ratio >= 40) {
            animation = 5;
            message = 18;
        } else if (ratio >= 10) {
            animation = 6;
            message = 16;
        } else {
            animation = 7;
            message = 39;
        }
        func_84124CC4(arg0, arg1, arg2);
    }
    BattleSnapshot_AppendCurrentText(message);
    if (func_84127140(arg0)) {
        BattleSnapshot_SetCurrentDialogue(arg0, -1, 60, animation);
    }
    BattleRecord_AdvanceWriteSlot();
}

extern void * sBattleTeams[];
void func_84133924(u8 arg0) {
    s32 offset;
    offset = arg0 << 2;
    offset = -offset;
    sBattleActiveMons[arg0][0x26] = 0;
    (*(u8 **)((u8 *)sBattleActiveMon1 + offset))[0x26] = 0;
    (*(u8 **)((u8 *)sBattleActiveMon1 + offset))[0x27] = 0;
    sBattleActiveMons[arg0][0x1B] = 0;
    ((u8 *)sBattleTeams[arg0])[1] = 0;
}

extern void func_8412693C(u8);
extern void func_84126994(u8);
extern void Battle_InitializeActivePokemon(u8, u8);
extern void func_84133924(u8);
void func_84133984(u8 arg0, u8 arg1) {
    func_84133924(arg0);
    Battle_InitializeActivePokemon(arg0, arg1);
    func_84126994(arg0);
    func_8412693C(arg0);
    func_84126A64();
}

extern void Battle_QueueSwitchInHpMessage(u8, s32, s32);
extern void Battle_LoadMoveCommandStream(u8);
extern void func_8412693C(u8 side);
extern void func_84126994(u8 side);
extern void func_84131AB8(u8 side);
extern void func_84131EAC(u8 side);
extern void * sBattleTeams[];
void Battle_RefreshSideAfterSwitch(u8 side) {
    s32 fainted;
    sBattleActiveMons[side][16] &= ~0x40;
    fainted = 0;
    if (((unk_D_84195200 *)sBattleActivePartyMons[side])->unk_26 == 0) fainted = 1;
    func_84131AB8(side);
    func_8412693C(side);
    Battle_QueueSwitchInHpMessage(side, fainted, 0);
    func_84126994(side);
    func_84126A64();
    ((u8 *)sBattleTeams[side])[1] = 0;
    sBattleActiveMons[side][38] = 0;
    (*(u8 **)((u8 *)sBattleActiveMon1 + -(side << 2)))[38] = 0;
    sBattleActiveMons[side][39] = 0;
    D_841951D5 = 0;
    Battle_LoadMoveCommandStream(0);
    func_84131EAC(side);
}

void func_84133ACC(u8 arg0) {
    ((u8 *) sBattleTeams[arg0])[0x10] = 1;
    Battle_QueueHpLossFeedback(arg0);
    Battle_RefreshSideAfterSwitch(arg0);
}

extern void BattleThread_RequestTurnChoices(u8, u8, u8);
extern void func_84131AB8(u8);
extern void func_84125734(u8);
extern void Battle_QueueSwitchInHpMessage(u8, s32, s32);
extern void func_84131EAC(u8);
extern void *sBattleTeams[];
void Battle_ApplySwitchInState(u8 arg0) {
    s32 fainted;
    fainted = 0;
    BattleSnapshot_FlushAndWait();
    if (arg0) BattleThread_RequestTurnChoices(12, 5, 1);
    else BattleThread_RequestTurnChoices(5, 12, 1);
    if (((unk_D_84195200 *)sBattleActivePartyMons[arg0])->unk_26 == 0) fainted = 1;
    func_84131AB8(arg0);
    func_84125734(arg0);
    Battle_QueueSwitchInHpMessage(arg0, fainted, 1);
    ((u8 *)sBattleTeams[arg0])[1] = 0;
    sBattleActiveMons[arg0][38] = 0;
    (*(u8 **)((u8 *)sBattleActiveMon1 + -(arg0 << 2)))[38] = 0;
    sBattleActiveMons[arg0][39] = 0;
    D_841951D5 = 0;
    func_84131EAC(arg0);
}

extern void Battle_SignalBattleEnd(u8);
extern void Battle_RefreshSideAfterSwitch(u8 side);
extern void func_84124E44(u8 arg0);
extern s32 func_84126320(u8 arg0);
extern void func_84126994(u8 arg0);
extern void func_841270D8(u8 arg0, u8 arg1);
extern void Battle_QueueHpLossFeedback(u8);
extern void BattleSnapshot_InitCurrentHeader(u8, u8);
extern void BattleSnapshot_AppendCurrentText(u16);
extern s32 BattleSnapshot_TryQueueCurrentDialogue(u8, s16, u16, u8, u8);
extern void BattleSnapshot_SetCurrentTextMeta(u8, s16);
extern void BattleThread_RequestTurnChoices(u8, u8, u8);
extern void * sBattleTeams[];
void Battle_ResolveOpponentFaint(u8 side) {
    s32 remaining[2];
    u8 peer;
    peer = 1 - side;
    sBattleActiveMons[side][0xF] &= 0xFFFB;
    ((BattleMonRuntime *)sBattleActiveMons[peer])->effectCounter = 0;
    func_84126994(peer);
    func_841270D8(peer, ((u8 *)sBattleTeams[peer])[0xA]);
    func_84124E44(side);
    BattleSnapshot_TryQueueCurrentDialogue(side, -1, 60, 2, 0);
    func_84124E44(peer);
    BattleSnapshot_SetCurrentTextMeta(peer, -1);
    BattleSnapshot_AppendCurrentText(111);
    BattleSnapshot_InitCurrentHeader(peer, 28);
    BattleRecord_AdvanceWriteSlot();
    Battle_QueueHpLossFeedback(peer);
    remaining[peer] = func_84126320(peer) > 0;
    if (((unk_D_84195200 *)sBattleActivePartyMons[side])->unk_26 == 0) {
        sBattleActiveMons[peer][0xF] &= 0xFFFB;
        ((BattleMonRuntime *)sBattleActiveMons[side])->effectCounter = 0;
        func_84126994(side);
        func_84124E44(side);
        func_841270D8(side, ((u8 *)sBattleTeams[side])[0xA]);
        BattleSnapshot_TryQueueCurrentDialogue(peer, -1, 60, 2, 0);
        BattleSnapshot_SetCurrentTextMeta(side, -1);
        BattleSnapshot_AppendCurrentText(111);
        BattleSnapshot_InitCurrentHeader(side, 28);
        BattleRecord_AdvanceWriteSlot();
        Battle_QueueHpLossFeedback(side);
        BattleSnapshot_FlushAndWait();
        remaining[side] = func_84126320(side) > 0;
        if (remaining[0] == 0 && remaining[1] == 0) {
            if (D_841951C3 == 7) {
                if ((u32)side != 0) Battle_SignalBattleEnd(0);
                else Battle_SignalBattleEnd(1);
            } else Battle_SignalBattleEnd(2);
        } else if (remaining[0] == 0) {
            Battle_SignalBattleEnd(1);
        } else if (remaining[1] == 0) {
            Battle_SignalBattleEnd(0);
        }
        BattleThread_RequestTurnChoices(5, 5, 0);
        Battle_RefreshSideAfterSwitch(side);
    } else {
        BattleSnapshot_FlushAndWait();
        if (remaining[peer] == 0) Battle_SignalBattleEnd(side);
        if (sBattleActivePartyMons != &sBattleActivePartyMons[side]) BattleThread_RequestTurnChoices(5, 12, 0);
        else BattleThread_RequestTurnChoices(12, 5, 0);
    }
    Battle_RefreshSideAfterSwitch(peer);
    BattleSnapshot_FlushAndWait();
}

extern void Battle_ResolveOpponentFaint(u8 side);
extern void Battle_RunSideCommandSequence(u8 arg0);
s32 Battle_ResolveSideAfterCommands(u8 side) {
    u8 peer;
    sBattleActiveMons[side][0x11] &= 0xFFBF;
    Battle_RunSideCommandSequence(side);
    peer = 1 - side;
    sBattleActiveMons[peer][0xD] &= 0xFFDB;
    sBattleActiveMons[peer][0x11] &= 0xFFBF;
    if (((unk_D_84195200 *)sBattleActivePartyMons[peer])->unk_26 == 0) {
        Battle_ResolveOpponentFaint(side);
        return 1;
    }
    if (((unk_D_84195200 *)sBattleActivePartyMons[side])->unk_26 == 0) {
        Battle_ResolveOpponentFaint(peer);
        return 1;
    }
    if (Battle_ApplyResidualStatusDamage(side) == 0) {
        Battle_ResolveOpponentFaint(peer);
        return 1;
    }
    return 0;
}

s32 func_84134018(u8 arg0) {
    if (sBattleActiveMons[arg0][0x10] & 0x20) return 0;
    sBattleActiveMons[arg0][0xF] &= 0xFFF7;
    if (sBattleActiveMons[arg0][0xF] & 0x12) return 0;
    if (sBattleActiveMons[arg0][0xD] & 0x40) return 0;
    return 1;
}

extern void * sBattleTeams[];
// The engine asks for a side's action; for side 0 the turn's presentation is over and the command menu comes up.
u8 func_84134098(u8 arg0) {
    u8 result;
    u16 index;
    result = 1;
    index = arg0 * 4;
    ((u8 *)sBattleTeams[arg0])[0] = 0xFF;
    if (func_84134018(arg0)) {
        if (sBattleActiveMons[arg0][0xF] & 1) {
            sBattleActiveMons[arg0][0x18] = 0;
            sBattleActiveMons[arg0][0x19] = 0;
            sBattleActiveMons[arg0][0x1D] = 0;
            sBattleActiveMons[arg0][0x10] &= 0xFFBF;
        }
    } else {
        result = 0xC;
        sBattleActiveMons[arg0][0x18] = 0;
        sBattleActiveMons[arg0][0x19] = 0;
        sBattleActiveMons[arg0][0x1D] = 0;
        sBattleActiveMons[arg0][0x10] &= 0xFFBF;
    }
    return result;
}

extern void * sBattleTeams[];
void func_84134170(u8 arg0) {
    u8 **ptr = (u8 **)&sBattleTeams[arg0];
    (*ptr)[0] = 0xFF;
    (*ptr)[1] = 0;
    (*ptr)[6] = 0;
    (*ptr)[0xB] = 0;
    (*ptr)[0xC] = 0;
    (*ptr)[0xD] = 0;
    (*ptr)[0xE] = 0;
    (*ptr)[0xF] = 0;
    (*ptr)[0x10] = 0;
}

extern void * sBattleTeams[];
void func_841341D8(void) {
    s32 i; s32 flag;
    for (i = 0; i < 2; i++) {
        flag = ((u8 *)sBattleTeams[i])[2] == 2;
        if (flag != 0) flag = BattleSetup_GetRules() != 5;
        ((u8 *)sBattleTeams[i])[0x12] = flag;
    }
}

void func_8413425C(void) {
    u8 i;

    Battle_SeedRandomByteBuffer(**(void ***)((u8 *)sBattleContext + 0x9D8));
    func_841341D8();
    sBattleContext->isIntroTurn = 1;
    sBattleContext->weather = 0;
    sBattleContext->weatherTurns = 0;
    sBattleContext->winnerSide = 0;
    // Mark every slot of the 12-byte table filled by func_841270D8 as empty (0xFF).
    HAL_Memset((u8 *)sBattleContext + 0x9C8, 0xFF, 12);
    for (i = 0; i < 2; i++) {
        func_84134170(i);
        func_84126994(i);
        sBattleActiveMons[i][0x12] = 0;
        sBattleActiveMons[i][0x13] = 0;
        sBattleActiveMons[i][0x14] = 0;
        sBattleActiveMons[i][0x15] = 0;
        sBattleActiveMons[i][0x16] = 0;
        sBattleActiveMons[i][0x17] = 0;
        sBattleActiveMons[i][0x18] = 0;
        sBattleActiveMons[i][0x19] = 0;
        sBattleActiveMons[i][0x1A] = 0;
        ((BattleMonRuntime *)sBattleActiveMons[i])->turnStartHp = ((unk_D_84195200 *)sBattleActivePartyMons[i])->unk_26;
        func_8412693C(i);
    }
    if (sBattleContext->demoMode == 0) {
        BattleSnapshot_SetCurrentSideChange(0, -1, ((u8 *)sBattleTeams[0])[0xA], 4);
        Battle_QueueSwitchInHpMessage(0, 0, 0);
        BattleSnapshot_SetCurrentSideChange(1, -1, ((u8 *)sBattleTeams[1])[0xA], 4);
        Battle_QueueSwitchInHpMessage(1, 0, 0);
    }
    func_84126A64();
}

extern s32 Battle_ResolveSideAfterCommands(u8);
void func_841343FC(void) {
    u8 side;
    s32 result;

    switch (Battle_SelectTurnOrder()) {
    case 1:
        BattleSnapshot_InitCurrentHeader(0, 91);
        BattleSnapshot_SetCurrentSideChange(0, 5, 0, 6);
        D_841951BE = 0;
        result = Battle_ResolveSideAfterCommands(0);
        BattleSnapshot_FlushAndWait();
        ((u8 *)sBattleTeams[0])[6]++;
        if (result == 0) {
            func_84124BA0(1);
            BattleSnapshot_SetCurrentSideChange(1, 5, 0, 6);
            Battle_ResolveSideAfterCommands(1);
            BattleSnapshot_FlushAndWait();
            ((u8 *)D_841951FC[0])[6]++;
        }
        break;
    case 2:
        BattleSnapshot_InitCurrentHeader(1, 91);
        BattleSnapshot_SetCurrentSideChange(1, 5, 0, 6);
        D_841951BE = 1;
        result = Battle_ResolveSideAfterCommands(1);
        BattleSnapshot_FlushAndWait();
        ((u8 *)sBattleTeams[0])[6]++;
        if (result == 0) {
            func_84124BA0(0);
            BattleSnapshot_SetCurrentSideChange(0, 5, 0, 6);
            Battle_ResolveSideAfterCommands(0);
            BattleSnapshot_FlushAndWait();
            ((u8 *)D_841951FC[0])[6]++;
        }
        break;
    case 3:
        BattleSnapshot_InitCurrentHeader(0, 91);
        BattleSnapshot_SetCurrentSideChange(0, 5, 0, 6);
        D_841951BE = 0;
        func_84133ACC(0);
        result = Battle_ResolveSideAfterCommands(0);
        BattleSnapshot_FlushAndWait();
        ((u8 *)sBattleTeams[0])[6]++;
        if (result == 0) {
            func_84124BA0(1);
            BattleSnapshot_SetCurrentSideChange(1, 5, 0, 6);
            Battle_ResolveSideAfterCommands(1);
            BattleSnapshot_FlushAndWait();
            ((u8 *)D_841951FC[0])[6]++;
        }
        break;
    case 4:
        BattleSnapshot_InitCurrentHeader(1, 91);
        BattleSnapshot_SetCurrentSideChange(1, 5, 0, 6);
        D_841951BE = 1;
        func_84133ACC(1);
        result = Battle_ResolveSideAfterCommands(1);
        BattleSnapshot_FlushAndWait();
        ((u8 *)D_841951FC[0])[6]++;
        if (result == 0) {
            func_84124BA0(0);
            BattleSnapshot_SetCurrentSideChange(0, 5, 0, 6);
            Battle_ResolveSideAfterCommands(0);
            BattleSnapshot_FlushAndWait();
            ((u8 *)sBattleTeams[0])[6]++;
        }
        break;
    case 5:
        side = func_84125080() & 1;
        BattleSnapshot_InitCurrentHeader(side, 91);
        BattleSnapshot_SetCurrentSideChange(side, 5, 0, 6);
        func_84133ACC(side);
        BattleSnapshot_FlushAndWait();
        ((u8 *)sBattleTeams[side])[6]++;
        func_84124BA0(1 - side);
        BattleSnapshot_SetCurrentSideChange(1 - side, 5, 0, 6);
        func_84133ACC(1 - side);
        Battle_ResolveSideAfterCommands(1 - side);
        BattleSnapshot_FlushAndWait();
        ((u8 *)sBattleTeams[1 - side])[6]++;
        Battle_ResolveSideAfterCommands(side);
        BattleSnapshot_FlushAndWait();
        break;
    }
}
