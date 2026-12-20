#ifndef _340C0_H_
#define _340C0_H_

#include "global.h"


/* Function prototypes */
s32 GbAudio_IsSfxChannelOn(void);
void func_800339CC(void);
void func_800339D4(void);
void GbAudio_CmdLoop(u8 channel, u8 arg1);


void GbAudio_UpdateChannel2(s32 arg0);
void func_800337D8(s32 arg0);
void func_80033864(s32 arg0);
void GbAudio_UpdateChannel4(s32 arg0);

#endif // _340C0_H_
