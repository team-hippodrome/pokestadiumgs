#ifndef _FRAGMENT39_H_
#define _FRAGMENT39_H_

#include "global.h"


typedef struct Unk88A00248Slots {
    /* 0x0 */ u8 **slots;
    /* 0x4 */ u8 count;
    /* 0x5 */ u8 count2;
    /* 0x6 */ u8 capacity;
} Unk88A00248Slots; // size = 0x8

typedef struct Unk88A00248Rec {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 arg;
    /* 0x08 */ u8 index;
    /* 0x0C */ Unk88A00248Slots sub;
} Unk88A00248Rec; // size = 0x14

typedef struct Unk88A00248Buf {
    /* 0x0 */ void *buf;
    /* 0x4 */ u8 capacity;
    /* 0x5 */ u8 unk5;
    /* 0x6 */ u8 unk6;
} Unk88A00248Buf; // size = 0x8

typedef struct Unk88A00248Slot {
    /* 0x00 */ Unk88A00248Rec *owner;
    /* 0x04 */ u8 index;
    /* 0x08 */ s32 flag;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ Unk88A00248Buf sub;
} Unk88A00248Slot; // size = 0x18

typedef struct Unk88A00248Entry {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s8 unk4;
    /* 0x05 */ u8 unk5[US_JP(0x5B, 0x57)];
} Unk88A00248Entry; // size = 0x60


/* Function prototypes */
void func_88A00248(void *pool, Unk88A00248Rec **arg1, Unk88A00248Slot **arg2, Unk88A00248Entry **arg3, u8 n, u8 arg5);
void func_88A0057C(void);
u8 * func_88A00710(s32 arg0, s16 arg1);
u8 func_88A007BC(s32 arg0);
s32 func_88A0083C(u8 *arg0);
void func_88A00938(u8 *arg0);


void func_88A00B44(u8 *arg0, u8 *arg1);
void func_88A00D0C(s32 arg0);
s32 func_88A00FD4(u8 arg0);
s32 func_88A01018(u8 arg0);
void func_88A013E8(s32 arg0, s8 arg1);
void func_88A014C8(s32 arg0, u8 arg1, s8 arg2);
void func_88A015A0(s32 arg0);
void func_88A01990(void);

#endif // _FRAGMENT39_H_
