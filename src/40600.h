#ifndef _40600_H_
#define _40600_H_

#include "global.h"

typedef struct unk_geo_layout_cmd_branch {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} unk_geo_layout_cmd_branch;

typedef struct unk_geo_layout_cmd_17 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
} unk_geo_layout_cmd_17;


void * process_geo_layout(S1_MemoryBlock *pool, void *script);

#endif // _40600_H_
