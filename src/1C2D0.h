#ifndef _1C2D0_H_
#define _1C2D0_H_

#include "global.h"


/* Function prototypes */
void AudioChannel_Update(void *arg0, s32 updateVolume, s32 updateFrequency);
void AudioSequence_Update(u8 *sequence);
s32 func_8001BA84(u8 *arg0);
f32 AudioVibrato_Update(void *arg0);
void func_8001BCA4(u8 *arg0);
void AudioVibrato_Init(void *arg0);
void func_8001BDF0(u8 *arg0);
void func_8001BE1C(void *arg0, s32 arg1, s32 arg2);
f32 AudioAdsr_Update(void *arg0);


f32 func_8001BA28(void *arg0);

#endif // _1C2D0_H_
