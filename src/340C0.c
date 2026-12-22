#include "229E0.h"
#include "340C0.h"


void GbAudio_UpdateSquare1Registers(u8 channel) {
    if ((&D_800D2B78 + channel * 0x3C)[0x14] & 8) {
        GbAudio_QueueRegisterWrite(0xFF10, (u8)D_800D2B4B, 0);
    }
    if ((&D_800D2B78 + channel * 0x3C)[0x14] & 0x20) {
        u8 value;
        value = GbAudio_GetRegisterValue(0xFF26);
        value &= 0x8E;
        GbAudio_QueueRegisterWrite(0xFF26, value, 0);
        GbAudio_QueueChannelReset(0xFF10);
    } else if ((&D_800D2B78 + channel * 0x3C)[0x14] & 0x10) {
        GbAudio_QueueRegisterWrite(0xFF11, ((u8)D_800D2B42 | 0x3F) & 0xFF, 0);
        GbAudio_QueueRegisterWrite(0xFF12, D_800D2B43, 0);
        GbAudio_QueueRegisterWrite(0xFF13, D_800D2B44 & 0xFF, 0);
        GbAudio_QueueRegisterWrite(0xFF14, ((D_800D2B44 >> 8) | 0x80) & 0xFF, 0);
    } else {
        if ((&D_800D2B78 + channel * 0x3C)[0x14] & 2) {
            u8 lowByte = D_800D2B44 & 0xFF;
            GbAudio_QueueRegisterWrite(0xFF13, lowByte, 0);
            GbAudio_QueueRegisterWrite(0xFF14, (D_800D2B44 >> 8) & 0xFF, 0);
        }
        if ((&D_800D2B78 + channel * 0x3C)[0x14] & 1) {
            u8 value;
            value = GbAudio_GetRegisterValue(0xFF11);
            value &= 0x3F;
            value |= (u8)D_800D2B42;
            GbAudio_QueueRegisterWrite(0xFF11, value & 0xFF, 0);
        }
    }
}

/* Forwards to GbAudio_UpdateSquare2Registers (NR21-NR24, 0xFF16-0xFF19) for music channel index 1, Game Boy sound channel 2.
 * Case 1 of GbAudio_WriteChannelRegisters's per-channel switch (//@src/33A40.c); case 5 (record 5, the SFX channel on the same hardware) calls GbAudio_UpdateSquare2Registers directly. */
void GbAudio_UpdateChannel2(s32 arg0) { s32 *p = &arg0; GbAudio_UpdateSquare2Registers(arg0 & 0xFF); }

void GbAudio_UpdateSquare2Registers(u8 channel)
{
  s32 flags = (&D_800D2B8C)[channel * 0x3C];
  if (flags & 0x20)
  {
    s32 value;
    value = GbAudio_GetRegisterValue(0xFF26);
    value &= 0x8D;
    GbAudio_QueueRegisterWrite(0xFF26, value, 0);
    GbAudio_QueueChannelReset(0xFF15);
  }
  else
    if (flags & 0x10)
  {
    GbAudio_QueueRegisterWrite(0xFF16, (((u8) D_800D2B42) | 0x3F) & 0xFF, 0);
    GbAudio_QueueRegisterWrite(0xFF17, D_800D2B43, 0);
    GbAudio_QueueRegisterWrite(0xFF18, D_800D2B44 & 0xFF, 0);
    GbAudio_QueueRegisterWrite(0xFF19, ((D_800D2B44 >> 8) | 0x80) & 0xFF, 0);
  }
  else
    if (flags & 0x40)
  {
    u8 lowByte;
    u8 value;
    value = GbAudio_GetRegisterValue(0xFF16);
    value = value & 0x3F;
    value = value | ((u8) D_800D2B42);
    GbAudio_QueueRegisterWrite(0xFF16, value & 0xFF, 0);
    lowByte = D_800D2B44 & 0xFF;
    GbAudio_QueueRegisterWrite(0xFF18, lowByte, 0);
  }
  else
    if (flags & 1)
  {
    u8 value;
    value = GbAudio_GetRegisterValue(0xFF16);
    value &= 0x3F;
    value |= (u8)D_800D2B42;
    GbAudio_QueueRegisterWrite(0xFF16, value & 0xFF, 0);
  }
}

/**
 * Wave-channel register update for GB sound channel 2; forwards to func_80033864, which is empty.
 * Called by GbAudio_WriteChannelRegisters (//@src/33A40.c), case 2 of its channel switch. Kept as func_ because //@src/33A40.c redefines this name around the header include.
 */
void func_800337D8(s32 arg0) { s32 *p = &arg0; func_80033864(arg0 & 0xFF); }

/* Queues 0 for register indexes 0x20-0x2F, then NR32 (0xFF1C) = (D_800D2B43 & 0xF0) << 1. No caller
 * found; the indexes are not the wave RAM addresses (0xFF30-0xFF3F), so its purpose is unclear. */
void func_800337FC(void) {
    s32 var_s0;

    var_s0 = 0x20;
    do {
        GbAudio_QueueRegisterWrite(var_s0, 0, 0);
        var_s0 += 1;
    } while (var_s0 != 0x30);
    GbAudio_QueueRegisterWrite(0xFF1C, ((D_800D2B43 & 0xF0) * 2) & 0xFF, 0);
}

/**
 * Register update for the SFX-slot wave channel (channel 6); empty body.
 * Called by GbAudio_WriteChannelRegisters (//@src/33A40.c) case 6 and by func_800337D8.
 */
void func_80033864(s32 arg0) {}

/* Forwards to GbAudio_UpdateNoiseRegisters (NR41-NR44, 0xFF20-0xFF23) for music channel index 3, Game Boy sound channel 4 (noise).
 * Case 3 of GbAudio_WriteChannelRegisters's per-channel switch (//@src/33A40.c); case 7 (record 7, the SFX noise channel) calls GbAudio_UpdateNoiseRegisters directly. */
