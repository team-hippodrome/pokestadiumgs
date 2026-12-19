#include "global.h"
#include "libaudio/load.h"
#include "libaudio/thread.h"
#include "libaudio/synthesis.h"
#include "libaudio/os.h"

// Audio thread update (Majora's Mask audio_thread.c order) onwards; split from 14640.c at
// AudioThread_Update, which starts 16-aligned right after 14640.c's .data and .rodata end padding.

extern u8 *D_80121EDC[];
extern void *D_80122A28;
extern void *D_80122A2C;
extern void AudioHeap_PopPersistentCache(s32 arg0);
extern void AudioHeap_SetReverbData(); // no prototype here: the prototyped call compiles differently
extern s32 AudioLoad_GetFontsForSequence(); // K&R definition in 14640.c
extern u32 osSetIntMask(u32);
// Majora's Mask counterpart: AudioThread_Update.
s32 AudioThread_Update(void) {
    u32 sp1C;
    s32 temp_v0;
    temp_v0 = AudioThread_UpdateImpl();
    sp1C = osSetIntMask(1U);
    func_80013A8C();
    osSetIntMask(sp1C);
    return temp_v0;
}

// Close to Ocarina of Time AudioThread_UpdateImpl (src/audio/internal/thread.c); GS counts
// frame DMAs as unsigned, calls func_8000C6D8 after the script loads, does not point
// gWaveSamples[8] into code, keeps the maximum command count at D_8011BE90 + 0x2D2C and gives
// the task a DRAM stack (D_8008FC90). Returns the RSP task to run this frame, or NULL; the
// task waiting for the last update of a multi-update frame is kept in D_8008FA80.
extern void *D_8008FA80;
extern u64 D_800871D0[];
extern s32 AudioHeap_ResetStep(void);
extern s32 AudioSynth_Update(s32, s32 *, s16 *, s32);
// Close to Majora's Mask AudioThread_UpdateImpl; Stadium 2 counts frame DMAs as unsigned, runs the GB channel slots
// (func_8000C6D8) after the script loads and gives the task a DRAM stack (D_8008FC90). Returns the RSP task to run
// this frame, or NULL; the task waiting for the last update of a multi-update frame is kept in D_8008FA80.
s32 AudioThread_UpdateImpl(void) {
    u32 samplesRemainingInAi;
    s32 abiCmdCnt;
    s32 pad;
    s32 j;
    u32 sp5C;
    s16 *curAiBuffer;
    OSTask_t *task;
    s32 index;
    u32 sp4C;
    u32 sp48;
    u32 i;

    gAudioContext.totalTaskCount++;
    if ((gAudioContext.totalTaskCount % gAudioContext.specUnk4) != 0) {
        if (D_80122A20 != NULL) {
            ((void (*)(void))D_80122A20)();
        }

        if (((gAudioContext.totalTaskCount % gAudioContext.specUnk4) + 1) ==
            gAudioContext.specUnk4) {
            return (s32)D_8008FA80;
        } else {
            return (s32)NULL;
        }
    }

    osSendMesg(gAudioContext.unk_6328, (OSMesg)gAudioContext.totalTaskCount, OS_MESG_NOBLOCK);
    gAudioContext.unk_2C38 ^= 1;
    gAudioContext.curAiBufferIndex++;
    gAudioContext.curAiBufferIndex %= 3;
    index = (gAudioContext.curAiBufferIndex - 2 + 3) % 3;
    samplesRemainingInAi = osAiGetLength() / 4;

    if (((volatile AudioContext *)&gAudioContext)->resetTimer < 16) {
        if (gAudioContext.numSamplesPerFrame[index] != 0) {
            Audio_AiSetNextBuffer(gAudioContext.aiBuffers[index], gAudioContext.numSamplesPerFrame[index] * 4);
            if (gAudioContext.aiBuffers[index]) {}
            if (gAudioContext.numSamplesPerFrame[index]) {}
        }
    }

    if (D_80122A20 != NULL) {
        ((void (*)(void))D_80122A20)();
    }

    sp5C = (u32)gAudioContext.curAudioFrameDmaCount;
    for (i = 0; i < (u32)gAudioContext.curAudioFrameDmaCount; i++) {
        if (osRecvMesg((OSMesgQueue *)D_8011E0F0, NULL, OS_MESG_NOBLOCK) == 0) {
            sp5C--;
        }
    }

    if (sp5C != 0) {
        for (i = 0; i < sp5C; i++) {
            osRecvMesg((OSMesgQueue *)D_8011E0F0, NULL, OS_MESG_BLOCK);
        }
    }

    sp48 = MQ_GET_COUNT(&gAudioContext.unk_2260);
    if (sp48 != 0) {
        for (i = 0; i < sp48; i++) {
            osRecvMesg((OSMesgQueue *)D_8011E0F0, NULL, OS_MESG_NOBLOCK);
        }
    }

    gAudioContext.curAudioFrameDmaCount = 0;
    AudioLoad_DecreaseSampleDmaTtls();
    AudioLoad_ProcessLoads(gAudioContext.resetStatus);
    AudioLoad_ProcessScriptLoads();
    func_8000C6D8();

    if (gAudioContext.resetStatus != 0) {
        if (AudioHeap_ResetStep() == 0) {
            if (gAudioContext.resetStatus == 0) {
                osSendMesg(gAudioContext.unk_6324, (OSMesg)(u32)gAudioContext.specId, OS_MESG_NOBLOCK);
            }

            D_8008FA80 = NULL;
            return (s32)NULL;
        }
    }

    if (((volatile AudioContext *)&gAudioContext)->resetTimer > 16) {
        return (s32)NULL;
    }
    if (((volatile AudioContext *)&gAudioContext)->resetTimer != 0) {
        ((volatile AudioContext *)&gAudioContext)->resetTimer++;
    }

    gAudioContext.unk_2C4C = &gAudioContext.unk_2C50[gAudioContext.unk_2C38];
    gAudioContext.unk_2C48 = gAudioContext.abiCmdBufs[gAudioContext.unk_2C38];

    index = gAudioContext.curAiBufferIndex;
    curAiBuffer = gAudioContext.aiBuffers[index];

    gAudioContext.numSamplesPerFrame[index] =
        (s16)((((gAudioContext.samplesPerFrameTarget - samplesRemainingInAi) + 0x80) & ~0xF) + 0x10);
    if (gAudioContext.numSamplesPerFrame[index] < gAudioContext.minAiBufferLength) {
        gAudioContext.numSamplesPerFrame[index] = gAudioContext.minAiBufferLength;
    }

    if (gAudioContext.numSamplesPerFrame[index] > gAudioContext.maxAiBufferLength) {
        gAudioContext.numSamplesPerFrame[index] = gAudioContext.maxAiBufferLength;
    }

    j = 0;
    if (gAudioContext.resetStatus == 0) {
        // The message packs the command ring's read and end positions.
        while (osRecvMesg(gAudioContext.cmdProcQueueP, (OSMesg *)&sp4C, OS_MESG_NOBLOCK) != -1) {
            if (1) {}
            AudioThread_ProcessCmds(sp4C);
            j++;
        }
        if ((j == 0) && (gAudioContext.cmdQueueFinished)) {
            AudioThread_ScheduleProcessCmds();
        }
    }

    gAudioContext.unk_2C48 =
        AudioSynth_Update(gAudioContext.unk_2C48, &abiCmdCnt, curAiBuffer, gAudioContext.numSamplesPerFrame[index]);

    gAudioContext.audioRandom = (gAudioContext.audioRandom + gAudioContext.totalTaskCount) * osGetCount();
    gAudioContext.audioRandom =
        gAudioContext.audioRandom + gAudioContext.aiBuffers[index][gAudioContext.totalTaskCount & 0xFF];

    index = gAudioContext.unk_2C38;
    ((unk_func_80017B00 *)gAudioContext.unk_2C4C)->unk_40 = NULL;
    ((unk_func_80017B00 *)gAudioContext.unk_2C4C)->unk_44 = NULL;

    task = (OSTask_t *)gAudioContext.unk_2C4C;
    task->type = M_AUDTASK;
    task->flags = 0;
    task->ucode_boot = (u64 *)D_80000460;
    task->ucode_boot_size = 0x1000;
    task->ucode_data_size = (size_t)(D_800871D0 - D_80086EF0) * sizeof(u64) - 1;
    task->ucode = (u64 *)D_80000460;
    task->ucode_data = D_80086EF0;
    task->ucode_size = 0x1000;
    task->dram_stack = (u64 *)D_8008FC90;
    task->dram_stack_size = 0;
    task->output_buff = NULL;
    task->output_buff_size = NULL;
    if (1) {}
    task->data_ptr = (u64 *)gAudioContext.abiCmdBufs[index];
    task->data_size = abiCmdCnt * sizeof(Acmd);
    task->yield_data_ptr = NULL;
    task->yield_data_size = 0;

    if (gAudioContext.numAbiCmdsMax < abiCmdCnt) {
        gAudioContext.numAbiCmdsMax = abiCmdCnt;
    }

    if (gAudioContext.specUnk4 == 1) {
        return (s32)gAudioContext.unk_2C4C;
    } else {
        D_8008FA80 = gAudioContext.unk_2C4C;
        return (s32)NULL;
    }
}

