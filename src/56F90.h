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
s32 GbPak_IsPokemonCartridge(u8 *arg0);
s32 GbPak_InitializePorts(void);
s32 GbPak_IsCartOff(s32 arg0);
s32 GbPak_IsCartOn(s32 arg0);
s32 GbPak_RawRead(s32 arg0, u8 *arg1, u16 arg2, u16 arg3);
s32 GbPak_RawWrite(s32 arg0, u8 *arg1, u16 arg2, u16 arg3);
s32 GbPak_EnableCartRam(u8 arg0);
s32 GbPak_LatchClock(u8 arg0);
s32 GbPak_ReadClockRegister(u8 arg0, u8 *arg1, u8 arg2);
s32 GbPak_WriteClockRegister(u8 arg0, u8 arg1, u8 arg2);
s32 GbPak_ReadClock(u8 port, u16 *days, u8 *hours, u8 *minutes, u8 *seconds);
s32 GbPak_WriteClock(u8 port, u16 days, u8 hours, u8 minutes, u8 seconds);
u8 GbTower_SetPollMask(u8 arg0);
void GbPak_PollConnection(void);
void GbPak_EnablePullShutdown(u8 arg0);
void GbPak_DisablePullShutdown(u8 arg0);
void GbPak_ClearPortState(u8 arg0);


s32 GbPak_InitializeCartridge(s32 port);
s32 GbTower_VerifyPakStillInserted(s32 arg0, u8 *arg1);
s32 GbPak_ReadCommand(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
s32 GbPak_WriteCommand(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void GbPak_ReadId(u8 arg0, OSGbpakId *arg1, u8 *arg2);

#endif // _56F90_H_