void GbAudio_UpdateChannel4(s32 arg0) { s32 *p = &arg0; GbAudio_UpdateNoiseRegisters(arg0 & 0xFF); }

void GbAudio_UpdateNoiseRegisters(u8 channel) {
    s32 flags = (&D_800D2B8C)[channel * 0x3C];
    if (flags & 0x20) {
        s32 value;
        value = GbAudio_GetRegisterValue(0xFF26);
        value &= 0x87;
        GbAudio_QueueRegisterWrite(0xFF26, value, 0);
        GbAudio_QueueChannelReset(0xFF1F);
    } else if (flags & 0x10) {
        GbAudio_QueueRegisterWrite(0xFF20, 0x3F, 0);
        GbAudio_QueueRegisterWrite(0xFF21, D_800D2B43, 0);
        GbAudio_QueueRegisterWrite(0xFF22, D_800D2B44 & 0xFF, 0);
        GbAudio_QueueRegisterWrite(0xFF23, 0x80, 0);
    }
}

extern u8 D_800D2C6B;
/* Returns 1 if any of channel records 4-7 (the SFX/cry channels) has its on flag (flags_03 bit 0) set, else 0.
 * Same test as pokecrystal's _CheckSFX (audio/engine.asm). No caller found statically. */
s32 GbAudio_IsSfxChannelOn(void) {
    if (D_800D2C6B & 1) {
        return 1;
    }
    if (D_800D2CA7 & 1) {
        return 1;
    }
    if (D_800D2CE3 & 1) {
        return 1;
    }
    if (D_800D2D1F & 1) {
        return 1;
    }
    return 0;
}

/**
 * Empty function. No caller in code or data found statically.
 */
void func_800339CC(void) {
}

/**
 * Empty function. No caller in code or data found statically.
 */
void func_800339D4(void) {
}

/* Empty. GbAudio_ProcessChannelStream calls it after setting a note's pitch and frequency. */
void func_800339DC(u8 arg0) {}

/**
 * Empty function. No caller in code or data found statically.
 */
void func_800339E4(void) {
}

/**
 * Per-tick channel effects: duty-cycle loop (record byte 4 bit 0x04, GbAudio_RotateDutyPattern), pitch offset (bit
 * 0x10, GbAudio_ApplyPitchOffset) and vibrato (bit 0x01, GbAudio_ApplyVibrato).
 * Counterpart of pret pokecrystal HandleTrackVibrato (audio/engine.asm), which tests SOUND_DUTY_LOOP,
 * SOUND_PITCH_OFFSET and SOUND_VIBRATO in this order. Called per channel by GbAudio_UpdateChannels (//@src/33A40.c).
 */
void GbAudio_UpdateChannelEffects(u8 arg0) { if ((s32)(&D_800D2B78 + arg0 * 0x3C)[4] & 4) { GbAudio_RotateDutyPattern(arg0); } if ((s32)(&D_800D2B78 + arg0 * 0x3C)[4] & 0x10) { GbAudio_ApplyPitchOffset(arg0); } if ((s32)(&D_800D2B78 + arg0 * 0x3C)[4] & 1) { GbAudio_ApplyVibrato(arg0); } }

/* Duty cycle loop for channel `arg0`: rotates the duty pattern byte (record +0x25) left by 2, sets the current duty D_800D2B42 to its top two bits and sets note flag bit 0 (flags_14), which makes GbAudio_UpdateSquare1Registers/UpdateSquare2Registers rewrite NRx1.
 * Called from GbAudio_UpdateChannelEffects when flags_04 bit 0x04 is set (stream command 0xDE, GbAudio_CmdDutyCyclePattern). Same as the duty-loop step of pokecrystal's HandleTrackVibrato. */
void GbAudio_RotateDutyPattern(u8 arg0) {
    s32 value;
    s32 offset;
    s32 high;

    offset = arg0 * 0x3C;
    value = (&D_800D2B78)[offset + 0x25];
    high = (value & 0xC0) >> 6;
    value <<= 2;
    value |= high;
    (&D_800D2B78)[offset + 0x25] = value;
    value &= 0xC0;
    D_800D2B42 = value;
    (&D_800D2B78)[offset + 0x14] |= 1;
}

/* Adds channel `arg0`'s pitch offset (record +0x30) to the current frequency D_800D2B44.
 * The offset is the cry pitch stored by GbAudio_StartSequence (from the D_80092620 cry table) or the value of stream command 0xE6. Called from GbAudio_UpdateChannelEffects when flags_04 bit 0x10 is set; same as the pitch-offset step of pokecrystal's HandleTrackVibrato. */
void GbAudio_ApplyPitchOffset(u8 arg0) {
    D_800D2B44 += (s16)((GbAudioStreamRecord *)&D_800D2B78)[arg0].unk_30;
}


/* mkdraft:GbAudio_ApplyVibrato begin */
extern u8 D_800D2B78;
extern u16 D_800D2B44;


/* Vibrato for channel `arg0` (stream command 0xE1 data): counts down the delay (+0x26), then every rate period (+0x29) toggles direction bit 0 of +5 and sets note flag 0x40.
 * Unlike pokecrystal's HandleTrackVibrato, which only changes the frequency low byte, this stores a byte into the whole 16-bit D_800D2B44: the down step writes (low byte - (extent & 0xF)) clamped at 0, and the up step writes (extent >> 4) without adding the current frequency.
 * Called from GbAudio_UpdateChannelEffects when flags_04 bit 0x01 is set. */
