#include "global.h"
#include "libaudio/effects.h"


extern void AudioScript_SequencePlayerDisable(void *);
// Same code as Majora's Mask AudioScript_SequenceChannelProcessSound (six layers in Stadium 2).
void AudioScript_SequenceChannelProcessSound(unk_func_8001B6D0 *chan, s32 updateVolume, s32 updateFrequency) {
    typedef struct { u8 frequency:1; u8 volume:1; u8 pan:1; u8 other:5; } ChannelUpdateFlags;
    typedef struct { u32 reserved:9; u32 volumeChanged:1; u32 panChanged:1; u32 rest:21; } ChannelWordFlags;
    typedef struct { u32 reserved:2; u32 muted:1; u32 rest:29; } SequenceWordFlags;
    typedef struct { u16 ignoreVolume:1; u16 tail:15; } LayerVolumeFlags;
    typedef struct { u8 ignorePan:1; u8 tail:7; } LayerPanFlags;
    s32 i;
    unk_func_8001B6D0_54 *layer;
    u8 *updates;
    f32 volume;
    f32 frequency;

    if (((ChannelWordFlags *)chan)->volumeChanged || updateVolume) {
        volume = (chan->unk_30 * chan->unk_2C) * chan->unk_50->unk_30;
        if (((SequenceWordFlags *)chan->unk_50)->muted && (chan->unk_03 & 0x20)) {
            volume = chan->unk_50->unk_28 * volume;
        }
        chan->unk_38 = volume * volume;
    }
    if (((ChannelWordFlags *)chan)->panChanged) { chan->unk_34 = chan->unk_0A * chan->unk_0B; }
    frequency = chan->unk_3C;
    if (updateFrequency) {
        frequency *= chan->unk_50->unk_34;
        ((ChannelUpdateFlags *)&chan->unk_01)->frequency = 1;
    }

    for (i = 0; i < 6; i++) {
        layer = chan->unk_54[i];
        if (layer != NULL && (*(u32 *)layer >> 31) && layer->unk_3C != NULL) {
            updates = &chan->unk_01;
            if (layer->unk_00 & 1) {
                updates = D_8008FC20;
                layer->unk_00 &= 0xFFFE;
            }
            if (((ChannelUpdateFlags *)updates)->frequency) {
                if (layer->unk_08_17 == 0) { layer->unk_54 = layer->unk_40; }
                else { layer->unk_54 = layer->unk_40 * frequency; }
            }
            if (((ChannelUpdateFlags *)updates)->volume || updateVolume) {
                if (((LayerVolumeFlags *)((u8 *)layer + 0xA))->ignoreVolume == 0) { layer->unk_50 = layer->unk_48; }
                else { layer->unk_50 = layer->unk_48 * chan->unk_38; }
            }
            if (((ChannelUpdateFlags *)updates)->pan) {
                if (((LayerPanFlags *)((u8 *)layer + 0xB))->ignorePan == 0) { layer->unk_50 = (f32)(u32)layer->unk_06; }
                else { layer->unk_07 = (chan->unk_34 + layer->unk_06 * (128 - chan->unk_0B)) >> 7; }
            }
        }
    }
    chan->unk_01 = 0;
}

// Same code as Majora's Mask AudioScript_SequencePlayerProcessSound.
void AudioScript_SequencePlayerProcessSound(u8 *sequence) {
    typedef struct { u8 reserved:5; u8 recalculateVolume:1; u8 reserved1:1; u8 applyBend:1; } SequenceUpdates;
    unk_func_8001B8D0 *seq = (unk_func_8001B8D0 *)sequence;
    s32 i;
    unk_func_8001B6D0 *channel;

    if (seq->unk_12 != 0 && seq->unk_DC == 0) {
        seq->unk_1C += seq->unk_20;
        ((SequenceUpdates *)seq)->recalculateVolume = 1;
        if (seq->unk_1C > 1.0f) { seq->unk_1C = 1.0f; }
        if (seq->unk_1C < 0.0f) { seq->unk_1C = 0.0f; }
        seq->unk_12--;
        if (seq->unk_12 == 0) {
            if (seq->unk_01 == 2) {
                AudioScript_SequencePlayerDisable(seq);
                return;
            }
        }
    }
    if (((*(u32 *)seq << 5) >> 31)) {
        seq->unk_30 = seq->unk_1C * seq->unk_2C;
    }
    for (i = 0; i < 16; i++) {
        channel = seq->unk_38[i];
        if ((*(u32 *)channel >> 31) == 1) {
            AudioScript_SequenceChannelProcessSound(channel, ((*(u32 *)seq << 5) >> 31), (seq->unk_00 & 1));
        }

    }
    ((SequenceUpdates *)seq)->recalculateVolume = 0;
}

f32 AudioEffects_UpdatePortamento(void *arg0) {
    struct State { u8 pad0[2]; u16 sum; u16 step; u8 pad6[2]; f32 scale; };
    struct State *state = arg0;
    u32 index;
    f32 one;
    f32 result;
    one = 1.0f;
    state->sum += state->step;
    index = (state->sum >> 8) & 0xFF;
    if (index >= 0x7F) {
        index = 0x7F;
        state->pad0[0] = 0;
    }
    result = (D_8008E994[index] - one) * state->scale + one;
    return result;
}

