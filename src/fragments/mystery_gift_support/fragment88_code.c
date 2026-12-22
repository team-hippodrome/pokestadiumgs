#include "global.h"
#include "fragment88.h"
#include "4CC20.h"
#include "585D0.h"
#include "615D0.h"
#include "36300.h"
extern void _bzero(void *, s32);


u16 fragment88_main(u8 arg0) {
    u16 result;
    if (arg0 < 0x29) {
        result = arg0 + 0x2A4;
    } else {
        result = arg0 + 0x2A7;
    }
    return result;
}

// D_81C0089C maps these weighted indices to Mystery Gift item IDs.
u8 MysteryGift_RollItemIndex_fragment88(u8 first_bits, u8 second_bits) {
    u8 index;
    u8 result;
    s32 bit_set;

    if ((u8)Math_NextLcg() < 25U) {
        if ((u8)Math_NextLcg() < 50U) {
            if ((u8)Math_NextLcg() < 50U) {
                if (first_bits & 0x80) {
                    result = 33;
                } else {
                    result = 32;
                }
            } else {
                result = ((first_bits >> 4) & 7) + 24;
            }
        } else {
            index = Math_NextLcg();
            index &= 3;
            bit_set = (first_bits & (1 << index)) ? 1 : 0;
            result = index * 2 + bit_set + 16;
        }
    } else {
        index = Math_NextLcg();
        index &= 7;
        bit_set = (second_bits & (1 << index)) ? 1 : 0;
        result = index * 2 + bit_set;
    }
    return result;
}

// D_81C008C4 maps these weighted indices to decoration rewards.
u8 MysteryGift_RollDecorationIndex_fragment88(u8 first_bits, u8 second_bits, u8 rare_choice) {
    u8 index;
    u8 result;
    s32 bit_set;

    if ((u8)Math_NextLcg() < 36U) {
        if ((u8)Math_NextLcg() < 72U) {
            if ((u8)Math_NextLcg() < 72U) {
                result = Math_NextLcg() % 256;
                if (result < 77) {
                    if (rare_choice) {
                        result = 34;
                    } else {
                        result = 36;
                    }
                } else if (result < 154) {
                    result = 36;
                } else if (first_bits & 0x80) {
                    result = 33;
                } else {
                    result = 32;
                }
            } else {
                result = ((first_bits >> 4) & 7) + 24;
            }
        } else {
            index = Math_NextLcg();
            index &= 3;
            bit_set = (first_bits & (1 << index)) ? 1 : 0;
            result = index * 2 + bit_set + 16;
        }
    } else {
        index = Math_NextLcg();
        index &= 7;
        bit_set = (second_bits & (1 << index)) ? 1 : 0;
        result = index * 2 + bit_set;
    }
    return result;
}

void func_81C002E4(void *arg0, void *arg1, u8 arg2) {
    (*(s8 *)((u8 *)(arg1) + (0))) = (s8) (Math_NextLcg() & 1);
    (*(s8 *)((u8 *)(arg1) + (1))) = MysteryGift_RollItemIndex_fragment88((*(u8 *)((u8 *)(arg0) + (0))), (*(u8 *)((u8 *)(arg0) + (1))));
    (*(s8 *)((u8 *)(arg1) + (2))) = MysteryGift_RollDecorationIndex_fragment88((*(u8 *)((u8 *)(arg0) + (1))), (*(u8 *)((u8 *)(arg0) + (0))), arg2);
}

// Record this save's ID while under the five-entry limit, then roll both selections.
s32 MysteryGift_TryPrepareSelections_fragment88(u8 slot, u8 allow_special) {
    u8 count;
    s32 save_index;
    s32 metadata[4];
    u8 id_bytes[2];
    s32 result;

    result = 0;
    Math_SeedLcg(osGetCount());
    save_index = slot;
    GbSave_GetTrainerIdAndName(save_index, metadata);
    GbData_WriteU16BE(id_bytes, *(u16 *)metadata);
    count = GbSave_GetMysteryGiftPartnerCount(save_index);
    if (count < 5) {
        GbSave_SetMysteryGiftPartnerId(save_index, count, *(u16 *)metadata);
        count++;
        GbSave_SetMysteryGiftPartnerCount(save_index, count);
        func_81C002E4(id_bytes, D_81C00972, allow_special);
        func_81C002E4(id_bytes, D_81C00976, allow_special);
        result = 1;
    }
    return result;
}

