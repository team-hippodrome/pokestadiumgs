#ifndef _72540_H_
#define _72540_H_

#include "global.h"

typedef struct unk_func_80071984_entry {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08; // main-pool bytes it took
} unk_func_80071984_entry;

typedef struct unk_func_80071984 {
    /* 0x000 */ unk_func_80071984_entry unk_000[0xE3];
    /* 0xAA4 */ s32 unk_AA4;
} unk_func_80071984;


/* Function prototypes */
s32 ModelLibrary_InitLoadTable(s32 arg0, s32 arg1);
void func_80071A40(s32 arg0, s16 *arg1);
s32 func_80071ADC(s32 arg0, s32 arg1);


void func_80071984(s32 arg0, s32 arg1);
s32 func_80071AA0(s32 arg0, s32 arg1);

#endif // _72540_H_
