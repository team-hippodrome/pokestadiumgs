#include "229E0.h"
#include <PR/os_internal_reg.h>
#include "35D60.h"


/*
 * Returns the s32 at index arg0 of the table D_80094870 (no bounds check).
 * Called by Save_InitAtBoot (//@src/517E0.c) and by func_82701300 and func_82701978
 * (//@src/fragments/options/fragment22_14B090.c).
 */
s32 func_80035160(s32 index) { return D_80094870[index]; }

void Audio_ThreadMain(void *unused) {
    OSTask *task;
    s32 tick;
    __osSetFpcCsr(0x01000C01);
    Sched_InitClientQueue(&D_80122B20, 1, 1);
    Sched_AddClient(&D_80122B20);
    D_80122A40 = 1;
    D_80122B18 = 0;
    osCreateMesgQueue(&D_80122A4C, &D_80122A48[0].message, 1);
    osCreateMesgQueue(&D_80122AB4, &D_80122AB0, 1);
    osSendMesg(&D_80122A4C, (OSMesg)0x444F4E45, OS_MESG_NOBLOCK);
    osSendMesg(&D_80122AB4, (OSMesg)0x444F4E45, OS_MESG_NOBLOCK);
    Audio_InitializeTaskState();
    Audio_SetSoundMode(2);
    while (1) {
        Sched_WaitClientQueue((u8 *)&D_80122B20);
        profiler_log_thread4_time();
        if (D_80122A40 != 0 && ((unk_D_800CD020_35D60 *)D_800CD020)->unk_A38 < 21) {
            task = (OSTask *)Audio_BuildSchedulerTask();
            if (task != NULL) {
                D_80122A48[D_80122B18].task = *task;
                Sched_SubmitTask(&D_80122A48[D_80122B18], 0);
            }
        }
        D_80122B18 ^= 1;
        profiler_log_thread4_time();
        tick = D_8009486C;
        D_8009486C = tick + 1;
    }
}

void Thread4_CreateThread(void) {
    osCreateThread(&D_80122B20, 4, Audio_ThreadMain, NULL, D_80124D00, 0x50);
    osStartThread(&D_80122B20);
}

/* Runs one frame of audio updates by calling Audio_Update (src/226C0.c): pending player changes, sound events,
 * deferred cries and announcer sounds, the announcer command queue and the move-sound fade timer, then
 * AudioThread_ScheduleProcessCmds. Called by Audio_SetModeBlocking and on every frame advance in src/8470.c. */
void Audio_UpdateFrame(void) {
    Audio_Update();
}

s32 Audio_StopProcessing(void) {
    Audio_PreNMI();
    D_80122A40 = 0;
    return 0;
}

s32 Audio_WaitForPendingTasks(void) {
    s32 completed = 0;

    while (Audio_GetPlayingNoteCount() != 0) {
        completed++;
    }
    return completed;
}

/* Fades out all sequence players (Audio_FadeOutAll) over `arg0` scaled by
 * field 0x10 of the current stage context, when one is active. */
void Audio_FadeOutAllForStage(s32 arg0) {
    s32 value = arg0;
    void *entry = StageContext_GetCurrent();
    if (entry != 0) {
        value = arg0;
        value *= ((unk_func_80035424 *)entry)->unk_10;
    }
    Audio_FadeOutAll(value);
}

void Audio_SetProcessingEnabled(s32 enabled) { D_80122A40 = enabled ? 0 : 1; }

void Audio_ResetModeSelector(void) {
    D_80094860 = -1;
}

void Audio_EnableModeFlag(void) {
    D_80094868 = 1;
}

s32 Audio_SetModeBlocking(s32 mode, s32 arg1, s32 arg2) {
    s32 changed = 0;
    s32 tick;
    s32 readyTick;
    if (mode == 2) {
        if (D_80094868 != 0) {
            D_80094868 = 0;
            mode = 11;
        }
    }
    if (mode != D_80094860) {
        D_80094860 = mode;
        changed = 1;
        do {
            tick = *(volatile s32 *)&D_8009486C;
            Audio_UpdateFrame();
            while (tick == *(volatile s32 *)&D_8009486C) {
            }
        } while (Audio_GetPlayingNoteCount() != 0);
        Audio_StartModeChange(mode, arg1, arg2);
        while (Audio_IsModeChangeDone() == 0) {
            readyTick = *(volatile s32 *)&D_8009486C;
            while (readyTick == *(volatile s32 *)&D_8009486C) {
            }
        }
        Audio_ResetCategoryState();
        if (D_80094860 == 11) {
            D_80094860 = 2;
        }
    }
    return changed;
}

void Audio_ResetRequestId(void) {
    D_80094864 = -1;
}

s32 Audio_RequestIfChanged(s32 requestId) {
    if (requestId != D_80094864) {
        D_80094864 = requestId;
        Audio_PlayMusic(requestId);
    }
    return 0;
}

