#ifndef _78D0_H_
#define _78D0_H_

#include "global.h"


/* Function prototypes */
#ifdef VERSION_US
void Gfx_InitDisplayListBuffers(s32 arg0, s32 arg1);
void Gfx_FreeDisplayListBuffers(void);
void Gfx_SwapDisplayListBuffer(void);
void Gfx_GetDisplayListRange(void **arg0, s32 *arg1);
s32 Gfx_GetDisplayListRemaining(void);
#endif

#endif // _78D0_H_
