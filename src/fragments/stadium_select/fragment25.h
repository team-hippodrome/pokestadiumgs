#ifndef _FRAGMENT25_H_
#define _FRAGMENT25_H_

#include "global.h"

typedef struct { s32 unk_00[12]; } unk_func_821008BC_block;

typedef struct {
    u8 unk_00[0x28];
    s32 unk_28, unk_2C, unk_30, unk_34, unk_38;
    u8 unk_3C;
    u8 unk_3D[3];
    unk_func_821008BC_block unk_40;
    u8 unk_70, unk_71;
    u8 unk_72[16];
    u8 unk_82, unk_83;
    u8 unk_84[14];
    u16 unk_92;
} unk_func_821008BC;

typedef struct {
    u8 bytes[0x34];
} Rec;

typedef struct { u8 padA[0xA]; s16 a; u8 padC[2]; s16 b; } S82101p;

typedef struct { u8 pad30[0x30]; f32 c; } T82101p;

typedef struct { S82101p *p; u8 pad4[4]; T82101p *q; } U82101p;

typedef struct {
    u8 pad[0xC];
    s16 x;
    s16 y;
} Func82101B44Record;

/* Function prototypes */
void func_82100214(s32 x, s32 y, s32 width, s32 height);
s32 func_82100514(s32 arg0, s16 *arg1, u8 *arg2);
void func_82100658(void *arg0);
void func_821006AC(s32 arg0, s32 arg1);
s32 func_821008BC(unk_func_821008BC *state);
void func_82100A40(void *arg0);
void func_82100C50(void *arg0, s32 arg1);
s32 func_82100CD8(void *arg0);
void func_82100D20(void *arg0);
s32 func_82100D9C(void *arg0);
void func_82100F68(void *arg0);
void func_82101040(void *arg0);
void func_82101648(s32 arg0);
s32 fragment25_main(s32 arg0, s32 arg1);
s32 func_821016F0(void *arg0);
void * func_82101728(void *arg0, s32 arg1, u8 *arg2, void *arg3, s32 arg4);
void * func_821019AC(void *arg0, void *arg1);
f32 * func_82101B94(void *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
void func_821020B0(u8 **list, u8 *state);
void func_82102BE8(u8 *arg0, u8 *arg1);
void func_82102C0C(f32 *arg0, const f32 *arg1);
void func_82102C30(u8 *arg0, u8 *arg1, u8 *arg2);
f32 func_82102CB4(u8 *arg0, u8 *arg1);
f32 func_82102CE4(u8 *arg0, u8 *arg1);
void func_82102D34(f32 *arg0);
void func_82102DB8(Vec2f *arg0, Vec2f *arg1, f32 arg2);


void func_82100020(s32 x, s32 y, s32 width, s32 height, u8 *prim, u8 *env);
s32 func_82100764(f32 arg0);
s32 func_82100AEC(s32 a, void *p);
s32 func_82100B2C(s32 a, void *p);
s32 func_82100B6C(s32 arg0, void *arg1);
s32 func_82100C14(s32 arg0, void *arg1);
void func_82101094(void *arg0, s32 arg1, s32 arg2);
void func_82101420(s32 arg0);
void func_8210144C(u8 *arg0, s32 arg1);
void func_82101A30(void *arg0);
f32 func_82101AB4(u8 *arg0);
f32 func_82101AFC(U82101p *arg0);
f32 func_82101B44(void **arg0);
void func_82101CB4(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
void func_82101D88(void *arg0, f32 arg1, f32 arg2, f32 arg3);
void func_82101FB4(u8 *arg0, f32 *arg1, f32 arg2);
void func_82102444(s32 arg0, s32 arg1);
void func_82102B94(u8 *arg0, f32 arg1, f32 arg2);

/* Accessed through D_8210418C in fragment stadium_select; fields are the offsets those accesses use. */
typedef struct unk_D_8210418C {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void *unk_04;
} unk_D_8210418C;
extern unk_D_8210418C *D_8210418C;

#endif // _FRAGMENT25_H_
