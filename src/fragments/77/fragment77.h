#ifndef _FRAGMENT77_H_
#define _FRAGMENT77_H_

#include "global.h"

#ifdef VERSION_US

typedef union {
    u16 halfwords[18];
    s32 words[9];
    s8 bytes[36];
    struct {
        u16 geometry[4];
        s16 selected;
        u16 last;
        s8 digits[8];
        s32 value;
    } numeric;
    struct {
        u16 fields[6];
        s16 cursor;
        s8 buffer[18];
        u16 capacity;
    } text;
} F77EditorState;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_8F8006B0(void);
void func_8F800924(void);
void func_8F800E50(void);
void func_8F800F7C(void);
void func_8F8010E4(void);
void func_8F8014E4(void);
void func_8F8015A8(void);
void func_8F801988(void);
void func_8F801F44(void);
s32 func_8F801FC4(void);
s32 func_8F8021E8(void);
void func_8F8022B4(void);
void func_8F802324(u8 character);
s32 func_8F802670(void);
void func_8F8026DC(void);
s32 func_8F8027C4(void);
s32 func_8F80299C(void);
void func_8F802A68(void);
s32 func_8F802B40(void);
s32 func_8F802D0C(void);
s32 func_8F802DD8(void);
s32 func_8F802ECC(void);
void func_8F803130(void);
s32 fragment77_main(s32 arg0, s32 arg1);
#endif

#endif // _FRAGMENT77_H_
