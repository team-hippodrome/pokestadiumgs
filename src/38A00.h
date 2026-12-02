#ifndef _38A00_H_
#define _38A00_H_

#include "global.h"

/* void* first parameter: fragment callers pass float bit patterns in integer
   registers, so the typed prototypes in 229E0.h stay out of fragment TUs. */
void func_800383DC(void *arg0, s16 arg1, s16 arg2);
void func_80038E14(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, u16 arg7);
void func_80038F8C(void *arg0, void *arg1);

#endif // _38A00_H_
