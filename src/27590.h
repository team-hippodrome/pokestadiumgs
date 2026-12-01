#ifndef _27590_H_
#define _27590_H_

#include "global.h"


typedef struct {
    u8 unk_00;  /* upper limit of result: the loop stops once result passes it */
    u8 unk_01;
    u16 unk_02; /* scaled by the random draw to form the loop's sum target */
} AudioTuneRecord_80026990;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
} unk_D_80090C84;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ s8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
} unk_D_80090BB8;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F;
} unk_D_80090D28;

typedef struct {
    /* 0x0000 */ u8 pad_0000[0x346C];
    /* 0x346C */ s32 unk_346C;
    /* 0x3470 */ u8 unk_3470;
} unk_D_8011BE90;


/* Function prototypes */
void func_80027490(void);
void func_80027634(void);
void func_800278C0(u16 channel, u8 type, void *resource, f32 pitch);
void func_80027A28(u16 arg0, u8 arg1);


void func_80027774(u16 arg0, u8 arg1);
void func_800277C4(u16 resource_id, u8 mode);
void func_80028014(void);
s32 func_8002806C(void);
void func_8002809C(void);
void func_800280C0(void);

#endif // _27590_H_
