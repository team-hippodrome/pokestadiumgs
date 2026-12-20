#ifndef _654A0_H_
#define _654A0_H_

#include "global.h"


typedef struct unk_func_80064AC8 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
} unk_func_80064AC8; // size = 4


/* Function prototypes */
s32 func_800648B8(u8 arg0);
s32 func_80064940(u8 arg0);
s32 func_80064980(u8 arg0);
void RoomDecor_ClearSpriteList(void);
void RoomDecor_AddSprite(u8 arg0, u8 arg1);
void RoomDecor_SortSpritesByClass(void);
void RoomDecor_AssignSpriteTileOffsets(u8 arg0);


u8 RoomDecor_GetSpriteTileOffset(u8 arg0);

#endif // _654A0_H_
