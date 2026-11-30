#ifndef _4CC20_H_
#define _4CC20_H_

#include "global.h"

#ifdef VERSION_US

typedef struct TextureSelectionState {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 spacing;
    /* 0x04 */ u8* texture;
} TextureSelectionState;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_8004C020(void);
void func_8004C088(s32 arg0, s32 arg1);
s32 func_8004C09C(u16 flags);
void func_8004C3A4(s32 unused, u8 *arg1);
void func_8004C5E0(s8* output, s32 capacity, s8* input);
void * func_8004C874(s32 arg0, s32 arg1);
void * func_8004C8A0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8004C8C0(u16 arg0);
#endif

#endif // _4CC20_H_
