#include "global.h"
#include "63CF0.h"
#include "4CC20.h"


const u32 D_800A5090[1] = { 0 };

s32 Type_IdToChartIndex(u8 arg0) {
    switch (arg0) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        case 4:
            return 4;
        case 5:
            return 5;
        case 7:
            return 6;
        case 8:
            return 7;
        case 9:
            return 8;
        case 19:
            return 9;
        case 20:
            return 10;
        case 21:
            return 11;
        case 22:
            return 12;
        case 23:
            return 13;
        case 24:
            return 14;
        case 25:
            return 15;
        case 26:
            return 16;
        case 27:
            return 17;
    }
    return 0x12;
}
s32 Type_ChartIndexToId(s32 arg0) {
    switch (arg0) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        case 4:
            return 4;
        case 5:
            return 5;
        case 6:
            return 7;
        case 7:
            return 8;
        case 8:
            return 9;
        case 9:
            return 19;
        case 10:
            return 20;
        case 11:
            return 21;
        case 12:
            return 22;
        case 13:
            return 23;
        case 14:
            return 24;
        case 15:
            return 25;
        case 16:
            return 26;
        case 17:
            return 27;
    }
    return 0;
}
/* Returns the name of type `arg0` from text bank 12, or a placeholder for an
 * invalid type. */
s32 Type_GetName(u8 arg0) {
    s32 result;
    if (arg0 < 0x1C) {
        result = Text_GetString(0xC, D_80097FD8[Type_IdToChartIndex(arg0)]);
        if (result != 0) {
            return result;
        }
    }
    return (s32)D_800A5090;
}


/* Multiplies the damage at `arg0` by the type chart entries for attacking type
 * `arg1` against defending types `arg2` and `arg3` (in tenths), and returns the
 * combined multiplier x10. Normal and Fighting do nothing to Ghost unless
 * `arg4` (Foresight) is set. */
u8 Type_ApplyEffectiveness(s32 *arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4) {
    u16 result = 10;
    u8 *entry = D_80097E90;
    s32 hasDamage = 1;

    if (*arg0 == 0) {
        hasDamage = 0;
    }

    if (arg4 == 0) {
        if ((arg1 == 0 || arg1 == 1) && (arg2 == 8 || arg3 == 8)) {
            *arg0 = 0;
            return 0;
        }
    }

    while (entry[0] != 0xFF) {
        if (arg1 == entry[0]) {
            if (arg2 == entry[1] || arg3 == entry[1]) {
                *arg0 *= entry[2];
                result *= entry[2];
                result &= 0xFFFF;
                if (hasDamage && *arg0 == 0) {
                    return 0;
                }
                *arg0 /= 10;
                result /= 10;
                result &= 0xFFFF;
                if (hasDamage && *arg0 == 0) {
                    arg0++;
                }
            }
        }
        entry += 3;
    }

    return result;
}

/* Returns the type chart multiplier x10 of attacking type `arg0` against
 * defending types `arg1` and `arg2`; 0 for Normal or Fighting against Ghost
 * unless `arg3` (Foresight) is set. */
u8 Type_GetEffectiveness(u8 arg0, u8 arg1, u8 arg2, s32 arg3) {
    u16 result = 10;
    u8 *entry = D_80097E90;
    if (((arg3 == 0) && ((arg0 == 0) || (arg0 == 1))) && ((arg1 == 8) || (arg2 == 8))) {
        if (!arg0) {
        }
        return 0;
    }
    while (entry[0] != 0xFF) {
        if ((arg0 == entry[0]) && ((arg1 == entry[1]) || (arg2 == entry[1]))) {
            result *= entry[2];
            result &= 0xFFFF;
            result /= 10;
        }
        entry += 3;
    }
    return result;
}

/*
 * Scans the 3-byte records at D_80097E90 (terminated by 0xFF) for a record whose first two bytes equal
 * arg0 and arg1, and returns its third byte. Returns 0 for arg0 0 or 1 with arg1 8, and 0 when no record matches.
 * Called by func_8AF15080 (//@src/fragments/earls_pokemon_academy/fragment44_2030B0.c).
 * pj64 (Dec 20 hunt on a382167): hit in scene "academy lib type matchups", called from func_8AF15080+0x58. */
u8 func_80063550(u8 arg0, u8 arg1) {
    u8 *entry;
    entry = D_80097E90;
    if (((arg0 == 0) || (arg0 == 1)) && (arg1 == 8)) {
        return 0;
    }
    while (entry[0] != 0xFF) {
        if ((arg0 == entry[0]) && (arg1 == entry[1])) {
            return entry[2];
        }
        entry += 3;
    }
    return 0xA;
}
