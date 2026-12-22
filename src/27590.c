#include "229E0.h"
#include "27590.h"
#include "libaudio/thread.h"
#include "libaudio/audio_context.h"


// Sounds per bank, summed by Audio_BuildAndDispatchSoundEvent.
const u8 D_800A3990[] = { 8, 15, 18, 12, 8, 11, 13, 6, 26, 12, 12, 7, 25 };



extern AudioTuneRecord_80026990 D_800918DC[];

/* Returns a random scale for a sound voice in [1.0, base], weighted by the
 * record that the upper bits of `arg0` select. */
f32 Audio_GetRandomScale(u8 arg0) {
    u16 value;
    u16 result;
    u16 sum;
    u16 upper;
    /* The four u16 locals above live at 0x38..0x3E; these two unused slots
       keep the frame at 0x40, which in turn places index at 0x24 and the
       incoming argument at 0x28. */
    u32 pad1;
    u32 pad2;
    u8 index;
    u8 col;

    /* arg0 packs a column selector in its low two bits; the remaining bits
       index the record table one-based, so index is upper - 1. */
    upper = arg0 >> 2;
    index = upper - 1;
    if (index == 2) {
        value = AudioThread_NextRandom() & 0x7FFF;
        result = (u16)((D_800918DC[index].unk_00 * value) / 32767);
    } else {
        result = 0;
        sum = 0;
        value = AudioThread_NextRandom() & 0x7FFF;
        upper = (u16)((D_800918DC[index].unk_02 * value) / 32767);
        /* Add weights while their running total stays under the target. */
        while (sum < upper) {
            if (D_800918DC[index].unk_00 < result) {
                break;
            }
            sum += D_80091814[result++];
        }
    }
    value = AudioThread_NextRandom() & 0x7FFF;
    if (value < 0x3FFF) {
        col = arg0 & 3;
        return (f32)result * (D_800918BC[col][0] - 1.0f) / (f32)D_800918DC[index].unk_00 + 1.0f;
    }
    col = arg0 & 3;
    return (f32)result * (D_800918C0[col][0] - 1.0f) / (f32)D_800918DC[index].unk_00 + 1.0f;
}

void Audio_DebugSampleHistogram(u8 mode) {
    s32 i;
    for (i = 0; i < 100; i++) D_800D19A0[i] = 0;
    for (i = 0; i < 1000; i++) {
        osSyncPrintf("%f\n", (f64)Audio_GetRandomScale(mode));
    }
    for (i = 0; i < 100; i++) {
        osSyncPrintf("%2d : %3d\n", i, D_800D19A0[i]);
    }
}

void Audio_ProcessChannelEvent(AudioChannelEvent *event, s32 arg1) {
    PackedRecord *entry;
    if (event->slot == 15) {
        D_800918E8 = Audio_NextChannelIndex(Audio_SetupEventVoice(event, D_800918E8));
        return;
    }
    entry = &D_80090C84[event->slot];
    if (((u8 *)entry)[6] == 1) {
        switch (((u8 *)entry)[0]) {
        case 1:
            Audio_ReleaseEventSlot(event->slot);
            break;
        case 3:
            ((u8 *)entry)[0] = 2;
            break;
        case 4:
            return;
        }
        entry = &D_80090C84[event->slot];
    }
    if (((unk_D_80090C84 *)entry)->unk_04 != event->sound) {
        D_800918E8 = Audio_ConfigureEventChannel(event, D_800918E8);
        return;
    }
    switch (((u8 *)entry)[0]) {
    case 2:
        ((u8 *)entry)[0] = 3;
        Audio_UpdateEventVoiceParameters(event, ((u8 *)&D_80090C84[event->slot])[1], 0);
        ((u8 *)&D_80090C84[event->slot])[6] = 1;
        return;
    case 4:
        return;
    }
    *entry = D_80090CFC;
}

