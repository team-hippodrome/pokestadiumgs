#include "global.h"
#include "72720.h"


void *BinArchive_GetFile(s32, s32);
/*
 * For arg1 in 0-4, returns BinArchive_GetFile(arg0, arg1) as an s32; otherwise returns 0.
 * Called by func_8130251C (//@src/fragments/team_entry/fragment14_FA520.c).
 */
s32 func_80071B20(s32 arg0, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= 5)) {
        return 0;
    }
    return (s32)BinArchive_GetFile(arg0, arg1);
}

/*
 * Returns 0 when arg0 is 0 or BinArchive_GetFile(arg0, arg1) returns 0. Otherwise returns that base address + arg2 * 0x98 + 4,
 * so arg2 indexes 0x98-byte (152-byte) rows; the same row size is noted at //@src/fragments/battle_prep/fragment20_128B10.c:67.
 * No caller found in code or data statically.
 */
s32 func_80071B58(s32 arg0, s32 arg1, s32 arg2) {
    s32 offset;
    s32 base;
    if (arg0 == 0) {
        return 0;
    }
    base = (s32)BinArchive_GetFile(arg0, arg1);
    if (base == 0) {
        return 0;
    }
    offset = arg2 * 0x98;
    return base + offset + 4;
}


void Pokemon_FromPresetRecord(void *, void *);

/* Converts up to six compact Pokemon records of a preset (COM trainer) roster `arg1` into the party
 * `arg0` with Pokemon_FromPresetRecord and clears the remaining slots. Its callers pass the same row to
 * BattleSetup_SetSideComHeader. */
void Party_FromPresetRoster(CopyFillDstRecord *arg0, CopyFillInput *arg1) {
    s32 i;
    if (arg1 != NULL) {
        for (i = 0; (i < (s32)arg1->count) && (i != 6); i++) {
            Pokemon_FromPresetRecord(&arg0[i], &arg1->records[i]);
        }
        for (; i < 6; i++) {
            arg0[i].bytes[0] = 0;
        }
    }
}

/*
 * Splits arg0 into its integer part, stored through arg1, and returns the fractional part (arg0 minus the integer part).
 * Called by func_81305BA8 (//@src/fragments/team_entry/fragment14_FD770.c).
 * pj64 (Dec 20 hunt on a382167): hit scrolling in Team Entry, called from func_81305BA8+0x58.
 */
f32 Math_Modf(f32 arg0, f32 *arg1) { s32 value = (s32)arg0; *arg1 = (f32)value; return arg0 - *arg1; }