// Same code as Majora's Mask AudioEffects_GetVibratoPitchChange.
s32 AudioEffects_GetVibratoPitchChange(u8 *arg0) {
    unk_func_8001BA84 *state = (unk_func_8001BA84 *)arg0;
    u32 index;
    state->unk_04 += (s32)state->unk_10;
    index = (state->unk_04 >> 10) & 0x3F;
    return state->unk_08[index];
}

// Same code as Majora's Mask AudioEffects_GetVibratoFreqScale.
f32 AudioEffects_UpdateVibrato(void *arg0) {
    typedef struct { u16 rateStart; u16 extentStart; u16 rateTarget; u16 extentTarget; u16 rateDelay; u16 extentDelay; u16 delay; } VibratoParams;
    typedef struct { VibratoParams *params; u32 phase; s16 *curve; f32 extent; f32 rate; s8 active; u8 pad15; u16 rateTimer; u16 extentTimer; u16 delay; } VibratoState;
    VibratoState *state = arg0;
    VibratoParams *params;
    s32 pitchChange;
    f32 extent;
    f32 result;
    params = state->params;
    if (state->delay != 0) {
        state->delay--;
        return 1.0f;
    }
    if (params != NULL) {
        if (state->extentTimer) {
            if (state->extentTimer == 1) { state->extent = (s32)params->extentTarget; }
            else { state->extent += ((s32)params->extentTarget - state->extent) / (s32)state->extentTimer; }
            state->extentTimer--;
        } else if (params->extentTarget != (s32)state->extent) {
            if ((state->extentTimer = params->extentDelay) == 0) { state->extent = (s32)params->extentTarget; }
        }
        if (state->rateTimer) {
            if (state->rateTimer == 1) { state->rate = (s32)params->rateTarget; }
            else { state->rate += ((s32)params->rateTarget - state->rate) / (s32)state->rateTimer; }
            state->rateTimer--;
        } else if (params->rateTarget != (s32)state->rate) {
            if ((state->rateTimer = params->rateDelay) == 0) { state->rate = (s32)params->rateTarget; }
        }
    }
    if (state->extent == 0.0f) { return 1.0f; }
    pitchChange = AudioEffects_GetVibratoPitchChange(arg0);
    extent = state->extent / 4096.0f;
    result = 65536.0f / (65536.0f + pitchChange * extent);
    return result;
}

void AudioEffects_UpdatePortamentoAndVibrato(u8 *arg0) {
    unk_func_8001BCA4 *state;
    state = (unk_func_8001BCA4 *)arg0;
    if (*(u8 *)&state->unk_80 != 0) {
        state->unk_38 = AudioEffects_UpdatePortamento(&state->unk_80);
    }
    if (state->unk_A0 != 0) {
        state->unk_3C = AudioEffects_UpdateVibrato(state->unk_8C);
    }
}

// Same code as Majora's Mask AudioEffects_InitVibrato.
void AudioEffects_InitVibrato(void *arg0) {
    typedef struct { u16 rateStart; u16 extentStart; u16 rateTarget; u16 extentTarget; u16 rateDelay; u16 extentDelay; u16 delay; } NoteVibratoParams;
    typedef struct { NoteVibratoParams *params; u32 phase; s16 *curve; f32 extent; f32 rate; s8 active; u8 pad15; u16 rateTimer; u16 extentTimer; u16 delay; } NoteVibratoState;
    typedef struct { u8 pad0[8]; u32 reserved:19; u32 channelVibrato:1; u32 tail:12; u8 padC[0x54]; u8 *channel; } NoteVibratoLayer;
    typedef struct { u8 priority; u8 pad1[3]; u8 state; u8 pad5[7]; f32 vibratoScale; void *previous; NoteVibratoLayer *parent; void *wanted; } NoteVibratoPlayback;
    typedef struct { u8 pad0[0x30]; NoteVibratoPlayback playback; u8 pad4C[0x40]; NoteVibratoState vibrato; } NoteVibratoOwner;

    NoteVibratoOwner *note = arg0;
    NoteVibratoPlayback *playback;
    NoteVibratoState *vibrato;
    NoteVibratoParams *params;
    note->vibrato.active = 1;
    note->vibrato.curve = D_8008E778;
    playback = &note->playback;
    vibrato = &note->vibrato;
    if (playback->parent->channelVibrato == 1) {
        vibrato->params = (NoteVibratoParams *)(playback->parent->channel + 0x14);
    } else {
        vibrato->params = (NoteVibratoParams *)((u8 *)playback->parent + 0xC);
    }
    params = vibrato->params;
    if ((vibrato->extentTimer = params->extentDelay) == 0) {
        vibrato->extent = (s32)params->extentTarget;
    } else { vibrato->extent = (s32)params->extentStart; }
    if ((vibrato->rateTimer = params->rateDelay) == 0) {
        vibrato->rate = (s32)params->rateTarget;
    } else { vibrato->rate = (s32)params->rateStart; }
    playback->vibratoScale = 1.0f;
    vibrato->phase = 0;
    vibrato->delay = params->delay;
}

