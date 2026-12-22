#ifndef _35D60_H_
#define _35D60_H_

#include "global.h"

typedef struct unk_D_800CD020_35D60 {
    /* 0x000 */ u8 pad_000[0xA38];
    /* 0xA38 */ s16 unk_A38;
} unk_D_800CD020_35D60;

typedef struct unk_func_80035424 {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s8 unk_10;
} unk_func_80035424;


s32 func_80035160(s32 index);
void Audio_UpdateFrame(void);
s32 Audio_StopProcessing(void);
s32 Audio_WaitForPendingTasks(void);
void Audio_FadeOutAllForStage(s32 arg0);
void Audio_SetProcessingEnabled(s32 enabled);
void Audio_ResetModeSelector(void);
void Audio_EnableModeFlag(void);
s32 Audio_SetModeBlocking(s32 mode, s32 arg1, s32 arg2);
void Audio_ResetRequestId(void);

#endif // _35D60_H_
