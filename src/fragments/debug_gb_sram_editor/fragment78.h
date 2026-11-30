#ifndef _FRAGMENT78_H_
#define _FRAGMENT78_H_

#include "global.h"

#ifdef VERSION_US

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

#endif


/* Function prototypes */
#ifdef VERSION_US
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
#endif

#endif // _FRAGMENT78_H_
