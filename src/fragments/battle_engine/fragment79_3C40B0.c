#include "global.h"
#include "fragment79.h"
#include "638E0.h"
#include "641E0.h"
#include "63CF0.h"


/* mkdraft:func_84154820 begin */
extern s32 func_84154FC4(u8 *, u8, u8);

// D_8419E780 is an array of 0xCC-byte side records (func_84154B30 returns
// D_8419E780 + arg0 * 0xCC for the same array), so a record pointer makes an
// entry index scale by 0xCC without a source-level multiply. D_8419E84C is the
// next record (D_8419E780 + 0xCC), so 8 - arg0 * 0xCC below addresses record
// 1 - arg0 at byte 0x1D. Writing that address as base + (8 - arg0 * 0xCC)
// computes the product a second time; reusing the entry-block product instead
// makes IDO keep the product in a word spill across the func_84154FC4 call,
// while the target spills only the u8 parameter (sb/lbu of its home-slot byte
// at 0x1B).
//@src/fragments/79/fragment79_3C40B0.c

// func_84154FC4 reads a0, a1 and a2 (its asm masks a1 and a2 and stores all
// three to their home slots), so it takes three arguments. Passing arg1 as the
// third one keeps arg1's masked value in a2 up to the call, which leaves a3 for
// the masked arg0 that survives the call.


void func_84154820(u8 arg0, u8 arg1) {
    u8 *p = (u8 *)((struct unk_D_8419E780 *)D_8419E780 + arg0);
    if (p[0] != arg1) {
        p[1] = arg1;
        func_84154FC4(p + 8, arg0, arg1);
        ((struct unk_D_8419E780 *)((u32)D_8419E84C + (8 - arg0 * 0xCC)))->unk_15 &= ~0x80;
    }
}
/* mkdraft:func_84154820 end */

extern u8 *D_841951F8[];
void func_841548CC(u8 arg0) {
    D_8419E780[arg0 * 0xCC] = D_841951F8[arg0][8];
    D_8419E780[arg0 * 0xCC + 1] = D_841951F8[arg0][0xA];
    D_8419E780[arg0 * 0xCC + 2] = D_841951F8[arg0][9];
    D_8419E780[arg0 * 0xCC + 3] = D_841951F8[arg0][0xB];
    D_8419E780[arg0 * 0xCC + 4] = D_841951F8[arg0][0xC];
    D_8419E780[arg0 * 0xCC + 5] = D_841951F8[arg0][0xD];
    D_8419E780[arg0 * 0xCC + 6] = D_841951F8[arg0][0xE];
}

extern void func_84156550(void);
/* Side flags at 0x8419E918 (read back by the getters below as D_8419E918..B).
 * A function-scope static so as1 shares the `lui $at` for its stores; the TU's
 * .bss is pinned there by datamig_bss.ld. */
void func_84154948(u8 arg0) {
    u32 self;
    static F79Flags sFlags;
    u8 o;
    u8 j;
    u8 *b;
    u8 *a;
    s32 other;
    s32 i;

    func_84156550();
    _bzero(D_8419E780, 0x19C);
    self = arg0;
    sFlags.c = arg0;
    other = 1 - arg0;
    sFlags.d = o = other;
    self = self * 0xCC;
    func_841548CC(0);
    func_841548CC(1);
    a = D_8419E780 + self;
    b = D_8419E780 + other * 0xCC;
    for (i = 0; i < 6; i++) {
        j = i;
        func_8415541C(a + 0x54 + i * 0x14, arg0, j);
        func_841554B4(b + 0x54 + i * 0x14, o, j);
    }
    func_84154C10(a + 8, arg0);
    if (!o) { } // FAKE
    func_841551D4(b + 8, o, D_841951F8[other][0xA]);
    // volatile view: retail reloads D_841951F0 after the first flag store.
    sFlags.a = (*(u8 *volatile *)&D_841951F0)[0x9C4];
    sFlags.b = (*(u8 *volatile *)&D_841951F0)[0x9C5];
}