extern void AudioScript_SkipForwardSequence(u8 *);
extern void AudioScript_SequencePlayerDisableAsFinished(u8 *);
extern s32 AudioPlayback_SetFontInstrument(s32, s32, s32, s32);
// Majora's Mask counterpart: AudioThread_ProcessGlobalCmd.
void AudioThread_ProcessGlobalCmd(AudioCmd *cmd) {
    s32 i;
    u8 *note;
    u32 flags;
    u8 playerIndex;
    s32 arg;
    u8 *seqPlayer;
    u32 slot;

    playerIndex = cmd->arg0;
    if (!cmd) {} // FAKE
    seqPlayer = (u8 *)gAudioContext.seqPlayers[playerIndex];
    switch (cmd->op) {
        case 0x81:
            AudioLoad_SyncLoadSeqParts(cmd->arg1, cmd->arg2, cmd->data.asInt, &D_8011DFC0);
            break;
        case 0x82:
            AudioLoad_SyncInitSeqPlayer(cmd->arg0, cmd->arg1, cmd->arg2);
            AudioThread_SetFadeInTimer(cmd->arg0, cmd->data.asInt);
            break;
        case 0x85:
            AudioLoad_SyncInitSeqPlayerSkipTicks(cmd->arg0, cmd->arg1, cmd->data.asInt);
            AudioScript_SkipForwardSequence(seqPlayer);
            break;
        case 0x83:
            if (((F78Flags *)seqPlayer)->enabled) {
                switch (cmd->data.asInt) {
                    case 0:
                        AudioScript_SequencePlayerDisableAsFinished(seqPlayer);
                        break;
                    default:
                        AudioThread_SetFadeOutTimer(cmd->arg0, cmd->data.asInt);
                        break;
                }
            }
            break;
        case 0xF0:
            gAudioContext.unk_2C2E = cmd->data.asInt;
            break;
        case 0xF1:
            if (cmd->arg0 == 0xFF) {
                for (i = 0; i < gAudioContext.numSequencePlayers; i++) {
                    ((F78Flags *)(&gAudioContext.seqPlayerRecords[i]))->muted = 1;
                    ((F78Flags *)(&gAudioContext.seqPlayerRecords[i]))->recalculateVolume = 1;
                }
            } else {
                ((F78Flags *)seqPlayer)->muted = 1;
                ((F78Flags *)seqPlayer)->recalculateVolume = 1;
            }
            break;
        case 0xF2:
            if (cmd->data.asInt == 1) {
                for (i = 0; i < gAudioContext.numNotes; i++) {
                    note = i * 0x100 + gAudioContext.notes;
                    flags = (u32)(note + 0xD0);
                    if (((F78Flags *)flags)->enabled && note[0x34] == 0 &&
                        (((unk_func_8001926C_note *)note)->unk_44->unk_60->unk_03 & 8) != 0) {
                        ((F78Flags *)flags)->muted = 1;
                    }
                }
            }
            if (cmd->arg0 == 0xFF) {
                for (i = 0; i < gAudioContext.numSequencePlayers; i++) {
                    ((F78Flags *)(&gAudioContext.seqPlayerRecords[i]))->muted = 0;
                    ((F78Flags *)(&gAudioContext.seqPlayerRecords[i]))->recalculateVolume = 1;
                }
            } else {
                ((F78Flags *)seqPlayer)->muted = 0;
                ((F78Flags *)seqPlayer)->recalculateVolume = 1;
            }
            break;
        case 0xF3:
            AudioLoad_SyncLoadInstrument(cmd->arg0, cmd->arg1, cmd->arg2);
            break;
        case 0xF4:
            AudioLoad_AsyncLoadSampleBank(cmd->arg0, cmd->arg1, cmd->arg2, (s32)&D_8011DFC0);
            break;
        case 0xF5:
            AudioLoad_AsyncLoadFont(cmd->arg0, cmd->arg1, cmd->arg2, (s32)&D_8011DFC0);
            break;
        case 0xFC:
            AudioLoad_AsyncLoadSeq(cmd->arg0, cmd->arg1, cmd->arg2, (s32)&D_8011DFC0);
            break;
        case 0xF6:
            AudioLoad_DiscardSeqFonts(cmd->arg1);
            break;
        case 0x90:
            gAudioContext.activeChannelMasks[cmd->arg0] = cmd->data.asUShort;
            break;
        case 0xF9:
            gAudioContext.resetStatus = 5;
            gAudioContext.specId = cmd->data.asInt;
            break;
        case 0xFA:
            if (cmd->data.asInt == 0) {
                ((unk_func_80018ED4 *)gAudioContext.unk_60EC)->unk_D0[4] = -1;
            } else {
                ((unk_func_80018ED4 *)gAudioContext.unk_60EC)->unk_D0[2] = cmd->arg1;
                ((unk_func_80018ED4 *)gAudioContext.unk_60EC)->unk_D0[1] = cmd->arg0;
                ((unk_func_80018ED4 *)gAudioContext.unk_60EC)->unk_D0[0] = cmd->arg2;
            }
            break;
        case 0xFD:
            flags = cmd->data.asInt + 0x80;
            ((unk_func_80018ED4 *)gAudioContext.unk_60EC)->unk_3C = D_8008EB94[flags];
            ((FDBits *)gAudioContext.unk_60EC)->hi = 1;
            flags = cmd->arg2;
            ((unk_func_80018ED4 *)gAudioContext.unk_60EC)->unk_1A = flags * 4;
            ((unk_func_80018ED4 *)gAudioContext.unk_60EC)->unk_1E = 0x20;
            break;
        case 0xFB:
            D_80122A20 = cmd->data.asPtr;
            break;
        case 0xE4:
            slot = cmd->arg2;
            if (slot == 0xFF) {
                D_80122A28 = cmd->data.asPtr;
            } else if (slot == 0xFE) {
                D_80122A2C = cmd->data.asPtr;
            } else {
                gAudioContext.unk_2D18[cmd->arg2] = cmd->data.asPtr;
            }
            break;
        case 0xE0:
        case 0xE1:
        case 0xE2:
            if (AudioPlayback_SetFontInstrument(cmd->op - 0xE0, cmd->arg1, cmd->arg2, cmd->data.asInt) != 0) {
            }
            break;
        case 0xFE:
            arg = cmd->data.asInt;
            if (arg == 1) {
                for (i = 0; i < gAudioContext.numSequencePlayers; i++) {
                    if (((F78Flags *)(&gAudioContext.seqPlayerRecords[i]))->enabled) {
                        AudioScript_SequencePlayerDisableAsFinished(&gAudioContext.seqPlayerRecords[i]);
                    }
                }
            }
            AudioThread_CountAndReleaseNotes(arg);
            break;

        case 0xE3:
            AudioHeap_PopPersistentCache(cmd->data.asInt);
            break;
        case 0xE5:
            func_800149A8(cmd->arg0, cmd->arg1, cmd->arg2, cmd->data.asInt);
            break;
        case 0xE6:
            AudioHeap_SetReverbData(cmd->arg1, cmd->arg0, cmd->data.asInt, 0);
            break;
    }
}

