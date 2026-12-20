#ifndef _41B60_H_
#define _41B60_H_

#include "global.h"
#include "geo.h"

typedef struct unk_func_800411F0 {
    u8 pad_00[0x10];
    u32 unk_10;
} unk_func_800411F0;

typedef struct unk_func_80041430_entry {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} unk_func_80041430_entry;

typedef struct unk_func_80041430 {
    u16 unk_00;
    u16 unk_02;
    s32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    unk_func_80041430_entry unk_10[1];
} unk_func_80041430;

typedef struct unk_func_80041430_frag {
    u8 pad_00[0x08];
    s32 unk_08;
    s32 unk_0C;
} unk_func_80041430_frag;

typedef struct unk_D_80126530 {
    u8 pad_00[0x9E8];
    s32 unk_9E8;
    s32 unk_9EC;
    s32 unk_9F0;
    s32 unk_9F4;
    s32 unk_9F8;
    s32 unk_9FC;
} unk_D_80126530;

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
u8 * func_800429D8(SceneLoadContext *arg0, s32 arg1);


void PokeIcon_InitResourceArchives(void);
void func_80041FA0(SceneLoadContext *arg0, u16 arg1, Func80041FA0State arg2);
s32 PokeIcon_RequestFrameLoadWithVariant(SceneLoadContext *arg0, u16 arg1, Func80041FA0State arg2, s32 arg3);
s32 PokeIcon_PollFrameLoad(SceneLoadContext *arg0);
void PokeIcon_WaitFrameLoad(SceneLoadContext *arg0);
S1_arg1_func_80019420 * BattleAnim_LoadResourceTable(s32 arg0);

#endif // _41B60_H_
