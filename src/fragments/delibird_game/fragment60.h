#ifndef _FRAGMENT60_H_
#define _FRAGMENT60_H_

#include "global.h"
#include "geo.h"

typedef struct unk_D_86A443F0_108 {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 head;
    /* 0x08 */ s32 values[5];
} unk_D_86A443F0_108; // size = 0x1C

typedef struct unk_D_86A443F0 {
    /* 0x0000 */ s32 unk_0000; // func_86A06D04 compares it against multiples of D_86A0F8E4
    /* 0x0004 */ f32 position[4][2]; // ground-plane x, z; func_86A0B7F0 and func_86A0BA80 copy them to object x and z
    /* 0x0024 */ s32 unk_0024[4]; // func_86A06C3C sets 9 when func_86A0585C reports the player past the edge
    /* 0x0034 */ char unk_0034[0x10];
    /* 0x0044 */ f32 unk_0044[4][2]; // func_86A06BDC adds unk_0074 and unk_0094 when unk_0064 is set
    /* 0x0064 */ s32 unk_0064[4];
    /* 0x0074 */ f32 unk_0074[4][2];
    /* 0x0094 */ f32 unk_0094[4][2];
    /* 0x00B4 */ s32 unk_00B4[4]; // func_86A0B49C (asm) flags in unk_0178 the players holding the maximum
    /* 0x00C4 */ s32 unk_00C4[4]; // func_86A07334 draws each player's value in decimal digits
    /* 0x00D4 */ s32 unk_00D4; // while set, func_86A07334 draws the players flagged in unk_0178 in the blended color
    /* 0x00D8 */ f32 unk_00D8[4]; // func_86A0405C subtracts the popped D_86A0D560 entry's f32 at 0x8
    /* 0x00E8 */ s32 unk_00E8[4]; // func_86A0405C subtracts the popped D_86A0D560 entry's s32 at 0x4
    /* 0x00F8 */ s32 unk_00F8[4]; // ItemQueue_TryPush stores the last value it queued
    /* 0x0108 */ unk_D_86A443F0_108 queues[4];
    /* 0x0178 */ s32 unk_0178[4];
    /* 0x0188 */ s32 unk_0188[4]; // func_86A06C3C sets 40 together with unk_0024 = 9
    /* 0x0198 */ char unk_0198[0x14];
    /* 0x01AC */ s32 unk_01AC; // func_86A06D88 clears it
    /* 0x01B0 */ char unk_01B0[0xC68];
    /* 0x0E18 */ s32 unk_0E18[4]; // func_86A095A0 draws it in decimal digits at the player's D_86A0F304 position
    /* 0x0E28 */ s32 unk_0E28[4]; // effect kind 1-4; func_86A095A0 picks the effect colors and texture by it
    /* 0x0E38 */ s32 unk_0E38[4]; // effect timer; func_86A095A0 draws the effect while nonzero and counts it down
    /* 0x0E48 */ u8 unk_0E48[4][2]; // func_86A0B5CC passes the player's pair to Audio_PlaySoundForPlayer
    /* 0x0E50 */ char unk_0E50[4];
    /* 0x0E54 */ Color_RGBA8_u32 unk_0E54; // func_86A07334 blends from this color to unk_0E58
    /* 0x0E58 */ Color_RGBA8_u32 unk_0E58; // both are refilled from D_86A464C0 every 10 frames
    /* 0x0E5C */ s32 unk_0E5C; // frame counter 0-59 that func_86A07334 advances
    /* 0x0E60 */ char unk_0E60[4];
    /* 0x0E64 */ s16 unk_0E64[4]; // func_86A06400 stores the heading from MathUtil_Atan2s
    /* 0x0E6C */ char unk_0E6C[8];
    /* 0x0E74 */ s16 unk_0E74[4]; // func_86A0638C stores the heading from MathUtil_Atan2s
    /* 0x0E7C */ char unk_0E7C[8];
    /* 0x0E84 */ f32 unk_0E84[3][5]; // x, z, vx, vz, pad; func_86A0C9B4 copies x/z into unk_16A8 and steps x by vx
    /* 0x0EC0 */ s32 unk_0EC0; // number of unk_16A8 entries CollisionBounds_ContainsPoint (asm) tests; func_86A06D88 clears it
    /* 0x0EC4 */ char unk_0EC4[0x7BC];
    /* 0x1680 */ s32 unk_1680; // func_86A06D88 clears it
    /* 0x1684 */ f32 unk_1684[4][2]; // func_86A0C7B4 passes the player's pair to func_86A0CF80
    /* 0x16A4 */ s32 unk_16A4;
    /* 0x16A8 */ f32 unk_16A8[5][2]; // x, z pairs; five entries reach D_86A45AC0, the next symbol
} unk_D_86A443F0; // size = 0x16D0

typedef struct {
    s32 count;
    u8 unk_04[4];
    u8 *items;
} StagePoolResetState;

typedef struct {
    u8 unk_00[28];
    s32 active;
} StagePoolResetRecord;

typedef struct { s32 unk_00[9]; f32 unk_24[3]; f32 unk_30[3]; s32 unk_3C[(0x168 - 0x3C) / 4]; } Fragment60Model;

typedef struct { u8 unk_00[0x24]; Fragment60Model unk_24; } Fragment60Obj;