// Majora's Mask counterpart: AudioThread_SetFadeOutTimer.
void AudioThread_SetFadeOutTimer(s32 arg0, s32 arg1) { SequencePlayerHead *ptr = (SequencePlayerHead *)D_80121EDC[arg0]; if (arg1 == 0) arg1 = 1; ptr->unk_01 = 2; ptr->unk_12 = arg1; ptr->unk_20 = -(ptr->unk_1C / (f32)arg1); }

// Majora's Mask counterpart: AudioThread_SetFadeInTimer.
void AudioThread_SetFadeInTimer(s32 arg0, s32 arg1) { if (arg1 != 0) { SequencePlayerHead *ptr = (SequencePlayerHead *)D_80121EDC[arg0]; ptr->unk_01 = 1; ptr->unk_14 = arg1; ptr->unk_12 = arg1; ptr->unk_1C = 0.0f; ptr->unk_20 = 0.0f; } }


// Majora's Mask counterpart: AudioThread_InitMesgQueuesInternal.
void AudioThread_InitMesgQueuesInternal(void) {
    gAudioContext.cmdWrPos = 0;
    gAudioContext.cmdRdPos = 0;
    gAudioContext.cmdQueueFinished = 0;
    gAudioContext.unk_6328 = &D_801221C0;
    gAudioContext.cmdProcQueueP = &D_801221D8;
    gAudioContext.unk_6324 = &D_801221F0;
    osCreateMesgQueue(gAudioContext.unk_6328, D_80122208, 1);
    osCreateMesgQueue(gAudioContext.cmdProcQueueP, D_80122210, 4);
    osCreateMesgQueue(gAudioContext.unk_6324, D_8012220C, 1);
}