// Updates the saved gift and decoration flags for D_81C00972's selection.
//@src/585D0.c
u16 MysteryGift_ReceiveReward_fragment88(u8 slot) {
    u8 decoration;
    u16 result;

    result = 0;
    if (D_81C00972[0]) {
        if (D_81C00972[2] < 37) {
            decoration = D_81C008C4[D_81C00972[2]];
            if (GbSave_TestGiftDecorationFlag(slot, decoration) == 0) {
                result = D_81C008EA[decoration];
                GbSave_MarkGiftDecorationReceived(slot, decoration);
                GbSave_SetEventFlag(slot, fragment88_main(decoration));
            }
        }
    }
    if (result == 0) {
        if (D_81C00972[1] < 37) {
            result = D_81C0089C[D_81C00972[1]];
            GbSave_SetMysteryGiftItem(slot, result);
        }
    }
    if (result == 0) {
        result = 173;
    }
    return result;
}

// Prefer an unowned decoration (256 + decoration ID), then an item, then Berry.
u16 MysteryGift_SelectReward_fragment88(s32 decoration_flags_addr) {
    u16 result;
    u8 index;

    result = 0;
    if (D_81C00976[0]) {
        if (D_81C00976[2] < 37) {
            index = D_81C008EA[D_81C008C4[D_81C00976[2]]] - 256;
            if (*(index + (u8 *)decoration_flags_addr) == 0) {
                result = index + 256;
            }
        }
    }
    if (result == 0) {
        if (D_81C00976[1] < 37) {
            result = D_81C0089C[D_81C00976[1]];
        }
    }
    if (result == 0) {
        result = 173;
    }
    return result;
}

extern u8 func_8005D92C(s32);
extern Fragment88GiftPokemon D_81C00830[3][6];
extern Fragment88GiftTeam D_81C00940;
// Fill and save a six-Pokemon Mystery Gift team from one of three ROM templates.
void MysteryGift_BuildTeam_fragment88(u8 slot) {
    u8 template_index;
    s32 i;

    _bzero(&D_81C00940, sizeof(D_81C00940));
    GbText_EncodeName(&D_81C00940, Text_GetString(61, 62));
    switch (func_8005D92C(slot)) {
    case 5:
    case 7:
        D_81C00940.version = 1;
        break;
    case 6:
        D_81C00940.version = 2;
        break;
    }
    template_index = Math_NextLcg() % 3;
    for (i = 0; i < 6; i++) {
        D_81C00940.pokemon[i] = D_81C00830[template_index][i];
    }
    D_81C00940.marker = 0xFF;
    GbSave_SetTrainerHouseEntry(slot, &D_81C00940);
}

void func_81C00740(u8 arg0, s16 *arg1, s16 *arg2, s32 arg3, u8 arg4) {
    if (MysteryGift_TryPrepareSelections_fragment88(arg0, arg4) != 0) {
        MysteryGift_BuildTeam_fragment88(arg0);
        *arg1 = MysteryGift_ReceiveReward_fragment88(arg0);
        *arg2 = MysteryGift_SelectReward_fragment88(arg3);
    }
}

/* mkdraft:func_81C007A4 begin */
// Read the slot's three bytes at D_801285D8[...] + 0x5FA, subtract
// (arg1 - data[1]) from data[0], adding 140 when that subtrahend is negative,
// write data[0] = 1 and data[1] = arg1's low byte back, then clear the
// D_80128570 entry's 0x5E5 byte when the difference is not positive.
//@src/585D0.c


void func_81C007A4(u8 arg0, u16 arg1) {
    u8 data[3];
    s32 result;

    GbSave_GetMysteryGiftTimer(arg0, data);
    result = arg1 - data[1];
    if (result < 0) {
        result += 140;
    }
    result = data[0] - result;
    data[0] = 1;
    data[1] = arg1 & 0xFF; // FAKE: mask is a no-op on this u8 store; without it the diff scores 35
    GbSave_SetMysteryGiftTimer(arg0, data);
    if (result <= 0) {
        GbSave_SetMysteryGiftPartnerCount(arg0, 0);
    }
}
/* mkdraft:func_81C007A4 end */
