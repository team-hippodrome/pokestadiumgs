#ifndef _56F90_H_
#define _56F90_H_

#include "global.h"


/* Function prototypes */
s32 GbPak_EnableRamAccess(u8 port);
s32 GbPak_SelectRamBank(u8 port, u8 bank);
s32 GbPak_ReadWriteRam(u8 port, u16 flags, s32 address, u8 *buffer, s32 size);
s32 GbPak_VerifyPattern(s32 arg0, u8 *arg1);
s32 GbPak_DetectRam(s32 arg0, u8* arg1);
s32 GbPak_ReadIdAndDetectRam(s32 port, u8 *previous_state, u8 *ram_buffer);
s32 GbPak_ValidateAndRefresh(s32 arg0, u8 *arg1, u8 *arg2);
s32 GbTower_CheckPakRemoved(s32 arg0, u8 arg1);
void GbTower_PowerOffAllPaks(void);
s32 func_80056BA4(u8 *arg0);
s32 GbPak_InitializePorts(void);
s32 GbPak_IsCartOff(s32 arg0);
s32 GbPak_IsCartOn(s32 arg0);
s32 func_8005718C(s32 arg0, u8 *arg1, u16 arg2, u16 arg3);
s32 func_80057210(s32 arg0, u8 *arg1, u16 arg2, u16 arg3);
s32 func_800572D8(u8 arg0);
s32 func_80057318(u8 arg0);
s32 func_800573C4(u8 arg0, u8 *arg1, u8 arg2);
s32 func_80057450(u8 arg0, u8 arg1, u8 arg2);
s32 GbPak_ReadClock(u8 port, u16 *days, u8 *hours, u8 *minutes, u8 *seconds);
s32 GbPak_WriteClock(u8 port, u16 days, u8 hours, u8 minutes, u8 seconds);
u8 GbTower_SetPollMask(u8 arg0);
void GbPak_PollConnection(void);
void func_80057908(u8 arg0);
void func_80057944(u8 arg0);
void func_80057970(u8 arg0);


s32 GbPak_InitializeCartridge(s32 port);
s32 GbTower_VerifyPakStillInserted(s32 arg0, u8 *arg1);
s32 GbPak_ReadCommand(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
s32 GbPak_WriteCommand(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void func_80057294(u8 arg0, OSGbpakId *arg1, u8 *arg2);

#endif // _56F90_H_
