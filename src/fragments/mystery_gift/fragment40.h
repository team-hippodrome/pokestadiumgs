#ifndef _FRAGMENT40_H_
#define _FRAGMENT40_H_

#include "global.h"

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

/* Function prototypes */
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


void func_88B003B0(s32 arg0);
void func_88B010A0(f32 arg0, s32 arg1);
void func_88B01824(s32 x, s32 y, s32 width, s32 height);
void func_88B01FE0(s32 arg0);
void func_88B03B78(s32 arg0);
s32 func_88B04380(u8 arg0);
s32 func_88B048C4(void);
s32 func_88B04A08(u16 arg0);
s32 func_88B04ADC(u16 arg0);
s32 func_88B04C38(u16 arg0);
s32 func_88B0552C(u16 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Accessed through D_88B05F60 in fragment mystery_gift; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88B05F60 {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ char unk_01[0x1];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ char unk_0C[0x10];
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ char unk_1E[0xA];
    /* 0x28 */ u16 unk_28;
    /* 0x2A */ char unk_2A[0x216];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ u8 unk_24C;
    /* 0x24D */ char unk_24D[0x203];
    /* 0x450 */ void *unk_450;
    /* 0x454 */ s32 unk_454;
    /* 0x458 */ s32 unk_458;
    /* 0x45C */ s16 unk_45C;
    /* 0x45E */ char unk_45E[0x2];
    /* 0x460 */ s32 unk_460;
    /* 0x464 */ s32 unk_464;
    /* 0x468 */ s32 unk_468;
    /* 0x46C */ s8 unk_46C;
    /* 0x46D */ s8 unk_46D;
    /* 0x46E */ s8 unk_46E;
    /* 0x46F */ s8 unk_46F;
} unk_D_88B05F60;
extern unk_D_88B05F60 *D_88B05F60;

#endif // _FRAGMENT40_H_
