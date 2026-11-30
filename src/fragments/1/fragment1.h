#ifndef _FRAGMENT1_H_
#define _FRAGMENT1_H_

#include "global.h"

#ifdef VERSION_US

typedef struct unk_D_83503B00 {
    s32 unk_00[42];
} unk_D_83503B00;

typedef struct Table4 { s32 a; s32 b; s32 c; s32 d; } Table4;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
} unk_D_83503E80;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_83500020(s32 arg0, s32 arg1);
s32 func_83500124(s32 arg0, s32 arg1);
s32 func_83500198(s32 arg0, void *arg1);
s32 func_83500200(s32 arg0, void *arg1);
void func_8350026C(void);
void func_83500300(void);
void func_83500708(void);
void func_83500C14(void);
void func_835012C8(void);
void func_8350182C(void);
void func_83501D3C(void);
void func_83501DC0(void);
void func_83503188(void);
void func_83503324(void);
void func_83503548(void);
void func_835035F0(void);
s32 func_83503678(s32 arg0);
void func_835038BC(void);
s32 func_83503918(s32 arg0, void *arg1);
#endif

#endif // _FRAGMENT1_H_
