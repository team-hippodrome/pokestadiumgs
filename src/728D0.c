#include "global.h"
#include "728D0.h"
#include "615D0.h"
#include "638E0.h"
#include "C180.h"
#include "4C2E0.h"
extern void _bzero(void *, s32);
extern void _bzero(void *, s32);


/* Returns bit arg1 of the byte array at arg0, MSB-first within each byte (nonzero when set). Operation fully
 * determined by the body. func_80071D14 writes the same bits; the rules' allowed-species bitmap at +0x14 is read with it. */
s32 BitArray_Test(s32 arg0, s32 arg1) {
    return *((u8 *)arg0 + (arg1 / 8)) & (1 << (7 - (arg1 % 8)));
}

// Sets or clears one bit of a byte-backed bit array: bit arg1 of the array
// based at arg0, MSB-first within each byte. arg2 != 0 sets the bit, arg2 == 0
// clears it. The read-only twin of this operation is BitArray_Test directly
// above in this file (same (u8 *)arg0 + arg1/8 addressing, same
// 1 << (7 - arg1 % 8) mask).
//
// FAKE: the store spelling is load-bearing for IDO codegen, not style. ~var_v0
// is read in the same expression whose ternary assigns var_v0 (unsequenced in C;
// IDO evaluates the ternary first). The ternary
// must stay inline on the right of the `|`: ugen then emits the ternary value
// in the first source slot of the final `or` (an inline ternary and a temp
// give opposite operand orders). var_v0 is a named
// local assigned inside both ternary arms: claiming its v0 home first forces
// the ternary's result temp into v1, and assigning per arm is what keeps the
// mask shift duplicated into both branch arms (two sllv v0) instead of
// hoisting one copy. The else arm still assigns var_v0 because the common
// tail reads ~var_v0, and yields 0 via the comma so the store clears the bit.
// The pointer arithmetic stays inline (no temp_a2 local): the store is one
// statement, so IDO evaluates the branchy ternary before the and-tree's
// arg1/8 division, matching the target's branch-first layout.
/*
 * Sets (arg2 != 0) or clears (arg2 == 0) bit arg1 of the bit array at arg0. Bit 0 is the MSB of byte 0, so the bit lives at
 * byte arg1 / 8 and mask 1 << (7 - arg1 % 8). No caller found in code or data statically.
 */
void func_80071D14(s32 arg0, s32 arg1, s32 arg2)
{
  s32 var_v0;
  *((u8 *)arg0 + (arg1 / 8)) = ((*(((u8 *)arg0) + (arg1 / 8))) & (~var_v0)) | ((arg2 != 0) ? (var_v0 = 1 << (7 - (arg1 % 8))) : (var_v0 = 1 << (7 - (arg1 % 8)), 0));
}
/*
 * Fills the 32 bytes at arg0 with 0xFF when arg1 is nonzero, otherwise with 0. No caller found in code or data statically.
 */
void func_80071D98(u8 *arg0, s32 arg1) {
    s32 index;
    s32 value;

    if (arg1 != 0) {
        value = 0xFF;
    } else {
        value = 0;
    }
    for (index = 0; index < 0x20; index++) {
        arg0[index] = value;
    }
}

/* mkdraft:func_80071DD8 begin */

/*
 * Loops over indices 0-0xFF, calling Species_GetName(i + 1) and BitArray_Test(arg0, i). The loop body keeps only these calls
 * and empty if statements marked FAKE. No caller found in code or data statically.
 */
void func_80071DD8(s32 arg0) {
    s32 i;
    s32 name;
    s32 bit;

    bit = 0;
    for (i = 0; i != 0x100; i++) {
        name = Species_GetName(i + 1);
        if (bit == name) {
        }
        bit = BitArray_Test(arg0, i);
        if (arg0) {} // FAKE: the two empty uses of arg0 give it $s2.
        if (name == bit) {
        }
        if (arg0) {} // FAKE
    }
}
/* mkdraft:func_80071DD8 end */

/* Converts one compact ROM Pokemon record (species, level, moves, item, stat experience, DVs, nickname)
 * into a 0x58-byte Pokemon, deriving its experience from its level. Used for COM trainers, Battle Now
 * teams and rentals; the caller sets the rental flag itself. */
