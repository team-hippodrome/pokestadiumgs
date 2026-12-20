#ifndef _6670_H_
#define _6670_H_

#include "global.h"


/* Function prototypes */
void func_80005A70(void);
void Cont_StartReadInputs(void);
void Cont_ReadInputs(void);
void func_800060F4(s16 arg0, s16 arg1);
s32 func_800061EC(void);
s32 Cont_AttemptReadEeprom(u8 *buffer, u32 size, s32 inaddr);
s32 Cont_AttemptWriteEeprom(u8 *buffer, u32 size, s32 inaddr);
void Cont_BlockEepromQueue(void);
void Cont_NoBlockEepromQueue(void);
void Cont_InitEepromQueue(void);


void Cont_ResetInputModes(void);

#endif // _6670_H_
