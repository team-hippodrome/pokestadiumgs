#ifndef _FRAGMENT32_H_
#define _FRAGMENT32_H_

#include "global.h"


typedef struct { s32 unk0; char pad4[0xA]; s16 unkE; s16 unk10; u16 unk12; u16 unk14; s16 unk16; } Ent88308E38;

typedef struct {
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} Bounds_88305B30;

typedef struct {
    u8 unused[6];
    Bounds_88305B30 current;
    Bounds_88305B30 initial;
} State_88305B30;

typedef struct {
    s32 state;
    u8 unk_04;
    s8 progress;
    Bounds_88305B30 current;
    Bounds_88305B30 initial;
} unk_func_88305CA8;

typedef struct F32AnimState {
    /* 0x00 */ s8 frames;
    /* 0x01 */ u8 unk_01[7];
    /* 0x08 */ unk_func_88305CA8 nodes[4];
} F32AnimState; // size = 0x68

typedef struct unk_D_88308E38 {
    s32 unk_00;
    u8 unk_04;
    u8 unk_05[19];
} unk_D_88308E38;

typedef struct F32TextureSize {
    u16 width;
    u16 height;
} F32TextureSize;

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 unk4;
    u8 unk5;
} unk_func_8830780C;

typedef struct {
    s32 unk0;
    s32 unk4; // FAKE: unused second word; sizes the record so the two locals land at 0x50/0x48 (diff score 12 with plain s32 locals).
} unk_func_8830780C_pos;

typedef struct unk_D_88308ED0 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0xA];
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18[8];
} unk_D_88308ED0; // size = 0x20

typedef struct {
    u8 pad0[0xA];
    s16 unk_0A;
    u16 unk_0C;
    u8 unk_0E;
} Struct_88307FB0;

typedef struct unk_func_88308530 {
    /* 0x0 */ u16 width;
    /* 0x2 */ u16 height;
    /* 0x4 */ u8 format;
    /* 0x5 */ u8 size;
} unk_func_88308530;


/* Function prototypes */
void func_88300020(s32 arg0, s32 arg1);
void func_88300054(s16 arg0, u8 arg1, u8 arg2);
void func_88300230(u16 species);
void func_883002B8(void);
void func_88300304(void);
s32 func_88300550(void);
void func_88300640(void);
void func_8830088C(void);
void func_8830099C(void);
s32 func_88300A78(void);
void func_88300B48(void);
void func_88304E60(void);
void func_88304F5C(void);
void func_88305020(void);
void func_883051E4(s32 arg0, s32 arg1);
s32 func_883059F0(s32 arg0, s32 arg1);
void func_88305B30(State_88305B30 *arg0, s16 arg1, s16 arg2, u16 arg3, u16 arg4);
s32 func_8830602C(void);
void func_8830639C(void);
void func_88306B24(void);
s32 func_88306D00(u16 *arg0, u16 *arg1);
s32 func_88306D6C(u16 *arg0, u16 *arg1);
s32 func_88306DAC(u16 *arg0, u16 *arg1);
void func_88306E18(s32 arg0);
void func_88306E90(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, s8 arg5);
void func_88307294(void);
void func_88307468(void);
void func_88307DE8(void);
void func_88308080(void);
u8 func_883083C8(u8 *arg0);
u8 func_88308464(const u8 *arg0);


void func_8830032C(s32 arg0);
void func_883004E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8830058C(u8 value);
void func_883005B8(s32 arg0);
void func_88300AC4(u16 arg0);
void func_88301C00(s32 arg0);
void func_88305CA8(void);
s32 func_8830609C(void);
void func_8830610C(s16 x, s16 y, u16 width, u16 height);
void func_88306404(s32 arg0);
void func_88306430(void);
void func_883064C8(s32 arg0);
void func_883067C4(s32 arg0);
void func_88306F90(void);
void func_8830700C(void);
void func_883074E4(s32 arg0, s16 arg1, s16 arg2, u16 arg3);
s32 func_88307BCC(s32 arg0, u8 arg1);
void func_88307DA4(void);
s32 func_88307F28(void);
void func_88308530(s32 x, s32 y, s32 code);
void func_8830865C(s32 x, s32 y, s32 align, s8 *str);


extern s32 D_88308948[5];

/* Accessed through D_88308DF0 in fragment pokedex; fields are the offsets those accesses use. */
typedef struct unk_D_88308DF0 {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ char unk_02[0x1A];
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ char unk_20[0x8];
    /* 0x28 */ u16 unk_28;
} unk_D_88308DF0;
extern unk_D_88308DF0 *D_88308DF0;

extern void **D_88601898;
extern u8 *D_88601890;
#endif // _FRAGMENT32_H_
