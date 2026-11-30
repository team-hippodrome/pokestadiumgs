#ifndef _6AA80_H_
#define _6AA80_H_

#include "global.h"

#ifdef VERSION_US

typedef struct NodeA1FC { s32 pad0; s32 next; s32 value; } NodeA1FC;

typedef struct InitA278 { u8 pad0[4]; s16 value4; s16 value6; s16 value8; } InitA278;

typedef struct CopyA4AC { s32 words[17]; } CopyA4AC;

typedef struct U4A { u8 bytes[4]; } U4A;

typedef struct U4F { u8 bytes[4]; } U4F;

typedef struct unk_D_8009DF70_58 {
    s32 unk_00[22];
} unk_D_8009DF70_58;

typedef struct unk_D_8009DF70_60 {
    unk_D_8009DF70_58 unk_00;
    u8 unk_58[8];
} unk_D_8009DF70_60;

typedef struct unk_D_8009DF70_0C {
    s32 unk_00[3];
} unk_D_8009DF70_0C;

typedef struct unk_D_8009DF70_24 {
    unk_D_8009DF70_60 unk_000[4][6];
    s8 unk_900[4];
    unk_D_8009DF70_0C unk_904[4];
} unk_D_8009DF70_24;

typedef struct unk_D_8009DF70_2C {
    u8 unk_00[144];
    unk_D_8009DF70_58 unk_90[4][6];
    unk_D_8009DF70_0C unk_8D0[4];
} unk_D_8009DF70_2C;

typedef struct unk_D_8009DF70 {
    u8 unk_00[8];
    s8 unk_08[4];
    u8 unk_0C[24];
    unk_D_8009DF70_24 *unk_24;
    u8 unk_28[4];
    unk_D_8009DF70_2C *unk_2C;
} unk_D_8009DF70;

typedef struct unk_func_8006B428 {
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
    unk_D_8009DF70_0C unk_04;
    unk_D_8009DF70_58 unk_10[6];
} unk_func_8006B428;

typedef struct { u32 b[22]; } Struct58b;

typedef struct { Struct58b e[6]; } S210b;

typedef struct { u8 b[0x60]; } S60b;

typedef struct unk_8006C714_result {
    u8 unk_00[8];
    unk_D_8009DF70_58 unk_08[6];
} unk_8006C714_result;

typedef struct SmallCA54 { s16 flag; s8 value; u8 pad3; } SmallCA54;

typedef struct InitCAE0 {
    s16 flag;
    s16 value4;
    u16 value5;
    u16 pad6;
    s16 value0;
    s16 value1;
    s16 value2;
    s16 value3;
} InitCAE0;

typedef struct PacketCC18B {
    u16 value0;
    s16 value2;
    s8 flag4;
    s8 value5;
    s8 value6;
    s8 value7;
    u16 value8;
    u8 copyA[12];
    u8 tail16;
} PacketCC18B;

typedef struct CopyCC18Phase2B { s32 words[22]; } CopyCC18Phase2B;

typedef struct CopyCDA0C { s32 words[22]; } CopyCDA0C;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_80069E80(void);
void * BattleScene_ResetParticipantModelFlags(s32 arg0);
void func_8006A180(void);
NodeA1FC * func_8006A1FC(s32 arg0);
InitA278 * func_8006A278(void);
s32 func_8006A35C(u16 value);
s32 func_8006A388(void);
s32 func_8006A3B8(u16 arg0);
s32 func_8006A3E0(void);
s32 func_8006A400(s32 value);
s32 func_8006A424(void);
s32 func_8006A444(s32 value);
s32 func_8006A48C(void);
s32 func_8006A4AC(void *arg0);
s32 func_8006A51C(s32 arg0);
s32 func_8006A600(u16 code, s32 arg1, s32 arg2);
void func_8006AB68(s32 arg0, s32 arg1, s32 arg2);
s32 func_8006AB8C(u16 arg0, s32 arg1, s32 arg2);
s32 func_8006ABD8(void *arg0);
s32 func_8006AC28(s32 value);
s32 func_8006AC4C(s32 value);
s32 func_8006AC70(void);
s32 func_8006AC90(void);
s32 func_8006ACCC(s32 value);
s32 func_8006ACF0(void);
s32 func_8006AD10(u16 code, s32 kind, s32 level);
s32 func_8006AE90(s32 value);
s32 func_8006AEB4(void);
s32 func_8006AED4(s32 arg0, void *arg1);
s32 func_8006AF28(s32 arg0, void *arg1);
s32 func_8006AF84(void);
s32 func_8006AF94(void);
s32 func_8006AFB4(s32 arg0);
void func_8006AFE4(s8 *arg0, s8 *arg1);
s32 func_8006B07C(s8 *arg0);
s32 func_8006B0B8(void);
s32 func_8006B428(u8 *arg0, s32 arg1);
s32 func_8006B790(s32 value);
s32 func_8006B7B4(s32 value);
s32 func_8006B7D8(s32 value);
s32 func_8006B7FC(s32 arg0);
s32 func_8006B854(s32 arg0, s32 arg1);
u8 * func_8006B928(void);
void func_8006BA74(u8 *arg0);
void * func_8006BAC4(void);
void * func_8006BF78(s32 arg0);
void * func_8006C664(void);
void * func_8006C714(void);
void func_8006C9C0(void);
void * func_8006C9F4(void);
SmallCA54 * func_8006CA54(s32 arg0);
InitCAE0 * func_8006CAE0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5);
s32 func_8006CBB8(s32 arg0);
s32 func_8006CC18(s32 arg0, s32 arg1);
s32 func_8006CDA0(u8 *arg0,u8 *arg1);
s32 func_8006CEE8(u16 arg0);
s32 func_8006CF70(s16 arg0);
void func_8006D068(s8 *arg0, s32 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5);
#endif

#endif // _6AA80_H_
