#ifndef _FRAGMENT10_H_
#define _FRAGMENT10_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {
    s16 x;
    s16 y;
} Point;

typedef struct {
    Point p[4];
} PointRow;

typedef struct {
    PointRow row[2];
} PointGrid;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_82800020(u8 *arg0, s16 *arg1, s32 arg2);
void func_828000CC(u8 *arg0);
void func_8280018C(u8 *arg0, s32 arg1);
s32 fragment10_main(s32 arg0, s16 *arg1);
void func_82800AE0(u8 *arg0);
s32 func_82800B94(u8 *arg0);
s32 func_82800BB4(u8 *arg0);
f32 func_82800E94(u8 *arg0, s16 *arg1, s32 arg2);
void func_8280105C(u8 *arg0, s16 *arg1, s32 arg2);
void func_82801144(void);
s32 func_828011F8(s32 arg0);
u8 func_828014AC(void);
s32 func_828016AC(u8 *arg0);
s32 func_828016BC(u8 *arg0);
s32 func_82801774(u8 *arg0);
s32 func_828019B4(u8 *arg0);
void func_82801A08(u8 *arg0);
void func_82802224(u8 *arg0, void *arg1);
s32 func_8280276C(u8 *arg0);
void func_828027C0(u8 *arg0);
#endif

#endif // _FRAGMENT10_H_
