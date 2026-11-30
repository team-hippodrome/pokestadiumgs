#ifndef _FRAGMENT40_H_
#define _FRAGMENT40_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} Func88B00288Rect;

typedef struct {
    u8 unk0[2];
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 pad06;
    u32 unk8;
    u16 unkC;
} Func88B003B0State;

typedef float S1_MtxF_t[4][4];

typedef union {
    S1_MtxF_t mf;
    struct {
        float xx, yx, zx, wx,
              xy, yy, zy, wy,
              xz, yz, zz, wz,
              xw, yw, zw, ww;
    };
} S1_MtxF;

typedef struct {
    u16 unk_0;
    u16 unk_2;
} Unk4;

typedef struct Entry16 {
    u8 data[16];
} Entry16;

typedef struct {
    u8 pad[0x3EA];
    u8 count;
    u8 unk_3EB;
    Entry16 entries[100];
} EntryList_88B04FB0;

typedef struct {
    /* 0x00 */ u8 count;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 entries[50][0x14];
} DeckList_88B052B0;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_88B00020(s16 arg0);
void func_88B00288(Func88B00288Rect *arg0, Func88B00288Rect *arg1, s32 arg2);
void func_88B00690(s16 *arg0);
void func_88B00700(s16 *arg0);
void func_88B007A0(void);
void func_88B01438(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, u8 *arg5);
void func_88B01A60(u8 *tex, s32 left, s32 top, s32 width, s32 height);
void func_88B01C54(u8 *tex0, u8 *tex1, s32 left, s32 top, s32 width, s32 height);
void func_88B038E8(void);
void func_88B039E4(void);
void func_88B03A70(void);
s32 fragment40_main(s32 arg0, s32 arg1);
void func_88B04170(void *arg0, s8 *arg1, s32 arg2);
s32 func_88B041C4(u8 *arg0);
void func_88B043B8(u8 arg0);
void * func_88B043EC(u8 arg0);
s32 func_88B04468(void);
s32 func_88B0449C(void);
s32 func_88B04698(void);
s32 func_88B046F0(void);
void func_88B04724(void);
s32 func_88B04950(void);
void func_88B04F70(s8 *arg0, u16 arg1);
void func_88B04FB0(u16 arg0);
void func_88B052B0(u16 arg0);
void func_88B05494(u16 arg0);
void func_88B05650(s16 *arg0);
#endif

#endif // _FRAGMENT40_H_
