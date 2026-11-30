#ifndef _BF50_H_
#define _BF50_H_

#include "global.h"


/* Function prototypes */
#ifdef VERSION_US
u16 MathUtil_Atan2Lookup(f32 y, f32 x);
s32 MathUtil_Random16(void);
f32 MathUtil_Random_ZeroOne(void);
#endif

#endif // _BF50_H_
