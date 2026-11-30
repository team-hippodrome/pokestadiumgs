#ifndef _3A00_H_
#define _3A00_H_

#include "global.h"

#ifdef VERSION_US

typedef struct MemPoolBlock3A00 {
    struct MemPoolBlock3A00 *next;
    u32 size;
} MemPoolBlock3A00;

typedef struct MemPool3A00 {
    OSMesg msgs[1];
    OSMesgQueue queue;
    u32 available;
    MemPoolBlock3A00 *firstBlock;
    MemPoolBlock3A00 freeList;
} MemPool3A00;

typedef struct S1_MemoryBlock {
    /* 0x00 */ struct S1_MemoryBlock *next;
    /* 0x04 */ u32 size;
} S1_MemoryBlock;

typedef unsigned int	S1_size_t;

typedef struct S1_MemoryPool {
    /* 0x00 */ OSMesg msgs[1];
    /* 0x04 */ OSMesgQueue queue;
    /* 0x1C */ S1_size_t available;
    /* 0x20 */ struct S1_MemoryBlock *firstBlock;
    /* 0x24 */ struct S1_MemoryBlock freeList;
} S1_MemoryPool;

typedef struct { s32 freeSpace; s32 listHeadL; s32 listHeadR; s32 prev; } MainPoolState;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 mem_pool_try_init(s32 arg0, s32 arg1);
void * mem_pool_alloc(MemPool3A00 *node, s32 size);
void mem_pool_free(S1_MemoryPool* pool, void* addr);
void MainPool_ResetState(u8 *arg0);
#endif

#endif // _3A00_H_