void GbAudio_ApplyVibrato(u8 arg0) {
    u8 period;
    s32 step;
    u8 sweep;
    s32 limit;
    u8 direction;

    if ((&D_800D2B78 + arg0 * 0x3C)[0x26] != 0) {
        (&D_800D2B78 + arg0 * 0x3C)[0x26]--;
        return;
    }
    step = (&D_800D2B78 + arg0 * 0x3C)[0x28];
    if (step == 0) {
        return;
    }
    sweep = (&D_800D2B78 + arg0 * 0x3C)[0x29];
    period = sweep >> 4;
    if ((sweep & 0xF) != 0) {
        (&D_800D2B78 + arg0 * 0x3C)[0x29]--;
        return;
    }
    (&D_800D2B78 + arg0 * 0x3C)[0x29] = period | sweep;
    limit = (s32)((u8 *)&D_800D2B44)[1];
    direction = (&D_800D2B78 + arg0 * 0x3C)[5];
    if ((&D_800D2B78 + arg0 * 0x3C)[5] & 1) {
        (&D_800D2B78 + arg0 * 0x3C)[5] = direction & (~1);
        step = (u8)(step & 0xF);
        if (step < limit) {
            limit = (limit - step) & 0xFF;
        } else {
            limit = 0;
        }
    } else {
        (&D_800D2B78 + arg0 * 0x3C)[5] = direction | 1;
        step = (((u32)((step & 0xF0) & 0xFF)) >> 4) & 0xFF;
        if (step >= 0x100) {
            limit = 0xFF;
        } else {
            limit = step & 0xFF;
        }
    }
    D_800D2B44 = limit;
    (&D_800D2B78 + arg0 * 0x3C)[0x14] |= 0x40;
}
/* mkdraft:GbAudio_ApplyVibrato end */

/**
 * If flags_04 bit 0x02 is set, calls func_80033C40 (empty hook; no stream command sets that bit).
 * Called per channel by GbAudio_UpdateChannels (//@src/33A40.c), the per-tick GB sound driver update.
 * pj64 (Dec 20 hunt on a382167): hit in scene "pokedex entry", called from GbAudio_UpdateChannels+0xC4. */
void func_80033BF4(u8 index) {
    if ((&D_800D2B78 + index * 0x3C)[4] & 2) {
        func_80033C40(index);
    }
}

/**
 * Empty hook. Called by func_80033BF4.
 */
void func_80033C40(s32 arg0) {}

/**
 * Empty hook run for each active channel after its effects update.
 * Called per channel by GbAudio_UpdateChannels (//@src/33A40.c), the per-tick GB sound driver update.
 * pj64 (Dec 20 hunt on a382167): hit in scene "pokedex entry", called from GbAudio_UpdateChannels+0xEC. */
void func_80033C48(s32 arg0) {}

/**
 * Empty function. No caller in code or data found statically.
 */
void func_80033C50(s32 arg0) {}

// pj64 (Dec 20 hunt on a382167): hit in scene "pokedex entry", called from GbAudio_ProcessChannelStream+0x80.
void func_80033C58(u8 arg0) {
    if (arg0 != 4) return;
    ((GbAudioStreamRecord *)&D_800D2B78)[5].unk_30 = 0;
    ((GbAudioStreamRecord *)&D_800D2B78)[7].unk_30 = 0;
    D_800D2B49 = D_800D2B68;
    D_800D2B68 = 0;
    D_800D2B6A = 0;
}

void GbAudio_ProcessChannelStream(u8 channel) {
    GbAudioStreamRecord *record = (GbAudioStreamRecord *)&D_800D2B78 + channel;
    s32 value;
    u8 command;
    u8 high;
    while (1) {
        value = (command = GbAudio_ReadStreamByte(channel));
        if (value == 0xFF) {
            if (record->flags_03 & 2) {
                goto dispatch_command;
            }
            if (!(channel < 4 && (D_800D2C6B & 1))) {
                if (record->flags_03 & 0x20) {
                    func_80033C58(channel);
                }
                if (channel == 4) {
                    GbAudio_QueueRegisterWrite(0xFF10, 0, 0);
                }
            }
            record->flags_03 &= 0xFFFE;
            record->flags_14 |= 0x20;
            record->unk_00 = 0;
            record->unk_02 = 0;
            return;
        }
        if (value >= 208) {
        dispatch_command:
            GbAudio_DispatchCommand(channel, command);
            continue;
        }
        if ((record->flags_03 & 8) || (record->flags_03 & 0x20)) {
            GbAudio_ReadChannelParameters(channel, command);
        } else if (record->flags_03 & 0x10) {
            func_80033ED0();
        } else {
            GbAudio_SetNoteDuration(channel, command & 0xF);
            high = (command >> 4) & 0xF;
            if (high == 0) {
                record->flags_14 |= 0x20;
            } else {
                record->unk_1A = high;
                record->unk_18 = GbAudio_GetNoteFrequency(channel, high, record->unk_1B);
                record->flags_14 |= 0x10;
                func_800339DC(channel);
            }
        }
        return;
    }
}

void GbAudio_ReadChannelParameters(u8 channel, u8 value) {
    u8 high;
    GbAudioStreamRecord *record = (GbAudioStreamRecord *)&D_800D2B78 + channel;
    record->flags_14 |= 0x10;
    GbAudio_SetNoteDuration(channel, value);
    record->unk_17 = GbAudio_ReadStreamByte(channel);
    record->unk_18 = GbAudio_ReadStreamByte(channel);
    if (((u32)channel & 3) != 3) {
        high = GbAudio_ReadStreamByte(channel);
        record->unk_18 = record->unk_18 + (high << 8);
    }
}

/* Empty. GbAudio_ProcessChannelStream calls it for note bytes of a channel in noise mode
 * (record byte 3 bit 0x10). */
void func_80033ED0(void) {
}

/* Calls handler D_800921E4[`b`](`a`, `b`) for stream command byte `b` of channel `a`.
 * GbAudio_ProcessChannelStream calls it for bytes 0xD0-0xFF (and for 0xFF while a channel is in a subroutine). The handlers used, slots 0xD0-0xFF at 0x80092524, follow the order of pokecrystal's music command table (0xD0-0xD7 octave ... 0xFF return). */
void GbAudio_DispatchCommand(u8 a, u8 b) {
    D_800921E4[b](a, b);
}