s32 Audio_ConfigureEventChannel(AudioChannelEvent *event, u8 request) {
    u8 channel;
    Audio_ReleaseEventSlot(event->slot);
    channel = Audio_SetupEventVoice(event, request);
    ((unk_D_80090C84 *)&D_80090C84[event->slot])->unk_01 = channel;
    ((unk_D_80090C84 *)&D_80090C84[event->slot])->unk_04 = event->sound;
    ((unk_D_80090C84 *)&D_80090C84[event->slot])->unk_03 = event->kind;
    if (event->kind == 0) {
        ((unk_D_80090C84 *)&D_80090C84[event->slot])->unk_00 = 1;
    } else {
        ((unk_D_80090C84 *)&D_80090C84[event->slot])->unk_00 = 4;
    }
    ((unk_D_80090C84 *)&D_80090C84[event->slot])->unk_06 = 1;
    return Audio_NextChannelIndex(channel);
}

/* Stops the channel used by sound event slot `arg0` and clears the slot. */
void Audio_ReleaseEventSlot(u8 arg0) {
    AudioThread_QueueCmdS8(0x06020000 | (((u8 *) &D_80090C84[arg0])[1] << 8), 0);
    D_80090C84[arg0] = D_80090CFC;
}

u8 Audio_SetupEventVoice(AudioChannelEvent *arg0, u8 request) {
    request = (u8)Audio_SelectEventChannel(arg0, request);
    Audio_UpdateEventVoiceParameters(arg0, request, 1);
    D_80090BC1[request * 12] = ((u8 *)D_80090D28)[arg0->sound * 16 + 12];
    AudioThread_QueueCmdS8(((0x06020000 | (((u32)request & 0xFF) << 8)) | 1), (s8)((u8 *)D_80090D28)[arg0->sound * 16]);
    AudioThread_QueueCmdS8((0x06020000 | (((u32)request & 0xFF) << 8)), 1);
    AudioThread_QueueCmdS8(((0x06020000 | (((u32)request & 0xFF) << 8)) | 3), (s8)((((u8 *)D_80090D28)[arg0->sound * 16] & 0x80) >> 7));
    return request;
}

void Audio_UpdateEventVoiceParameters(void *arg0, u8 channel, u8 reset) {
    if (reset) {
        ((unk_D_80090BB8 *)&sSfxChannelRecords[channel])->unk_00 = ((unk_D_80090D28 *)D_80090D28)[((AudioVoiceParameters *)arg0)->sound].unk_01;
        ((unk_D_80090BB8 *)&sSfxChannelRecords[channel])->unk_01 = ((unk_D_80090D28 *)D_80090D28)[((AudioVoiceParameters *)arg0)->sound].unk_08;
    }
    ((unk_D_80090BB8 *)&sSfxChannelRecords[channel])->unk_04 = ((unk_D_80090D28 *)D_80090D28)[((AudioVoiceParameters *)arg0)->sound].unk_04 * ((AudioVoiceParameters *)arg0)->pitch;
    if (((unk_D_80090BB8 *)&sSfxChannelRecords[channel])->unk_04 > 4.0) {
        ((unk_D_80090BB8 *)&sSfxChannelRecords[channel])->unk_04 = 4.0f;
    } else if (((unk_D_80090BB8 *)&sSfxChannelRecords[channel])->unk_04 < 0.01) {
        ((unk_D_80090BB8 *)&sSfxChannelRecords[channel])->unk_04 = 0.01f;
    }
    if (((unk_D_80090D28 *)D_80090D28)[((AudioVoiceParameters *)arg0)->sound].unk_0D & 0xF0) {
        ((unk_D_80090BB8 *)&sSfxChannelRecords[channel])->unk_04 *= Audio_GetRandomScale(((unk_D_80090D28 *)D_80090D28)[((AudioVoiceParameters *)arg0)->sound].unk_0D >> 4);
    }
    if (((unk_D_80090D28 *)D_80090D28)[((AudioVoiceParameters *)arg0)->sound].unk_0D & 1) {
        if (*((AudioVoiceParameters *)arg0)->pan >= 64) {
            ((unk_D_80090BB8 *)&sSfxChannelRecords[channel])->unk_02 = 127;
        } else if (*((AudioVoiceParameters *)arg0)->pan < -64) {
            ((unk_D_80090BB8 *)&sSfxChannelRecords[channel])->unk_02 = 0;
        } else {
            ((unk_D_80090BB8 *)&sSfxChannelRecords[channel])->unk_02 = *((AudioVoiceParameters *)arg0)->pan + 64;
        }
    } else {
        ((unk_D_80090BB8 *)&sSfxChannelRecords[channel])->unk_02 = ((AudioVoiceParameters *)arg0)->balance;
    }
}

