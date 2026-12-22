#include "global.h"
#include "638E0.h"
#include "4CC20.h"


/* Returns the name of move `arg0` from text bank 6, or a placeholder string when
 * it has none. */
s32 *Move_GetName(u8 arg0) {
    s32 *temp_v0;
    s32 *var_v1;

    temp_v0 = (s32 *)Text_GetString(6, arg0 - 1);
    if (temp_v0 != NULL) {
        var_v1 = temp_v0;
    } else {
        var_v1 = (s32 *)&D_800A5080;
    }
    return var_v1;
}

/* Returns the effect id of move `arg0` from the six-byte move table, or 0 for an
 * invalid move. */
u8 Move_GetEffect(u8 arg0) { extern u8 D_8009782A[]; if (arg0 > 0 && arg0 < 0xFC) return D_8009782A[arg0 * 6]; return 0; }

/* Returns the base power of move `arg0`, or 0 for an invalid move. */
u8 Move_GetPower(u8 arg0) { extern u8 D_8009782B[]; if (arg0 > 0 && arg0 < 0xFC) return D_8009782B[arg0 * 6]; return 0; }

/* Returns the type of move `arg0`, or 0xFF for an invalid move. */
u8 Move_GetType(u8 arg0) { extern u8 D_8009782C[]; if (arg0 > 0 && arg0 < 0xFC) return D_8009782C[arg0 * 6]; return 0xFF; }

/* Returns the accuracy of move `arg0` on the 0..255 scale (screens show it as
 * value * 100 / 255), or 0 for an invalid move. */
u8 Move_GetAccuracy(u8 arg0) { extern u8 D_8009782D[]; if (arg0 > 0 && arg0 < 0xFC) return D_8009782D[arg0 * 6]; return 0; }

/* Returns the base PP of move `arg0`, or 0 for an invalid move. */
u8 Move_GetBasePp(u8 arg0) { extern u8 D_8009782E[]; if (arg0 > 0 && arg0 < 0xFC) return D_8009782E[arg0 * 6]; return 0; }

/*
 * For arg0 in 1-0xFB, returns D_8009782E[arg0 * 6] / 5, clamped to 7; otherwise returns 0. The
 * table D_8009782E, indexed with a stride of 6 (sibling getters D_8009782C, D_8009782D and D_8009782F use the same stride).
 * Called by Move_GetMaxPp (same file) and func_882033B0 (//@src/fragments/lab_pc/fragment31_175260.c).
 */
u8 func_80062E4C(u8 arg0) {
    s32 temp_a0;
    u8 temp_a1;
    s32 temp_lo;
    s32 var_v1;

    temp_a0 = arg0;
    if ((temp_a0 > 0) && (temp_a0 < 0xFC)) {
        temp_lo = (temp_a1 = D_8009782E[temp_a0 * 6]) / 5;
        if (temp_lo >= 8) {
            var_v1 = 7;
        } else {
            var_v1 = temp_lo;
        }
        return var_v1;
    }
    return 0;
}

/* Returns the maximum PP of move `arg0` for the PP Up count in bits 6..7 of
 * `arg1`: base PP plus one fifth of it per PP Up, with those two bits kept. */
u8 Move_GetMaxPp(u8 arg0, u8 arg1) {
    u8 base;
    u32 step;
    s32 flags;

    if (arg0 > 0 && arg0 < 0xFC) {
        base = D_8009782E[arg0 * 6];
        step = func_80062E4C(arg0);
        flags = arg1 & 0xC0;
        base += step * (flags >> 6);
        return base | flags;
    }
    return 0;
}

/* Returns the secondary effect chance (byte 5 of the 6-byte move data entry: effect, power, type, accuracy, PP, effect
 * chance; 0x19 = 10% for Fire Punch) of move arg0, or 0 for ids outside 1-251. The battle engine compares a random byte
 * with it. */
u8 Move_GetEffectChance(u8 arg0) { extern u8 D_8009782F[]; if (arg0 > 0 && arg0 < 0xFC) return D_8009782F[arg0 * 6]; return 0; }

/*
 * For arg0 in 1-0x39, returns D_80097E13[arg0]; otherwise returns 0. Callers look up entries through
 * this table by index.
 * Called by func_80062F98 (same file), func_88201FE0 (//@src/fragments/lab_pc/fragment31_175260.c)
 * and func_8AF0D398, func_8AF141E8 and func_8AF19AC4 (//@src/fragments/earls_pokemon_academy/).
 */
u8 func_80062F68(u8 arg0) { extern u8 D_80097E13[]; if (arg0 > 0 && arg0 < 0x3A) return D_80097E13[arg0]; return 0; }

/*
 * Reverse lookup: for arg0 in 1-0xFB, scans index i = 1 to 0x39 and returns the first i with
 * func_80062F68(i) == arg0; returns 0 if none matches or arg0 is out of range.
 * Called by Pokemon_CanLearnGen2MachineMove (//@src/641E0.c) and func_82F00B28 (//@src/fragments/move_relearner_select/fragment8_code.c).
 */
s32 func_80062F98(u8 arg0) {
    s32 temp_a0;
    s32 temp_s1;
    s32 var_s0;

    temp_a0 = arg0;
    if (temp_a0 > 0) {
        var_s0 = 1;
        if (temp_a0 < 0xFC) {
            do {
                temp_s1 = var_s0 & 0xFF;
                if (temp_a0 == (s32) func_80062F68((u8) temp_s1)) {
                    return temp_s1;
                }
                var_s0 += 1;
            } while (var_s0 != 0x3A);
        }
    }
    return 0;
}

/*
 * For arg0 in 1-0x37, returns D_80097E4F[arg0]; otherwise returns 0.
 * Called by func_80063044 (same file), func_88201FE0 (//@src/fragments/lab_pc/fragment31_175260.c),
 * and func_8AF0D398, func_8AF141E8, func_8AF19B40 (//@src/fragments/earls_pokemon_academy/).
 */
u8 func_80063014(u8 arg0) { extern u8 D_80097E4F[]; if (arg0 > 0 && arg0 < 0x38) return D_80097E4F[arg0]; return 0; }

/*
 * Reverse lookup: for arg0 in 1-0xA5, scans index i = 1 to 0x37 and returns the first i with
 * func_80063014(i) == arg0; returns 0 if none matches or arg0 is out of range.
 * Called by func_80063EE4 and Pokemon_CanLearnMoveByGen1Machine (//@src/641E0.c) and func_82F00B28 (//@src/fragments/move_relearner_select/fragment8_code.c).
 */
s32 func_80063044(u8 arg0) {
    s32 temp_a0;
    s32 temp_s1;
    s32 var_s0;

    temp_a0 = arg0;
    if (temp_a0 > 0) {
        var_s0 = 1;
        if (temp_a0 < 0xA6) {
            do {
                temp_s1 = var_s0 & 0xFF;
                if (temp_a0 == (s32) func_80063014((u8) temp_s1)) {
                    return temp_s1;
                }
                var_s0 += 1;
            } while (var_s0 != 0x38);
        }
    }
    return 0;
}

extern u8 Move_GetType(u8);s32 func_800630C0(u8 arg0){return Move_GetType(arg0)<0x14;}
