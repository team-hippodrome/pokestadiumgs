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

/* Case 1 of func_800333CC's per-channel register update: GbAudio_UpdateSquare2Registers for music
 * channel 2 (channel 6, the SFX channel, calls it directly). */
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

void func_800337D8(s32 arg0) { s32 *p = &arg0; func_80033864(arg0 & 0xFF); }

/* Unused wave-channel load modeled on the Game Boy engine's ReloadWaveform: queues 0 for register
 * low bytes 0x20-0x2F (NR41-NR52 range, not wave RAM 0xFF30) and NR32 = (D_800D2B43 & 0xF0) << 1. */
void GbAudio_LoadWaveform(void) {
    s32 var_s0;

    var_s0 = 0x20;
    do {
        GbAudio_QueueRegisterWrite(var_s0, 0, 0);
        var_s0 += 1;
    } while (var_s0 != 0x30);
    GbAudio_QueueRegisterWrite(0xFF1C, ((D_800D2B43 & 0xF0) * 2) & 0xFF, 0);
}

void func_80033864(s32 arg0) {}

/* Case 3 of func_800333CC's per-channel register update: GbAudio_UpdateNoiseRegisters for music
 * channel 4 (channel 8 calls it directly). */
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
/* Returns 1 if any of the SFX/cry channels 4-7 has its on flag (bit 0 of record byte 3) set, else 0.
 * Game Boy engine counterpart: CheckSFX. */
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

void func_800339CC(void) {
}

void func_800339D4(void) {
}

/* Empty. GbAudio_ProcessChannelStream calls it after setting a note's pitch and frequency, where the Game
 * Boy engine runs LoadNote (pitch slide setup). */
void GbAudio_LoadNote(u8 arg0) {}

void func_800339E4(void) {
}

void func_800339EC(u8 arg0) { if ((s32)(&D_800D2B78 + arg0 * 0x3C)[4] & 4) { GbAudio_RotateDutyPattern(arg0); } if ((s32)(&D_800D2B78 + arg0 * 0x3C)[4] & 0x10) { GbAudio_ApplyPitchOffset(arg0); } if ((s32)(&D_800D2B78 + arg0 * 0x3C)[4] & 1) { GbAudio_ApplyVibrato(arg0); } }

/* Duty cycle loop for channel `arg0`: rotates the duty pattern byte (+0x25) left by 2 and sets the
 * current duty D_800D2B42 to its top two bits and note flag 1 (+0x14). Called from func_800339EC when
 * record byte 4 bit 2 is set (command 0xDE). */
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

/* Adds channel `arg0`'s pitch offset (+0x30; command 0xE6 or a cry's pitch) to the current frequency
 * D_800D2B44. Called from func_800339EC when record byte 4 bit 0x10 is set. */
void GbAudio_ApplyPitchOffset(u8 arg0) {
    D_800D2B44 += (s16)((GbAudioStreamRecord *)&D_800D2B78)[arg0].unk_30;
}


/* mkdraft:GbAudio_ApplyVibrato begin */
extern u8 D_800D2B78;
extern u16 D_800D2B44;


/* Vibrato for channel `arg0` (command 0xE1 data): waits out the delay count (+0x26), then every rate
 * period (+0x29) alternates the frequency low byte down by extent & 0xF or up to (extent >> 4), toggling
 * bit 0 of +5 and setting note flag 0x40. Game Boy engine counterpart: HandleTrackVibrato. */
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

void func_80033BF4(u8 index) {
    if ((&D_800D2B78 + index * 0x3C)[4] & 2) {
        func_80033C40(index);
    }
}

void func_80033C40(s32 arg0) {}

void func_80033C48(s32 arg0) {}