s32 Audio_SelectEventChannel(void *arg0, u8 request) {
    u8 i;
    u8 scanned;
    u32 next;
    for (i = 0; i < 16; i++) {
        ((u8 *)&sSfxChannelRecords[(u32)i])[8] = AudioThread_GetChannelIO(2, i, 2);
    }
    next = Audio_FindEnabledChannel((AudioChannelMask *)arg0, request, 0);
    request = next;
    scanned = 0;
    while (((u8 *)&sSfxChannelRecords[(u32)next])[8] == 1 && scanned < ((AudioChannelGroup *)arg0)->count) {
        next = Audio_FindEnabledChannel((AudioChannelMask *)arg0, request, 1);
        request = next;
        scanned++;
    }
    if (((u8 *)&sSfxChannelRecords[(u32)next])[8] == 1) {
        request = Audio_FindLowestPriorityChannel((AudioChannelGroup *)arg0, request);
    }
    return request;
}

u8 Audio_FindEnabledChannel(AudioChannelMask *state, u8 channel, u8 advance) {
    if (advance) {
        channel = Audio_NextChannelIndex(channel);
    }
    if (!((state->mask >> channel) & 1)) {
        s32 next;
        do {
            next = Audio_NextChannelIndex(channel);
            channel = next;
        } while (!((state->mask >> next) & 1));
    }
    return channel;
}

/* Returns the channel after `channel`, wrapping from 15 back to 0. */
s32 Audio_NextChannelIndex(u8 channel) {
    if (channel < 0xF) {
        channel++;
    } else {
        channel = 0;
    }
    return channel;
}

u8 Audio_FindLowestPriorityChannel(AudioChannelGroup *state, u8 channel) {
    u8 best = channel;
    u8 i;
    for (i = 1; i < state->count; i++) {
        Candidate27F7CRecord *bestRecord = &sSfxChannelRecords[best];
        s32 next = Audio_FindEnabledChannel(&state->channels, channel, 1);
        channel = next;
        if (((u8 *)&sSfxChannelRecords[next])[9] < ((u8 *)bestRecord)[9]) {
            best = next;
        }
    }
    return best;
}


/* Per-frame update of the sound effect engine: runs the ramp request, reads
 * each channel's state port, then advances every event slot, releasing slots
 * whose sound finished or whose hold time ran out. */
void Audio_UpdateSoundEvents(void) {
    u8 i;
    u8 *p;

    if ((u8)D_80090BB0 != 0) {
        Audio_UpdateRampRequest();
        for (i = 0; i < 16; i++) {
            ((u8 *)&sSfxChannelRecords[i])[8] = AudioThread_GetChannelIO(2, i, 2);
        }
        for (i = 0; i < 15; i++) {
            p = (u8 *)&D_80090C84[i];
            switch (p[0]) {
                case 1:
                case 3:
                    p[0] = 2;
                    break;
                case 4:
                    if (p[2] < p[3]) {
                        p[2]++;
                        break;
                    }
                    /* fallthrough */
                case 2:
                    Audio_ReleaseEventSlot(i);
                    break;
                case 0:
                default:
                    D_80090C84[i] = D_80090CFC;
                    break;
            }
        }
        for (i = 0; i < 15; i++) {
            ((u8 *)&D_80090C84[i])[6] = 0;
        }
    }
}

/*
 * Callback that fills a Candidate275E8Bits record: sets value to D_80090BBC[arg0][0] and active to 1,
 * then returns arg0. No direct caller found. The address is passed by Audio_StartSoundEngine (same file) as the
 * argument of command 0xE4000000 (//@src/27590.c, line 521).
 */
s32 func_800275E8(u8 arg0, Candidate275E8Bits *arg1) {
    arg1->value = D_80090BBC[arg0][0];
    arg1->active = 1;
    if (arg1->active == 1) {
        return arg0;
    }
}

