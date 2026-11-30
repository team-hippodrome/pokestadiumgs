#ifndef _44300_H_
#define _44300_H_

#include "global.h"

#ifdef VERSION_US

typedef struct PokeIconSlot44300 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0x12];
    /* 0x18 */ u8 *image; // color image from func_800071A4
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
} PokeIconSlot44300; // size = 0x24

typedef struct PokeIconList44300 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 count;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ PokeIconSlot44300 *slots;
    /* 0x10 */ u8 *depth; // shared depth image, made when arg0 is not NULL
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} PokeIconList44300; // size = 0x1C

typedef struct { u32 words[3]; } CopyValue_80043AEC;

typedef struct {
    u8 unused[8];
    CopyValue_80043AEC value;
    u8 tail[0x10];
} CopyRow_80043AEC;

typedef struct {
    u8 unused[2];
    s16 count;
    u8 pad[8];
    CopyRow_80043AEC *rows;
} CopyState_80043AEC;

typedef struct { u8 pad0[2]; s16 count; u8 pad4[8]; u8 *base; } Func80043BD4State;

typedef struct { s32 x, y, z; } IconVector44300;

typedef union { s32 word; s8 bytes[4]; } Adj44300;

typedef struct unk_func_80044144 {
    u16 unk_00;
    u8 unk_02[34];
} unk_func_80044144;

typedef struct unk_func_80044144_arg0 {
    u8 unk_00[2];
    s16 unk_02;
    u8 unk_04[8];
    unk_func_80044144* unk_0C;
} unk_func_80044144_arg0;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_80043714(void *arg0, s32 arg1, s32 arg2);
PokeIconList44300 * func_800437B4(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80043950(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80043A0C(void* arg0, void* arg1, s32 arg2);
void func_80043A30(void* arg0, void* arg1, s32 arg2);
s32 func_80043AA0(void *arg0, s32 arg1, s16 arg2);
s32 func_80043B48(void *arg0, s32 arg1, f32 arg2);
s32 func_80043B8C(void *arg0, s32 arg1, u16 arg2);
s32 func_80043BD4(Func80043BD4State *arg0, s32 arg1, s32 arg2);
void func_80043C14(PokeIconList44300 *arg0, s32 arg1);
s32 func_80043E70(u8 *arg0, s32 arg1);
s32 func_80044144(unk_func_80044144_arg0* arg0);
s32 func_8004418C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#endif

#endif // _44300_H_
