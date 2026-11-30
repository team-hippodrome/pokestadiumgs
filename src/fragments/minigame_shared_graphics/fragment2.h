#ifndef _FRAGMENT2_H_
#define _FRAGMENT2_H_

#include "global.h"

typedef struct Fragment2Model {
    /* 0x000 */ u8 unk_000[0x14];
    /* 0x014 */ s32 index;
    /* 0x018 */ u8 unk_018[0xC];
    /* 0x024 */ f32 x;
    /* 0x028 */ f32 y;
    /* 0x02C */ u8 unk_02C[4];
    /* 0x030 */ f32 unk_030;
    /* 0x034 */ f32 unk_034;
    /* 0x038 */ f32 unk_038;
    /* 0x03C */ u8 unk_03C[0x168 - 0x3C];
} Fragment2Model; // size = 0x168

typedef struct Fragment2State {
    /* 0x000 */ s32 active[4];
    /* 0x010 */ f32 scale;
    /* 0x014 */ s16 unk_014;
    /* 0x016 */ u8 unk_016[6];
    /* 0x01C */ s32 unk_01C;
    /* 0x020 */ Fragment2Model models[4];
} Fragment2State;

#ifdef VERSION_US

typedef struct Fragment2SceneObject {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 colorIndex;
} Fragment2SceneObject;

typedef struct Fragment2Color {
    /* 0x00 */ s32 primRed;
    /* 0x04 */ s32 primGreen;
    /* 0x08 */ s32 primBlue;
    /* 0x0C */ s32 primAlpha;
    /* 0x10 */ s32 envRed;
    /* 0x14 */ s32 envGreen;
    /* 0x18 */ s32 envBlue;
} Fragment2Color;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_81900020(s32 arg0);
void func_81900154(void);
void func_81900164(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4);
void func_81900214(s32 arg0);
void func_8190037C(s32 arg0);
void func_81900500(s32 arg0, s32 arg1);
#endif

#endif // _FRAGMENT2_H_
