#ifndef _LIBAUDIO_THREAD_H_
#define _LIBAUDIO_THREAD_H_

#include "global.h"


typedef struct { u32 enabled : 1; u32 finished : 1; u32 muted : 1; u32 seqDmaInProgress : 1; u32 fontDmaInProgress : 1; u32 recalculateVolume : 1; u32 stopScript : 1; u32 applyBend : 1; } F78Flags;

typedef struct { u32 pad : 8; u32 hi : 1; } FDBits;

typedef unsigned char AccByte;

typedef struct {
    s32 leading_pad;
    s32 message;
} Func80018B78Locals;

typedef struct SequencePlayerFlags {
    /* 0x00 */ u8 enabled : 1;
    /* 0x00 */ u8 finished : 1;
    /* 0x00 */ u8 muted : 1;
    /* 0x00 */ u8 seqDmaInProgress : 1;
    /* 0x00 */ u8 fontDmaInProgress : 1;
    /* 0x00 */ u8 recalculateVolume : 1;
    /* 0x00 */ u8 stopScript : 1;
    /* 0x00 */ u8 applyBend : 1;
} SequencePlayerFlags;

typedef struct SequenceChannelFlags {
    /* 0x00 */ u8 enabled : 1;
    /* 0x00 */ u8 finished : 1;
    /* 0x00 */ u8 stopScript : 1;
    /* 0x00 */ u8 muted : 1;
    /* 0x00 */ u8 hasInstrument : 1;
    /* 0x00 */ u8 stereoHeadsetEffects : 1;
    /* 0x00 */ u8 largeNotes : 1;
    /* 0x00 */ u8 unused : 1;
    /* 0x01 */ u8 changeFreqScale : 1;
    /* 0x01 */ u8 changeVolume : 1;
    /* 0x01 */ u8 changePan : 1;
} SequenceChannelFlags;

typedef struct {
    /* 0x00 */ OSTask_t unk_00;
    /* 0x40 */ void *unk_40;
    /* 0x44 */ void *unk_44;
    /* 0x48 */ u8 pad_48[0x08];
} unk_func_80017B00; // size = 0x50

typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ void *unk_04;
} unk_func_800186B8; // size = 0x08

typedef struct {
    /* 0x00 */ u8 pad_00[0x03];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 pad_04[0x14];
    /* 0x18 */ u16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ u8 pad_20[0x04];
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u8 pad_26[0x04];
    /* 0x2A */ u16 unk_2A;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x08];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad_40[0x14];
    /* 0x54 */ void *unk_54[4];
    /* 0x64 */ u8 pad_64[0x6C];
    /* 0xD0 */ s8 unk_D0[8];
    /* 0xD8 */ void *unk_D8;
    /* 0xDC */ s16 *unk_DC;
    /* 0xE0 */ u8 unk_E0;
    /* 0xE1 */ u8 pad_E1[0x03];
    /* 0xE4 */ s32 unk_E4;
} unk_func_80018ED4;

typedef struct {
    /* 0x00 */ u8 pad_00[0x04];
    /* 0x04 */ s32 unk_04;
} unk_func_8001926C_loop;

typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u8 pad_04[0x38];
    /* 0x3C */ void *unk_3C;
    /* 0x40 */ u8 pad_40[0x20];
    /* 0x60 */ unk_func_80018ED4 *unk_60;
} unk_func_8001926C_layer;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad_20[0x24];
    /* 0x44 */ unk_func_8001926C_layer *unk_44;
    /* 0x48 */ u8 pad_48[0x88];
    /* 0xD0 */ u32 unk_D0;
    /* 0xD4 */ u8 pad_D4[0x0C];
    /* 0xE0 */ void *unk_E0;
} unk_func_8001926C_note;

typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ f32 unk_3C;
} unk_func_800193B8_playback;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
} unk_func_800193B8_sample;


/* Function prototypes */
s32 AudioThread_Update(void);
s32 AudioThread_UpdateImpl(void);
void AudioThread_InitMesgQueuesInternal(void);
void AudioThread_QueueCmd(u32 arg0, void **arg1);
void AudioThread_QueueCmdU16(s32 arg0, s16 arg1);
void AudioThread_ResetCmdQueue(void);
u32 AudioThread_GetExternalLoadQueueMsg(s32 *arg0);
void AudioThread_GetFontsForSequence(void);
void AudioThread_GetSampleBankIdsOfFont(s32 arg0, s32 *arg1, s32 *arg2);
void AudioThread_WaitForAudioResetQueueP();
s32 AudioThread_ResetAudioHeap(s32 arg0);
void AudioThread_InitExternalPool(s32 arg0, s32 arg1);
void AudioThread_ProcessSeqPlayerCmd(u8 *arg0, u8 *arg1);
void AudioThread_Noop1Cmd(s32 arg0, s32 arg1, s32 arg2);
void AudioThread_Noop1CmdZeroed(void);
void AudioThread_Noop2Cmd(s32 arg0, s32 arg1);
s32 AudioThread_GetSamplePosFromStart(s32 arg0, s32 arg1, s32 arg2);
void AudioThread_GetEnabledSampledNotesCount(void);
u32 AudioThread_NextRandom(void);
void AudioThread_InitMesgQueues(void);


void AudioThread_SetFadeOutTimer(s32 arg0, s32 arg1);
void AudioThread_SetFadeInTimer(s32 arg0, s32 arg1);
void AudioThread_QueueCmdF32(s32 arg0, f32 arg1);
s32 AudioThread_ScheduleProcessCmds(void);
void AudioThread_ProcessCmds(u32 msg);
s32 AudioThread_GetSamplePos(s32 arg0, s32 arg1, s32 arg2, s32 *loopEnd, s32 *samplePosInt);
s32 AudioThread_CountAndReleaseNotes(s32 flags);

#endif // _LIBAUDIO_THREAD_H_