void func_80033C50(s32 arg0) {}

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
            GbAudio_GetNoiseSample();
        } else {
            GbAudio_SetNoteDuration(channel, command & 0xF);
            high = (command >> 4) & 0xF;
            if (high == 0) {
                record->flags_14 |= 0x20;
            } else {
                record->unk_1A = high;
                record->unk_18 = GbAudio_GetNoteFrequency(channel, high, record->unk_1B);
                record->flags_14 |= 0x10;
                GbAudio_LoadNote(channel);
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

/* Empty. GbAudio_ProcessChannelStream calls it for note bytes on a channel in noise mode (record byte 3
 * bit 0x10), where the Game Boy engine runs GetNoiseSample. */
void GbAudio_GetNoiseSample(void) {
}

/* Calls handler D_800921E4[`b`](`a`, `b`) for command byte `b` (0xD0-0xFF, and 0xFF on a channel in a
 * subroutine) of channel `a`. Called by GbAudio_ProcessChannelStream. */
void GbAudio_DispatchCommand(u8 a, u8 b) {
    D_800921E4[b](a, b);
}

void func_80033F14(s32 arg0, s32 arg1) {}

void func_80033F20(u8 arg0, u8 arg1) {
    GbAudioStreamRecord *entry;

    entry = (GbAudioStreamRecord *)&D_800D2B78 + arg0;
    entry->flags_03 &= 0xFFFD;
    entry->unk_08 = entry->unk_0C;
}

void func_80033F5C(s32 arg0, s32 arg1) {}

void func_80033F68(s32 arg0, s32 arg1) {}

void func_80033F74(u8 channel, u8 arg1) {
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

void func_80034058(u8 arg0, s32 arg1) {
    *(&D_800D2B8D + (arg0 * 0x3C)) = GbAudio_ReadStreamByte(arg0);
}

void func_80034098(s32 arg0, s32 arg1) {}

void func_800340A4(s32 arg0, s32 arg1) {}

void func_800340B0(s32 arg0, s32 arg1) {
    D_800D2B69 = 1;
}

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

void func_800341BC(s32 arg0, s32 arg1) {}

void AudioSeq_ReadWordParameter(u8 channel, s32 unused) {
    u8 high;
    u8 low;
    ((ChannelWordRecord *)(&D_800D2B78 + channel * 0x3C))->flags |= 0x10;
    high = GbAudio_ReadStreamByte(channel);
    low = GbAudio_ReadStreamByte(channel);
    ((ChannelWordRecord *)(&D_800D2B78 + channel * 0x3C))->value = (high << 8) + low;
}

void func_80034238(unsigned char arg0, s32 arg1)
{
  arg0 &= 0xFF;
  ((u8 *)&D_800D2B78 + (arg0 * 0x3C))[4] |= 0x40;
  ((u8 *)&D_800D2B78 + (arg0 * 0x3C))[0x32] = GbAudio_ReadStreamByte(arg0);
}

void func_8003428C(u8 index, s32 unused) {
    u8 result;
    (&D_800D2B78 + index * 0x3C)[4] |= 4;
    result = GbAudio_ReadStreamByte(index);
    result = (u8)((u32)result >> 2) | (u8)((result << 1) << 5);
    (&D_800D2B78 + index * 0x3C)[0x25] = result;
    (&D_800D2B78 + index * 0x3C)[0x16] = result & 0xC0;
}

void func_800342F4(char arg0, s32 arg1)
{
  arg0 &= 0xFF;
  ((u8 *)&D_800D2B78 + (arg0 * 0x3C))[4] |= 0x20;
  ((u8 *)&D_800D2B78 + (arg0 * 0x3C))[0x33] = GbAudio_ReadStreamByte(arg0);
}

void func_80034348(u8 arg0, s32 arg1) {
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

/* Command 0xE3 (toggle_noise) for channel `arg0`: clears record byte 3 bit 0x10; if it was clear, reads
 * the music drum set into D_800D2B56. Both paths clear the bit. */
void GbAudio_CmdToggleNoise(u8 arg0, s32 arg1) {
    u8 *entry;

    entry = &D_800D2B78 + (arg0 * 0x3C);
    if (entry[3] & 0x10) {
        entry[3] = entry[3] & 0xFFEF;
    } else {
        entry[3] = entry[3] & 0xFFEF;
        D_800D2B56 = GbAudio_ReadStreamByte(arg0);
    }
}

/* Command 0xF0 (sfx_toggle_noise) for channel `arg0`: clears record byte 3 bit 0x10; if it was clear,
 * reads the SFX drum set into D_800D2B57. Both paths clear the bit. */
void GbAudio_CmdSfxToggleNoise(u8 arg0, s32 arg1) {
    u8 *entry;

    entry = &D_800D2B78 + (arg0 * 0x3C);
    if (entry[3] & 0x10) {
        entry[3] = entry[3] & 0xFFEF;
    } else {
        entry[3] = entry[3] & 0xFFEF;
        D_800D2B57 = GbAudio_ReadStreamByte(arg0);
    }
}

void func_80034464(u8 arg0, u8 arg1) {
    s8 result = GbAudio_ReadStreamByte(arg0);
    D_800D2BAE[arg0 * 0x3C] = result;
    if ((arg0 & 3) != 3) {
        func_8003455C(arg0, arg1);
    }
}

/* Command 0xDD (pitch_sweep) for channel `arg0`: reads the NR10 sweep byte into D_800D2B4B and sets note
 * flag 8 (+0x14) so GbAudio_UpdateSquare1Registers writes it. */
void GbAudio_CmdPitchSweep(u8 arg0, s32 arg1) {
    GbAudioStreamRecord *temp_v1;

    D_800D2B4B = GbAudio_ReadStreamByte(arg0);
    temp_v1 = (GbAudioStreamRecord *)&D_800D2B78 + arg0;
    temp_v1->flags_14 = temp_v1->flags_14 | 8;
}

void func_80034518(u8 arg0, s32 arg1)
{
  unsigned char new_var;
  new_var = (s8)GbAudio_ReadStreamByte(arg0);
  (&D_800D2B8E)[0x3C * arg0] = (new_var << 1) << 5;
}

void func_8003455C(u8 arg0, s32 arg1) {
    *(&D_800D2B8F + (arg0 * 0x3C)) = GbAudio_ReadStreamByte(arg0);
}

void func_8003459C(u8 arg0, s32 arg1) {
    struct { u8 pad[7]; u8 hi; } temp;
    s32 low;
    temp.hi = GbAudio_ReadStreamByte(arg0);
    low = GbAudio_ReadStreamByte(arg0);
    func_8003492C(arg0, (u16)((temp.hi << 8) + low));
}

void func_800345E8(s32 arg0, s32 arg1) {
    s32 *p0 = &arg0;
    s32 *p1 = &arg1;
    arg0 = *p0 & 0xFF;
    ((GbAudioStreamRecord *)&D_800D2B78)[arg0].unk_1B = *p1 & 7;
}

void func_80034614(u8 arg0, s32 arg1) {
    *(&D_800D2B94 + (arg0 * 0x3C)) = GbAudio_ReadStreamByte(arg0);
}

void func_80034654(u8 arg0, u8 arg1) {
    if (D_80092520 & 0x20) {
        func_800346A4(arg0, arg1);
    } else {
        GbAudio_ReadStreamByte(arg0);
    }
}

void func_800346A4(u8 arg0, u8 arg1) {
    func_80034A50(arg0);
    (&D_800D2B78 + arg0 * 0x3C)[0x24] &= GbAudio_ReadStreamByte(arg0);
}

/* Command 0xE5 (volume) for channel `arg0`: reads the NR50 master volume byte and stores it in D_800D2B49
 * unless a fade (D_800D2B59) is active. */
void GbAudio_CmdVolume(u8 arg0, s32 arg1) {
    s8 result = GbAudio_ReadStreamByte(arg0);
    if (D_800D2B59 == 0) D_800D2B49 = result;
}

void func_80034738(u8 arg0, s32 arg1) {
    s32 result = GbAudio_ReadStreamByte(arg0);
    u16 value = result;
    if (result >= 0x80) value = result + 0xFF00;
    value += ((GbAudioStreamRecord *)&D_800D2B78)[arg0].unk_22;
    func_8003492C(arg0, value);
}

void func_800347A4(s32 arg0, s32 arg1) {
    D_800D2B6A = 1;
}

void func_800347BC(s32 arg0, s32 arg1) {
    D_800D2B6A = 0;
}

void func_800347D0(s32 arg0, s32 arg1) { }

void func_800347DC(s32 arg0, s32 arg1) { }

/* Returns the next byte of channel `arg0`'s music stream and advances it. */
u8 GbAudio_ReadStreamByte(u8 arg0) {
    GbAudioStreamRecord *entry = (GbAudioStreamRecord *)&D_800D2B78 + arg0;
    u8 result = func_80034D98(entry->unk_08);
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

void func_8003492C(u8 arg0, u16 arg1) {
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

/* Sets channel `arg0`'s left/right output mask (func_80034A50) and turns the channel on (record byte 3
 * bit 0). Game Boy engine counterpart: StartChannel. Called per channel by GbAudio_StartSequence. */
void GbAudio_StartChannel(u8 arg0) {
    GbAudioStreamRecord *temp_v0;

    func_80034A50(arg0);
    temp_v0 = (GbAudioStreamRecord *)&D_800D2B78 + arg0;
    temp_v0->flags_03 = temp_v0->flags_03 | 1;
}

void func_80034A50(u8 arg0) {
    u8 *table;
    u8 offset;

    table = func_80034DA0();
    offset = arg0 & 3;
    D_800D2B9C[arg0 * 0x3C] = *(offset + table);
}

/* Stops the GB sound update (func_800331C8) and stores music id `arg0` in D_800D2B4C, which
 * GbAudio_StartSequenceChannel copies into each loaded channel. Loads no channels. */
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

void func_80034C48(s32 arg0) { }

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
    record = (GbAudioStreamRecord *)&D_800D2B78 + channel;
    record->unk_22 = 0x100;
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

u8 func_80034D98(const u8 *arg0) { return arg0[0]; }

 u8 *func_80034DA0(void) { if (D_80092520 & 0x20) return D_800925E8; return D_800925E4; }

 void func_80034DD0(void) { GbAudio_ResetState(); }

 void func_80034DF0(void) { GbAudio_UpdateChannels(); }

u8 func_80034E10(const u8 *arg0, s32 unused) { return arg0[0]; }

/* Calls GbAudio_SetMusicIdAndPause(`arg0`) when its low byte is nonzero, else GbAudio_ResetState.
 * Game Boy engine counterpart: PlayMusic (music 0 = stop and reinitialize). */
void GbAudio_PlayMusic(u16 arg0) {
    if (arg0 & 0xFF) {
        GbAudio_SetMusicIdAndPause(arg0);
    } else {
        GbAudio_ResetState();
    }
}

/* Plays the Game Boy cry of table entry `arg0` (species - 1): D_80092620 rows are {u8 base cry, u16
 * pitch, u16 length}, matching pokecrystal's PokemonCries, passed to GbAudio_StartSequence. Called by
 * func_80026068 for species 1-251. */
void GbAudio_PlayPokemonCry(s32 arg0, s32 arg1)
{
    s32 *input;
    Func80034E5CRecord *record;
    input = &arg0;
    arg1 = *input & 0xFFFF;
    record = &D_80092620[arg1];
    GbAudio_StartSequence(record->unk0, record->unk2, record->unk4);
}

void func_80034EA4(void) { D_800D2B49 = 0x77; }

void func_80034EB4(void) { D_800D2B49 = 0x33; }

 void func_80034EC4(void) { D_800D2B49 = 0; }

void func_80034ED0(void) { D_800D2B59 = 4; }

void func_80034EE0(void) { D_800D2B59 = 0x84; }

void func_80034EF0(s32 arg0)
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