void func_84154AD4(void) {
    _bzero(D_8419E780, 0x19C);
    _bzero(D_8419E920, 0x4D8);
}

u8 *func_84154B0C(void) {
    return D_8419E780;
}

u8 func_84154B18(void) {
    return D_8419E918;
}

u8 func_84154B24(void) {
    return D_8419E91A;
}

u8 *func_84154B30(u8 arg0) {
    return D_8419E780 + arg0 * 0xCC;
}

u8 *func_84154B64(u8 arg0) {
    return D_8419E780 + arg0 * 0xCC + 8;
}

s32 func_84154B9C(u8 arg0, u16 arg1) {
    s32 i = 0;
    u8 *record = D_841951F8[arg0];

    for (; i < record[8]; i++) {
        if ((*(u16 *)(record + i * 0x58 + 0x3E) != 0) && (*(u8 *)(record + i * 0x58 + 0x3C) & arg1)) {
            return 1;
        }
    }
    return 0;
}


void func_84154C10(u8 *arg0, u8 arg1) {
    u8 *value = D_84195208[arg1];
    u8 *aux = D_84195200[arg1];
    arg0[0] = value[0];
    arg0[1] = aux[1];
    ((unk_D_84195200 *)arg0)->unk_26 = aux[0x24];
    arg0[2] = value[1];
    arg0[3] = value[2];
    arg0[4] = value[5];
    arg0[5] = value[6];
    arg0[6] = value[7];
    arg0[7] = value[8];
    arg0[8] = value[9];
    arg0[9] = value[0xA];
    arg0[0xA] = value[0xB];
    arg0[0xB] = value[0xC];
    arg0[0xC] = aux[0x1D];
    ((unk_D_84195200 *)arg0)->unk_28 = *(u16 *)(aux + 0x26);
    ((unk_D_84195200 *)arg0)->unk_2A = *(u16 *)(aux + 0x28);
    ((unk_D_84195200 *)arg0)->unk_2C = ((unk_D_84195200 *)value)->unk_32;
    ((unk_D_84195200 *)arg0)->unk_2E = ((unk_D_84195200 *)value)->unk_34;
    ((unk_D_84195200 *)arg0)->unk_30 = ((unk_D_84195200 *)value)->unk_36;
    ((unk_D_84195200 *)arg0)->unk_32 = ((unk_D_84195200 *)value)->unk_38;
    ((unk_D_84195200 *)arg0)->unk_34 = ((unk_D_84195200 *)value)->unk_3A;
    ((unk_D_84195200 *)arg0)->unk_36 = ((unk_D_84195200 *)value)->unk_3C;
    ((unk_D_84195200 *)arg0)->unk_38 = ((unk_D_84195200 *)value)->unk_3E;
    ((unk_D_84195200 *)arg0)->unk_3A = ((unk_D_84195200 *)value)->unk_40;
    ((unk_D_84195200 *)arg0)->unk_3C = ((unk_D_84195200 *)value)->unk_42;
    ((unk_D_84195200 *)arg0)->unk_3E = ((unk_D_84195200 *)value)->unk_44;
    arg0[0xD] = value[0x1E];
    arg0[0xE] = value[0x1F];
    arg0[0xF] = value[0x20];
    arg0[0x10] = value[0x21];
    arg0[0x11] = value[0x22];
    arg0[0x12] = value[0x23];
    arg0[0x13] = value[0x24];
    arg0[0x14] = aux[0x1C];
    ((unk_D_84195200 *)arg0)->unk_40 = ((unk_D_84195200 *)value)->unk_2E;
    ((unk_D_84195200 *)arg0)->unk_42 = ((unk_D_84195200 *)value)->unk_46;
    arg0[0x15] = value[0xD];
    arg0[0x16] = value[0xE];
    arg0[0x17] = value[0xF];
    arg0[0x18] = value[0x10];
    arg0[0x19] = value[0x11];
    arg0[0x1A] = value[0x12];
    arg0[0x1B] = value[0x13];
    arg0[0x1C] = value[0x14];
    arg0[0x1D] = value[0x15];
    arg0[0x1E] = value[0x16];
    arg0[0x1F] = value[0x17];
    arg0[0x20] = value[0x18];
    arg0[0x21] = value[0x19];
    arg0[0x23] = value[0x1B];
    arg0[0x24] = value[0x26];
    arg0[0x25] = value[0x27];
    ((unk_D_84195200 *)arg0)->unk_44 = ((unk_D_84195200 *)value)->unk_4C;

    arg0[0x22] = value[0x1A];
    ((unk_D_84195200 *)arg0)->unk_46 = ((unk_D_84195200 *)value)->unk_30;
    *(u32 *)(arg0 + 0x48) = value[0x2A];
}


