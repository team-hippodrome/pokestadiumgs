#ifndef _C180_H_
#define _C180_H_

#include "global.h"


/* Function prototypes */
#ifdef VERSION_US
s8 * HAL_Strcpy(s8 *arg0, s8 *arg1);
s8 * func_8000B5B0(s8 *arg0, s8 *arg1);
s32 HAL_Strcmp(const s8 *a, const s8 *b);
char * HAL_Memset(char *dest, s32 c, u32 nsize);
#endif

#endif // _C180_H_
