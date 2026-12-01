#ifndef _36300_H_
#define _36300_H_

#include "global.h"


void func_80035700(u32 seed);
u32 func_8003570C(void);
Color_RGBA8 * Color_SetRGB(Color_RGBA8 *arg0, u8 r, u8 g, u8 b);
Vec3f * Vec3f_AddInPlace(Vec3f *arg0, Vec3f *arg1);
Vec3f * Vec3f_Subtract(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2);
Vec3f * Vec3f_FromVec3s(Vec3f *arg0, Vec3s *arg1);
Vec3f * Vec3f_CrossProductFromPoints(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, Vec3f *arg3);
void * Vec3s_SetComponents(void *arg0, s16 arg1, s16 arg2, s16 arg3);
Vec3s * Vec3s_FromVec3f(Vec3s *arg0, Vec3f *arg1);
void MtxF_Copy(u32 *dest, u32 *src);
void MtxF_Identity(f32 *arg0);
void MtxF_SetTranslation(f32 *dest, f32 *source);
void MtxF_SetRotationTranslationF(f32 matrix[4][4], Vec3f *position, Vec3s *rotation);
void MtxF_Multiply(MtxF* arg0, MtxF* arg1, MtxF* arg2);
void MtxF_ToFixed(void *destination, MtxF *source);
s16 Math_StepToS(s16 current, s16 target, s16 inc);
s32 Math_StepToS32(s32 current, s32 target, s32 inc, s32 dec);
f32 Math_StepToF(f32 current, f32 target, f32 inc, f32 dec);

#endif // _36300_H_