/**
 * Empty handler shared by stream-command slots 0xF1-0xF8 of the table at 0x80092524.
 * Dispatched by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_80033F14(s32 arg0, s32 arg1) {}

/**
 * GB sound-driver stream command 0xFF, pret Music_Ret: clears the channel's subroutine flag (flags_03 bit 0x02) and
 * resumes the stream at the saved return address unk_0C. (Slot 0xFE, pret Music_Call, is the empty func_80033F5C
 * here.)
 * Slot 0xFF of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdReturn(u8 arg0, u8 arg1) {
    GbAudioStreamRecord *entry;

    entry = (GbAudioStreamRecord *)&D_800D2B78 + arg0;
    entry->flags_03 &= 0xFFFD;
    entry->unk_08 = entry->unk_0C;
}

/**
 * Stream command 0xFE (call); empty body in this build.
 * Dispatched as slot 0xFE of the stream-command table at 0x80092524 (D_800921E4[command], commands 0xD0-0xFF) by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_80033F5C(s32 arg0, s32 arg1) {}

/**
 * Stream command 0xFC (jump); empty body in this build.
 * Dispatched as slot 0xFC of the stream-command table at 0x80092524 (D_800921E4[command], commands 0xD0-0xFF) by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_80033F68(s32 arg0, s32 arg1) {}

/**
 * GB sound-driver stream command 0xFD, pret Music_Loop: reads a loop count (0 = loop forever) and a backward offset;
 * while the count (unk_20, active flag flags_03 bit 0x04) is nonzero it jumps back, then falls through past the offset
 * byte.
 * Slot 0xFD of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdLoop(u8 channel, u8 arg1) {
    GbAudioStreamRecord *entry;

    arg1 = GbAudio_ReadStreamByte(channel);
    entry = (GbAudioStreamRecord *)&D_800D2B78 + channel;
    if (!(entry->flags_03 & 4)) {
        if (arg1 != 0) {
            arg1--;
            entry->flags_03 |= 4;
            entry->unk_20 = arg1;
        } else {
            entry->unk_08 = entry->unk_08 - GbAudio_ReadStreamByte(channel) - 1;
            return;
        }
    }
    if (entry->unk_20 == 0) {
        entry->flags_03 &= 0xFFFB;
        entry->unk_08 += 1;
    } else {
        entry->unk_20--;
        entry->unk_08 = entry->unk_08 - GbAudio_ReadStreamByte(channel) - 1;
    }
}

/**
 * Stream command 0xFA (set condition): stores the next stream byte at record offset 0x15 (unk_15).
 * Dispatched as slot 0xFA of the stream-command table at 0x80092524 (D_800921E4[command], commands 0xD0-0xFF) by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_80034058(u8 arg0, s32 arg1) {
    *(&D_800D2B8D + (arg0 * 0x3C)) = GbAudio_ReadStreamByte(arg0);
}

/**
 * Stream command 0xFB (conditional jump); empty body in this build.
 * Dispatched as slot 0xFB of the stream-command table at 0x80092524 (D_800921E4[command], commands 0xD0-0xFF) by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_80034098(s32 arg0, s32 arg1) {}

/**
 * Stream command 0xEE; empty body in this build.
 * Dispatched as slot 0xEE of the stream-command table at 0x80092524 (D_800921E4[command], commands 0xD0-0xFF) by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_800340A4(s32 arg0, s32 arg1) {}

/**
 * Stream command 0xF9: sets D_800D2B69 = 1 (cleared by GbAudio_ResetState //@src/33A40.c). Reader of D_800D2B69 not found.
 * Dispatched as slot 0xF9 of the stream-command table at 0x80092524 (D_800921E4[command], commands 0xD0-0xFF) by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_800340B0(s32 arg0, s32 arg1) {
    D_800D2B69 = 1;
}

/**
 * Stream command 0xE2: stores the next stream byte at record offset 0x35 and sets flags_04 bit 0x08.
 * Dispatched as slot 0xE2 of the stream-command table at 0x80092524 (D_800921E4[command], commands 0xD0-0xFF) by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_800340C8(u8 arg0, s32 arg1) {
    s32 result;
    u8 *record;

    result = GbAudio_ReadStreamByte(arg0);
    record = &D_800D2B78 + arg0 * 0x3C;
    record[0x35] = result;
    record[4] |= 8;
}

void GbAudio_ReadPackedChannelParameters(u8 channel, u8 high) {
    u8 value;
    (&D_800D2B78 + channel * 0x3C)[4] |= 1;
    (&D_800D2B78 + channel * 0x3C)[5] &= ~1;
    value = GbAudio_ReadStreamByte(channel);
    (&D_800D2B78 + channel * 0x3C)[0x27] = value;
    (&D_800D2B78 + channel * 0x3C)[0x26] = value;
    value = GbAudio_ReadStreamByte(channel);
    high = (u8)((value & 0xF0U) >> 4);
    value &= 0xF;
    {
        u8 shifted = (u32)high >> 1;
        u8 wrapped = high & 1;
        wrapped <<= 4;
        (&D_800D2B78 + channel * 0x3C)[0x28] = shifted | wrapped;
    }
    {
        u8 repeated;
        repeated = value << 4;
        (&D_800D2B78 + channel * 0x3C)[0x29] = value | repeated;
    }
}

/**
 * Stream command 0xE0 (pitch slide); empty body in this build.
 * Dispatched as slot 0xE0 of the stream-command table at 0x80092524 (D_800921E4[command], commands 0xD0-0xFF) by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_800341BC(s32 arg0, s32 arg1) {}

void AudioSeq_ReadWordParameter(u8 channel, s32 unused) {
    u8 high;
    u8 low;
    ((ChannelWordRecord *)(&D_800D2B78 + channel * 0x3C))->flags |= 0x10;
    high = GbAudio_ReadStreamByte(channel);
    low = GbAudio_ReadStreamByte(channel);
    ((ChannelWordRecord *)(&D_800D2B78 + channel * 0x3C))->value = (high << 8) + low;
}

/**
 * Stream command 0xE7: sets flags_04 bit 0x40 and stores the next stream byte at record offset 0x32. No reader of that offset found.
 * Dispatched as slot 0xE7 of the stream-command table at 0x80092524 (D_800921E4[command], commands 0xD0-0xFF) by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_80034238(unsigned char arg0, s32 arg1)
{
  arg0 &= 0xFF;
  ((u8 *)&D_800D2B78 + (arg0 * 0x3C))[4] |= 0x40;
  ((u8 *)&D_800D2B78 + (arg0 * 0x3C))[0x32] = GbAudio_ReadStreamByte(arg0);
}

/**
 * GB sound-driver stream command 0xDE, pret Music_DutyCyclePattern: sets the duty-loop flag (record byte 4 bit 0x04),
 * stores the pattern byte (+0x25) that GbAudio_RotateDutyPattern rotates each tick, and sets the current duty (+0x16)
 * to its top two bits.
 * Slot 0xDE of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdDutyCyclePattern(u8 index, s32 unused) {
    u8 result;
    (&D_800D2B78 + index * 0x3C)[4] |= 4;
    result = GbAudio_ReadStreamByte(index);
    result = (u8)((u32)result >> 2) | (u8)((result << 1) << 5);
    (&D_800D2B78 + index * 0x3C)[0x25] = result;
    (&D_800D2B78 + index * 0x3C)[0x16] = result & 0xC0;
}

/**
 * Stream command 0xE8: sets flags_04 bit 0x20 and stores the next stream byte at record offset 0x33. No reader of that offset found.
 * Dispatched as slot 0xE8 of the stream-command table at 0x80092524 (D_800921E4[command], commands 0xD0-0xFF) by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_800342F4(char arg0, s32 arg1)
{
  arg0 &= 0xFF;
  ((u8 *)&D_800D2B78 + (arg0 * 0x3C))[4] |= 0x20;
  ((u8 *)&D_800D2B78 + (arg0 * 0x3C))[0x33] = GbAudio_ReadStreamByte(arg0);
}

/**
 * GB sound-driver stream command 0xDF, pret Music_ToggleSFX: toggles flags_03 bit 0x08, the channel's SFX flag.
 * Slot 0xDF of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdToggleSfx(u8 arg0, s32 arg1) {
    u8 *ptr;
    s32 value;

    ptr = &D_800D2B78 + arg0 * 0x3C;
    value = ptr[3];
    if (value & 8) {
        ptr[3] = value & ~8;
        return;
    }
    ptr[3] = value | 8;
}

/* Stream command 0xE3 (toggle_noise in the Game Boy engine) for channel `arg0`: clears noise mode (flags_03 bit 0x10) and, when it was already clear, reads the drum set parameter byte into D_800D2B56.
 * Both paths clear the bit, so noise mode is never turned on here, and no code reads D_800D2B56 (GbAudio_ResetState only clears it); the command's effect is to consume its parameter byte.
 * Dispatched as slot 0xE3 of the stream-command table at 0x80092524 by GbAudio_DispatchCommand. */
