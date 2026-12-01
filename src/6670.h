#ifndef _6670_H_
#define _6670_H_

#include "global.h"


/* Function prototypes */
void func_80005A70(void);
void Cont_StartReadInputs(void);
void func_80005F0C(void);
void func_800060F4(s16 arg0, s16 arg1);
s32 func_800061EC(void);
s32 func_80006240(u8 *buffer, u32 size, s32 inaddr);
s32 func_800062F8(u8 *buffer, u32 size, s32 inaddr);
void Cont_BlockEepromQueue(void);
void Cont_NoBlockEepromQueue(void);
void Cont_InitEepromQueue(void);


void func_80006158(void);

#endif // _6670_H_
