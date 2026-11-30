#ifndef _FRAGMENT27_H_
#define _FRAGMENT27_H_

#include "global.h"

#ifdef VERSION_US

typedef union { u32 bits; f32 value; } Frag27FloatBits;

#endif


/* Function prototypes */
#ifdef VERSION_US
void fragment27_main(u32 *arg0, u32 arg1);
void func_81100030(u32 *arg0, u32 arg1);
void func_81100044(u32 *arg0, u32 arg1);
s32 ParticleMath_HasBits(s32 *arg0, s32 arg1);
s32 ParticleMath_LacksBits(u32 *arg0, u32 arg1);
s32 ParticleMath_RandomRange(s32 arg0);
s32 ParticleMath_RandomSigned(s32 arg0);
s32 func_81100120(s32 arg0, s32 arg1);
s32 func_81100144(s32 arg0, s32 arg1);
s32 ParticleMath_RandomSignedOffsetBySign(s32 arg0, s32 arg1);
f32 * ParticleMath_RotateVec3fY(f32 *arg0, Frag27FloatBits arg1, Frag27FloatBits arg2, Frag27FloatBits arg3, u16 arg4);
void ParticleMath_CopyVec3f(f32 *arg0, f32 *arg1);
void func_81100228(s16 *arg0, const s16 *arg1);
#endif

#endif // _FRAGMENT27_H_