void GbAudio_CmdConsumeDrumSet(u8 arg0, s32 arg1) {
    u8 *entry;

    entry = &D_800D2B78 + (arg0 * 0x3C);
    if (entry[3] & 0x10) {
        entry[3] = entry[3] & 0xFFEF;
    } else {
        entry[3] = entry[3] & 0xFFEF;
        D_800D2B56 = GbAudio_ReadStreamByte(arg0);
    }
}

/* Stream command 0xF0 (sfx_toggle_noise in the Game Boy engine) for channel `arg0`: clears noise mode (flags_03 bit 0x10) and, when it was already clear, reads the SFX drum set parameter byte into D_800D2B57.
 * Both paths clear the bit, so noise mode is never turned on here, and no code reads D_800D2B57 (GbAudio_ResetState only clears it); the command's effect is to consume its parameter byte.
 * Dispatched as slot 0xF0 of the stream-command table at 0x80092524 by GbAudio_DispatchCommand. */
void GbAudio_CmdSfxConsumeDrumSet(u8 arg0, s32 arg1) {
    u8 *entry;

    entry = &D_800D2B78 + (arg0 * 0x3C);
    if (entry[3] & 0x10) {
        entry[3] = entry[3] & 0xFFEF;
    } else {
        entry[3] = entry[3] & 0xFFEF;
        D_800D2B57 = GbAudio_ReadStreamByte(arg0);
    }
}

/**
 * GB sound-driver stream command 0xD8, pret Music_NoteType: reads the note length (+0x36) and, except on the noise
 * channel (channel & 3 == 3), the volume envelope via GbAudio_CmdVolumeEnvelope.
 * Slot 0xD8 of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdNoteType(u8 arg0, u8 arg1) {
    s8 result = GbAudio_ReadStreamByte(arg0);
    D_800D2BAE[arg0 * 0x3C] = result;
    if ((arg0 & 3) != 3) {
        GbAudio_CmdVolumeEnvelope(arg0, arg1);
    }
}

/* Stream command 0xDD (pitch_sweep) for channel `arg0`: reads the sweep byte into D_800D2B4B and sets note flag bit 3 (flags_14), so GbAudio_UpdateSquare1Registers writes it to NR10 (0xFF10).
 * Dispatched as slot 0xDD of the stream-command table at 0x80092524 by GbAudio_DispatchCommand; same as pokecrystal's Music_PitchSweep. */
void GbAudio_CmdPitchSweep(u8 arg0, s32 arg1) {
    GbAudioStreamRecord *temp_v1;

    D_800D2B4B = GbAudio_ReadStreamByte(arg0);
    temp_v1 = (GbAudioStreamRecord *)&D_800D2B78 + arg0;
    temp_v1->flags_14 = temp_v1->flags_14 | 8;
}

