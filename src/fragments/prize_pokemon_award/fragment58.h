#ifndef _FRAGMENT58_H_
#define _FRAGMENT58_H_

#include "global.h"

typedef struct {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Fragment58State;

typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 frame;
    /* 0x10 */ s32 cameraMode;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x18];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x24];
    /* 0x5C */ f32 cameraPos[2];
    /* 0x64 */ f32 cameraAt[3];
    /* 0x70 */ f32 perspNear;
    /* 0x74 */ f32 perspFar;
    /* 0x78 */ u8 colorA[4];
    /* 0x7C */ u8 unk_7C[0x10];
    /* 0x8C */ u8 colorB[4];
} Fragment58State188;

typedef struct { s32 w[17]; } Func834006A8Entry;

typedef struct { s32 w[8]; } F58Blob;

typedef struct { u8 unk_00[0x4C]; f32 x; f32 y; f32 z; } F58Pos;

typedef struct { u8 unk_00[0x10]; u8 c[8]; f32 unk_18; u8 unk_1C[4]; f32 unk_20; f32 unk_24; f32 unk_28; } F58Sub;

typedef struct { u8 unk_00[0x10]; f32 unk_10; f32 unk_14; f32 unk_18; u8 unk_1C[4]; F58Sub *unk_20; } F58Obj;

typedef struct {
    u8 color[4];
    u8 unk_04[0x10];
} unk_83401E64_Palette;

typedef struct {
    u8 unk_00[0x20];
    s32 select;
    s32 palette;
    u8 unk_28[0x48];
    f32 unk_70;
    f32 unk_74;
    unk_83401E64_Palette palettes[3];
} unk_83401E64_State;

typedef struct {
    s32 unk00[16];
} Fragment58NodePair;

typedef struct {
    s32 unk00[41];
} Fragment58StageRecord;

/* Function prototypes */
s32 func_83400020(s32 arg0, s32 arg1);
void func_8340010C(Fragment58State *arg0);
s32 func_834006A8(s32 arg0, u8 *arg1);
s32 func_83400A64(s32 arg0, u8 *arg1);
s32 func_83400AFC(s32 arg0, u8 *arg1);
void func_83400B98(void);
void func_8340135C(Fragment58State *arg0);
s32 func_83401454(Fragment58State *arg0);
void func_8340156C(void);
void func_83401904(void);
void func_83401AAC(void);
void func_83401E64(void);
void func_834022F8(void);
void func_8340295C(void);
void func_83402A24(void);
void func_83402B08(void);
void func_83402B10(void);
void func_83402C80(void);
void func_83402D00(void);
void func_83402DA8(void);
void func_83402F08(void);
void func_834034CC(void);
s32 func_83403560(s32 arg0, s16 *arg1);


void func_83400038(s32 arg0);
void func_83400EA4(s32 arg0);
s32 func_83402FE8(s32 arg0);


extern Fragment58State188 D_83404188;
extern Fragment58NodePair D_83404848;

/* Accessed through D_83404164 in fragment prize_pokemon_award; fields are the offsets those accesses use. */
typedef struct unk_D_83404164 {
    /* 0x00 */ char unk_00[0x2D4];
    /* 0x2D4 */ void *unk_2D4;
    /* 0x2D8 */ char unk_2D8[0x380];
    /* 0x658 */ s16 unk_658;
} unk_D_83404164;
extern unk_D_83404164 *D_83404164;

#endif // _FRAGMENT58_H_
