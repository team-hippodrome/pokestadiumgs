#ifndef _MATH_H_
#define _MATH_H_

#include <ultra64.h>

/*
 * Float angles in radians. M_PI comes from libultra's PR/gu.h and is a double;
 * the f32 casts keep IDO from promoting the surrounding math to double.
 */
#define M_PI_F ((f32)M_PI)               // 3.1415927f
#define TWO_PI_F ((f32)(2 * M_PI))       // 6.2831855f
#define HALF_PI_F ((f32)(M_PI / 2))      // 1.5707964f
#define DEG_TO_RAD(deg) ((f32)((deg) * (M_PI / 180)))

/*
 * Binary angles: s16/u16 angle units where 0x10000 is one full turn.
 * DEG_TO_BINANG truncates toward zero, so DEG_TO_BINANG(10) is 0x71C.
 */
#define DEG_TO_BINANG(deg) ((deg) * 0x10000 / 360)

typedef float MtxF_t[4][4];
typedef union MtxF {
    MtxF_t mf;
    struct {
        float xx, yx, zx, wx, xy, yy, zy, wy, xz, yz, zz, wz, xw, yw, zw, ww;
    };
} MtxF;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size = 0xC

typedef struct Vec3s {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
} Vec3s; // size = 0x6

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size = 0x8

typedef struct Vec2s {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} Vec2s; // size = 0x4

#endif // _MATH_H_
