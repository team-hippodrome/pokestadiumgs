#ifndef _78D0_H_
#define _78D0_H_

#include "global.h"

typedef struct DisplayListState {
    /* 0x00 */ s32 entries[3];
    /* 0x0C */ s32 size;
    /* 0x10 */ s16 index;
} DisplayListState;


/* Function prototypes */
void Gfx_InitDisplayListBuffers(s32 arg0, s32 arg1);
void Gfx_FreeDisplayListBuffers(void);
void Gfx_SwapDisplayListBuffer(void);
void Gfx_GetDisplayListRange(void **arg0, s32 *arg1);
s32 Gfx_GetDisplayListRemaining(void);



#endif // _78D0_H_
