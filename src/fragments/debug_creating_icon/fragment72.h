#ifndef _FRAGMENT72_H_
#define _FRAGMENT72_H_

#include "global.h"


typedef struct Fragment72PlaybackResources {
    u16 *iconList; // render list from PokeIcon_CreateRenderList
    void *image;   // color image from GfxImage_Allocate
} Fragment72PlaybackResources;

typedef struct Fragment72Pair {
    s16 unk_00;
    s16 unk_02;
} Fragment72Pair;

typedef struct Fragment72State {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ void *unk_08[1];
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ Fragment72PlaybackResources playback[1];
    /* 0x18 */ u8 unk_18[0x24];
    /* 0x3C */ s16 unk_3C[1];
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ Fragment72Pair pairs[2];
} Fragment72State; // size = 0x48

typedef struct Fragment72RuntimeBlock {
    u8 pad_00[2];
    s16 unk_02;
    s16 unk_04;
    u8 pad_06[2];
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
} Fragment72RuntimeBlock;


/* Function prototypes */
void func_8F400020(void);
void func_8F400198(void);
void func_8F4009A4(void);
u16 func_8F400A8C(u16* image, u16 stride);
void func_8F400B88(u16* dest, u16* image);
void func_8F400C08(s32 arg0, s32 arg1);
void func_8F400C58(void);
void func_8F400DE8(void);
void func_8F400E74(s32 arg0, s32 arg1, s32 arg2);
void func_8F401464(void);
void func_8F401750(void);
void func_8F401828(void);
void func_8F401918(s32 arg0);
s32 func_8F401A08(s16 *arg0);
s32 func_8F401B74(s32 arg0);
s32 func_8F401BC4(s32 arg0);
s32 func_8F401C30(s32 arg0);
void func_8F401D88(void);
s32 fragment72_main(s32 arg0, s32 arg1);


void func_8F4001CC(void);
void func_8F400EE0(s32 arg0, s32 arg1);
void func_8F4015FC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/* Accessed through D_8F4020CC in fragment debug_creating_icon; fields are the offsets those accesses use. */
typedef struct unk_D_8F4020CC {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ char unk_14[0x8];
    /* 0x1C */ void *unk_1C;
} unk_D_8F4020CC;
extern unk_D_8F4020CC *D_8F4020CC;

/* Accessed through D_8F4020D4 in fragment debug_creating_icon; fields are the offsets those accesses use. */
typedef struct unk_D_8F4020D4 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ void *unk_08;
} unk_D_8F4020D4;
extern unk_D_8F4020D4 *D_8F4020D4;

#endif // _FRAGMENT72_H_