/**
 * GB sound-driver stream command 0xDB, pret Music_DutyCycle: reads a duty value and stores it shifted into bits 6-7
 * (+0x16).
 * Slot 0xDB of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdDutyCycle(u8 arg0, s32 arg1)
{
  unsigned char new_var;
  new_var = (s8)GbAudio_ReadStreamByte(arg0);
  (&D_800D2B8E)[0x3C * arg0] = (new_var << 1) << 5;
}

/**
 * GB sound-driver stream command 0xDC, pret Music_VolumeEnvelope: reads one byte into the channel's volume envelope
 * (+0x17).
 * Slot 0xDC of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdVolumeEnvelope(u8 arg0, s32 arg1) {
    *(&D_800D2B8F + (arg0 * 0x3C)) = GbAudio_ReadStreamByte(arg0);
}

/**
 * GB sound-driver stream command 0xDA, pret Music_Tempo: reads a big-endian 16-bit tempo and applies it to the channel
 * group with GbAudio_SetGroupTempo.
 * Slot 0xDA of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdTempo(u8 arg0, s32 arg1) {
    struct { u8 pad[7]; u8 hi; } temp;
    s32 low;
    temp.hi = GbAudio_ReadStreamByte(arg0);
    low = GbAudio_ReadStreamByte(arg0);
    GbAudio_SetGroupTempo(arg0, (u16)((temp.hi << 8) + low));
}

/**
 * GB sound-driver stream command 0xD0-0xD7, pret Music_Octave8 to Music_Octave1: stores command byte & 7 as the
 * channel octave (unk_1B).
 * Slot 0xD0-0xD7 of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdOctave(s32 arg0, s32 arg1) {
    s32 *p0 = &arg0;
    s32 *p1 = &arg1;
    arg0 = *p0 & 0xFF;
    ((GbAudioStreamRecord *)&D_800D2B78)[arg0].unk_1B = *p1 & 7;
}

/**
 * GB sound-driver stream command 0xD9, pret Music_Transpose: reads one byte into the channel transposition (+0x1C).
 * Slot 0xD9 of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdTranspose(u8 arg0, s32 arg1) {
    *(&D_800D2B94 + (arg0 * 0x3C)) = GbAudio_ReadStreamByte(arg0);
}

/**
 * GB sound-driver stream command 0xEF, pret Music_StereoPanning: applies the panning byte with
 * GbAudio_CmdForceStereoPanning only when D_80092520 bit 0x20 is set (pret wOptions bit STEREO = 5), else just
 * consumes the byte.
 * Slot 0xEF of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdStereoPanning(u8 arg0, u8 arg1) {
    if (D_80092520 & 0x20) {
        GbAudio_CmdForceStereoPanning(arg0, arg1);
    } else {
        GbAudio_ReadStreamByte(arg0);
    }
}

/**
 * GB sound-driver stream command 0xE4, pret Music_ForceStereoPanning: resets the channel's NR51 track bits
 * (GbAudio_SetLRTracks) and ANDs the parameter byte into them (+0x24).
 * Slot 0xE4 of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdForceStereoPanning(u8 arg0, u8 arg1) {
    GbAudio_SetLRTracks(arg0);
    (&D_800D2B78 + arg0 * 0x3C)[0x24] &= GbAudio_ReadStreamByte(arg0);
}

/* Stream command 0xE5 (volume) for channel `arg0`: reads the master volume byte and stores it in D_800D2B49 (written to NR50, 0xFF24, every tick by GbAudio_UpdateChannels) unless a fade (D_800D2B59) is active.
 * Dispatched as slot 0xE5 of the stream-command table at 0x80092524; same as pokecrystal's Music_Volume. */
void GbAudio_CmdVolume(u8 arg0, s32 arg1) {
    s8 result = GbAudio_ReadStreamByte(arg0);
    if (D_800D2B59 == 0) D_800D2B49 = result;
}

/**
 * GB sound-driver stream command 0xE9, pret Music_TempoRelative: adds a signed parameter byte to the current tempo
 * (unk_22) and applies the result with GbAudio_SetGroupTempo.
 * Slot 0xE9 of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdTempoRelative(u8 arg0, s32 arg1) {
    s32 result = GbAudio_ReadStreamByte(arg0);
    u16 value = result;
    if (result >= 0x80) value = result + 0xFF00;
    value += ((GbAudioStreamRecord *)&D_800D2B78)[arg0].unk_22;
    GbAudio_SetGroupTempo(arg0, value);
}

/**
 * GB sound-driver stream command 0xEC, pret Music_SFXPriorityOn: sets D_800D2B6A (pret wSFXPriority) to 1.
 * Slot 0xEC of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdSfxPriorityOn(s32 arg0, s32 arg1) {
    D_800D2B6A = 1;
}

/**
 * GB sound-driver stream command 0xED, pret Music_SFXPriorityOff: clears D_800D2B6A (pret wSFXPriority).
 * Slot 0xED of the command table at 0x80092524 (GbAudio_DispatchCommand), whose entries match pret pokecrystal
 * MusicCommands (audio/engine.asm) one for one.
 */
void GbAudio_CmdSfxPriorityOff(s32 arg0, s32 arg1) {
    D_800D2B6A = 0;
}

/**
 * Stream command 0xEA (restart channel); empty body in this build.
 * Dispatched as slot 0xEA of the stream-command table at 0x80092524 (D_800921E4[command], commands 0xD0-0xFF) by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_800347D0(s32 arg0, s32 arg1) { }

/**
 * Stream command 0xEB (new song); empty body in this build.
 * Dispatched as slot 0xEB of the stream-command table at 0x80092524 (D_800921E4[command], commands 0xD0-0xFF) by GbAudio_DispatchCommand from GbAudio_ProcessChannelStream.
 */
void func_800347DC(s32 arg0, s32 arg1) { }

/* Returns the next byte of channel `arg0`'s music stream and advances it. */
u8 GbAudio_ReadStreamByte(u8 arg0) {
    GbAudioStreamRecord *entry = (GbAudioStreamRecord *)&D_800D2B78 + arg0;
    u8 result = GbAudio_LoadStreamByte(entry->unk_08);
    entry->unk_08 += 1;
    return result;
}

/* mkdraft:GbAudio_GetNoteFrequency begin */


/* Looks up note `arg1` (plus the channel's transposition) in the pitch table
 * D_800925EC and shifts it down by octave, like pokecrystal's GetFrequency. */