void AudioEffects_InitPortamento(u8 *arg0) {
    unk_func_8001BCA4 *note = (unk_func_8001BCA4 *)arg0;

    note->unk_38 = 1.0f;
    note->unk_80 = note->unk_44->unk_30;
}

// Same code as Majora's Mask AudioEffects_InitAdsr, which also clears the velocity and fade-out rate.
void AudioEffects_InitAdsr(void *arg0, s32 arg1, s32 arg2) {
    unk_func_8001BE1C *adsr = arg0;

    adsr->unk_00 = 0;
    adsr->unk_02 = 0;
    adsr->unk_1C = arg1;
    adsr->unk_04 = 0.0f;
    adsr->unk_10 = 0.0f;
    adsr->unk_08 = 0.0f;
    adsr->unk_0C = 0.0f;
}

// Same code as Majora's Mask AudioEffects_UpdateAdsr, with Stadium 2's -4 envelope command (a starting level: the
// "hang" flag is set and the point's value becomes startLevel).
f32 AudioEffects_UpdateAdsr(void *arg0) {
    typedef struct { s16 delay; s16 value; } AudioAdsrEnvelopePoint;
    typedef struct { u8 flags; u8 index; s16 delay; f32 sustain; f32 velocity; f32 fadeOutVelocity; f32 current; f32 target; f32 fadeIn; AudioAdsrEnvelopePoint *envelope; } AudioAdsrState;
    typedef struct { u8 special:1; u8 startDisabled:1; u8 decay:1; u8 release:1; u8 state:4; } AudioAdsrFlags;
    typedef struct { u32 special:1; u32 startDisabled:1; u32 decay:1; u32 release:1; u32 state:4; u32 tail:24; } AdsrWordFlags;

    AudioAdsrState *adsr = arg0;
    u8 state;
    state = adsr->flags & 15;
    switch (state) {
        case 0: return 0.0f;
        case 1:
            if (((AdsrWordFlags *)adsr)->startDisabled) {
                adsr->flags = (adsr->flags & 0xFFF0) | 5;
                break;
            }
        case 2:
            adsr->index = 0;
            adsr->flags = (adsr->flags & 0xFFF0) | 3;
read_envelope:
        case 3:
            adsr->delay = adsr->envelope[adsr->index].delay;
            switch (adsr->delay) {
                case 0: adsr->flags = (adsr->flags & 0xFFF0) | 0; break;
                case -1: adsr->flags = (adsr->flags & 0xFFF0) | 5; break;
                case -2: adsr->index = adsr->envelope[adsr->index].value; goto read_envelope;
                case -3: adsr->flags = (adsr->flags & 0xFFF0) | 1; break;
                case -4:
                    adsr->fadeIn = (f32)adsr->envelope[adsr->index].value / 32767.0f;
                    ((AudioAdsrFlags *)adsr)->special = 1;
                    adsr->index++;
                    goto read_envelope;
                default:
                    adsr->delay = (f32)adsr->delay * D_8011EA90;
                    if (adsr->delay == 0) { adsr->delay = 1; }
                    adsr->target = (f32)adsr->envelope[adsr->index].value / 32767.0f;
                    adsr->target = adsr->target * adsr->target;
                    adsr->velocity = (adsr->target - adsr->current) / adsr->delay;
                    adsr->flags = (adsr->flags & 0xFFF0) | 4;
                    adsr->index++;
                    break;
            }
            if ((adsr->flags & 15) != 4) { break; }
        case 4:
            adsr->delay--;
            adsr->current += adsr->velocity;
            if (adsr->delay <= 0) { adsr->flags = (adsr->flags & 0xFFF0) | 3; }
            break;
        case 6:
        case 7:
            adsr->current -= adsr->fadeOutVelocity;
            if (adsr->sustain != 0.0f && state == 6) {
                if (adsr->current < adsr->sustain) {
                    adsr->current = adsr->sustain;
                    adsr->delay = 128;
                    adsr->flags = (adsr->flags & 0xFFF0) | 8;
                }
            } else if (adsr->current < 0.00001f) {
                adsr->current = 0.0f;
                adsr->flags = (adsr->flags & 0xFFF0) | 0;
            }
            break;
        case 8:
            adsr->delay--;
            if (adsr->delay == 0) { adsr->flags = (adsr->flags & 0xFFF0) | 7; }
            break;
    }
    if (((AdsrWordFlags *)adsr)->decay) {
        adsr->flags = (adsr->flags & 0xFFF0) | 6;
        adsr->flags &= 0xDF;
    }
    if (((AdsrWordFlags *)adsr)->release) {
        adsr->flags = (adsr->flags & 0xFFF0) | 7;
        adsr->flags &= 0xEF;
    }
    if (adsr->current < 0.0f) { return 0.0f; }
    if (adsr->current > 1.0f) { return 1.0f; }
    return adsr->current;
}
