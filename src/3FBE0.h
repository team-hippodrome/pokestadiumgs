#ifndef _3FBE0_H_
#define _3FBE0_H_

#include "global.h"
#include "geo.h"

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
ColorAdjustment * Model_ComputeNicknameColorVariant(ColorAdjustment *arg0, unk_func_8003F5AC_arg1 *arg1);


void ModelRenderer_InitDisplayRoots(void);
void ModelRenderer_AttachDisplayObject(s32 arg0);
void ModelRenderer_AttachDisplayObjectTo(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
void Model_InitDisplayObject(S1_unk_D_86002F58_004_000 *node, s16 animation, s16 model, void *data);
void ModelRenderer_ClearDisplayObject(S1_unk_D_86002F58_004_000 *arg0);
s32 ModelAnim_SetEventTrack(S1_unk_D_86002F58_004_000 *arg0, s32 arg1);
void Model_SetMaterialColor2(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);
void Model_SetMaterialTextureMode(S1_unk_D_86002F58_004_000 *arg0, u8 value);
void *ModelAnim_GetAnimatedModelState(S1_unk_D_86002F58_004_000 *arg0);
void SceneLoader_InitResourceListRequest(SceneBackgroundRequest *arg0, SceneLoadContext *arg1);
void func_8003F84C(SceneBackgroundRequest *arg0, u32 value1, u32 value2);
void func_8003F864(SceneBackgroundRequest *arg0);
void SceneLoader_PollResourceListRequest(SceneBackgroundRequest *arg0);
s32 func_8003F954(u16 value);
s32 SceneObject_GetModelVariant(s32 arg0, u16 arg1);
s32 SceneObject_SetModelVariant(S1_unk_D_86002F58_004_000 *object, s32 kind, u16 value);

#endif // _3FBE0_H_
