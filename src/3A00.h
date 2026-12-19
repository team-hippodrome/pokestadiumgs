#ifndef _3A00_H_
#define _3A00_H_

#include "global.h"

/* Intrusive header prepended to every block managed by mem_pool_alloc / mem_pool_free. */
typedef struct MemoryBlock {
    /* 0x00 */ struct MemoryBlock* next;
    /* 0x04 */ u32 size;
} MemoryBlock; // size = 0x08

/* Arbitrary-order heap pool allocated from main_pool; queue serializes alloc/free calls. */
typedef struct MemoryPool {
    /* 0x00 */ OSMesg msgs[1];
    /* 0x04 */ OSMesgQueue queue;
    /* 0x1C */ u32 available;
    /* 0x20 */ MemoryBlock* firstBlock;
    /* 0x24 */ MemoryBlock freeList;
} MemoryPool; // size = 0x2C

/* Initialization view of MemoryPool: mem_pool_alloc only reads freeList.next (0x24), so
 * mem_pool_init places the initial free block directly at offset 0x28. */
typedef struct MemoryPoolInit {
    /* 0x00 */ OSMesg msgs[1];
    /* 0x04 */ OSMesgQueue queue;
    /* 0x1C */ u32 available;
    /* 0x20 */ MemoryBlock* firstBlock;
    /* 0x24 */ MemoryBlock* freeList;
    /* 0x28 */ MemoryBlock initialBlock;
} MemoryPoolInit; // size = 0x30

/* Function prototypes */
s32 mem_pool_try_init(s32 size, s32 side);
s32 mem_pool_init(s32 pool_addr, s32 total_size);
void* mem_pool_alloc(MemoryPool* pool, s32 size);
void mem_pool_free(MemoryPool* pool, void* addr);
u8* MainPool_AllocState(s32 size, s32 side);
void MainPool_FinalizeAllocation(struct S1_MemoryBlock* block);
u8* MainPool_InitState(u8* buf, s32 total_size);
s32 MainPool_AllocAligned(MainPoolState* state, s32 size, s32 alignment);
void MainPool_ResetStateToOffset(u8* buf, s32 offset);
void MainPool_ResetState(u8* buf);

#endif // _3A00_H_