s32 GbAudio_GetNoteFrequency(u8 arg0, u8 arg1, u8 arg2)
{
  u8 shift;
  u16 index;
  u16 value;
  u32 i;
  u16 bit;
  shift = ((u32) ((&D_800D2B94)[arg0 * 0x3C] & 0xFF)) >> 4;
  shift = shift + arg2;
  index = (&D_800D2B94)[arg0 * 0x3C] & 0xF;
  index = index + arg1;
  value = D_800925EC[index];
  for (i = shift; i < 7U; i++)
  {
    bit = value;
    bit = bit & 0x8000;
    value = ((u32) value) >> 1;
    value = value | bit;
  }
}
/* mkdraft:GbAudio_GetNoteFrequency end */

/* Sets channel `arg0`'s note duration to (`arg1` + 1) * note length * tempo,
 * carrying the fraction in the low byte, like pokecrystal's SetNoteDuration. */
void GbAudio_SetNoteDuration(u8 arg0, u8 arg1)
{
  u8 product;
  u32 value;
  GbAudioStreamRecord *entry;
  arg1++;
  product = ((GbAudioStreamRecord *)&D_800D2B78 + arg0)->unk_36 * arg1;
  entry = (GbAudioStreamRecord *)&D_800D2B78 + arg0;
  value = entry->unk_1E + (product * entry->unk_22);
  entry->unk_1E = value;
  entry->unk_1D = (((unsigned short) value) & 0xFF00) >> 8;
}

/**
 * Sets the tempo (unk_22) of all four channels in the caller's group (0-3 music, 4-7 SFX) and clears each one's note-
 * duration modifier (unk_1E).
 * Counterpart of pret pokecrystal SetGlobalTempo and Tempo (audio/engine.asm), which split on NUM_MUSIC_CHANS the same
 * way. Called by GbAudio_CmdTempo and GbAudio_CmdTempoRelative.
 */
void GbAudio_SetGroupTempo(u8 arg0, u16 arg1) {
    u32 first;
    u32 last;
    u32 i;
    GbAudioStreamRecord *record;

    if (arg0 >= 4) {
        first = 4;
        last = 7;
    } else {
        first = 0;
        last = 3;
    }
    for (i = first; i <= last; i++) {
        record = (GbAudioStreamRecord *)&D_800D2B78 + i;
        record->unk_22 = arg1;
        record->unk_1E = 0;
    }
}

/* Sets channel `arg0`'s left/right output mask (GbAudio_SetLRTracks) and turns the channel on (flags_03 bit 0, the bit GbAudio_GetActiveChannelMask reports).
 * Called per channel by GbAudio_StartSequence; same as pokecrystal's StartChannel. */
void GbAudio_StartChannel(u8 arg0) {
    GbAudioStreamRecord *temp_v0;

    GbAudio_SetLRTracks(arg0);
    temp_v0 = (GbAudioStreamRecord *)&D_800D2B78 + arg0;
    temp_v0->flags_03 = temp_v0->flags_03 | 1;
}

/**
 * Sets the channel's NR51 left/right track bits (+0x24) from the 4-byte table GetLRTracks-equivalent func_80034DA0
 * returns (D_800925E4 mono or D_800925E8 stereo by option bit 0x20; both 0x11 0x22 0x44 0x88), indexed by channel & 3.
 * Counterpart of pret pokecrystal SetLRTracks / MonoTracks / StereoTracks (audio/engine.asm). Called by
 * GbAudio_CmdForceStereoPanning and GbAudio_StartChannel.
 */
void GbAudio_SetLRTracks(u8 arg0) {
    u8 *table;
    u8 offset;

    table = func_80034DA0();
    offset = arg0 & 3;
    D_800D2B9C[arg0 * 0x3C] = *(offset + table);
}

/* Stops the GB sound tick (func_800331C8 clears D_800D2B41, which GbAudio_UpdateChannels checks) and stores music id `arg0` in D_800D2B4C, which GbAudio_StartSequenceChannel copies into each channel it loads. Loads no channels and does not restart the tick.
 * Only caller: GbAudio_SetMusicIdOrReset, which has no caller found statically.
 * Unreachable in US retail: GB music playback has no static callers (only Pokedex cries via GbAudio_PlayPokemonCry run; 251-species cry sweep did not hit this path). */
void GbAudio_SetMusicIdAndPause(u16 arg0) {
    func_800331C8();
    D_800D2B4C = arg0;
}

void GbAudio_StartSequence(u16 sequence, u16 parameter, u16 volume)
{
  OSIntMask saved;
  const u8 *header;
  const u8 *entry;
  u8 count;
  u32 i;
  saved = osSetIntMask(0x00000001);
  func_800331C8();
  osSetIntMask(saved);
#ifdef VERSION_EU
  if (osTvType == 0)
  {
    volume = (volume * 5.0f) / 6.0f;
  }
#endif
  GbAudio_QueueRegisterWrite(0xFF26, 0x8F, 0);
  header = D_80094454[sequence];
  count = ((GbAudio_ReadByte(header) >> 6) & 3) + 1;
  i = 0;
  if (count != 0)
  {
    entry = header;
    do
    {
      u8 channel = GbAudio_StartSequenceChannel(entry);
      GbAudioStreamRecord *record = (GbAudioStreamRecord *)&D_800D2B78 + channel;
      record->unk_30 = parameter;
      saved = channel;
      record->flags_03 |= 0x20;
      record->flags_04 |= 0x10;
      if ((s32)(saved & 3) < 3)
      {
        ((GbAudioStreamRecord *)&D_800D2B78)[channel].unk_22 = volume;
      }
      GbAudio_StartChannel(channel);
      entry += 8;
      i++;
    }
    while (i < count);
  }
  if (D_800D2B68 == 0)
  {
    D_800D2B68 = D_800D2B49;
    D_800D2B49 = 0x77;
  }
  D_800D2B6A = 1;
  saved = osSetIntMask(0x00000001);
  func_800331B8();
  osSetIntMask(saved);
}

/**
 * Empty function. No caller in code or data found statically.
 */
