#ifndef _FRAGMENT68_H_
#define _FRAGMENT68_H_

#include "global.h"


typedef struct F68SavedVector {
    u16 values[3];
} F68SavedVector;


/* Function prototypes */
void func_8F000020(s32 arg0);
void func_8F0004EC(void);
s32 func_8F000524(s32 incoming);
void func_8F00068C(void);
s32 func_8F0007C8(void);
s32 fragment68_main(s32 selection, s32 unused);


void func_8F000098(void);
void func_8F000284(void);

#endif // _FRAGMENT68_H_