void func_84154DF8(u8 *arg0, u8 arg1, u8 arg2) {
    u8 *p;
    p = D_841951F8[arg1] + arg2 * 88 + 0x18;
    arg0[0] = p[0];
    arg0[1] = p[1];
    ((unk_D_84195200 *)arg0)->unk_26 = p[0x24];
    arg0[2] = func_8006397C(p[0]);
    arg0[3] = func_800639C0(p[0]);
    arg0[4] = p[2];
    arg0[5] = p[3];
    arg0[6] = p[4];
    arg0[7] = p[5];
    arg0[8] = p[0x18];
    arg0[9] = p[0x19];
    arg0[0xA] = p[0x1A];
    arg0[0xB] = p[0x1B];
    arg0[0xC] = p[0x1D];
    ((unk_D_84195200 *)arg0)->unk_28 = ((unk_D_84195200 *)p)->unk_26;
    ((unk_D_84195200 *)arg0)->unk_2A = ((unk_D_84195200 *)p)->unk_28;
    ((unk_D_84195200 *)arg0)->unk_2C = ((unk_D_84195200 *)p)->unk_2A;
    ((unk_D_84195200 *)arg0)->unk_2E = ((unk_D_84195200 *)p)->unk_2C;
    ((unk_D_84195200 *)arg0)->unk_30 = ((unk_D_84195200 *)p)->unk_2E;
    ((unk_D_84195200 *)arg0)->unk_32 = ((unk_D_84195200 *)p)->unk_30;
    ((unk_D_84195200 *)arg0)->unk_34 = ((unk_D_84195200 *)p)->unk_32;
    ((unk_D_84195200 *)arg0)->unk_36 = ((unk_D_84195200 *)p)->unk_2A;
    ((unk_D_84195200 *)arg0)->unk_38 = ((unk_D_84195200 *)p)->unk_2C;
    ((unk_D_84195200 *)arg0)->unk_3A = ((unk_D_84195200 *)p)->unk_2E;
    ((unk_D_84195200 *)arg0)->unk_3C = ((unk_D_84195200 *)p)->unk_30;
    ((unk_D_84195200 *)arg0)->unk_3E = ((unk_D_84195200 *)p)->unk_32;
    arg0[0xD] = 7;
    arg0[0xE] = 7;
    arg0[0xF] = 7;
    arg0[0x10] = 7;
    arg0[0x11] = 7;
    arg0[0x12] = 7;
    arg0[0x13] = 7;
    arg0[0x14] = p[0x1C];
    ((unk_D_84195200 *)arg0)->unk_40 = ((unk_D_84195200 *)p)->unk_16;
    ((unk_D_84195200 *)arg0)->unk_42 = 0;
    arg0[0x15] = 0;
    arg0[0x16] = 0;
    arg0[0x17] = 0;
    arg0[0x18] = 0;
    arg0[0x19] = 0;
    arg0[0x1A] = 0;
    arg0[0x1B] = 0;
    arg0[0x1C] = 0;
    arg0[0x1D] = 0;
    arg0[0x1E] = 0;
    arg0[0x1F] = 0;
    arg0[0x20] = 0;
    arg0[0x21] = 0;
    arg0[0x23] = 0;
    arg0[0x24] = 0;
    arg0[0x25] = 0;
    ((unk_D_84195200 *)arg0)->unk_44 = 0;
    arg0[0x22] = 0;
    ((unk_D_84195200 *)arg0)->unk_46 = 0;
    *(s32 *)(arg0 + 0x48) = 0;
}

