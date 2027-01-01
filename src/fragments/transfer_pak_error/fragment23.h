#ifndef _FRAGMENT23_H_
#define _FRAGMENT23_H_

#include "global.h"

typedef struct {
    /* 0x00 */ s16 angle;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 dx;
    /* 0x0A */ s16 dy;
    /* 0x0C */ u8 unk_0C[4];
} Node_82A005D8; // size = 0x10

typedef struct Unk82A01990 {
    /* 0x00 */ s32 sel;
    /* 0x04 */ s32 count; // MSG0 shows text entry count - 1; hidden when count <= 0 (arg1)
    /* 0x08 */ s16 cursorX;
    /* 0x0A */ s16 cursorY;
    /* 0x0C */ s16 points[4][2];
    /* 0x1C */ s32 modelA; // layout scripts 0x24, 0xD and 0x14 of archive 6
    /* 0x20 */ s32 modelB;
    /* 0x24 */ s32 modelC;
    /* 0x28 */ u8 *sceneA; // their node trees
    /* 0x2C */ u8 *sceneB;
    /* 0x30 */ u8 *sceneC;
} Unk82A01990; // size = 0x34

/* Function prototypes */
s32 func_82A00178(s32 arg0, u8 *arg1);
s32 func_82A005D8(s32 arg0, u8 *arg1);
s32 func_82A00784(s32 arg0, u8 *arg1);
s32 func_82A007A0(s32 arg0, u8 *arg1);
s32 func_82A0083C(s32 arg0, void *arg1);
s32 func_82A0089C(s32 arg0, u8 *arg1);
s32 func_82A00A90(void *arg0);
s32 func_82A00ABC(s32 arg0, u8 *arg1);
void func_82A01098(void);
void func_82A016C4(void);
s32 fragment23_main(s32 arg0, s32 arg1);


void func_82A00020(void);
s32 func_82A009A0(s32 arg0);
s32 func_82A00A04(s32 arg0, s32 arg1);
void func_82A00C84(s32 arg0, s32 arg1);
void func_82A011E4(s32 arg0, s16 arg1, s32 arg2);
void func_82A015C0(void);

#endif // _FRAGMENT23_H_