// Consumes the pending mode request and advances a timed sequence of command 0x49 values.
// A call without a request resets the elapsed ticks and signed command value.
void Audio_UpdateRampRequest(void) {
    static u16 sAudioRequestTicks = 0;
    static s8 sAudioRequestValue = 0;
    s32 divisor;
    u16 interval;

    if (D_80090BB4 != 0) {
        D_80090BB4--;
        switch (D_80090BB4) {
        case 4:
            divisor = 15;
            break;
        case 6:
            divisor = 18;
            break;
        case 11:
            divisor = 30;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        default:
            divisor = 80;
            break;
        }
        if (sAudioRequestTicks < 450) {
            interval = 450 / divisor;
            if (sAudioRequestTicks % interval == 0) {
                AudioThread_QueueCmdS32(0x49000000, ++sAudioRequestValue);
            }
            sAudioRequestTicks++;
        }
    } else {
        sAudioRequestTicks = 0;
        sAudioRequestValue = 0;
    }
    D_80090BB4 = 0;
}

/* Plays sound `arg0` with the default resource, held for `arg1` frames (mini-games pass 36, 40, 68, 140). */
void Audio_PlaySoundWithDuration(u16 arg0, u8 arg1) {
    ResourceContext_80027774 context;

    context.resource = D_80090D04;
    context.kind = arg1;
    context.scale = 1.0f;
    Audio_BuildAndDispatchSoundEvent(arg0, 0, &context);
}

/*
 * Forwards resource_id and mode to Audio_PlaySoundForPlayer with a garbage third argument; the sound-event
 * dispatch behind it is not annotated here.
 * Called by func_861000B8 and func_86105204 (//@src/fragments/golbat_game/fragment49_code.c).
 * pj64 (Dec 20 hunt on a382167): hit in scene "mg gutsy golbat", called from func_86105204+0x290. */
void func_800277C4(u16 resource_id, u8 mode) {
    Audio_PlaySoundForPlayer(resource_id, mode);
}

/* Plays sound `resource_id` through Audio_PlaySoundForPlayer with channel offset 0, panned by the s8
 * value `context` points to (mini-games pass a per-player position). */
void Audio_PlaySoundWithPan(u16 resource_id, void *context) {
    Audio_PlaySoundForPlayer(resource_id, 0, context);
}

extern void func_80027BD4(u16, u8, ResourceContext_80027774 *); /* linker alias of Audio_BuildAndDispatchSoundEvent; u8 2nd param = in-place narrowing */

/* include/229E0.h declares Audio_PlaySoundForPlayer variadic so func_800277C4's
 * two-argument call leaves a2 untouched (retail does the same). IDO accepts
 * this fixed three-parameter definition under that variadic prototype; gcc
 * does not, so the host syntax check sees the function under another name.
 * Nothing in this file calls Audio_PlaySoundForPlayer after this definition. */
#ifdef CC_CHECK
#define Audio_PlaySoundForPlayer func_8002781C_cc_check
#endif


/* Plays sound `arg0` with sound resource `arg2` and channel offset `arg1` (a player index 0-3; 4 or more is clamped to 3).
 * Audio_BuildAndDispatchSoundEvent shifts the sound's channel mask and slot by `arg1` times the sound's channel count, so each player's copy of a sound gets its own channels.
 * Ids 0xFFF/0xFFE/0xFFD start/stop/restart the sound effect engine like Audio_HandleEngineCommand.
 * Minigames pass their per-player index and per-player resource block (e.g. //@src/fragments/delibird_game/fragment60_code.c). */
void Audio_PlaySoundForPlayer(u16 arg0, u8 arg1, void *arg2) {
    AudioChannelEvent event;

    event.resource = arg2;
    event.scale = 1.0f;
    switch (arg0) {
        case 0xFFF:
            Audio_StartSoundEngine();
            return;
        case 0xFFE:
            Audio_StopSoundEngine();
            return;
        case 0xFFD:
            Audio_StopSoundEngine();
            Audio_StartSoundEngine();
            return;
        default:
            event.kind = 0;
            if (arg1 >= 4) arg1 = 3;
            func_80027BD4(arg0, arg1, &event);
            return;
    }
}


