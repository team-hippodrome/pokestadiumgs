#include "global.h"
#include "3A00.h"

extern s32 main_pool_alloc(s32 size, s32 side);
extern void* main_pool_realloc(void* addr, s32 size);

/* Allocates a 4-byte-aligned block of size bytes from main_pool on the given side
 * (0 = left, 1 = right) and initializes it as a free-list MemoryPool via mem_pool_init.
 * //!bug: returns uninitialized result if main_pool_alloc returns 0. */
s32 mem_pool_try_init(s32 size, s32 side) {
    s32 block;
    s32 result;

    size = (size + 3) & ~3;
    block = main_pool_alloc(size, side);
    if (block != 0) {
        result = mem_pool_init(block, size);
    }
    return result;
}

/* Initializes raw buffer pool_addr of total_size bytes as a mutex-protected MemoryPool
 * with one initial free block spanning (total_size & ~3) - 0x28 bytes starting at +0x28. */
s32 mem_pool_init(s32 pool_addr, s32 total_size) {
    MemoryPoolInit* pool;
    s32 size;
    OSMesgQueue* queue;

    pool = (MemoryPoolInit*)pool_addr;
    size = (total_size & ~3) - 0x28;
    pool->available = size;
    pool->firstBlock = &pool->initialBlock;
    pool->freeList = &pool->initialBlock;
    pool->initialBlock.next = NULL;
    pool->initialBlock.size = size;
    queue = &pool->queue;
    osCreateMesgQueue(queue, pool->msgs, 1);
    osSendMesg(queue, NULL, OS_MESG_NOBLOCK);
    return (s32)pool;
}

/* Allocates size bytes (4-byte aligned, plus an 8-byte MemoryBlock header) from pool
 * using first-fit search over pool->freeList, splitting the block when more than one
 * header's worth of slack remains. Returns NULL if no free block fits. */
void* mem_pool_alloc(MemoryPool* pool, s32 size) {
    MemoryBlock* free_block;
    void* addr;

    osRecvMesg(&pool->queue, NULL, OS_MESG_BLOCK);

    addr = NULL;
    size = ((size + 3) & ~3) + sizeof(MemoryBlock);
    free_block = &pool->freeList;

    while (free_block->next != NULL) {
        if (free_block->next->size >= size) {
            addr = (u8*)free_block->next + sizeof(MemoryBlock);
            if (free_block->next->size - size <= sizeof(MemoryBlock)) {
                free_block->next = free_block->next->next;
            } else {
                MemoryBlock* new_block = (MemoryBlock*)((u8*)free_block->next + size);

                new_block->size = free_block->next->size - size;
                new_block->next = free_block->next->next;
                free_block->next->size = size;
                free_block->next = new_block;
            }
            break;
        }
        free_block = free_block->next;
    }
    osSendMesg(&pool->queue, NULL, OS_MESG_NOBLOCK);
    return addr;
}

/* Returns a block previously obtained from mem_pool_alloc back into pool's address-sorted
 * free list, coalescing with adjacent predecessor and successor free blocks. */
void mem_pool_free(MemoryPool* pool, void* addr) {
    MemoryBlock* block;
    MemoryBlock* free_list;

    if (addr != NULL) {
        osRecvMesg(&pool->queue, NULL, OS_MESG_BLOCK);
        block = (MemoryBlock*)((u8*)addr - sizeof(MemoryBlock));
        free_list = pool->freeList.next;
        if (pool->freeList.next == NULL) {
            pool->freeList.next = block;
            block->next = NULL;
        } else if (block < pool->freeList.next) {
            if ((u32)pool->freeList.next == ((u32)block + (u32)block->size)) {
                block->size += (u32)free_list->size;
                block->next = free_list->next;
                pool->freeList.next = block;
            } else {
                block->next = pool->freeList.next;
                pool->freeList.next = block;
            }
        } else {
            while (free_list->next != NULL) {
                if (free_list < block && block < free_list->next) {
                    break;
                }
                free_list = free_list->next;
            }
            if (((u32)free_list + (u32)free_list->size) == (u32)block) {
                free_list->size += block->size;
                block = free_list;
            } else {
                block->next = free_list->next;
                free_list->next = block;
            }
            if (block->next != NULL && (u32)block->next == ((u32)block + (u32)block->size)) {
                block->size = (u32)block->size + (u32)block->next->size;
                block->next = block->next->next;
            }
        }
        osSendMesg(&pool->queue, NULL, OS_MESG_NOBLOCK);
    }
}

/* Allocates a 4-byte-aligned buffer of size bytes from main_pool on the given side
 * and initializes its leading 0x10 bytes as a bump-allocator MainPoolState.
 * In MainPoolState: freeSpace = capacity, listHeadL = used bytes, listHeadR = data base,
 * prev = current bump pointer. Returns NULL if main_pool_alloc fails. */
u8* MainPool_AllocState(s32 size, s32 side) {
    s32 block;
    u8* result = NULL;

    size = (size + 3) & ~3;
    block = main_pool_alloc(size, side);
    if (block != 0) {
        result = MainPool_InitState((u8*)block, size);
    }
    return result;
}

/* Shrinks a bump-allocator block in main_pool down to its 16-byte-aligned used size
 * (header 0x10 + used bytes) via main_pool_realloc and updates its capacity field. */
void MainPool_FinalizeAllocation(struct S1_MemoryBlock* block) {
    s32 size = ALIGN16(block->size + 0x10);

    main_pool_realloc(block, size);
    block->next = (void*)(size - 0x10);
}

/* Initializes the leading 0x10 bytes of buf (total_size bytes) as an empty MainPoolState
 * bump allocator whose usable region starts at buf + 0x10. */
u8* MainPool_InitState(u8* buf, s32 total_size) {
    MainPoolState* state = (MainPoolState*)buf;
    s32 capacity = (total_size & ~3) - 0x10;
    u8* data_start = buf + 0x10;

    state->listHeadL = 0;
    state->freeSpace = capacity;
    state->listHeadR = (s32)data_start;
    state->prev = (s32)data_start;
    return buf;
}

/* Carves size bytes aligned up to a power-of-two alignment (when alignment > 0) from
 * bump allocator state. Returns the aligned address, or 0 if size <= 0 or capacity is exceeded. */
s32 MainPool_AllocAligned(MainPoolState* state, s32 size, s32 alignment) {
    s32 total_size;
    s32 new_used;
    s32 aligned_addr;
    s32 ret = 0;

    if (alignment > 0) {
        aligned_addr = ((state->prev + alignment) - 1) & ~(alignment - 1);
    } else {
        aligned_addr = state->prev;
    }
    total_size = (aligned_addr - state->prev) + size;
    if (total_size > 0) {
        new_used = state->listHeadL + total_size;
        if (state->freeSpace >= new_used) {
            ret = aligned_addr;
            state->prev += total_size;
            state->listHeadL = new_used;
        }
    }
    return ret;
}

/* Rewinds bump allocator buf to byte offset from its data base when offset <= capacity. */
void MainPool_ResetStateToOffset(u8* buf, s32 offset) {
    MainPoolState* state = (MainPoolState*)buf;

    if (state->freeSpace >= offset) {
        state->listHeadL = offset;
        state->prev = state->listHeadR + offset;
    }
}

/* Resets bump allocator buf back to empty, placing its data base and cursor at buf + 0x10. */
void MainPool_ResetState(u8* buf) {
    MainPoolState* state = (MainPoolState*)buf;
    u8* data_start = buf + 0x10;

    state->listHeadL = 0;
    state->listHeadR = (s32)data_start;
    state->prev = (s32)data_start;
}
