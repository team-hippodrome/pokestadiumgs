#ifndef _FRAGMENT78_H_
#define _FRAGMENT78_H_

#include "global.h"


typedef union {
    s32 words[9];
    struct {
        u16 geometry[4];
        s16 selected;
        u16 last;
        s8 digits[8];
        s32 value;
    } numeric;
} F78EditorState;


/* Function prototypes */
void func_8F9000D0(void);
void func_8F900200(u8 *arg0, s32 arg1);
void func_8F900574(void);
void func_8F900594(void);
void func_8F9005B4(void);
s32 func_8F900690(void);
s32 func_8F90083C(void);
s32 func_8F900968(s32 arg0);
s32 func_8F9009E8(void);
s32 func_8F900F14(void);
s32 func_8F901078(void);
void func_8F90132C(void);
s32 fragment78_main(s32 arg0, s32 arg1);


void func_8F900020(s32 arg0, s32 arg1, s32 arg2);
void func_8F900284(void);
s32 func_8F9008D0(s32 arg0);
u16 func_8F900A6C(s32 arg0);
void func_8F9013E4(s32 arg0);

#endif // _FRAGMENT78_H_
