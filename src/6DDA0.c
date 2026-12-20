#include "global.h"
#include "6DDA0.h"


extern u8 D_80128BF0[];

/* Returns the address of the halfword for flag group arg0 >> 8 (0x100-0x700) in the 7-halfword block
 * D_80128BF0, else NULL. func_8006D268 tests the low byte of an id against it; func_8006D240 clears the
 * block at boot. */
u8 *FlagGroup_GetHalfwordPtr(u16 arg0) {
    u8 *result = NULL;
    switch (arg0) {
    case 0x100: result = D_80128BF0; break;
    case 0x200: result = D_80128BF0 + 2; break;
    case 0x300: result = D_80128BF4; break;
    case 0x400: result = D_80128BF4 + 2; break;
    case 0x500: result = D_80128BF8; break;
    case 0x600: result = D_80128BF8 + 2; break;
    case 0x700: result = D_80128BFC; break;
    }
    return result;
}

extern u8 D_80128BF0[]; extern void _bzero(void *, s32); void func_8006D240(void) { _bzero(D_80128BF0, 0xE); }

/*
 * Looks up a record with FlagGroup_GetHalfwordPtr(arg0 & 0xFF00) and returns 1 when the record's low byte has any bit of arg0's low byte set, else 0. Returns 0 when no record is found.
 * Called by Game_State08_Stadium (//@src/674D0.c), func_820014C4 and func_82001688 (//@src/fragments/title_screen/fragment16_10E250.c),
 * func_82504628 (//@src/fragments/gym_leader_castle/fragment21_143DD0.c) and func_826003BC (//@src/fragments/battle_prep/fragment20_1280F0.c).
 */
s32 func_8006D268(u16 arg0) {
    s32 result = 0;
    u16 *ptr;

    ptr = (u16 *)FlagGroup_GetHalfwordPtr(arg0 & 0xFF00);
    if (ptr != NULL) {
        result = (((*ptr & 0xFFu) & arg0) & 0xFF) != 0;
    }
    return result;
}