typedef struct { s32 unk_00; f32 unk_04; f32 unk_08; f32 unk_0C; u8 unk_10[2]; u8 unk_12; u8 unk_13; u8 unk_14; u8 unk_15; u8 unk_16[2]; } Fragment60Unk46578Entry;

typedef struct { u8 unk_00[0x54]; f32 unk_54[3]; u8 unk_60[0x18C - 0x60]; } Fragment60Unk46578Obj;

typedef struct { u8 pad[0x14]; Fragment60Unk46578Obj *unk_14; Fragment60Unk46578Entry *unk_18; } Fragment60Unk46578;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
} Fragment60ItemUse;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    u8 unk_08[8];
    f32 unk_10[3];
    s32 active;
} PoolRec86A03B10;

typedef struct {
    s32 unk_00;
    s32 cost;
    f32 unk_08;
    s32 unk_0C;
    f32 width;
    f32 height;
} Fragment60QueueEntry;

typedef struct {
    f32 x, y, z;
    s32 pad[2];
} F60Ent;

typedef struct {
    f32 x;
    f32 z;
    s32 unk_08;
    s32 unk_0C;
    s32 item;
} Fragment60CollisionEntry;

typedef struct {
    f32 unk0;
    f32 unk4;
} Pair;

typedef struct {
    s32 pad;
    Pair pair;
} Local;

/* Function prototypes */
s32 func_86A00020(s32 arg0, void *camera);
s32 func_86A000DC(s32 arg0, SceneDirectionalLight *arg1);
s32 func_86A00144(s32 arg0, SceneDirectionalLight *arg1);
void StageState_ResetPoolsAndDefaults(void);
void func_86A003A8(void);
void func_86A004AC(void);
void func_86A004B4(void);
void func_86A012D4(void);
void StageCountdown_UpdateAndCheckExit(void);
void func_86A0167C(void);
void func_86A01C5C(void);
s32 func_86A01CC4(s32 arg0, s32 arg1);
void func_86A02A94(void);
void func_86A02A9C(void);
void func_86A036F4(void);
void func_86A03D0C(void);
void func_86A03DDC(f32 x, f32 z, f32 px, f32 pz, s32 kind);
s32 func_86A04100(void);
void func_86A041D8(void);
void func_86A05334(void);
void func_86A0533C(void);
s32 CollisionBounds_ContainsPoint(f32 point_x, f32 point_z);
s32 func_86A0585C(f32 arg0, f32 arg1);
s32 func_86A06650(s16 arg0, s16 arg1, s16 arg2);
s32 func_86A066F4(s16 arg0, s16 arg1);
s32 func_86A06740(s32 arg0, f32 arg1, f32 arg2);
void func_86A06BDC(s32 arg0);
void func_86A06C3C(void);
void func_86A06D04(void);
void func_86A06D88(void);
void func_86A06E0C(void);
void func_86A06E14(void);
void func_86A07124(void);
void func_86A07334(void);
void func_86A095A0(void);
void func_86A0B49C(void);
void func_86A0B5CC(s32 arg0);
void func_86A0B66C(void);
void func_86A0B7F0(s32 arg0);
void func_86A0B8A4(s32 arg0, s32 arg1);
void func_86A0B98C(void);
void func_86A0BB40(s32 arg0, s32 arg1);
void func_86A0C7B4(s32 arg0);
void func_86A0C8DC(s32 arg0);
s32 func_86A0C9AC(s32 arg0);
void func_86A0CED8(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3);


void func_86A01480(s32 arg0);
void func_86A03234(void);
void func_86A03B10(s32 arg0, s32 arg1);
s32 ItemQueue_TryPush(s32 player, s32 item);
s32 func_86A0405C(s32 arg0);
void func_86A046A4(void);
s32 func_86A04C04(s32 arg0);
s32 func_86A05344(f32 arg0, f32 arg1);
s32 PlayerBounds_ContainsPointExceptPlayer(s32 excluded_player, f32 point_x, f32 point_z);
s32 ItemBounds_ContainsRotatedOffset(s32 player, f32 point_x, f32 point_z);
s32 ItemBounds_ContainsPlayerPosition(s32 arg0, f32 arg1, f32 arg2, s32 arg3);
s32 func_86A05AAC(s32 arg0, f32 arg1, f32 arg2);
s32 ItemBounds_SumCostsAtPoint(f32 point_x, f32 point_z);
s32 ItemBounds_AnyContainsPoint(f32 point_x, f32 point_z);
void func_86A05DCC(void);
void func_86A0638C(s32 arg0, f32 arg1, f32 arg2);
void func_86A06400(s32 arg0, f32 arg1, f32 arg2);
void func_86A06474(s32 arg0);
void func_86A0B6F8(f32 arg0, f32 arg1, f32 arg2);
void func_86A0B7A0(void);
void func_86A0BA80(s32 arg0);
s32 func_86A0BD34(s32 player_index, f32 *stick_x, f32 *stick_y);
s32 func_86A0C9B4(s32 arg0, s32 arg1);
f32 func_86A0CF80(f32 *arg0, f32 *arg1, s32 arg2);


extern s32 D_86A0FD0C;
extern u8 D_86A11190;
extern u8 D_86A1AAD0;
extern u8 D_86A2DD40;
extern u8 D_86A40FA0;
extern unk_D_86A443F0 D_86A443F0;
extern s32 D_86A452B0;

#endif // _FRAGMENT60_H_
