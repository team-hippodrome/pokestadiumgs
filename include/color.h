#ifndef _COLOR_H_
#define _COLOR_H_

#include <ultra64.h>

typedef struct Color_RGB8 {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
} Color_RGB8; // size = 0x3

typedef struct Color_RGBA8 {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} Color_RGBA8; // size = 0x4

typedef struct Color_RGB16 {
    /* 0x0 */ s16 r;
    /* 0x2 */ s16 g;
    /* 0x4 */ s16 b;
} Color_RGB16; // size = 0x6

typedef union Color_RGBA8_u32 {
    struct {
        u8 r, g, b, a;
    };
    u32 rgba;
} Color_RGBA8_u32; // size = 0x4

typedef struct Color_RGBf {
    f32 r, g, b;
} Color_RGBf; // size = 0xC

typedef struct Color_RGBAf {
    f32 r, g, b, a;
} Color_RGBAf; // size = 0x10

#endif // _COLOR_H_
