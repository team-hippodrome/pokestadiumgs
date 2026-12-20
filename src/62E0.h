#ifndef _62E0_H_
#define _62E0_H_

#include "global.h"


typedef struct {
    u8 pad0[4];
    u16 width;
    u16 *buf;
} struct_80001FE4;

typedef struct {
    /* 0x000 */ u8 pad_000[0xA38];
    /* 0xA38 */ s16 unk_A38;
} unk_D_800CD020_62E0;

typedef struct {
    /* 0x000 */ u8 pad_000[0x5E0];
    /* 0x5E0 */ s32 unk_5E0;
} unk_D_800CDA60;


/* Function prototypes */
void SoftReset_ClearLines320(u16* buf);
void SoftReset_ClearLines640(u16* buf);
void SoftReset_FadeFramebuffer(void);
void SoftReset_ThreadMain(UNUSED void *arg0);
void SoftReset_CreateThread(void);

#endif // _62E0_H_
