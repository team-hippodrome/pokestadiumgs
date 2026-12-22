#ifndef _71E10_H_
#define _71E10_H_

#include "global.h"


typedef struct {u8 pad[0x1D];u8 value;u8 rest[US_JP(0x3A, 0x36)];} R;

typedef struct unk_func_80071210 {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u8 unk_14[0x20];
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36;
    /* 0x37 */ u8 unk_37;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u16 unk_3A;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ u8 pad_3E[2];
    /* 0x40 */ u32 unk_40;
} unk_func_80071210;


/* Function prototypes */
s32 Rules_AllowsDuplicateSpecies(u8 *arg0);
s32 Rules_AllowsDuplicateItems(u8 *arg0);
s32 Rules_IsChallengeCup(u8 *arg0);
s32 func_8007126C(s32 arg0, s32 arg1, s32 arg2);
s32 func_800712DC(s32 arg0, void *arg1);
s32 func_8007131C(R *arg0);
s32 func_800714E8(void *rules, R *roster);
s32 Rules_IsLevelSumWithinLimit(void *arg0, s32 arg1);
s32 BattleRules_GetPreset(s32 arg0);
s32 func_800718E4(u8 *arg0);
s16 func_80071914(void *arg0);

#endif // _71E10_H_
