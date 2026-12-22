#ifndef _208A0_H_
#define _208A0_H_

#include "global.h"

/* Function prototypes */
u32 AudioStream_ConsumeSamples(u8* channel, u32 count);
void AudioStream_MarkLoaded(u8* channel);
void AudioStream_Abort(u8* channel);

#endif // _208A0_H_
