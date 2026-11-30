#ifndef _3E40_H_
#define _3E40_H_

#include "global.h"

#ifdef VERSION_US

typedef struct PoolBlock3280 PoolBlock3280;

typedef struct PoolState3280 PoolState3280;

typedef struct Pool3280 {
    OSMesg msgs[1];
    OSMesgQueue queue;
    s32 available;
    PoolBlock3280 *start;
    PoolBlock3280 *end;
    PoolBlock3280 *listHeadL;
    PoolBlock3280 *listHeadR;
    PoolState3280 *mainState;
} Pool3280;

#endif


/* Function prototypes */
#ifdef VERSION_US
void Util_InitMainPools(void);
void Util_DrawRect(Gfx** dlist, s32 ulx, s32 lrx, u16 color);
void func_800034E4(Gfx **dlist);
void Util_Memclear(u64 *dest, u32 size);
s32 Util_CheckStubMemArea(u64 *ptr);
#endif

#endif // _3E40_H_
