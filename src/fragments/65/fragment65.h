#ifndef _FRAGMENT65_H_
#define _FRAGMENT65_H_

#include "global.h"

#ifdef VERSION_US

typedef struct F65Vec2 { f32 x; f32 y; } F65Vec2;

#endif


/* Function prototypes */
#ifdef VERSION_US
void fragment65_main(f32* m, f32 angle, f32 x, f32 y, f32 z);
void func_87D001A4(f32* m, f32 angle, f32 x, f32 y, f32 z);
void func_87D00354(f32* m, f32* vector);
s32 func_87D00438(f32* m, f32 nx, f32 ny, f32 nz, f32 px, f32 py, f32 pz, f32 dx, f32 dy, f32 dz);
f32 func_87D0059C(f32 *arg0, f32 *arg1);
f32 func_87D005E8(f32 *a, f32 *b, f32 *c);
void func_87D00648(void *arg0, void *arg1, void *arg2);
#endif

#endif // _FRAGMENT65_H_
