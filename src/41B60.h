#ifndef _41B60_H_
#define _41B60_H_

#include "global.h"

typedef struct unk_func_8004186C {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
} unk_func_8004186C;

/* Function prototypes */
u8 * func_800429D8(s32 arg0, s32 arg1);


void PokeIcon_InitResourceArchives(void);
void func_80041FA0(s32 arg0, u16 arg1, Func80041FA0State arg2);
s32 func_80041FD0(s32 arg0, u16 arg1, Func80041FA0State arg2, s32 arg3);
s32 func_800427B8(s32 arg0);
void func_800428F8(s32 arg0);
S1_arg1_func_80019420 * BattleAnim_LoadResourceTable(s32 arg0);

#endif // _41B60_H_