// Same code as Majora's Mask AudioThread_QueueCmd (src/audio/lib/thread.c).
// Appends an 8-byte command (op/args word, data word) to the ring at D_8011BE90 + 0x6390; the
// write position byte is at 0x6314 and the read position byte at 0x6315.
void AudioThread_QueueCmd(u32 arg0, void **arg1) {
    unk_func_800186B8 *cmd = (unk_func_800186B8 *)&gAudioContext.cmdBuf[gAudioContext.cmdWrPos & 0xFF];

    cmd->unk_00 = arg0;
    cmd->unk_04 = *arg1;

    gAudioContext.cmdWrPos++;

    if (gAudioContext.cmdWrPos == gAudioContext.cmdRdPos) {
        gAudioContext.cmdWrPos--;
    }
}

void AudioThread_QueueCmdF32(s32 arg0, f32 arg1) {
    AudioThread_QueueCmd(arg0, &arg1);
}

// Majora's Mask counterpart: AudioThread_QueueCmdS32.
void AudioThread_QueueCmdS32(s32 arg0, s32 arg1) {
    AudioThread_QueueCmd(arg0, &arg1);
}

// Majora's Mask counterpart: AudioThread_QueueCmdS8.
void AudioThread_QueueCmdS8(s32 arg0, s8 arg1) {
    s32 value;

    value = arg1 << 24;
    AudioThread_QueueCmd(arg0, &value);
}

// Majora's Mask counterpart: AudioThread_QueueCmdU16.
void AudioThread_QueueCmdU16(s32 arg0, s16 arg1) {
    s32 value;

    value = arg1 << 16;
    AudioThread_QueueCmd(arg0, &value);
}


// Same code as Majora's Mask AudioThread_ScheduleProcessCmds without the queue-size tracking.
s32 AudioThread_ScheduleProcessCmds(void) {
    s32 ret;

    ret = osSendMesg(gAudioContext.cmdProcQueueP,
                     (OSMesg)((gAudioContext.cmdRdPos & 0xFF) << 8 |
                              (gAudioContext.cmdWrPos & 0xFF)),
                     OS_MESG_NOBLOCK);
    if (ret != -1) {
        gAudioContext.cmdRdPos = gAudioContext.cmdWrPos;
        ret = 0;
    } else {
        return -1;
    }
    return ret;
}

// Majora's Mask counterpart: AudioThread_ResetCmdQueue.
void AudioThread_ResetCmdQueue(void) {
    gAudioContext.cmdRdPos = gAudioContext.cmdWrPos;
    gAudioContext.cmdQueueFinished = 0;
}


extern void AudioThread_ProcessGlobalCmd(AudioCmd *);
extern void AudioThread_ProcessChannelCmd(u8 *, AudioCmd *);

// Same code as Ocarina of Time Audio_ProcessCmd (src/code/audio_thread.c); GS treats every
// op >= 0xE0 as global and keeps the sequence players as a pointer array.
void AudioThread_ProcessCmd(AudioCmd *cmd) {
    SequencePlayerHead *seqPlayer;
    u16 channelMask;
    s32 i;

    if ((cmd->op & 0xF0) >= 0xE0) {
        AudioThread_ProcessGlobalCmd(cmd);
        return;
    }

    if (cmd->arg0 < gAudioContext.numSequencePlayers) {
        seqPlayer = gAudioContext.seqPlayers[cmd->arg0];
        if (cmd->op & 0x80) {
            AudioThread_ProcessGlobalCmd(cmd);
            return;
        }
        if (cmd->op & 0x40) {
            AudioThread_ProcessSeqPlayerCmd((u8 *)seqPlayer, (u8 *)cmd);
            return;
        }
        if (cmd->arg1 < 0x10) {
            AudioThread_ProcessChannelCmd(seqPlayer->channels[cmd->arg1], cmd);
            return;
        }
        if (cmd->arg1 == 0xFF) {
            channelMask = gAudioContext.activeChannelMasks[cmd->arg0];
            for (i = 0; i < 16; i++) {
                if (channelMask & 1) {
                    AudioThread_ProcessChannelCmd(seqPlayer->channels[i], cmd);
                }
                channelMask = channelMask >> 1;
            }
        }
    }
}

