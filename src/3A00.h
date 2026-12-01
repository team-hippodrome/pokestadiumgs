#ifndef _3A00_H_
#define _3A00_H_

#include "global.h"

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

typedef struct MemPoolInit3A00 {
    /* 0x00 */ OSMesg msgs[1];
    /* 0x04 */ OSMesgQueue queue;
    /* 0x1C */ u32 available;
    /* 0x20 */ MemPoolBlock3A00 *firstBlock;
    /* 0x24 */ MemPoolBlock3A00 *freeList;
    /* 0x28 */ MemPoolBlock3A00 initialBlock;
} MemPoolInit3A00;

typedef unsigned int	S1_size_t;

typedef struct S1_MemoryPool {
    /* 0x00 */ OSMesg msgs[1];
    /* 0x04 */ OSMesgQueue queue;
    /* 0x1C */ S1_size_t available;
    /* 0x20 */ struct S1_MemoryBlock *firstBlock;
    /* 0x24 */ struct S1_MemoryBlock freeList;
} S1_MemoryPool;

/* Function prototypes */
s32 mem_pool_try_init(s32 arg0, s32 arg1);
void * mem_pool_alloc(MemPool3A00 *node, s32 size);
void mem_pool_free(S1_MemoryPool* pool, void* addr);
void MainPool_ResetState(u8 *arg0);


u8 * MainPool_AllocState(s32 arg0, s32 arg1);
void MainPool_FinalizeAllocation(struct S1_MemoryBlock* block);
s32 MainPool_AllocAligned(MainPoolState *state, s32 arg1, s32 arg2);

#endif // _3A00_H_
