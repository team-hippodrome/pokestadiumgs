#include "global.h"
#include "73C80.h"
#include "517E0.h"
#include "615D0.h"


/*
 * Stores arg2, arg3 and arg4 into the unk_1D4 bytes of entry arg1 in the WholeCopyDestination476 array at arg0.
 * Called by func_81407310 (//@src/fragments/battle_order_select/fragment12_E7C00.c).
 */
void func_80073080(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    WholeCopyDestination476 *temp_v0;

    temp_v0 = &((WholeCopyDestination476 *)arg0)[arg1];
    temp_v0->unk_1D4[0] = arg2;
    temp_v0->unk_1D4[1] = arg3;
    temp_v0->unk_1D4[2] = arg4;
}

extern void func_80051864(s32, s32);
/*
 * Copies the names of both sides, six slots each, and the config from arg1 into arg0.
 * Called by func_81407310 (//@src/fragments/battle_order_select/fragment12_E7C00.c).
 */
void func_800730BC(WholeCopyDestination1128 *arg0, WholeCopySource2200 *arg1) {
    s32 side;
    s32 slot;
    for (side = 0; side != 2; side++) {
        GbText_EncodeName(&arg0->sides[side], arg1->names[side]);
        for (slot = 0; slot != 6; slot++) {
            func_80051864((s32)&arg1->entries[side][slot], (s32)&arg0->sides[side].entries[slot]);
        }
        arg0->sides[side].unk_0B = arg1->signed_fields[side][0];
        arg0->sides[side].unk_0C = arg1->signed_fields[side][1];
        arg0->sides[side].unk_24 = arg1->side_fields[side];
    }
    arg0->config = *arg1->config;
}

/*
 * Two-pass copy on the side records at arg0 and arg1: the selected pass uses an address, the fill pass a source slot index.
 * Called by BattleSetup_BuildBattleArgs (//@src/6AA80.c).
 * JP Mobile Stadium only: gated on (mode & 0xFF00) == 0x700.
 */
void func_80073208(u8 *arg0, u8 *arg1) {
    s32 side;
    s32 filled;
    u32 selected;
    // Selected pass: destination address. Fill pass: source slot index.
    s32 address_or_index;
    u8 mask;
    for (side = 0; side != 2; side++) {
        mask = 0;
        ((unk_func_80073208 *)(arg0 + side * sizeof(unk_func_80073208)))->unk_002 = 1;
        ((unk_func_80073208 *)(arg0 + side * sizeof(unk_func_80073208)))->unk_003 = 3;
        ((unk_func_80073208 *)(arg0 + side * sizeof(unk_func_80073208)))->unk_007 = 6;
        ((unk_func_80073208 *)(arg0 + side * sizeof(unk_func_80073208)))->unk_008 = 3;
        ((unk_func_80073208 *)(arg0 + side * sizeof(unk_func_80073208)))->unk_00A = 0;
        ((unk_func_80073208 *)(arg0 + side * sizeof(unk_func_80073208)))->unk_004 = side;
        ((unk_func_80073208 *)(arg0 + side * sizeof(unk_func_80073208)))->unk_005 = side;
        filled = 0;
        for (; filled != 3; filled++) {
            address_or_index = (s32)&((unk_func_80073208 *)(arg0 + side * sizeof(unk_func_80073208)))->unk_018[filled];
            selected = ((WholeCopyDestination476 *)(arg1 + side * sizeof(WholeCopyDestination476)))->unk_1D4[filled];
            func_80051830((void *)address_or_index, &((WholeCopyDestination476 *)(arg1 + side * sizeof(WholeCopyDestination476)))->entries[selected]);
            mask |= 1 << selected;
        }
        while (filled < 6) {
            for (address_or_index = 0; address_or_index != 6; address_or_index++) {
                if (!(mask & (1U << address_or_index))) {
                    func_80051830(&((unk_func_80073208 *)(arg0 + side * sizeof(unk_func_80073208)))->unk_018[filled], &((WholeCopyDestination476 *)(arg1 + side * sizeof(WholeCopyDestination476)))->entries[address_or_index]);
                    mask |= (1U << address_or_index);
                    break;
                }
            }
            filled++;
        }
        GbText_DecodeName(((unk_func_80073208 *)(arg0 + side * sizeof(unk_func_80073208)))->unk_48C, (WholeCopyDestination476 *)(arg1 + side * sizeof(WholeCopyDestination476)));
    }
}


/*
 * Copies one WholeCopyDestination476 entry from arg1 (index arg3) into arg0 (index arg2).
 * Called by BattleSetup_BuildOrderSelectArgs (//@src/6AA80.c).
 * JP Mobile Stadium only: gated on (mode & 0xFF00) == 0x700.
 */
void func_80073394(u8 *arg0, u8 *arg1, u8 arg2, u8 arg3) {
    WholeCopyDestination476 *src;
    unk_func_80073208 *dst;

    src = &((WholeCopyDestination476 *)arg1)[arg3];
    dst = &((unk_func_80073208 *)arg0)[arg2];
    dst->unk_49C = src->unk_190;
    dst->unk_49A = 0xFF;
}