/*
 * Builds a ResourceContext with resource and pitch as scale. When channel is 0x4000 the scale is
 * recomputed as pitch * 0.5 + 0.25, adjusted by type (0: -0.05, 1: +0.05, 3: -0.1). type is clamped
 * to 3 when 4 or higher. Dispatches the result through func_80027BD4 (alias of
 * Audio_BuildAndDispatchSoundEvent).
 * Called by func_860032DC (//@src/fragments/hitmontop_game/fragment47_2471D0.c) and func_86006364
 * (//@src/fragments/hitmontop_game/fragment47_24AE60.c).
 * pj64 (Dec 20 hunt on a382167): hit in scene "mg topsy turvy", called from func_86006364+0xA4. */
void func_800278C0(u16 channel, u8 type, void *resource, f32 pitch) {
    ResourceContext_80027774 context;

    context.resource = resource;
    context.kind = 0;
    context.scale = pitch;
    if (channel == 0x4000) {
        context.scale = (pitch * 0.5) + 0.25;
        switch (type) {
        case 0: context.scale -= 0.05; break;
        case 1: context.scale += 0.05; break;
        case 2: break;
        case 3: context.scale -= 0.1; break;
        }
    }
    if (type >= 4) {
        type = 3;
    }
    func_80027BD4(channel, type, &context);
}

void Audio_PlayDefaultSound(u16 id) {
    ResourceContext_80027774 context;
    context.resource = D_80090D04;
    context.kind = 0;
    context.scale = 1.0f;
    if (id == 0x5F0A) {
        Audio_FadeOutMusic(5);
    }
    Audio_BuildAndDispatchSoundEvent(id, 0, &context);
}

extern u16 D_80090D08[], D_80090D10[], D_80090D20[], D_80090D18[];

/* Plays sound `arg0` for object `arg1`, using the object's slot in the table for
 * the sound's bank and a per-sound pitch for some objects. */
void Audio_PlayObjectSound(u16 arg0, u8 arg1) {
 ResourceContext_80027774 context;
 context.kind = 0;
 context.scale = 1.0f;
 context.bank = (arg0 & 0xF000) >> 12;
 switch (context.bank) {
 case 1: case 3: case 7: case 8: case 9: context.resource = &D_80090D08[arg1]; break;
 case 2: case 4: context.resource = &D_80090D10[arg1]; break;
 case 6: context.resource = &D_80090D20[arg1]; break;
 case 11: context.resource = &D_80090D18[arg1]; break;
 default: context.resource = D_80090D04; break;
 }
 switch (arg0) {
 case 0x7F01:
 switch (arg1) {
 case 0: context.scale = 0.97f; break;
 case 1: break;
 case 2: context.scale = 0.98f; break;
 case 3: context.scale = 0.99f; break;
 default: return;
 } break;
 case 0x3F02:
 switch (arg1) {
 case 0: context.scale = 1.34f; break;
 case 1: break;
 case 2: context.scale = 0.85f; break;
 case 3: context.scale = 0.68f; break;
 default: return;
 } break;
 default: break;
 }
 func_80027BD4(arg0, arg1, &context);
}
void Audio_BuildAndDispatchSoundEvent(u16 encoded, s32 offset, ResourceContext_80027774 *event) {
    u8 i;
    u8 j;
    u8 total = 0;

    event->slot = (encoded & 0xF00) >> 8;
    event->bank = (encoded & 0xF000) >> 12;
    event->sound = encoded & 0xFF;
    for (i = 0; i < event->bank; i++) event->sound += D_800A3990[i];
    event->unknown14[0] = D_80090D31[event->sound * 16];
    for (i = 0; i < 13; i++) total += D_800A3990[i];
    if (event->sound >= total) event->sound = total - 1;
    event->count = 0;
    for (i = 0; i < 16; i++) {
        if ((((unk_D_80090D28 *)D_80090D28)[event->sound].unk_0A >> i) & 1) {
            event->count++;
        }
    }
    event->mask = ((unk_D_80090D28 *)D_80090D28)[event->sound].unk_0A;
    if (event->bank != 6 && ((D_80090D28[event->sound][13] >> 1) & 1)) {
        if ((u8)offset * event->count >= 49) return;
        for (i = 0; i < (u8)offset * event->count; i++) {
            event->mask <<= 1;
            total = 0;
            for (j = 0; j < 16; j++) {
                if ((event->mask >> j) & 1) total++;
            }
            if (total == event->count - 1) {
                if (event->mask & 1) return;
                event->mask |= 1;
            } else if (total < event->count - 1) {
                return;
            }
        }
        if (event->slot != 15) {
            event->slot += offset;
            if (event->slot >= 15) event->slot -= 15;
        }
    }
    if (event->count) Audio_ProcessChannelEvent(event, offset);
}

