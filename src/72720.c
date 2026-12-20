#include "global.h"
#include "72720.h"


void *BinArchive_GetFile(s32, s32);
s32 func_80071B20(s32 arg0, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= 5)) {
        return 0;
    }
    return (s32)BinArchive_GetFile(arg0, arg1);
}

s32 func_80071B58(s32 arg0, s32 arg1, s32 arg2) {
    s32 offset;
    s32 base;
    if (arg0 == 0) {
        return 0;
    }
    base = (s32)BinArchive_GetFile(arg0, arg1);
    if (base == 0) {
        return 0;
    }
    offset = arg2 * 0x98;
    return base + offset + 4;
}


void Party_FromRentalRecord(void *, void *);
/* Converts up to six compact Pokemon records from `arg1` into party records
 * with Party_FromRentalRecord and clears the remaining slots. */
void Party_FromRentalRecords(CopyFillDstRecord *arg0, CopyFillInput *arg1) {
    s32 i;
    if (arg1 != NULL) {
        for (i = 0; (i < (s32)arg1->count) && (i != 6); i++) {
            Party_FromRentalRecord(&arg0[i], &arg1->records[i]);
        }
        for (; i < 6; i++) {
            arg0[i].bytes[0] = 0;
        }
    }
}

f32 func_80071CA0(f32 arg0, f32 *arg1) { s32 value = (s32)arg0; *arg1 = (f32)value; return arg0 - *arg1; }
