#ifndef _72720_H_
#define _72720_H_

#include "global.h"


typedef struct {
    u8 bytes[US_JP(0x58, 0x54)];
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


/* Function prototypes */
s32 func_80071B20(s32 arg0, s32 arg1);
s32 func_80071B58(s32 arg0, s32 arg1, s32 arg2);
void Party_FromPresetRoster(CopyFillDstRecord *arg0, CopyFillInput *arg1);
f32 Math_Modf(f32 arg0, f32 *arg1);

#endif // _72720_H_