/* mkdraft:Audio_StartSoundEngine begin */
// Audio_StartSoundEngine -- MATCHED (byte-identical, full ROM check passes)
//
// Start the fade, then dispatch command 0x1002xx00 with i in bits 8-15 and a
// pointer to record i of sSfxChannelRecords for i = 0..15; finish with command
// 0xE4000000 carrying the func_800275E8 callback.
//
// The loop index is s32 and is masked in the increment (`i = (i + 1) & 0xFF`):
// that spelling produces the target's preheader `sll t9,s0,2`, body `andi
// t7,s0,0xff` and latch `addiu s0,s0,1; andi s0,s0,0xff; slti at,s0,0x10;
// bnel at,zero,L; sll t9,s0,2`.
//
// The key is the (u32) cast on the address. `AudioThread_QueueCmdS32` is varargs, so the
// address is already converted to an integer there; writing it explicitly moves
// the address expression out of the "pointer argument" path and makes IDO/uopt
// expand the x12 struct scale in place in a single pseudo (t9):
//     sll t9,s0,2 ; subu t9,t9,s0 ; sll t9,t9,2
// and software-pipeline its first shift into the preheader / branch delay slot.
// Without the cast, `&sSfxChannelRecords[i]` as the *second* argument takes the
// `li s3,12; multu s0,s3; mflo` path (and the loop is not rotated), and the
// hand-written `(i * 4 - i) * 4` form gives the right chain but in three
// rotating temps (t9 -> t0 -> t1, a 3-word residual). Only the cast yields a
// single register and a 0 diff.
//
// Verified with:
//   .venv/bin/python3 matching_notes/try_candidate.py src/229E0.c \
//       Audio_StartSoundEngine <this file>   -> score 0
//   PATH="$PWD/.venv/bin:$PATH" make -j4 rom PYTHON=.venv/bin/python3
//       -> build/pokestadiumgs-us.z64: OK


/* Starts the sound effect engine: clears the slots, points each sequence
 * channel at its record and installs the channel callback. */
void Audio_StartSoundEngine(void) {
    s32 i;

    Audio_ResetSoundSlots();
    D_80090BB0 = 1;
    AudioThread_QueueCmdS32(0x82020900, 0);
    AudioThread_QueueCmdF32(0x41020000, US_JP(0.648f, 0.72f));
    for (i = 0; i < 16; i = (i + 1) & 0xFF) {
        AudioThread_QueueCmdS32(((u8)i << 8) | 0x10020000, (u32)&sSfxChannelRecords[i]);
    }
    AudioThread_QueueCmdS32(0xE4000000, func_800275E8);
}
/* mkdraft:Audio_StartSoundEngine end */

/* Handles the sound engine's special sound ids: 0xFFF starts the engine, 0xFFE
 * stops it and 0xFFD restarts it. */
void Audio_HandleEngineCommand(u16 arg0) {
    switch (arg0) {
        case 0xFFF:
            Audio_StartSoundEngine();
            return;
        case 0xFFE:
            Audio_StopSoundEngine();
            return;
        case 0xFFD:
            Audio_StopSoundEngine();
            Audio_StartSoundEngine();
            return;
        default:
            return;
    }
}

/* Stops the sound effect engine: queues command 0x83 for sequence player 2 with 20 frames (AudioThread_ProcessGlobalCmd starts its fade-out timer),
 * resets the event slots and channel records with Audio_ResetSoundSlots and clears the engine-running flag D_80090BB0.
 * Counterpart of Audio_StartSoundEngine (id 0xFFE in Audio_HandleEngineCommand).
 * //@src/libaudio/thread.c */
void Audio_StopSoundEngine(void) {
    AudioThread_QueueCmdS32(0x83020000U, 0x14);
    Audio_ResetSoundSlots();
    D_80090BB0 = 0;
}

