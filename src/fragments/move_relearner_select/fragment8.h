#ifndef _FRAGMENT8_H_
#define _FRAGMENT8_H_

#include "global.h"


typedef struct { u8 b[US_JP(0x58, 0x54)]; } MonRec58;

typedef struct unk_func_82F01958 {
    u8 unk_000[US_JP(3791, 3767)];
    u8 unk_ECF;
    u8 unk_ED0[16];
} unk_func_82F01958;

typedef struct {
    s32 unk_00[US_JP(0x16, 0x15)];
} unk_func_82F01A5C;


/* Function prototypes */
s32 func_82F00020(u32 arg0);
s32 func_82F00460(u8 *arg0);
void func_82F00580(u8 *arg0);
void func_82F005F8(void *arg0, s32 arg1);
void func_82F00644(void *arg0, s32 arg1);
void func_82F00670(void *arg0, s32 arg1);
void func_82F0069C(void *arg0, s32 arg1);
void func_82F006C8(void *arg0, s32 arg1);
void func_82F006F4(void *arg0);
void func_82F00730(void *arg0, s32 arg1);
void func_82F00788(void *arg0);
void func_82F007C0(void *arg0, s32 arg1);
void func_82F00818(s32 arg0, s32 arg1, s32 arg2);
void func_82F00860(s32 arg0, void *arg1, void *arg2);
void func_82F00A3C(void *arg0, s32 arg1);
void func_82F00B28(void *arg0, s32 arg1);
u8 * func_82F00C2C(u8 *pokemon);
void func_82F00CF4(s32 arg0, u8 *arg1, s16 *arg2);
void func_82F01220(void *arg0, s32 arg1);
void func_82F012AC(s32 arg0, u8 *arg1, s16 *arg2);
void func_82F01958(void *arg0, void *arg1, s16 *arg2);
void func_82F019CC(void *arg0, void *arg1, s16 *arg2);
s32 func_82F01A5C(void *arg0);
void func_82F01D38(s32 arg0);
s32 fragment8_main(s32 arg0, s32 arg1);


void func_82F01658(s32 x, s32 y, s32 arg2, f32 arg3);
s32 func_82F01BAC(void *arg0, s32 arg1, void *arg2);
void func_82F01D74(s32 arg0, s32 arg1);
void func_82F01DC4(s32 arg0, s32 arg1);
void func_82F01EC8(s32 arg0, s32 arg1);

#endif // _FRAGMENT8_H_
