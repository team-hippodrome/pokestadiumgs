#ifndef _27590_H_
#define _27590_H_

#include "global.h"


typedef struct {
    u8 unk_00;  /* upper limit of result: the loop stops once result passes it */
    u8 unk_01;
    u16 unk_02; /* scaled by the random draw to form the loop's sum target */
} AudioTuneRecord_80026990;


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