// File data between AudioLoad_ScriptLoad's and AudioThread_ProcessCmds's statics (rom.yaml .data window).
// D_8008FA80 is probably the audio update's waiting-task static.
void *D_8008FA80 = NULL;
s32 D_8008FA84 = 0;


// Same code as Ocarina of Time Audio_ProcessCmds (src/code/audio_thread.c).
void AudioThread_ProcessCmds(u32 msg) {
    static u8 sCurCmdRdPos = 0;
    AudioCmd *cmd;
    u8 endPos;

    if (!gAudioContext.cmdQueueFinished) {
        sCurCmdRdPos = msg >> 8;
    }

    while (TRUE) {
        endPos = msg & 0xFF;
        if (sCurCmdRdPos == endPos) {
            gAudioContext.cmdQueueFinished = FALSE;
            break;
        }
        cmd = &gAudioContext.cmdBuf[sCurCmdRdPos++ & 0xFF];
        if (cmd->op == 0xF8) {
            gAudioContext.cmdQueueFinished = TRUE;
            break;
        }
        AudioThread_ProcessCmd(cmd);
        cmd->op = 0;
    }
}

// Majora's Mask counterpart: AudioThread_GetExternalLoadQueueMsg.
u32 AudioThread_GetExternalLoadQueueMsg(s32 *arg0) {
    void *sp1C;

    if (osRecvMesg(&D_8011DFC0, &sp1C, 0) == -1) {
        *arg0 = 0;
        return 0U;
    }
    *arg0 = (s32) sp1C & 0xFFFFFF;
    return (u32) sp1C >> 0x18;
}

void AudioThread_GetFontsForSequence(void) {
    AudioLoad_GetFontsForSequence();
}

// Majora's Mask counterpart: AudioThread_GetSampleBankIdsOfFont.
void AudioThread_GetSampleBankIdsOfFont(s32 arg0, s32 *arg1, s32 *arg2) { *arg1 = gAudioContext.soundFonts[arg0].sampleBankId1; *arg2 = gAudioContext.soundFonts[arg0].sampleBankId2; }

// Majora's Mask counterpart: func_80193C5C: 1 once the audio heap reset for the current spec finished, -1 for another spec, 0 while pending
s32 func_80018ACC(void) { struct { s32 msg; s32 spare; } local; if (osRecvMesg(D_801221B4, (OSMesg *)&local.msg, 0) == -1) return 0; if (local.msg != D_8011F2E5) return -1; return 1; }


// Majora's Mask counterpart: AudioThread_WaitForAudioResetQueueP.
void AudioThread_WaitForAudioResetQueueP() {
    s32 status;
    OSMesg msg;

    do {
        status = -1;
    } while (osRecvMesg(gAudioContext.unk_6324, &msg, 0) != status);
}
extern void AudioThread_QueueCmdS32(s32 arg0, s32 arg1);
s32 AudioThread_ResetAudioHeap(s32 arg0) {
    s32 status;
    Func80018B78Locals local;

    AudioThread_WaitForAudioResetQueueP(arg0);
    status = gAudioContext.resetStatus;
    if (status == 0) {
    } else {
        AudioThread_ResetCmdQueue();
        if (arg0 == gAudioContext.specId) {
            return -2;
        }
        if (status >= 3) {
            gAudioContext.specId = arg0;
            return -3;
        }
        osRecvMesg(gAudioContext.unk_6324, &local.message, 1);
    }
    AudioThread_WaitForAudioResetQueueP();
    AudioThread_QueueCmdS32(0xF9000000, arg0);
    AudioThread_ScheduleProcessCmds();
}

extern s32 D_8008FA78;
void AudioThread_PreNMIInternal(void) {
    volatile s32 *word_ptr;
    volatile u8 *byte_ptr;
    word_ptr = (s32 *)&gAudioContext.resetTimer;
    word_ptr[0] = 1;
    if (D_8008FA78 != 0) {
        AudioThread_ResetAudioHeap(0);
        byte_ptr = &gAudioContext.resetStatus;
        byte_ptr[0] = 0;
    }
}

// Majora's Mask counterpart: AudioThread_GetChannelIO.
s8 AudioThread_GetChannelIO(s32 arg0, s32 arg1, s32 arg2)
{
  SequencePlayerHead *temp_v1;
  unk_func_80018ED4 *new_var2;
  temp_v1 = (SequencePlayerHead *)D_80121EDC[arg0];
  if (((u32) (*((u32 *) temp_v1))) >> 31)
  {
    new_var2 = (unk_func_80018ED4 *)temp_v1->channels[arg1];
    return new_var2->unk_D0[arg2];
  }
  return -1;
}

extern u8 *D_80121EDC[]; s8 AudioThread_GetSeqPlayerIO(s32 arg0, s32 arg1) { return ((SequencePlayerHead *)D_80121EDC[arg0])->unk_158[arg1]; }

extern s32 D_8011EBD0;
extern void AudioHeap_InitPool(s32 *, s32, s32);
// Majora's Mask counterpart: AudioThread_InitExternalPool.
void AudioThread_InitExternalPool(s32 arg0, s32 arg1) {
    AudioHeap_InitPool(&D_8011EBD0, arg0, arg1);
}