extern u8 *D_841951F8[];


s32 func_84154FC4(u8 *arg0, u8 arg1, u8 arg2) {
    u8 *side;
    u8 *state;

    state = D_841951F8[arg1] + arg2 * 0x58;
    side = D_8419E780 + (u32)arg1 * 0xCC + (u32)arg2 * 0x14;

    arg0[0] = state[0x18];
    arg0[1] = side[0x5C];
    side += 0x54;
    state += 0x18;
    ((unk_D_84195200 *)arg0)->unk_26 = state[0x24];
    arg0[2] = func_8006397C(state[0]);
    arg0[3] = func_800639C0(state[0]);
    arg0[4] = side[0];
    arg0[5] = side[1];
    arg0[6] = side[2];
    arg0[7] = side[3];
    arg0[8] = side[4];
    arg0[9] = side[5];
    arg0[0xA] = side[6];
    arg0[0xB] = side[7];
    arg0[0xC] = state[0x1D];
    ((unk_D_84195200 *)arg0)->unk_28 = *(u16 *)(state + 0x26);
    ((unk_D_84195200 *)arg0)->unk_2A = *(u16 *)(state + 0x28);
    ((unk_D_84195200 *)arg0)->unk_2C = *(u16 *)(side + 0xA);
    ((unk_D_84195200 *)arg0)->unk_2E = ((unk_D_84195200 *)side)->unk_0C;
    ((unk_D_84195200 *)arg0)->unk_30 = ((unk_D_84195200 *)side)->unk_0E;
    ((unk_D_84195200 *)arg0)->unk_32 = ((unk_D_84195200 *)side)->unk_10;
    ((unk_D_84195200 *)arg0)->unk_34 = ((unk_D_84195200 *)side)->unk_12;
    ((unk_D_84195200 *)arg0)->unk_36 = *(u16 *)(side + 0xA);
    ((unk_D_84195200 *)arg0)->unk_38 = ((unk_D_84195200 *)side)->unk_0C;
    ((unk_D_84195200 *)arg0)->unk_3A = ((unk_D_84195200 *)side)->unk_0E;
    ((unk_D_84195200 *)arg0)->unk_3C = ((unk_D_84195200 *)side)->unk_10;
    ((unk_D_84195200 *)arg0)->unk_3E = ((unk_D_84195200 *)side)->unk_12;
    arg0[0xD] = 7;
    arg0[0xE] = 7;
    arg0[0xF] = 7;
    arg0[0x10] = 7;
    arg0[0x11] = 7;
    arg0[0x12] = 7;
    arg0[0x13] = 7;
    arg0[0x14] = side[9];
    ((unk_D_84195200 *)arg0)->unk_40 = *(u16 *)(state + 0x16);
    ((unk_D_84195200 *)arg0)->unk_42 = 0;
    arg0[0x15] = 0;
    arg0[0x16] = 0;
    arg0[0x17] = 0;
    arg0[0x18] = 0;
    arg0[0x19] = 0;
    arg0[0x1A] = 0;
    arg0[0x1B] = 0;
    arg0[0x1C] = 0;
    arg0[0x1D] = 0;
    arg0[0x1E] = 0;
    arg0[0x1F] = 0;
    arg0[0x20] = 0;
    arg0[0x21] = 0;
    arg0[0x23] = 0;
    arg0[0x24] = 0;
    arg0[0x25] = 0;
    ((unk_D_84195200 *)arg0)->unk_44 = 0;
    arg0[0x22] = 0;
    ((unk_D_84195200 *)arg0)->unk_46 = 0;
    *(s32 *)(arg0 + 0x48) = 0;
}

/* mkdraft:func_841551D4 begin */
extern u8 *func_84156590(u8, u8);
extern u8 *func_841565E0(u8 arg0);


