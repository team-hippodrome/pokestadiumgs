#ifndef _3FBE0_H_
#define _3FBE0_H_

#include "global.h"

typedef struct unk_func_8003F5AC_arg1 {
    /* 0x00 */ u8 species;
    /* 0x01 */ u8 unk_01[5];
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u8 unk_08[0x2C];
    /* 0x34 */ s8 unk_34[0xC];
    /* 0x40 */ s8 unk_40[0x10];
} unk_func_8003F5AC_arg1;

typedef union { struct { s16 value; s16 pad; }; u32 raw; } SizeResult;

/* Function prototypes */
ColorAdjustment * func_8003F5AC(ColorAdjustment *arg0, unk_func_8003F5AC_arg1 *arg1);


void ModelRenderer_InitDisplayRoots(void);
void func_8003F018(s32 arg0);
void func_8003F03C(s32 arg0, void *arg1);
void func_8003F114(u8 *node, s16 animation, s16 model, void *data);
void func_8003F1DC(void *arg0);
s32 ModelAnim_SetEventTrack(void *arg0, s32 arg1);
void func_8003F498(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);
void func_8003F4E8(u8 *arg0, u8 value);
void * func_8003F54C(void *arg0);
void func_8003F818(s32 *arg0, s32 arg1);
void func_8003F84C(u8 *arg0, u32 value1, u32 value2);
void func_8003F864(u8 *arg0);
void func_8003F904(u8 *arg0);
s32 func_8003F954(u16 value);
s32 func_8003F970(s32 arg0, u16 arg1);
s32 SceneObject_SetModelVariant(u8 *object, s32 kind, u16 value);

#endif // _3FBE0_H_