extern s32 D_8011EBD0; void AudioThread_ResetExternalPool(void) { D_8011EBD0 = 0; }

// Flag byte at offset 0 of a sequence player; AudioThread_ProcessSeqPlayerCmd sets recalculateVolume (0x04)
// and applyBend (0x01). Names follow the Majora's Mask SequencePlayerHead bitfield.

// Same code as Majora's Mask AudioThread_ProcessSeqPlayerCmd (src/audio/lib/thread.c).
// arg1 is an 8-byte audio command: opcode at 0x0, argument bytes at 0x2 and 0x3, data at 0x4.
void AudioThread_ProcessSeqPlayerCmd(u8 *arg0, u8 *arg1) {
    f32 fade_volume;

    switch (((AudioCmd *)arg1)->op) {
        case 0x41:
            if (((SequencePlayerHead *)arg0)->unk_2C != ((AudioCmd *)arg1)->data.asFloat) {
                ((SequencePlayerHead *)arg0)->unk_2C = ((AudioCmd *)arg1)->data.asFloat;
                ((SequencePlayerFlags *)arg0)->recalculateVolume = TRUE;
            }
            break;

        case 0x47:
            ((SequencePlayerHead *)arg0)->unk_08 = ((AudioCmd *)arg1)->data.asInt * 48;
            break;

        case 0x49:
            ((SequencePlayerHead *)arg0)->unk_0C = ((AudioCmd *)arg1)->data.asInt * 48;
            break;

        case 0x4E:
            ((SequencePlayerHead *)arg0)->unk_0C = ((AudioCmd *)arg1)->data.asInt;
            break;

        case 0x48:
            ((SequencePlayerHead *)arg0)->unk_0E = ((AudioCmd *)arg1)->data.asSbyte;
            break;

        case 0x46:
            ((SequencePlayerHead *)arg0)->unk_158[((AudioCmd *)arg1)->arg2] = ((AudioCmd *)arg1)->data.asSbyte;
            break;

        case 0x4A:
            fade_volume = (s32)((AudioCmd *)arg1)->arg1 / 127.0f;
            goto apply_fade;

        case 0x4B:
            fade_volume = ((s32)((AudioCmd *)arg1)->arg1 / 100.0f) * ((SequencePlayerHead *)arg0)->unk_1C;
        apply_fade:
            if (((SequencePlayerHead *)arg0)->unk_01 != 2) {
                ((SequencePlayerHead *)arg0)->unk_24 = ((SequencePlayerHead *)arg0)->unk_1C;
                if (((AudioCmd *)arg1)->data.asInt == 0) {
                    ((SequencePlayerHead *)arg0)->unk_1C = fade_volume;
                } else {
                    s32 fade_timer = ((AudioCmd *)arg1)->data.asInt;

                    ((SequencePlayerHead *)arg0)->unk_01 = 0;
                    ((SequencePlayerHead *)arg0)->unk_12 = fade_timer;
                    ((SequencePlayerHead *)arg0)->unk_20 = (fade_volume - ((SequencePlayerHead *)arg0)->unk_1C) / fade_timer;
                }
            }
            break;

        case 0x4C:
            if (((SequencePlayerHead *)arg0)->unk_01 != 2) {
                if (((AudioCmd *)arg1)->data.asInt == 0) {
                    ((SequencePlayerHead *)arg0)->unk_1C = ((SequencePlayerHead *)arg0)->unk_24;
                } else {
                    s32 fade_timer = ((AudioCmd *)arg1)->data.asInt;

                    ((SequencePlayerHead *)arg0)->unk_01 = 0;
                    ((SequencePlayerHead *)arg0)->unk_12 = fade_timer;
                    ((SequencePlayerHead *)arg0)->unk_20 = (((SequencePlayerHead *)arg0)->unk_24 - ((SequencePlayerHead *)arg0)->unk_1C) / fade_timer;
                }
            }
            break;

        case 0x4D:
            ((SequencePlayerHead *)arg0)->unk_34 = ((AudioCmd *)arg1)->data.asFloat;
            if (((SequencePlayerHead *)arg0)->unk_34 == 1.0f) {
                ((SequencePlayerFlags *)arg0)->applyBend = FALSE;
            } else {
                ((SequencePlayerFlags *)arg0)->applyBend = TRUE;
            }
            break;

        default:
            break;
    }
}

extern void AudioHeap_LoadFilter(s16 *filter, s32 lowPassCutoff, s32 highPassCutoff);
// Flag bytes at offsets 0 and 1 of a sequence channel; AudioThread_ProcessChannelCmd writes muted (0x10 in
// byte 0) and the change flags in byte 1. Names follow the Majora's Mask SequenceChannel
// bitfields.

