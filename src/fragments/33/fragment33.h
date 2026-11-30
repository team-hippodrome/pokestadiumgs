#ifndef _FRAGMENT33_H_
#define _FRAGMENT33_H_

#include "global.h"

#ifdef VERSION_US

typedef struct unk_D_884017E0 {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 clearColor;
    /* 0x04 */ s16 width;
    /* 0x06 */ s16 height;
    /* 0x08 */ void *callback;
    /* 0x0C */ s16 countdown;
    /* 0x0E */ s16 rotationStep;
    /* 0x10 */ f32 scale;
    /* 0x14 */ s32 resource;
    /* 0x18 */ u8 *layout;
    /* 0x1C */ u8 *model;
    /* 0x20 */ u8 *image;
    /* 0x24 */ u8 *depth;
    /* 0x28 */ u16 selectionFlags;
    /* 0x2C */ u32 selectionValue;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u16 species; // passed to func_80042FE4, which calls ModelPreview_SetSelection
    /* 0x34 */ s8 unk_34;
    /* 0x35 */ s8 unk_35;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s16 unk_48; // func_884001CC reloads countdown from this after manual rotation
} unk_D_884017E0; // size = 0x4C

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} PreviewRotation;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_88400020(s32 arg0, s32 arg1);
s32 func_88400034(s32 arg0, u8 *arg1);
void ModelPreview_UpdateAutoRotation_fragment33(void *state);
void func_884001CC(u8 *arg0);
void func_88400284(s32 arg0);
void func_8840045C(s16 x, s16 y, s16 width, s16 height);
void func_88400610(void);
void func_88400F48(void);
void func_8840104C(void);
void func_88401200(void);
s32 fragment33_main(s32 arg0, s32 arg1);
#endif

#endif // _FRAGMENT33_H_
