#ifndef _FRAGMENT30_H_
#define _FRAGMENT30_H_

#include "global.h"
#include "fragment30_globals.h"

typedef struct unk_func_881000B8 {
    s16 unk_00;
    s16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
} unk_func_881000B8;

typedef struct Unk881024F8 {
    u8 unk00[4];
    u8 unk04; u8 unk05; u8 unk06; u8 unk07;
    s8 unk08; u8 unk09; u8 pad0A[2];
    s32 unk0C; s32 unk10;
    u8 unk14; u8 unk15; u8 unk16; u8 pad17;
    s32 unk18; s32 unk1C; s32 unk20; s32 unk24;
    u8 pad28[0x10];
    u8 unk38[0xC];
} Unk881024F8;

typedef struct {
    s32 enabled;
    u8 *flags;
} unk_func_881035C0;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u16 count;
    /* 0x06 */ s16 cursor;
    /* 0x08 */ u8 unk_08[8];
} unk_D_88104EA0_list; // size = 0x10

typedef struct {
    /* 0x00 */ u8 unk_00[16];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[19];
    /* 0x24 */ u8 unk_24;
} unk_D_88A01C30;


/* Function prototypes */
void func_881000B8(void);
void func_88100C80(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, u8 *arg5);
void func_881014E4(f32 arg0);
void func_881015A8(u32 texture, s32 clipX, s32 clipY, s32 clipWidth, s32 clipHeight);
void func_88102234(void);
void func_88102338(void);
void func_881023CC(void);
s32 func_88102F60(void);
void func_88103058(void);
void func_88103080(void);
void func_881030BC(void);
void func_881030F4(void);
void func_881033FC(void);
s32 func_881035C0(u8 arg0);
void func_881038A0(void);
s32 func_88103A64(void);
void func_88103B90(void);
void func_88103BB8(void);
void func_88103CAC(void);
void func_88103CE0(void);
void func_88103DC8(void);
s32 func_88104730(u8 arg0);


void func_8810009C(s32 arg0, s32 arg1);
void func_88100264(void);
void func_88101184(s32 center_x, s32 center_y, s32 texture, f32 scale);
void func_8810179C(s32 arg0);
void func_88104214(void);

/* Accessed through D_88104E90 in fragment pokemon_lab; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88104E90 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ char unk_12[0x8];
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ char unk_1C[0x10];
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ char unk_2E[0x8A];
    /* 0xB8 */ void *unk_B8;
    /* 0xBC */ void *unk_BC;
    /* 0xC0 */ void *unk_C0;
    /* 0xC4 */ char unk_C4[0x3];
    /* 0xC7 */ u8 unk_C7;
    /* 0xC8 */ s32 unk_C8;
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ u8 unk_D0;
    /* 0xD1 */ s8 unk_D1;
    /* 0xD2 */ s8 unk_D2;
    /* 0xD3 */ s8 unk_D3;
} unk_D_88104E90;
extern unk_D_88104E90 *D_88104E90;

#endif // _FRAGMENT30_H_
