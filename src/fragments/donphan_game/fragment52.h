#ifndef _FRAGMENT52_H_
#define _FRAGMENT52_H_

#include "global.h"
#include "geo.h"

typedef struct {
    u8 pad[0x18];
    f32 unk_18;
    u8 pad_1C[0x2C];
    f32 unk_48;
} unk_func_864013A8;

typedef struct {
    f32 unk_00;
} unk_D_86416C00;

struct Func86405CB4State {
    u8 pad0[0xCDFC];
    s32 unk_CDFC;
    u8 pad1[0xCEAC - 0xCE00];
    s32 unk_CEAC;
};

typedef struct unk_func_86407290_1 {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
} unk_func_86407290_1;

typedef struct unk_func_86407290 {
    u8 unk_00[20];
    unk_func_86407290_1 unk_14;
    unk_func_86407290_1 unk_20;
    unk_func_86407290_1 unk_2C;
    unk_func_86407290_1 unk_38;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
    f32 unk_50;
    f32 unk_54;
    f32 unk_58;
    s32 unk_5C;
    s32 unk_60;
    // Last frame applied by func_864073B0.
    u16 unk_64;
} unk_func_86407290;

typedef struct {
    Vec3f cur0;
    Vec3f cur1;
    Vec3f from;
    Vec3f unk38;
    Vec3f to;
    Vec3f unk50;
    s32 f5C;
    s32 f60;
} POSE;

typedef struct unk_func_864079AC {
    u8 unk_00[0xC];
    u32 unk_0C_flag : 1;
} unk_func_864079AC;

typedef struct F52Group {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 rest[0x10];
} F52Group;

typedef struct F52RelatedState {
    u8 pad00[0x20];
    /* 0x20 */ s32 state20;
} F52RelatedState;

typedef struct F52Item {
    u8 pad00[0x20];
    /* 0x20 */ F52RelatedState* related;
    u8 pad24[0x1C];
    /* 0x40 */ s16 angles[3];
    u8 pad46[2];
    /* 0x48 */ f32 position[3];
    /* 0x54 */ f32 scale[3];
    u8 pad60[0x12C];
} F52Item;

typedef struct F52State {
    u8 pad00[0x7B0];
    /* 0x07B0 */ void* graph;
    u8 pad7B4[0xA754];
    /* 0xAF08 */ F52Group group;
    /* 0xAF1C */ F52Item items[4];
    /* 0xB54C */ Gfx* displayList;
} F52State;

typedef struct F52Node {
    u8 pad00[0x14];
    /* 0x14 */ F52Item* source;
    u8 pad18[8];
    /* 0x20 */ s16 angle;
    u8 pad22[2];
    /* 0x24 */ f32 position[3];
    /* 0x30 */ f32 scale[3];
} F52Node;

typedef struct { u8 pad[0xCEB8]; s32 a,b,c,d; } BE0State;

typedef struct unk_func_86409280_item {
    /* 0x000 */ u8 unk_000[0x38];
    /* 0x038 */ void *unk_038;
    /* 0x03C */ u8 unk_03C[0x150];
} unk_func_86409280_item;

typedef struct unk_func_86409280_record {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
} unk_func_86409280_record;

typedef struct unk_func_86409280 {
    /* 0x0000 */ u8 unk_0000[0x14];
    /* 0x0014 */ unk_func_86409280_item unk_0014[12];
    /* 0x12A4 */ unk_func_86409280_record unk_12A4[12];
    /* 0x1364 */ s32 unk_1364;
} unk_func_86409280;

/* Function prototypes */
void func_86400020(void);
s32 func_86400114(void *arg0, f32 arg1, void *arg2, void *arg3, void *arg4, f32 *arg5);
s32 func_864001E0(f32 *arg0, f32 arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5);
void func_864002CC(void);
void func_864004B4(s32 arg0, s32 arg1);
void func_864007B8(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
void func_86400804(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, s32 arg7);
void func_864009D4(void);
void func_864012A0_padding(void);
void func_864013A8(u8 *arg0, unk_func_864013A8 *arg1, u8 *arg2);
void func_86401550(void);
void func_864018B0(u8 *arg0, u8 *arg1);
void func_86401920(void *arg0, void *arg1);
void func_86401D1C(void);
void func_86401DBC(void *arg0, void *arg1, f32 arg2);
s32 func_86401F60(void *arg0);
void func_86402304(u8 *arg0);
s32 func_864028B8(u8 *arg0, u8 *arg1, u16 *arg2);
void func_86402A2C(u8 *arg0);
void func_86402B1C(u8 *arg0, u16 arg1);
void func_864033AC(void);
void func_86403550(u8 *arg0);
f32 func_8640377C(void *arg0, void *arg1);
s32 func_864037C0(void *arg0, u8 *arg1, f32 arg2, f32 *arg3, f32 *arg4, void *arg5, f32 arg6);
f32 func_86403B3C(u8 *arg0, void *arg1, f32 arg2, f32 *arg3, void *arg4);
s32 func_86403CB4();
u16 func_86403F5C(u8 *arg0);
f32 func_86404724(void);
s32 func_86404824(u8 *arg0);
void func_86404A0C(u8 *arg0);
void func_86404D48(u8 *arg0, u8 *arg1);
void func_86405138(void);
void func_86405778(void);
void func_864057E0(void);
void func_86405BEC(void);
void func_86405CB4(void);
void func_86405E08(void);
void func_86405EA4(void);
s32 func_8640633C(void);
void func_864064DC(void);
void func_86406544(void);
void func_864066B4(void);
void func_86406710(void);
void func_864068A4(void);
void func_864069DC(void);
s32 func_86406CF8(s32 arg0, s32 arg1);
void func_86407034(void);
void func_8640708C(void);
s32 func_864073B0(s32 arg0, void *arg1);
void func_864079AC(void);
void func_86407A54(void);
void func_86407AA0(void);
void func_86407B54(void);
void func_86407BF0(s32 kind, s32 unused);
void func_86407CE0(s32 kind, F52Node* node);
void func_86407E00(u8 *arg0, f32 arg1, f32 arg2);
void func_86407E2C(u8 *arg0, f32 arg1, f32 arg2, s32 arg3);
void func_86407E58(u8 *arg0);
void func_86408048(void);
void func_864080A0(void);
void func_86408148(void);
void func_864081E8(void);
void func_8640826C(void);
void func_864082A8(void);
void func_86408BE0(void);
void func_86408C1C(void);
void func_86408D00(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
void func_86408F84(s32 arg0, s32 arg1);


void func_86400028(void);
s32 func_86403CDC(void *arg0, void *arg1, f32 arg2);
void func_86404D8C(void);
void func_8640533C(void);
void func_864055CC(void);
void func_86405F28(void);
void func_86406660(s32 arg0);
void func_86406C6C(void);
void func_86406EF0(void);
void func_86407290(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);
void func_86407330(f32 a, f32 b, f32 c, f32 d, f32 e, f32 g);
void func_86408CA0(s32 arg0, s32 arg1);
void func_86408D4C(void);


extern u8 D_86409C70[];

extern unk_D_86416C00 *D_86416C00;
#endif // _FRAGMENT52_H_