void func_841551D4(u8 *arg0, u8 arg1, u8 arg2) {
    u8 *sp1C;
    u8 *temp_v0;
    u8 *temp_v1;
    u8 *temp_a1;

    sp1C = func_841565E0(arg1);
    temp_v0 = func_84156590(arg1, arg2);
    temp_v1 = D_84195208[arg1];
    temp_a1 = D_841951F8[arg1] + arg2 * 0x58;
    arg0[0] = temp_v1[0];
    arg0[1] = temp_v0[0xB];
    *(s16 *)(arg0 + 0x26) = *(u8 *)(temp_a1 + 0x3C);
    temp_a1 += 0x18;
    arg0[2] = temp_v1[1];
    arg0[3] = temp_v1[2];
    arg0[4] = sp1C[1];
    arg0[5] = sp1C[2];
    arg0[6] = sp1C[3];
    arg0[7] = sp1C[4];
    if (!sp1C && !sp1C && !sp1C) {} // FAKE: triplicated empty test; still load-bearing
    arg0[8] = temp_v1[9];
    arg0[9] = temp_v1[0xA];
    arg0[0xA] = temp_v1[0xB];
    arg0[0xB] = temp_v1[0xC];
    arg0[0xC] = temp_a1[0x1D];
    ((unk_D_84195200 *)arg0)->unk_28 = *(u16 *)(temp_a1 + 0x26);
    ((unk_D_84195200 *)arg0)->unk_2A = *(u16 *)(temp_a1 + 0x28);
    ((unk_D_84195200 *)arg0)->unk_2C = *(u16 *)(temp_v0 + 0xE);
    ((unk_D_84195200 *)arg0)->unk_2E = *(u16 *)(temp_v0 + 0x10);
    ((unk_D_84195200 *)arg0)->unk_30 = *(u16 *)(temp_v0 + 0x12);
    ((unk_D_84195200 *)arg0)->unk_32 = *(u16 *)(temp_v0 + 0x14);
    ((unk_D_84195200 *)arg0)->unk_34 = *(u16 *)(temp_v0 + 0x16);
    ((unk_D_84195200 *)arg0)->unk_36 = *(u16 *)(sp1C + 6);
    ((unk_D_84195200 *)arg0)->unk_38 = *(u16 *)(sp1C + 8);
    ((unk_D_84195200 *)arg0)->unk_3A = *(u16 *)(sp1C + 0xA);
    ((unk_D_84195200 *)arg0)->unk_3C = *(u16 *)(sp1C + 0xC);
    ((unk_D_84195200 *)arg0)->unk_3E = *(u16 *)(sp1C + 0xE);
    arg0[0xD] = temp_v1[0x1E];
    arg0[0xE] = temp_v1[0x1F];
    arg0[0xF] = temp_v1[0x20];
    arg0[0x10] = temp_v1[0x21];
    arg0[0x11] = temp_v1[0x22];
    arg0[0x12] = temp_v1[0x23];
    arg0[0x13] = temp_v1[0x24];
    arg0[0x14] = temp_v0[0xC];
    ((unk_D_84195200 *)arg0)->unk_40 = *(u16 *)(temp_a1 + 0x16);
    ((unk_D_84195200 *)arg0)->unk_42 = *(u16 *)(temp_v1 + 0x46);
    arg0[0x15] = temp_v1[0xD];
    arg0[0x16] = temp_v1[0xE];
    arg0[0x17] = temp_v1[0xF];
    arg0[0x18] = temp_v1[0x10];
    arg0[0x19] = temp_v1[0x11];
    arg0[0x1A] = temp_v1[0x12];
    arg0[0x1B] = temp_v1[0x13];
    arg0[0x1C] = temp_v1[0x14];
    arg0[0x1D] = temp_v1[0x15];
    arg0[0x1E] = temp_v1[0x16];
    arg0[0x1F] = temp_v1[0x17];
    arg0[0x20] = temp_v1[0x18];
    arg0[0x21] = temp_v1[0x19];
    arg0[0x23] = temp_v1[0x1B];
    arg0[0x24] = temp_v1[0x26];
    arg0[0x25] = temp_v1[0x27];
    *(s16 *)(arg0 + 0x44) = *(s32 *)(temp_v1 + 0x4C);
    arg0[0x22] = temp_v1[0x1A];
    ((unk_D_84195200 *)arg0)->unk_46 = *(u16 *)(temp_v1 + 0x30);
    *(s32 *)(arg0 + 0x48) = temp_v1[0x2A];
}
/* mkdraft:func_841551D4 end */

