#ifndef _35D60_H_
#define _35D60_H_

#include "global.h"


s32 func_80035160(s32 index);
void func_8003539C(void);
s32 Audio_StopProcessing(void);
s32 Audio_WaitForPendingTasks(void);
void func_80035424(s32 arg0);
void Audio_SetProcessingEnabled(s32 enabled);
void Audio_ResetModeSelector(void);
void Audio_EnableModeFlag(void);
s32 Audio_SetModeBlocking(s32 mode, s32 arg1, s32 arg2);
void Audio_ResetRequestId(void);

#endif // _35D60_H_
