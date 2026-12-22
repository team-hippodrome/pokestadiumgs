#include "global.h"
#include "226C0.h"
#include "libaudio/thread.h"
#include "27590.h"
#include "28D40.h"
#include "35BE0.h"
#include "254A0.h"
#include "269B0.h"
#include "23DA0.h"


extern void AudioLoad_Init(void);
extern void AudioThread_QueueCmdF32(s32, f32);
/* Initializes the audio loader and sets the default volumes of sequence
 * players 0 and 1. */
void Audio_InitPlayers(s32 arg0, s32 arg1) {
    if (arg0 || arg1) {
        /* intentionally empty */
    }
    AudioLoad_Init();
    AudioThread_QueueCmdF32(0x41010000, US_JP(0.63f, 0.7f));
    AudioThread_QueueCmdF32(0x41000000, US_JP(0.81f, 0.9f));
}

extern void Audio_InitPlayers(s32, s32);
extern void AudioThread_QueueCmdS32(s32, s32);

void Audio_InitializeTaskState(void) {
    Audio_InitPlayers(0, 0);
    func_80028140();
    Rom_InitDevice(2);
    Audio_LoadVoiceCueTable();
    AudioThread_QueueCmdS32(0xE40000FF, Audio_RenderNextBuffer);
}

/* Starts sequence 0 (common sound effects) on sequence player 1 with no fade-in (command 0x82010000), as
 * Audio_Update does when D_80090094 is set. Player 1 also plays the move sound sequences.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
void Audio_PlaySeq0OnPlayer1(void) {
    AudioThread_QueueCmdS32(0x82010000, 0);
}

s32 Audio_BuildSchedulerTask(void) {
    s32 *address;
    address = &D_80090090;
    *address = AudioThread_Update();
    GbAudio_Tick();
    if (*address == 0) {
        return 0;
    }
    return *address;
}

extern s32 AudioThread_ScheduleProcessCmds(void);
extern void Audio_UpdateCommandQueue(void);
extern u8 D_80090220;
extern u8 D_80090A54;
extern s8 D_80090B80;
extern s32 D_80094570;

/* Per-frame audio tick (wrapped by Audio_UpdateFrame): updates sequence players 1-3, the sound effect
 * engine, deferred cries and announcer sounds, the announcer queue and the move sound fade-out, then
 * schedules the audio command queue. */
void Audio_Update(void) {
    s32 desired;
    s32 first;
    s32 second_value;
#ifdef VERSION_EU
    if (osTvType) {} // karodo
#endif
    if (D_80090094 != 0) {
        AudioThread_QueueCmdS32(0x82010000, 0);
        D_80090B80 = 1;
        AudioThread_QueueCmdS32(0x82020600, 0);
        AudioThread_QueueCmdF32(0x41020000, US_JP(0.648f, 0.72f));
        D_80090094 = 0;
    }
#ifdef VERSION_EU
    // 5/6 of the 60 Hz values.
    if (osTvType == 0) {
        switch ((u32)D_80094570) {
            case 1:
            case 2:
                desired = 187;
                break;
            case 3:
                desired = 125;
                break;
            default:
                desired = 94;
        }
    } else
#endif
    {
        switch ((u32)D_80094570) {
            case 1:
            case 2:
                desired = 225;
                break;
            case 3:
                desired = 150;
                break;
            default:
                desired = 113;
        }
    }
    if (desired != D_80090098) {
        first = D_80090220;
        if (first >= 3 || first == 0) {
            AudioThread_QueueCmdS32(0x47010000, desired);
        } else {
            D_8009009C = 1;
        }
        if (D_80090A54 >= 3 || D_80090A54 == 0) {
            AudioThread_QueueCmdS32(0x47030000, desired);
        } else {
            D_800900A0 = 1;
        }
    }
    D_80090098 = desired;
    D_80094570 = 0;
    if (D_8009009C != 0) {
        first = D_80090220;
        if (first >= 3 || first == 0) {
            AudioThread_QueueCmdS32(0x47010000, D_80090098);
            D_8009009C = 0;
        }
    }
    second_value = D_80090A54;
    if (D_800900A0 != 0) {
        if (second_value >= 3 || D_80090A54 == 0) {
            AudioThread_QueueCmdS32(0x47030000, D_80090098);
            second_value = D_80090A54;
            D_800900A0 = 0;
        }
    }
    first = D_80090220;
    if (first > 0 && first < 3) {
        D_80090220 = first + 1;
    }
    if (second_value > 0 && second_value < 3) {
        D_80090A54 = D_80090A54 + 1;
    }
    Audio_UpdateSoundEvents();
    Audio_UpdateDeferredSounds();
    Audio_UpdateCommandQueue();
    Audio_UpdateMoveSfxFadeOutTimer();
    AudioThread_ScheduleProcessCmds();
}