void Pokemon_FromPresetRecord(u8 *dst, u8 *src) {
    char *name;
    s32 shift;
    s32 i;

    _bzero(dst, sizeof(unk_func_80071E48_arg0));
    ((unk_func_80071E48_arg0 *)dst)->unk_00 = ((unk_func_80071E48_arg1 *)src)->unk_01;
    ((unk_func_80071E48_arg0 *)dst)->unk_01 = ((unk_func_80071E48_arg1 *)src)->unk_02;
    ((unk_func_80071E48_arg0 *)dst)->unk_1D = ((unk_func_80071E48_arg1 *)src)->unk_00;

    for (i = 0; i < 4; i++) {
        ((unk_func_80071E48_arg0 *)dst)->unk_02[i] = ((unk_func_80071E48_arg1 *)src)->unk_04[i];
    }

    ((unk_func_80071E48_arg0 *)dst)->unk_08 = Pokemon_ExpForLevel(((unk_func_80071E48_arg0 *)dst)->unk_00, ((unk_func_80071E48_arg0 *)dst)->unk_1D);

    ((unk_func_80071E48_arg0 *)dst)->unk_0C = ((unk_func_80071E48_arg1 *)src)->unk_0A;
    ((unk_func_80071E48_arg0 *)dst)->unk_0E = ((unk_func_80071E48_arg1 *)src)->unk_0C;
    ((unk_func_80071E48_arg0 *)dst)->unk_10 = ((unk_func_80071E48_arg1 *)src)->unk_0E;
    ((unk_func_80071E48_arg0 *)dst)->unk_12 = ((unk_func_80071E48_arg1 *)src)->unk_10;
    ((unk_func_80071E48_arg0 *)dst)->unk_14 = ((unk_func_80071E48_arg1 *)src)->unk_12;
    ((unk_func_80071E48_arg0 *)dst)->unk_16 = ((unk_func_80071E48_arg1 *)src)->unk_14;
    ((unk_func_80071E48_arg0 *)dst)->unk_1C = ((unk_func_80071E48_arg1 *)src)->unk_09;

    ((unk_func_80071E48_arg0 *)dst)->unk_28 = Pokemon_CalculateStat(0, ((unk_func_80071E48_arg0 *)dst)->unk_00, ((unk_func_80071E48_arg0 *)dst)->unk_0C, ((unk_func_80071E48_arg0 *)dst)->unk_1D, ((unk_func_80071E48_arg0 *)dst)->unk_16);
    ((unk_func_80071E48_arg0 *)dst)->unk_2A = Pokemon_CalculateStat(1, ((unk_func_80071E48_arg0 *)dst)->unk_00, ((unk_func_80071E48_arg0 *)dst)->unk_0E, ((unk_func_80071E48_arg0 *)dst)->unk_1D, ((unk_func_80071E48_arg0 *)dst)->unk_16);
    ((unk_func_80071E48_arg0 *)dst)->unk_2C = Pokemon_CalculateStat(2, ((unk_func_80071E48_arg0 *)dst)->unk_00, ((unk_func_80071E48_arg0 *)dst)->unk_10, ((unk_func_80071E48_arg0 *)dst)->unk_1D, ((unk_func_80071E48_arg0 *)dst)->unk_16);
    ((unk_func_80071E48_arg0 *)dst)->unk_2E = Pokemon_CalculateStat(3, ((unk_func_80071E48_arg0 *)dst)->unk_00, ((unk_func_80071E48_arg0 *)dst)->unk_12, ((unk_func_80071E48_arg0 *)dst)->unk_1D, ((unk_func_80071E48_arg0 *)dst)->unk_16);
    ((unk_func_80071E48_arg0 *)dst)->unk_30 = Pokemon_CalculateStat(4, ((unk_func_80071E48_arg0 *)dst)->unk_00, ((unk_func_80071E48_arg0 *)dst)->unk_14, ((unk_func_80071E48_arg0 *)dst)->unk_1D, ((unk_func_80071E48_arg0 *)dst)->unk_16);
    ((unk_func_80071E48_arg0 *)dst)->unk_32 = Pokemon_CalculateStat(5, ((unk_func_80071E48_arg0 *)dst)->unk_00, ((unk_func_80071E48_arg0 *)dst)->unk_14, ((unk_func_80071E48_arg0 *)dst)->unk_1D, ((unk_func_80071E48_arg0 *)dst)->unk_16);

    name = (char *)Species_GetName(((unk_func_80071E48_arg0 *)dst)->unk_00);
    HAL_Strcpy((s8 *)((unk_func_80071E48_arg0 *)dst)->unk_34, (s8 *)name);

    for (i = 0; i < 4; i++) {
        shift = 8 - i * 2;
        ((unk_func_80071E48_arg0 *)dst)->unk_18[i] = Move_GetMaxPp(((unk_func_80071E48_arg0 *)dst)->unk_02[i], (u8)((((unk_func_80071E48_arg1 *)src)->unk_08 & (3 << shift)) << 6));
    }

    ((unk_func_80071E48_arg0 *)dst)->unk_26 = ((unk_func_80071E48_arg0 *)dst)->unk_28;
}
