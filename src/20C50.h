#ifndef _20C50_H_
#define _20C50_H_

#include "global.h"

#ifdef VERSION_US

typedef struct { s16 unk0,unk2,unk4,unk6,unk8,unkA,unkC,unkE; } AnimBlock;

typedef struct { char pad[0x168]; AnimBlock blocks[2]; s16 index; } AnimState;

typedef struct S1_AnimBlock19 {
    s16 xRotA;
    s16 xRotB;
    s16 flag0;
    s16 yRotA;
    s16 yRotB;
    s16 flag1;
    s16 zRotA;
    s16 zRotB;
    s16 flag2;
    s16 unkA;
    s16 unkB;
    s16 unkC;
    s16 unkD;
} S1_AnimBlock19;

typedef struct S1_unk_arg1_func_80045A80 {
    s16 unk0, unk2, unk4, unk6, unk8, unkA, unkC, unkE;
} S1_unk_arg1_func_80045A80;

typedef struct S1_unk_arg0_func_80045A80 {
    char pad0[0x168];
    S1_unk_arg1_func_80045A80 unk168[2];
    s16 unk188;       // 0x188
} S1_unk_arg0_func_80045A80;

typedef struct S1_unk_arg1_func_80045D60 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
} S1_unk_arg1_func_80045D60;

typedef struct { char pad[0x18A]; s16 unk_18A; s16 unk_18C; s16 unk_18E; } GS_DecodeInner;

typedef struct { GS_DecodeInner unk_0000; char pad_190[0x1408]; u32 unk_1598[0x400]; char pad_2598[0x24]; u32 unk_25BC; } GS_DecodeState;

typedef struct { s16 xRotA; s16 xRotB; s16 flag0; s16 yRotA; s16 yRotB; s16 flag1; s16 zRotA; s16 zRotB; s16 flag2; s16 unkA; s16 unkB; s16 unkC; s16 unkD; } GS_XMc;

#endif


/* Function prototypes */
#ifdef VERSION_US
void Anim_UpdateDoubleBufferedTransform(AnimState *arg0, AnimBlock *arg1, s32 arg2, s32 arg3);
void Anim_BuildTransformCurves(S1_unk_arg0_func_80045A80* arg0, S1_unk_arg1_func_80045A80* arg1, s16* arg2, s16* arg3, s16* arg4, s16* arg5, S1_AnimBlock19* arg6, s32 arg7);
s32 func_80020330(S1_unk_arg0_func_80045A80 *arg0, S1_unk_arg1_func_80045D60 *arg1, s32 arg2);
s32 func_800205C0(GS_DecodeState* state, void* arg1);
#endif

#endif // _20C50_H_
