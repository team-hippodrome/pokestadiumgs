#ifndef _72720_H_
#define _72720_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {
    u8 bytes[0x58];
} CopyFillDstRecord;

typedef struct {
    u8 bytes[0x18];
} CopyFillSrcRecord;

typedef struct {
    u8 unk00[4];
    u8 count;
    u8 unk05[3];
    CopyFillSrcRecord records[1];
} CopyFillInput;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_80071B20(s32 arg0, s32 arg1);
s32 func_80071B58(s32 arg0, s32 arg1, s32 arg2);
void func_80071BB8(CopyFillDstRecord *arg0, CopyFillInput *arg1);
f32 func_80071CA0(f32 arg0, f32 *arg1);
#endif

#endif // _72720_H_
