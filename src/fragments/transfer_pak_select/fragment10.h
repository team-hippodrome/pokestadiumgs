#ifndef _FRAGMENT10_H_
#define _FRAGMENT10_H_

#include "global.h"

typedef struct {
    Vec2s p[4];
} PointRow;

typedef struct {
    PointRow row[2];
} PointGrid;

/* Function prototypes */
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


s32 func_828001FC(u8 *arg0);
void func_82800620(s32 arg0, s32 arg1, f32 arg2);
void func_82800864(f32 arg0, s16* arg1);
void func_82800984(s32 arg0, f32 arg1);
void func_82800BC8(s32 arg0, f32 arg1);
s32 func_82801718(u8 *arg0, s32 arg1, s32 arg2);
void func_82801D7C(u8 *arg0, s32 arg1, s32 arg2);
void func_82801F88(u8 *arg0, s32 arg1);

#endif // _FRAGMENT10_H_
