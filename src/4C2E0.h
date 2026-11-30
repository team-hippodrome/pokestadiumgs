#ifndef _4C2E0_H_
#define _4C2E0_H_

#include "global.h"

#ifdef VERSION_US

typedef struct { f32 x, y, z; } FleetVec3f4C2E0;

typedef struct { s16 x, y, z; } FleetVec3s4C2E0;

typedef struct Result_8004B9E0 {
    s32 value;
} Result_8004B9E0;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_8004B6E0(void);
void * func_8004B7A4(s32 arg0);
s32 func_8004B7E0(s32 arg0, FleetVec3f4C2E0 *arg1);
f32 func_8004B888(s32 arg0);
s32 func_8004B8E4(s32 arg0);
s16 func_8004B920(s32 arg0, s32 arg1);
s32 func_8004B98C(s32 arg0);
Result_8004B9E0 func_8004B9E0(s32 arg0);
s32 func_8004BA34(s32 arg0);
u8 * func_8004BA70(s32 arg0);
f32 func_8004BAE8(s32 arg0, s32 arg1);
s16 func_8004BB58(s32 arg0, s32 arg1);
s32 func_8004BBA8(s32 arg0, s32 arg1, FleetVec3f4C2E0 *arg2);
s32 func_8004BC6C(s32 arg0, s32 arg1);
void func_8004BCBC(s32 arg0, s32 arg1);
void func_8004BD28(s32 arg0, f32 arg1);
void func_8004BD78(s32 a, s16 b);
void func_8004BDB0(s32 arg0, s32 arg1, s16 arg2);
void func_8004BE18(s32 a, s32 b);
void func_8004BE50(void);
void func_8004BE84(s32 arg0, s32 arg1, f32 arg2);
void func_8004BEEC(s32 arg0, s32 arg1, s16 arg2);
void func_8004BF3C(s32 arg0, s32 arg1, s32 arg2);
void func_8004BFC4(s32 arg0, s32 arg1, s16 arg2);
#endif

#endif // _4C2E0_H_
