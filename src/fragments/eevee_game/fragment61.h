#ifndef _FRAGMENT61_H_
#define _FRAGMENT61_H_

#include "global.h"
#include "geo.h"

typedef struct {
    u8 unk_00[0x14];
    f32 vel[4][2];
    u8 unk_34[0x48 - 0x34];
    f32 mag[4];
    f32 angle[4];
    s32 mode;
    s32 all;
    u8 unk_70[0x4B4 - 0x70];
} Blob86B007D0;

typedef struct {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ u8 unk_004[0x34 - 0x04];
    /* 0x034 */ s32 panelMode[4];
    /* 0x044 */ u8 unk_044[0xF8 - 0x44];
    /* 0x0F8 */ f32 phase;
    /* 0x0FC */ u8 unk_0FC[0x17C - 0xFC];
    /* 0x17C */ s32 targetCount[4];
    /* 0x18C */ s32 count[4];
    /* 0x19C */ s32 unk_19C;
    /* 0x1A0 */ s32 countDone;
    /* 0x1A4 */ u8 unk_1A4[0x274 - 0x1A4];
    /* 0x274 */ s32 panelArg[4];
    /* 0x284 */ s32 timer;
    /* 0x288 */ u8 unk_288[0x35C - 0x288];
    /* 0x35C */ s32 unk_35C;
    /* 0x360 */ u8 unk_360[0x4B4 - 0x360];
} State86B17A78;

typedef struct { s32 unk00; Vec3f unk04; u8 pad10[2]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u8 pad16[2]; } Unk86B_18;

typedef struct { u8 pad0[0x54]; Vec3f unk54; u8 pad60[0x12C]; } Unk86B_18C;

typedef struct { u8 pad0[0x14]; Unk86B_18C *unk14; Unk86B_18 *unk18; } Unk86B181F0;

typedef struct { f32 x, y, z, w; } V16;

typedef struct { s32 w; } F61Col4;

typedef struct {
    s32 x[10];
} Rec40;

/* Function prototypes */
s32 func_86B00020(s32 arg0, void *camera);
s32 func_86B000F0(s32 arg0, SceneDirectionalLight *arg1);
s32 func_86B00158(s32 arg0, SceneDirectionalLight *arg1);
s32 func_86B001C4(s32 arg0, s32 arg1);
void func_86B007D0(void);
void func_86B00994(void);
void func_86B00994_padding(void);
void func_86B00A3C(void);
void func_86B014E8(void);
void func_86B01A94(void);
void func_86B02180(void);
s32 func_86B021E8(s32 arg0, void *arg1);
void func_86B03628(void);
void func_86B04870(void);
void func_86B05194(void);
void func_86B05428(void);
void func_86B05484(f32 arg0, f32 arg1, f32 arg2, s32 arg3);
s32 func_86B05548(s32 *arg0);
s32 func_86B05610(f32 arg0);
void func_86B057B0(void);
s16 func_86B07D58(f32 arg0, f32 arg1);
void func_86B07D94(s32 arg0, s32 arg1);
s16 func_86B07FB0(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
s32 func_86B08088(s16 arg0, s16 arg1);
f32 func_86B080D4(f32 arg0, f32 arg1);
f32 func_86B08120(f32 arg0, f32 arg1);
void func_86B081B4(void);
void func_86B08978(void);
void func_86B08B74(void);
void func_86B08CEC(void);
void func_86B08CF4(void);
void func_86B08E08(void);
void func_86B08E10(void);
void func_86B08F18(void);
void func_86B08F20(void);
void func_86B09378(void);
void func_86B09380(void);
void func_86B09478(void);
void func_86B09480(void);
void func_86B0952C(void);
void func_86B095B4(s32 arg0, Gfx *arg1);
void func_86B09834(void);
void func_86B0990C(void);
void func_86B0B04C(void);
void func_86B0B500(void);
void func_86B0B6CC(s32 arg0, s32 arg1);
void func_86B0B9A0(void);
void func_86B0BA28(s32 arg0, s32 arg1);
void func_86B0BB24(s32 arg0);


void func_86B01720(s32 arg0);
s32 func_86B023FC(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
s32 func_86B03228(s32 arg0, s32 arg1);
s32 func_86B0355C(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
void func_86B04500(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_86B04970(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6);
void func_86B052BC(s32 arg0);
f32 func_86B05738(f32 arg0);
void func_86B08214(void);
void D_86B0B600(void);
void func_86B0B608(s32 arg0);
void func_86B0B7B4(void);
s32 func_86B0BF2C(u8 *arg0);
void func_86B0CB1C(s32 arg0);


extern s32 D_86B0D160;
extern s32 D_86B0E188;
extern s32 D_86B0E194;
extern s32 D_86B0E198;
extern u8 D_86B0E1A8;
extern u8 D_86B0E7F8;
extern u8 D_86B0E9A0;
extern u8 D_86B0EE60;
extern u8 D_86B12AD0;
extern u8 D_86B13A68;
extern S1_unk_D_86002F58_004_000 D_86B16DA0[];
extern S1_unk_D_86002F58_004_000 D_86B17340[];
extern u8 D_86B17F30;

/* Accessed through D_86B181C0 in fragment eevee_game; fields are the offsets those accesses use. */
typedef struct EeveeMainState {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 nextState;
    /* 0x08 */ void *scene; // process_geo_layout(D_86B0D9A8)
    /* 0x0C */ void *session; // the Mini-Game Park session (players at 0x2180..)
    /* 0x10 */ char unk_10[0x8];
    /* 0x18 */ s32 result; // func_86B021E8's return value
} EeveeMainState;
extern EeveeMainState *D_86B181C0;

/* Accessed through D_86B1817C in fragment eevee_game; fields are the offsets those accesses use. */
typedef struct unk_D_86B1817C {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
} unk_D_86B1817C;
extern unk_D_86B1817C *D_86B1817C;

#endif // _FRAGMENT61_H_
