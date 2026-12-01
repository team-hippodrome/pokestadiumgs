#ifndef _39C70_H_
#define _39C70_H_

#include "global.h"

typedef struct unk_D_80094920 {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad_20[0x8];
    /* 0x28 */ u16 unk_28;
} unk_D_80094920;

/* Function prototypes */
void func_8003B350(u8 *arg0);


void * func_8003936C(s32 arg0);
void Geo_RenderRootNode(u8 *node);
void func_8003C964(s32 value);
void GeoRender_AdvanceFrameCounter(void);

#endif // _39C70_H_