/* Resets all 15 event slots and 16 channel records to their defaults. */
void Audio_ResetSoundSlots(void) { u8 i; u8 j; for (i = 0; i < 15; i++) { D_80090C84[i] = D_80090CFC; } for (j = 0; j < 16; j++) { sSfxChannelRecords[j] = D_80090C78; } }

/* Stops SFX (0xFFD), plays pause cue 0xCF07, and mutes/fades music player 0 (counterpart of Audio_UnmuteMusic). pj64 (Dec 20 hunt on a382167): hit pausing Eager Eevee, called from func_87F01A40+0xCC. */
void Audio_PauseSfxAndMuteMusic(void) {
    Audio_HandleEngineCommand(0xFFD);
    Audio_PlayDefaultSound(0xCF07);
    if (D_8011F300 == 0x5C) {
        AudioThread_QueueCmdS32(0x83000000U, 0x1E);
        return;
    }
    AudioThread_QueueCmdS32(0xF1000000U, 0);
}

/* Returns the sequence id of sequence player 0 (the music player) minus 0x27, i.e. the BGM number the game passes when starting music,
 * or 0 when the player is not enabled.
 * The minigame select screen and Pokemon Quiz compare it with 0x48 to avoid restarting music that is already playing
 * (//@src/fragments/minigame_select/fragment63_303990.c, //@src/fragments/pokemon_quiz/fragment45_22FAD0.c). */
s32 Audio_GetCurrentBgmId(void) {
    s32 result;

    result = gAudioContext.seqPlayerRecords[0].unk_04 - 0x27;
    if (((F78Flags *)&gAudioContext.seqPlayerRecords[0])->enabled == 0) {
        return 0;
    }
    return result;
}

/* Queues audio command 0xF2 for sequence player 0 (music); AudioThread_ProcessGlobalCmd clears that player's muted flag.
 * Counterpart of the 0xF1 mute queued by Audio_PauseSfxAndMuteMusic.
 * //@src/libaudio/thread.c
 * pj64 (Dec 20 hunt on a382167): hit unpausing Eager Eevee, called from func_87F019F0+0x8. */
void Audio_UnmuteMusic(void) {
    AudioThread_QueueCmdS32(0xF2000000, 0);
}

/* Stops the sound effect engine (id 0xFFE) and queues command 0x4B for sequence player 0, which saves its current volume and fades it to 0% over one frame.
 * Audio_ResumeSfxAndMusic restores both. The Eevee minigame pairs the two (//@src/fragments/eevee_game/fragment61_code.c).
 * //@src/libaudio/thread.c
 * pj64 (Dec 20 hunt on a382167): hit during Eager Eevee rounds, called from func_86B01770+0xC8. */
void Audio_SuspendSfxAndMusic(void) {
    Audio_HandleEngineCommand(0xFFE);
    AudioThread_QueueCmdS32(0x4B000000U, 1);
}

/* Restarts the sound effect engine (id 0xFFF) and queues command 0x4C for sequence player 0, which fades its volume back over one frame to the value
 * saved by the 0x4B command of Audio_SuspendSfxAndMusic.
 * //@src/libaudio/thread.c
 * pj64 (Dec 20 hunt on a382167): hit resuming after Eager Eevee Aipom fake-out, called from func_86B03228+0x278. */
void Audio_ResumeSfxAndMusic(void) {
    Audio_HandleEngineCommand(0xFFF);
    AudioThread_QueueCmdS32(0x4C000000U, 1);
}

/* Sets the pending request D_80090BB4 to `arg0` + 1 for this frame. Audio_UpdateRampRequest consumes it and, while requests keep arriving,
 * raises the music's tempo change (command 0x49 on sequence player 0) by one step every 450 / divisor ticks; the request value picks the divisor
 * (4: 15, 6: 18, 11: 30, others 80). It must be called every frame; a frame without a request resets the ramp.
 * Minigames call it during the last seconds of their timer (e.g. StageCountdown_UpdateAndCheckExit, //@src/fragments/delibird_game/fragment60_code.c).
 * pj64 (Dec 20 hunt on a382167): hit during the Delibird's Delivery final countdown, called from StageCountdown_UpdateAndCheckExit+0x2C. */
void Audio_RequestTempoRamp(u8 arg0) {
    D_80090BB4 = arg0 + 1;
}

