#ifndef _3280_H_
#define _3280_H_

#include "global.h"


typedef void (*PoolFunc3280)(u8 *, s32);


/* Function prototypes */
void main_pool_init(void *arg0, void *arg1);
s32 main_pool_alloc_with_func(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 main_pool_try_free(s32 arg0);
s32 main_pool_push_state(s32 arg0);
s32 main_pool_pop_state(s32 arg0);
u8 * main_pool_search(u32 arg0, s32 *arg1);
s32 MainPool_GetAllocationSize(u8 *arg0);


s32 main_pool_alloc_from_pool(s32 arg0, s32 arg1);
s32 main_pool_free(s32 arg0, s32 arg1);
s32 main_pool_alloc(s32 arg0, s32 arg1);
u8 * main_pool_set_func(u8 *arg0, s32 arg1, s32 arg2);

s32 main_pool_get_available(void);

#endif // _3280_H_