// Close to Majora's Mask AudioThread_ProcessChannelCmd (src/audio/lib/thread.c); GS has one
// extra opcode, 0x15, which stores the command's unsigned byte as a u16 at channel + 0x2A.
// GS channel offsets: vibrato rate/depth targets at 0x18/0x1A, combFilterGain at 0x24,
// seqScriptIO at 0xD0, sfxState at 0xD8, filter at 0xDC, stereo byte at 0xE0 and
// startSamplePos at 0xE4.
void AudioThread_ProcessChannelCmd(u8 *channel, AudioCmd *cmd) {
    u8 filterCutoff;

    switch (cmd->op) {
        case 0x1:
            if (((unk_func_80018ED4 *)channel)->unk_2C != cmd->data.asFloat) {
                ((unk_func_80018ED4 *)channel)->unk_2C = cmd->data.asFloat;
                ((SequenceChannelFlags *)channel)->changeVolume = TRUE;
            }
            break;

        case 0x2:
            if (((unk_func_80018ED4 *)channel)->unk_30 != cmd->data.asFloat) {
                ((unk_func_80018ED4 *)channel)->unk_30 = cmd->data.asFloat;
                ((SequenceChannelFlags *)channel)->changeVolume = TRUE;
            }
            break;

        case 0x3:
            if (channel[0xA] != cmd->data.asSbyte) {
                channel[0xA] = cmd->data.asSbyte;
                ((SequenceChannelFlags *)channel)->changePan = TRUE;
            }
            break;

        case 0x7:
            if (channel[0xA] != cmd->data.asSbyte) {
                channel[0xB] = cmd->data.asSbyte;
                ((SequenceChannelFlags *)channel)->changePan = TRUE;
            }
            break;

        case 0x4:
            if (((unk_func_80018ED4 *)channel)->unk_3C != cmd->data.asFloat) {
                ((unk_func_80018ED4 *)channel)->unk_3C = cmd->data.asFloat;
                ((SequenceChannelFlags *)channel)->changeFreqScale = TRUE;
            }
            break;

        case 0x5:
            if (channel[0x4] != cmd->data.asSbyte) {
                channel[0x4] = cmd->data.asSbyte;
            }
            break;

        case 0x11:
            if (channel[0x8] != cmd->data.asSbyte) {
                channel[0x8] = cmd->data.asSbyte;
            }
            break;

        case 0x12:
            channel[0x10] = cmd->data.asSbyte;
            break;

        case 0x6:
            if (cmd->arg2 < 8) {
                ((unk_func_80018ED4 *)channel)->unk_D0[cmd->arg2] = cmd->data.asSbyte;
            }
            break;

        case 0x8:
            ((SequenceChannelFlags *)channel)->muted = cmd->data.asSbyte;
            break;

        case 0x9:
            channel[0x3] = cmd->data.asSbyte;
            break;

        case 0xA:
            ((unk_func_80018ED4 *)channel)->unk_1A = cmd->data.asUbyte * 8;
            ((unk_func_80018ED4 *)channel)->unk_1E = 1;
            break;

        case 0xB:
            ((unk_func_80018ED4 *)channel)->unk_18 = cmd->data.asUbyte * 32;
            ((unk_func_80018ED4 *)channel)->unk_1C = 1;
            break;

        case 0xC:
            channel[0xF] = cmd->data.asUbyte;
            break;

        case 0xD:
            ((unk_func_80018ED4 *)channel)->unk_24 = cmd->data.asUShort;
            break;

        case 0xE:
            channel[0xE0] = cmd->data.asUbyte;
            break;

        case 0xF:
            ((unk_func_80018ED4 *)channel)->unk_E4 = cmd->data.asInt;
            break;

        case 0x10:
            ((unk_func_80018ED4 *)channel)->unk_D8 = cmd->data.asPtr;
            break;

        case 0x13:
            filterCutoff = cmd->arg2;
            if (cmd->data.asPtr != NULL) {
                ((unk_func_80018ED4 *)channel)->unk_DC = cmd->data.asPtr;
            }
            if (((unk_func_80018ED4 *)channel)->unk_DC != NULL) {
                AudioHeap_LoadFilter(((unk_func_80018ED4 *)channel)->unk_DC, filterCutoff >> 4, filterCutoff & 0xF);
            }
            break;

        case 0x14:
            channel[0xC] = cmd->data.asUbyte;
            break;

        case 0x15:
            ((unk_func_80018ED4 *)channel)->unk_2A = cmd->data.asUbyte;
            break;

        default:
            break;
    }
}

// Majora's Mask counterpart: AudioThread_Noop1Cmd (Stadium 2 uses op 0xFA to feed the sound effect channel's inputs)
void AudioThread_Noop1Cmd(s32 arg0, s32 arg1, s32 arg2) {
    AudioThread_QueueCmdS32(((arg0 & 0xFF) << 0x10) | 0xFA000000 | ((arg1 & 0xFF) << 8) | (arg2 & 0xFF), 1);
}

// Majora's Mask counterpart: AudioThread_Noop1CmdZeroed.
void AudioThread_Noop1CmdZeroed(void) {
    AudioThread_QueueCmdS32(0xFA000000, 0);
}

// Majora's Mask counterpart: AudioThread_Noop2Cmd (Stadium 2: op 0xFD, the sound effect channel's pitch)
void AudioThread_Noop2Cmd(s32 arg0, s32 arg1) {
    AudioThread_QueueCmdS32((arg1 & 0xFF) | 0xFD000000, arg0);
}

extern OSMesgQueue *D_801221B8; void AudioThread_WaitForAudioTask(void) { osRecvMesg(D_801221B8, NULL, 0); osRecvMesg(D_801221B8, NULL, 1); }

// Majora's Mask counterpart: AudioThread_GetSamplePosFromStart.
s32 AudioThread_GetSamplePosFromStart(s32 arg0, s32 arg1, s32 arg2) {
    s32 locals[4];
    if (AudioThread_GetSamplePos(arg0, arg1, arg2, &locals[2], &locals[1]) == 0) {
        return 0;
    }
    return locals[1];
}

// Majora's Mask counterpart: AudioThread_GetSamplePosUntilEnd.
s32 AudioThread_GetSamplePosUntilEnd(s32 arg0, s32 arg1, s32 arg2) {
    s32 locals[4];
    if (AudioThread_GetSamplePos(arg0, arg1, arg2, &locals[2], &locals[1]) == 0) {
        return 0;
    }
    return locals[2] - locals[1];
}