void func_8415541C(u8 *arg0, u8 arg1, u8 arg2) {
    u8 *value;
    value = D_841951F8[arg1] + arg2 * 0x58;
    arg0[0] = value[0x1A];
    value += 0x18;
    arg0[1] = value[3];
    arg0[2] = value[4];
    arg0[3] = value[5];
    arg0[8] = value[1];
    arg0[9] = value[0x1C];
    *(u16 *)(arg0 + 0xA) = ((unk_D_84195200 *)value)->unk_2A;
    ((unk_D_84195200 *)arg0)->unk_0C = ((unk_D_84195200 *)value)->unk_2C;
    ((unk_D_84195200 *)arg0)->unk_0E = ((unk_D_84195200 *)value)->unk_2E;
    ((unk_D_84195200 *)arg0)->unk_10 = ((unk_D_84195200 *)value)->unk_30;
    ((unk_D_84195200 *)arg0)->unk_12 = ((unk_D_84195200 *)value)->unk_32;
}

extern u8 *func_84156590(u8, u8);
void func_841554B4(u8 *arg0, u8 arg1, u8 arg2) {
    u8 *value;
    value = func_84156590(arg1, arg2);
    arg0[0] = value[1];
    arg0[1] = value[2];
    arg0[2] = value[3];
    arg0[3] = value[4];
    arg0[8] = value[0xB];
    arg0[9] = value[0xC];
    *(u16 *)(arg0 + 0xA) = ((unk_D_84195200 *)value)->unk_0E;
    ((unk_D_84195200 *)arg0)->unk_0C = ((unk_D_84195200 *)value)->unk_10;
    ((unk_D_84195200 *)arg0)->unk_0E = ((unk_D_84195200 *)value)->unk_12;
    ((unk_D_84195200 *)arg0)->unk_10 = ((unk_D_84195200 *)value)->unk_14;
    ((unk_D_84195200 *)arg0)->unk_12 = ((unk_D_84195200 *)value)->unk_16;
}

s32 func_84155544(u8 *arg0, u8 arg1) {
    s32 result;
    result = (arg1 == arg0[2]);
    if (result == 0) {
        result = (arg1 == arg0[3]);
    }
    return result;
}

void func_84155574(u8 *arg0, u8 arg1) {
    func_80063454(arg1, arg0[2], arg0[3], (arg0[0x15] & 8) != 0);
}

extern void _bcopy(void *source, u8 *destination, s32 size);
s32 BattleRecord_HasPoweredMoveOfType(u8 *record, u8 type) {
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
        if (type == func_80062D98((u8)move) && func_80062D5C((u8)move) >= 2) {
            return 1;
        }
    }
    return 0;
}

s32 BattleRecord_HasMove(u8 *record, u8 move) {
    s32 i;
    u8 current;

    for (i = 0; i < 4; i++) {
        current = record[i + 4];
        if (current == move) {
            return 1;
        }
    }
    return 0;
}

s32 func_841556C4(u8 *arg0, u8 arg1)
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
        if (var_s3 == func_80062D20(temp_a0)) {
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

void BattleState_PushSnapshot(void) {
    _bcopy(D_8419E780, &D_8419E920[D_8419E920[0]++ * 0x19C + 4], 0x19C);
}

void func_841557B0(void)
{
  u8 temp_v0;
  temp_v0 = ((*D_8419E920) - 1) & 0xFF;
 *D_8419E920 = temp_v0; _bcopy((D_8419E920 + (temp_v0 * 0x19C)) + 4, D_8419E780, 0x19C);
}