void func_80034C48(s32 arg0) { }

/**
 * Empty function. No caller in code or data found statically.
 */
void func_80034C50(s32 arg0) { }

u8 GbAudio_StartSequenceChannel(const u8 *command) {
    u8 value;
    u8 channel;
    GbAudioStreamRecord *record;
    value = GbAudio_ReadByte(command);
    channel = value & 7;
    record = (GbAudioStreamRecord *)&D_800D2B78 + channel;
    record->flags_03 &= ~1;
    GbAudio_ClearChannel(channel);
#ifdef VERSION_EU
    // FAKE: the same assignment in both branches
    if (osTvType == 0) {
        record = (GbAudioStreamRecord *)&D_800D2B78 + channel;
        record->unk_22 = 0xD5; // 0x100 * 5 / 6
    } else {
        record = (GbAudioStreamRecord *)&D_800D2B78 + channel;
        record->unk_22 = 0x100;
    }
#else
    record = (GbAudioStreamRecord *)&D_800D2B78 + channel;
    record->unk_22 = 0x100;
#endif
    record->unk_36 = 1;
    record->unk_08 = ((const unk_func_80034CA0 *)command)->unk_04;
    record->unk_00 = D_800D2B4C;
    record->unk_02 = D_800D2B4E;
    return channel;
}

/* Returns the byte at `arg0`. */
u8 GbAudio_ReadByte(const u8 *arg0) { return arg0[0]; }

void GbAudio_QueueChannelReset(u16 address) {
    GbAudio_QueueRegisterWrite(address++, 0, 0);
    GbAudio_QueueRegisterWrite(address++, 0, 0);
    GbAudio_QueueRegisterWrite(address++, 8, 0);
    GbAudio_QueueRegisterWrite(address++, 0, 0);
    GbAudio_QueueRegisterWrite(address, 128, 0);
}

/**
 * Returns the byte at stream address arg0. Counterpart of pret pokecrystal _LoadMusicByte (home/audio.asm); called by
 * GbAudio_ReadStreamByte, the GetMusicByte counterpart that then advances the channel's stream pointer.
 */
u8 GbAudio_LoadStreamByte(const u8 *arg0) { return arg0[0]; }

 u8 *func_80034DA0(void) { if (D_80092520 & 0x20) return D_800925E8; return D_800925E4; }

 void func_80034DD0(void) { GbAudio_ResetState(); }

 void func_80034DF0(void) { GbAudio_UpdateChannels(); }

/**
 * Returns the byte at the given pointer; second argument unused. No caller in code or data found statically.
 */
u8 func_80034E10(const u8 *arg0, s32 unused) { return arg0[0]; }

/* Calls GbAudio_SetMusicIdAndPause(`arg0`) when its low byte is nonzero, else GbAudio_ResetState.
 * No caller found. */
void GbAudio_SetMusicIdOrReset(u16 arg0) {
    if (arg0 & 0xFF) {
        GbAudio_SetMusicIdAndPause(arg0);
    } else {
        GbAudio_ResetState();
    }
}

/* Plays the Game Boy cry of species `arg0` + 1: row `arg0` of D_80092620 ({u8 base cry, u16 pitch, u16 length}, the same values as pokecrystal's PokemonCries, e.g. Bulbasaur = cry 0x0F, pitch 0x80, length 0x81) is passed to GbAudio_StartSequence, which stores the pitch as each channel's pitch offset and the length as its tempo.
 * Called by Audio_PlayGbCry (//@src/269B0.c) for species 1-251 from the Pokedex, Lab and Academy fragments. */
void GbAudio_PlayPokemonCry(s32 arg0, s32 arg1)
{
    s32 *input;
    Func80034E5CRecord *record;
    input = &arg0;
    arg1 = *input & 0xFFFF;
    record = &D_80092620[arg1];
    GbAudio_StartSequence(record->unk0, record->unk2, record->unk4);
}

/**
 * Sets D_800D2B49, the NR50 master volume written to 0xFF24 each tick by GbAudio_UpdateChannels, to 0x77 (both sides
 * at maximum).
 * Counterpart of pret pokecrystal MaxVolume (home/audio.asm); the next two functions match LowVolume (0x33) and
 * MinVolume (0) in the same order. No caller in code or data found statically, and none was hit in the runtime trace.
 */
void GbAudio_SetMasterVolumeMax(void) { D_800D2B49 = 0x77; }

/**
 * Sets D_800D2B49 (NR50 master volume shadow) to 0x33, volume level 3 on both sides. No caller in code or data found statically.
 */
void func_80034EB4(void) { D_800D2B49 = 0x33; }

 void func_80034EC4(void) { D_800D2B49 = 0; }

/**
 * Sets D_800D2B59 = 4. While D_800D2B59 is nonzero the volume stream command (GbAudio_CmdVolume) does not change D_800D2B49. No caller in code or data found statically.
 */
void func_80034ED0(void) { D_800D2B59 = 4; }

/**
 * Sets D_800D2B59 = 0x84 (see func_80034ED0). No caller in code or data found statically.
 */
void func_80034EE0(void) { D_800D2B59 = 0x84; }

/**
 * Runs the sound-driver tick (func_80034DF0, which calls GbAudio_UpdateChannels) arg0 & 0xFF times. No caller in code
 * or data found statically, and none was hit in the runtime trace.
 */
void GbAudio_RunTicks(s32 arg0)
{
  s32 var_s0;
  var_s0 = arg0 & 0xFF;
  if (var_s0 != 0)
  {
    do
    {
      var_s0 = ((unsigned long) (var_s0 - 1)) & 0xFF;
      func_80034DF0();
    }
    while (var_s0 != 0);
    if (arg0)
    {
    }
  }
}

u8 GbAudio_GetActiveChannelMask(void) {
    u8 mask = 0;
    s32 channel;
    for (channel = 0; channel < 8; channel++) {
        if ((&D_800D2B78 + channel * 0x3C)[3] & 1) {
            mask |= 1 << channel;
        }
    }
    return mask;
}