// Same code as Majora's Mask AudioThread_GetSamplePos (src/audio/lib/thread.c); GS reaches
// the sequence player through the pointer table D_80121EDC, and its note fields sit at
// smaller offsets (parentLayer at 0x44, the isSyntheticWave flag word at 0xD0, tunedSample
// at 0xE0; Majora's Mask uses 0x48, 0xD8 and 0xE8).
// Returns TRUE and writes the sample's loop end and the note's integer sample position when
// the layer's note is still owned by that layer and plays a real sample.
s32 AudioThread_GetSamplePos(s32 arg0, s32 arg1, s32 arg2, s32 *loopEnd, s32 *samplePosInt) {
    SequencePlayerHead *seqPlayer = (SequencePlayerHead *)D_80121EDC[arg0];
    unk_func_8001926C_layer *layer;
    unk_func_8001926C_note *note;
    TunedSample *tunedSample;

    if ((*(u32 *)seqPlayer >> 31) && (*(u32 *)seqPlayer->channels[arg1] >> 31)) {
        layer = (unk_func_8001926C_layer *)((unk_func_80018ED4 *)seqPlayer->channels[arg1])->unk_54[arg2];
        if (layer == NULL) {
            return FALSE;
        }

        if (layer->unk_00 >> 31) {
            if (layer->unk_3C == NULL) {
                return FALSE;
            }

            if (!((layer->unk_00 << 4) >> 31)) {
                return FALSE;
            }

            note = (unk_func_8001926C_note *)layer->unk_3C;
            if (layer == note->unk_44) {
                if (((note->unk_D0 << 13) >> 31) == TRUE) {
                    return FALSE;
                }

                tunedSample = (TunedSample *)note->unk_E0;
                if (tunedSample == NULL) {
                    return FALSE;
                }
                *loopEnd = ((unk_func_8001926C_loop *)tunedSample->sample->loop)->unk_04;
                *samplePosInt = note->unk_1C;
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

s32 AudioThread_CountAndReleaseNotes(s32 flags);

void AudioThread_GetEnabledNotesCount(void) {
    AudioThread_CountAndReleaseNotes(0);
}

void AudioThread_GetEnabledSampledNotesCount(void) {
    AudioThread_CountAndReleaseNotes(2);
}

// Same code as Ocarina of Time func_800E66C0 (src/audio/internal/thread.c), which counts
// the notes still playing and, for odd flags, releases them; GS's audio context is
// D_8011BE90 with the note count at 0x2C28, 0x100-byte notes from the pointer at
// 0x3468, and the release rate at 0x2BF8.
s32 AudioThread_CountAndReleaseNotes(s32 flags) {
    typedef struct { u8 unk_bits : 3; u8 release : 1; u8 state : 4; } AdsrAction;
    typedef struct {
        u32 enabled : 1;
        u32 needs_init : 1;
        u32 finished : 1;
        u32 unused : 1;
        u32 strong_right : 1;
        u32 strong_left : 1;
        u32 strong_reverb_right : 1;
        u32 strong_reverb_left : 1;
        u32 reverb_index : 3;
        u32 book_offset : 2;
        u32 is_synthetic_wave : 1;
        u32 has_two_parts : 1;
        u32 use_haas_effect : 1;
        u32 unk_bits : 16;
    } NoteSampleFlags;
    typedef struct { u8 unk_00[0x30]; u8 playback[0xA0]; u8 sample_state[0x30]; } Note;
    s32 count;
    u8 *playback;
    u8 *sample_state;
    s32 i;
    Note *note;
    u8 *tuned_sample;

    count = 0;
    for (i = 0; i < gAudioContext.numNotes; i++) {
        note = (Note *)(gAudioContext.notes + i * 0x100);
        playback = note->playback;
        if (((NoteSampleFlags *)note->sample_state)->enabled) {
            sample_state = note->sample_state;
            if (((AdsrAction *)(playback + 0x30))->state != 0) {
                if (flags >= 2) {
                    tuned_sample = ((unk_func_800193B8_sample *)sample_state)->unk_10;
                    if (tuned_sample == NULL || ((NoteSampleFlags *)sample_state)->is_synthetic_wave) {
                        continue;
                    }
                    if ((*(Sample **)tuned_sample)->medium == 0) {
                        continue;
                    }
                }

                count++;
                if ((flags & 1) == 1) {
                    ((unk_func_800193B8_playback *)playback)->unk_3C = gAudioContext.updatesPerFrameInv;
                    ((AdsrAction *)(playback + 0x30))->release = 1;
                }
            }
        }
    }
    return count;
}


// Same code as Ocarina of Time Audio_NextRandom (src/code/audio_thread.c).
u32 AudioThread_NextRandom(void) {
    static u32 sAudioRandom = 0x12345678;
    static u32 sAudioRandomPrev = 0x11111111;
    u32 count = osGetCount();

    sAudioRandom = (gAudioContext.totalTaskCount + sAudioRandom + count) *
                   (gAudioContext.audioRandom + 0x1234567);
    sAudioRandom = (sAudioRandom & 1) + (sAudioRandom * 2) + sAudioRandomPrev;
    sAudioRandomPrev = count;
    return sAudioRandom;
}


// Majora's Mask counterpart: AudioThread_InitMesgQueues.
void AudioThread_InitMesgQueues(void) {
    AudioThread_InitMesgQueuesInternal();
}
