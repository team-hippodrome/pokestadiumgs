#include "global.h"
#include "libaudio/playback.h"
#include "libaudio/effects.h"
#include "libaudio/audio_context.h"


// Same code as Majora's Mask AudioPlayback_InitSampleState, but Stadium 2 takes the note and its attributes (there
// is no separate sample state list here), has no comb filter and always takes the given gain.
void AudioPlayback_InitSampleState(u8 *note, void *arg1) {
    typedef struct {
        u8 high:2;
        u8 effect_mode:2;
        u8 strong_right:1;
        u8 strong_left:1;
        u8 unk_bit1:1;
        u8 unk_bit0:1;
    } ReverbData;
    typedef struct {
        u8 reverb;
        u8 synthesis;
        u8 pan;
        u8 output_index;
        ReverbData bits;
        f32 frequency;
        f32 velocity;
        u32 unk_10;
        void *filter;
    } ReverbInfo;
    typedef struct {
        u8 enabled:1;
        u8 needs_init:1;
        u8 finished:1;
        u8 env_init:1;
        u8 strong_right:1;
        u8 strong_left:1;
        u8 unk_bit1:1;
        u8 unk_bit0:1;
        u8 mode:3;
        u8 unk_01:2;
        u8 synthetic:1;
        u8 two_parts:1;
        u8 headset_pan:1;
        u8 synthesis;
        u8 pan_right;
        u8 pan_left;
        u8 reverb;
        u16 unk_06;
        u16 volume_left;
        u16 volume_right;
        u16 rate;
        u16 unk_0E;
        void *samples;
        void *filter;
        u8 unk_18;
        u8 output_index;
        u8 tail[6];
    } NoteSub;
    s32 volume;
    NoteSub *sub;
    f32 volume_right_scale;
    f32 volume_left_scale;
    s32 strong_right;
    s32 strong_left;
    s32 small;
    f32 velocity;
    u8 pan;
    u8 reverb;
    ReverbData bits;
    ReverbInfo *info = arg1;
    s32 headset;
    headset = note[0x35];

    AudioPlayback_NoteSetResamplingRate(note, info->frequency);
    velocity = info->velocity;
    pan = info->pan;
    reverb = info->reverb;
    bits = info->bits;
    pan &= 0x7F;
    sub = (NoteSub *)(note + 0xD0);
    sub->strong_right = 0;
    sub->strong_left = 0;
    sub->unk_bit1 = bits.unk_bit1;
    sub->unk_bit0 = bits.unk_bit0;
    if (headset && D_8011EABE == 1) {
        small = pan >> 1;
        if (small >= 64) {
            small = 63;
        }
        sub->pan_left = D_8008F204[small];
        sub->pan_right = D_8008F204[63 - small];
        sub->headset_pan = 1;
        volume_left_scale = D_8008F308[pan];
        volume_right_scale = D_8008F308[127 - pan];
        switch (bits.effect_mode) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
                sub->strong_right = bits.strong_right;
                sub->strong_left = bits.strong_left;
                break;
        }
    } else if (headset && D_8011EABE == 0) {
        sub->pan_right = 0;
        sub->pan_left = 0;
        sub->headset_pan = 0;
        volume_left_scale = D_8008F508[pan];
        volume_right_scale = D_8008F508[127 - pan];
        strong_right = 0;
        strong_left = 0;
        if (pan < 0x20) {
            strong_left = 1;
        }
        else if (pan > 0x60) {
            strong_right = 1;
        }
        sub->strong_right = strong_right;
        sub->strong_left = strong_left;
        switch (bits.effect_mode) {
            case 0:
                break;
            case 1:
                sub->strong_right = bits.strong_right;
                sub->strong_left = bits.strong_left;
                break;
            case 2:
                sub->strong_right = bits.strong_right | strong_right;
                sub->strong_left = bits.strong_left | strong_left;
                break;
            case 3:
                sub->strong_right = bits.strong_right ^ strong_right;
                sub->strong_left = bits.strong_left ^ strong_left;
                break;
        }
    } else if (D_8011EABE == 3) {
        sub->unk_bit1 = 0;
        sub->unk_bit0 = 0;
        volume_left_scale = 0.707f;
        volume_right_scale = 0.707f;
    } else {
        sub->strong_right = bits.strong_right;
        sub->strong_left = bits.strong_left;
        volume_left_scale = D_8008F708[pan];
        volume_right_scale = D_8008F708[127 - pan];
    }
    if (velocity < 0.0f) {
        velocity = 0.0f;
    }
    if (velocity > 1.0f) {
        velocity = 1.0f;
    }
    volume = (s32)(velocity * volume_left_scale * 4095.999f);
    sub->volume_left = volume;
    volume = (s32)(velocity * volume_right_scale * 4095.999f);
    sub->volume_right = volume;
    sub->synthesis = info->synthesis;
    sub->filter = info->filter;
    sub->reverb = reverb;
    sub->output_index = info->output_index;
}

// Same code as Majora's Mask AudioPlayback_SetFreqScale.
void AudioPlayback_NoteSetResamplingRate(u8 *note, f32 rate) {
    typedef struct { u8 header; u8 high:6; u8 two_parts:1; u8 low:1; } RateSubFlags;
    f32 result;
    RateSubFlags *sub;
    sub = (RateSubFlags *)(note + 0xD0);
    if (rate < 2.0f) {
        sub->two_parts = 0;
        if (1.99998f < rate) { result = 1.99998f; }
        else { result = rate; }
    } else {
        sub->two_parts = 1;
        if (3.99996f < rate) { result = 1.99998f; }
        else { result = rate * 0.5f; }
    }
    ((unk_func_80019DE4_note *)note)->unk_D0.s.unk_0C = (s32)(result * 32768.0f);
}
extern Copy32_1A360 D_8008F1E4;
// Same code as Majora's Mask AudioPlayback_NoteInit.
void AudioPlayback_NoteInit(void *arg0) {
    unk_func_80019DE4_layer *obj = ((unk_func_80019DE4_note *)arg0)->unk_44;
    if (obj->unk_28 == 0) {
        AudioEffects_InitAdsr(&((unk_func_80019DE4_note *)arg0)->unk_60,
            obj->unk_60->unk_8C,
            (s32)&((unk_func_80019DE4_note *)arg0)->unk_36);
    } else {
        AudioEffects_InitAdsr(&((unk_func_80019DE4_note *)arg0)->unk_60,
            obj->unk_2C,
            (s32)&((unk_func_80019DE4_note *)arg0)->unk_36);
    }
    ((unk_func_80019DE4_note *)arg0)->unk_34 = 0;
    ((unk_func_80019DE4_note *)arg0)->unk_60.asByte =
        (((unk_func_80019DE4_note *)arg0)->unk_60.asByte & 0xFFF0) | 1;
    ((unk_func_80019DE4_note *)arg0)->unk_D0.raw = D_8008F1E4;
}

// Same code as Majora's Mask AudioPlayback_NoteDisable.
void AudioPlayback_NoteDisable(u8 *arg0) {
    if (((u32)(((unk_func_80019DE4_note *)arg0)->unk_D0.word0 << 1) >> 31) == 1) {
        ((unk_func_80019DE4_note *)arg0)->unk_D0.s.unk_00 &= 0xFFBF;
    }
    ((unk_func_80019DE4_note *)arg0)->unk_30 = 0;
    ((unk_func_80019DE4_note *)arg0)->unk_D0.s.unk_00 &= 0xFF7F;
    ((unk_func_80019DE4_note *)arg0)->unk_34 = 0;
    ((unk_func_80019DE4_note *)arg0)->unk_D0.s.unk_00 &= 0xFFDF;
    ((unk_func_80019DE4_note *)arg0)->unk_44 = (unk_func_80019DE4_layer *)-1;
    ((unk_func_80019DE4_note *)arg0)->unk_40 = (unk_func_80019DE4_layer *)-1;
    ((unk_func_80019DE4_note *)arg0)->unk_60.asByte &= 0xFFF0;
    ((unk_func_80019DE4_note *)arg0)->unk_70 = 0.0f;
}

// First word of a note's sample state (note + 0xD0); names follow the Majora's Mask
// NoteSampleState bitfields.

// First byte of an ADSR state (playback state + 0x30); names follow Majora's Mask
// AdsrSettings action.s.

// First word of a sequence layer; names follow Majora's Mask SequenceLayer.

// Stereo flags byte copied as a unit from a layer, channel or note attributes.

// Parameters AudioPlayback_InitSampleState reads; Majora's Mask NoteSubAttributes
// without the comb filter fields.

// Pointer to the 0x100-byte note array, stored at D_8011BE90 + 0x3468.

// Close to Majora's Mask AudioPlayback_ProcessNotes (src/audio/lib/playback.c). GS has no
// separate sample state list: AudioPlayback_InitSampleState takes the note and the
// attributes. GS also drops the comb filter attributes and always takes the channel's gain.
// The note count is the u32 at D_8011BE90 + 0x2C28. The playback state is at note + 0x30
// (priority 0x0, status 0x4, parentLayer 0x14, wantedParentLayer 0x18, attributes 0x1C,
// ADSR state 0x30).
extern void AudioScript_SequenceChannelDisable(u8 *);
extern void AudioList_PushBack(void *, void *);
// Close to Majora's Mask AudioPlayback_ProcessNotes. Stadium 2 has no separate sample state list
// (AudioPlayback_InitSampleState takes the note), no comb filter, and always takes the channel's gain.
void AudioPlayback_ProcessNotes(void) {
    s32 pad;
    s32 playbackStatus;
    unk_func_80019DE4_attrs *attrs;
    NoteSampleStateBits *noteSampleState;
    unk_func_80019DE4_note *note;
    unk_func_80019DE4_pb *playbackState;
    NoteSubAttributes subAttrs;
    u8 bookOffset;
    f32 adsrVolumeScale;
    u32 i;

    for (i = 0; i < gAudioContext.numNotes; i++) {
        note = (unk_func_80019DE4_note *)(gAudioContext.notes + i * 0x100);
        playbackState = (unk_func_80019DE4_pb *)&note->unk_30;
        if (playbackState->unk_14 != (unk_func_80019DE4_layer *)-1) {
            if ((u32)playbackState->unk_14 < 0x7FFFFFFF) {
                continue;
            }

            if ((note != playbackState->unk_14->unk_3C) && (playbackState->unk_04 == 0)) {
                playbackState->unk_30.bits.release = TRUE;
                playbackState->unk_3C = gAudioContext.updatesPerFrameInv;
                playbackState->unk_00 = 1;
                playbackState->unk_04 = 2;
                goto out;
            } else if (!(playbackState->unk_14->unk_00.word >> 31) && (playbackState->unk_04 == 0) &&
                       (playbackState->unk_00 >= 1)) {
                // do nothing
            } else if (1) { // FAKE: diff score 98 without this wrapper.
                if (playbackState->unk_14->unk_60->unk_50 == NULL) {
                    AudioScript_SequenceChannelDisable((u8 *)playbackState->unk_14->unk_60);
                    playbackState->unk_00 = 1;
                    playbackState->unk_04 = 1;
                    continue;
                } else if (((playbackState->unk_14->unk_60->unk_50->unk_00.word << 2) >> 31) &&
                           (playbackState->unk_14->unk_60->unk_03 & 0x40)) {
                    // do nothing
                } else {
                    goto out;
                }
            }

            AudioPlayback_SeqLayerNoteRelease(playbackState->unk_14);
            AudioList_Remove(note);
            AudioList_PushFront((s32 *)&note->unk_00.unk_0C->unk_10, (s32 *)note);
            playbackState->unk_00 = 1;
            playbackState->unk_04 = 2;
        } else if ((playbackState->unk_04 == 0) && (playbackState->unk_00 >= 1)) {
            continue;
        }

    out:
        if (playbackState->unk_00 != 0) {
            if (1) {} // karodo
            noteSampleState = &note->unk_D0.bits;
            if ((playbackState->unk_04 >= 1) || noteSampleState->finished) {
                if (((playbackState->unk_30.asByte & 0xF) == 0) || noteSampleState->finished) {
                    if (playbackState->unk_18 != (unk_func_80019DE4_layer *)-1) {
                        AudioPlayback_NoteDisable((u8 *)note);
                        if (playbackState->unk_18->unk_60 != NULL) {
                            AudioPlayback_NoteInitForLayer((u8 *)note, (u8 *)playbackState->unk_18);
                            AudioEffects_InitVibrato(note);
                            AudioEffects_InitPortamento((u8 *)note);
                            AudioList_Remove(note);
                            AudioList_PushBack(&note->unk_00.unk_0C->unk_30, note);
                            playbackState->unk_18 = (unk_func_80019DE4_layer *)-1;
                        } else {
                            AudioPlayback_NoteDisable((u8 *)note);
                            AudioList_Remove(note);
                            AudioList_PushBack(note->unk_00.unk_0C, note);
                            playbackState->unk_18 = (unk_func_80019DE4_layer *)-1;
                            goto skip;
                        }
                    } else {
                        if (playbackState->unk_14 != (unk_func_80019DE4_layer *)-1) {
                            playbackState->unk_14->unk_00.bits.bit1 = TRUE;
                        }
                        AudioPlayback_NoteDisable((u8 *)note);
                        AudioList_Remove(note);
                        AudioList_PushBack(note->unk_00.unk_0C, note);
                        continue;
                    }
                }
            } else if ((playbackState->unk_30.asByte & 0xF) == 0) {
                if (playbackState->unk_14 != (unk_func_80019DE4_layer *)-1) {
                    playbackState->unk_14->unk_00.bits.bit1 = TRUE;
                }
                AudioPlayback_NoteDisable((u8 *)note);
                AudioList_Remove(note);
                AudioList_PushBack(note->unk_00.unk_0C, note);
                continue;
            }

            adsrVolumeScale = AudioEffects_UpdateAdsr(&playbackState->unk_30);
            AudioEffects_UpdatePortamentoAndVibrato((u8 *)note);
            playbackStatus = playbackState->unk_04;
            attrs = &playbackState->unk_1C;
            if ((playbackStatus == 1) || (playbackStatus == 2)) {
                subAttrs.frequency = attrs->unk_08;
                subAttrs.velocity = attrs->unk_0C;
                subAttrs.pan = attrs->unk_02;
                subAttrs.targetReverbVol = attrs->unk_00;
                subAttrs.stereoData = attrs->unk_04;
                subAttrs.gain = attrs->unk_01;
                subAttrs.filter = attrs->unk_10;
                subAttrs.surroundEffectIndex = attrs->unk_03;
                bookOffset = noteSampleState->bookOffset;
            } else {
                unk_func_80019DE4_layer *layer = playbackState->unk_14;
                unk_func_80019DE4_chan *channel = playbackState->unk_14->unk_60;

                subAttrs.frequency = layer->unk_54;
                subAttrs.velocity = layer->unk_50;
                subAttrs.pan = layer->unk_07;

                if (layer->unk_08.bytes.unk_08 == 0x80) {
                    subAttrs.surroundEffectIndex = channel->unk_10;
                } else {
                    subAttrs.surroundEffectIndex = layer->unk_08.bytes.unk_08;
                }

                if (((layer->unk_00.word << 10) >> 30) == 0) {
                    subAttrs.stereoData = channel->unk_E0;
                } else {
                    subAttrs.stereoData = layer->unk_00.bytes.unk_01;
                }

                // Bit 13 of the layer word at 0x8 (Majora's Mask unk_0A.s.bit_2).
                // FAKE: the (s32) cast; diff score 110 without it.
                if ((s32)((layer->unk_08.word << 18) >> 31) == 1) {
                    subAttrs.targetReverbVol = channel->unk_04;
                } else {
                    subAttrs.targetReverbVol = layer->unk_08.bytes.unk_09;
                }

                subAttrs.gain = channel->unk_0C;
                subAttrs.filter = channel->unk_DC;
                bookOffset = channel->unk_09 & 7;

                if (((channel->unk_50->unk_00.word << 2) >> 31) && (channel->unk_03 & 8)) {
                    subAttrs.frequency = 0.0f;
                    subAttrs.velocity = 0.0f;
                }
            }

            subAttrs.frequency *= playbackState->unk_0C * playbackState->unk_08;
            subAttrs.frequency *= gAudioContext.resampleRate;
            subAttrs.velocity *= adsrVolumeScale;
            AudioPlayback_InitSampleState((u8 *)note, &subAttrs);
            noteSampleState->bookOffset = bookOffset;
        skip:;
        }
    }
}


// Same code as Majora's Mask AudioPlayback_GetInstrumentTunedSample.
void *AudioPlayback_GetInstrumentTunedSample(void *arg0, s32 arg1) {
    u8 *p = (u8 *)arg0;
    void *result;

    if (arg1 < p[1]) {
        result = p + 8;
    } else if (p[2] >= arg1) {
        result = p + 0x10;
    } else {
        result = p + 0x18;
    }
    return result;
}

extern s32 AudioLoad_IsFontLoadComplete();
// Same code as Majora's Mask AudioPlayback_GetInstrumentInner.
s32 AudioPlayback_GetInstrumentInner(s32 arg0, s32 arg1) {
    s32 result;
    unk_func_8001A308_font *entry;
    if (arg0 == 0xFF) return 0;
    if (AudioLoad_IsFontLoadComplete() == 0) {
        gAudioContext.unk_2D10 = arg0 + 0x10000000;
        return 0;
    }
    entry = &((unk_func_8001A308_font *)gAudioContext.soundFonts)[arg0];
    if (arg1 >= entry->unk_00) {
        gAudioContext.unk_2D10 = (arg0 << 8) + arg1 + 0x03000000;
        return 0;
    }
    result = entry->unk_08[arg1];
    if (result == 0) {
        gAudioContext.unk_2D10 = (arg0 << 8) + arg1 + 0x01000000;
        return result;
    }
    return result;
}

// Same code as Majora's Mask AudioPlayback_GetDrum.
s32 AudioPlayback_GetDrum(s32 arg0, s32 arg1) {
    s32 result;
    unk_func_8001A308_font *entry;
    s32 *table;
    if (arg0 == 0xFF) return 0;
    if (AudioLoad_IsFontLoadComplete() == 0) {
        gAudioContext.unk_2D10 = arg0 + 0x10000000;
        return 0;
    }
    entry = &((unk_func_8001A308_font *)gAudioContext.soundFonts)[arg0];
    if (arg1 >= entry->unk_01) {
        gAudioContext.unk_2D10 = (arg0 << 8) + arg1 + 0x04000000;
        return 0;
    }
    table = entry->unk_0C;
    if ((u32)table < 0x80000000U) return 0;
    result = table[arg1];
    if (result == 0)
        gAudioContext.unk_2D10 = (arg0 << 8) + arg1 + 0x05000000;
    return result;
}

// Same code as Majora's Mask AudioPlayback_GetSoundEffect.
s32 *AudioPlayback_GetSoundEffect(s32 arg0, s32 arg1) {
    s32 *result;
    unk_func_8001A308_font *entry;
    void *base;
    if (arg0 == 0xFF) return NULL;
    if (AudioLoad_IsFontLoadComplete() == 0) {
        gAudioContext.unk_2D10 = arg0 + 0x10000000;
        return NULL;
    }
    entry = &((unk_func_8001A308_font *)gAudioContext.soundFonts)[arg0];
    if (arg1 >= entry->unk_04) {
        gAudioContext.unk_2D10 = (arg0 << 8) + arg1 + 0x04000000;
        return NULL;
    }
    base = entry->unk_10;
    result = (s32 *)((u8 *)base + (arg1 << 3));
    if ((u32)base < 0x80000000U) return NULL;
    if (result == NULL)
        gAudioContext.unk_2D10 = (arg0 << 8) + arg1 + 0x05000000;
    if (*result == 0) return NULL;
    return result;
}

extern s32 AudioLoad_IsFontLoadComplete(s32);
// Same code as Majora's Mask AudioPlayback_SetFontInstrument (thread commands 0xE0-0xE2).
s32 AudioPlayback_SetFontInstrument(s32 kind, s32 catalog_id, s32 index, void *value) {
    typedef struct {
        u32 word0, word1;
    } ResourcePair;
    typedef struct {
        u8 resource_count, primary_count, pool_a, pool_b;
        u16 secondary_count, unknown_06;
        void **resources;
        void **primary;
        ResourcePair *secondary;
    } ResourceCatalog;
    ResourceCatalog *catalog;
    if (catalog_id == 0xFF) { return -1; }
    if (AudioLoad_IsFontLoadComplete(catalog_id) == 0) { return -2; }
    switch (kind) {
    case 0:
        catalog = &((ResourceCatalog *)D_8011EA68)[catalog_id];
        if (index >= catalog->primary_count) { return -3; }
        catalog->primary[index] = value;
        break;
    case 1:
        catalog = &((ResourceCatalog *)D_8011EA68)[catalog_id];
        if (index >= catalog->secondary_count) { return -3; }
        catalog->secondary[index] = *(ResourcePair *)value;
        break;
    default:
        catalog = &((ResourceCatalog *)D_8011EA68)[catalog_id];
        if (index >= catalog->resource_count) { return -3; }
        catalog->resources[index] = value;
        break;
    }
    return 0;
}

// Same code as Majora's Mask AudioPlayback_SeqLayerDecayRelease without the comb filter. target: 6 = decay
// (ADSR_STATUS_DECAY), 7 = release.
void AudioPlayback_SeqLayerDecayRelease(void *request, s32 reason) {
    unk_func_80019DE4_note *voice;
    unk_func_80019DE4_attrs *state;
    unk_func_80019DE4_chan *metadata;
    u8 pan;
    u8 index;
    if ((unk_func_80019DE4_layer *)request == (unk_func_80019DE4_layer *)-1) { return; }
    ((unk_func_80019DE4_layer *)request)->unk_00.bytes.unk_00 &= ~8;
    if (((unk_func_80019DE4_layer *)request)->unk_3C == NULL) { return; }
    voice = ((unk_func_80019DE4_layer *)request)->unk_3C;
    if (voice->unk_48 == (unk_func_80019DE4_layer *)request) {
        voice->unk_48 = (unk_func_80019DE4_layer *)-1;
    }
    if ((unk_func_80019DE4_layer *)request != voice->unk_44) {
        if (voice->unk_44 == (unk_func_80019DE4_layer *)-1 && voice->unk_48 == (unk_func_80019DE4_layer *)-1 &&
            voice->unk_40 == (unk_func_80019DE4_layer *)request && reason != 6) {
            voice->unk_6C = D_8011EA88;
            voice->unk_60.decayBits.release = 1;
        }
    } else {
        state = &voice->unk_4C;
        if (voice->unk_60.decayBits.state != 6) {
            state->unk_08 = ((unk_func_80019DE4_layer *)request)->unk_54;
            state->unk_0C = ((unk_func_80019DE4_layer *)request)->unk_50;
            state->unk_02 = ((unk_func_80019DE4_layer *)request)->unk_07;
            if (((unk_func_80019DE4_layer *)request)->unk_60 != NULL) {
                metadata = ((unk_func_80019DE4_layer *)request)->unk_60;
                if ((s32)((((unk_func_80019DE4_layer *)request)->unk_08.word << 18) >> 31) == 1) {
                    state->unk_00 = metadata->unk_04;
                } else {
                    state->unk_00 = ((unk_func_80019DE4_layer *)request)->unk_08.bytes.unk_09;
                }
                pan = ((unk_func_80019DE4_layer *)request)->unk_08.bytes.unk_08;
                if (pan == 0x80) { state->unk_03 = metadata->unk_10; }
                else { state->unk_03 = pan; }
                state->unk_01 = metadata->unk_0C;
                state->unk_10 = metadata->unk_DC;
                if (metadata->unk_50->unk_00.bits.muted && (metadata->unk_03 & 8)) {
                    voice->unk_D0.bits.finished = 1;
                }
                if (((unk_func_80019DE4_layer *)request)->unk_00.bytes.unk_01.asByte == 0) { state->unk_04 = metadata->unk_E0; }
                else { state->unk_04 = ((unk_func_80019DE4_layer *)request)->unk_00.bytes.unk_01; }
                voice->unk_30 = metadata->unk_06;
            } else {
                state->unk_04 = ((unk_func_80019DE4_layer *)request)->unk_00.bytes.unk_01;
                voice->unk_30 = 1;
            }
            voice->unk_40 = voice->unk_44;
            voice->unk_44 = (unk_func_80019DE4_layer *)-1;
            if (reason == 7) {
                voice->unk_6C = D_8011EA88;
                voice->unk_60.decayBits.release = 1;
                voice->unk_34 = 2;
            } else {
                voice->unk_34 = 1;
                voice->unk_60.decayBits.decay = 1;
                index = ((unk_func_80019DE4_layer *)request)->unk_28;
                if (index == 0) {
                    voice->unk_6C = D_8011F2EC[((unk_func_80019DE4_layer *)request)->unk_60->unk_88];
                } else {
                    voice->unk_6C = D_8011F2EC[index];
                }
                voice->unk_64 =
                    (f32)(s32)((unk_func_80019DE4_layer *)request)->unk_60->unk_89 * voice->unk_70 * 0.00390625f;
            }
        }
        if (reason == 6) {
            AudioList_Remove(voice);
            AudioList_PushFront((s32 *)&voice->unk_00.unk_0C->unk_10, (s32 *)voice);
        }
    }
}

void AudioPlayback_SeqLayerNoteDecay(void *arg0) {
    AudioPlayback_SeqLayerDecayRelease(arg0, 6);
}

void AudioPlayback_SeqLayerNoteRelease(void *arg0) {
    AudioPlayback_SeqLayerDecayRelease(arg0, 7);
}

void AudioList_InitNoteList(u32 *arg0) {
    arg0[0] = (u32)arg0;
    arg0[1] = (u32)arg0;
    arg0[2] = 0;
}

void AudioList_InitNoteLists(void *arg0) {
    AudioList_InitNoteList((u32 *)&((unk_func_8001A9E4 *)arg0)->unk_00);
    AudioList_InitNoteList((u32 *)&((unk_func_8001A9E4 *)arg0)->unk_10);
    AudioList_InitNoteList((u32 *)&((unk_func_8001A9E4 *)arg0)->unk_20);
    AudioList_InitNoteList((u32 *)&((unk_func_8001A9E4 *)arg0)->unk_30);
    ((unk_func_8001A9E4 *)arg0)->unk_00.unk_0C = (unk_func_8001A9E4 *)arg0;
    ((unk_func_8001A9E4 *)arg0)->unk_10.unk_0C = (unk_func_8001A9E4 *)arg0;
    ((unk_func_8001A9E4 *)arg0)->unk_20.unk_0C = (unk_func_8001A9E4 *)arg0;
    ((unk_func_8001A9E4 *)arg0)->unk_30.unk_0C = (unk_func_8001A9E4 *)arg0;
}

extern void AudioList_PushBack(void *, void *);
void AudioList_InitNoteFreeList(void) {
    u32 index;
    unk_func_80019DE4_note *records;
    u32 node_address;
    AudioList_InitNoteLists(D_80121F04);
    for (index = 0; index < gAudioContext.numNotes; index++) {
        records = ((unk_func_80019DE4_note *)gAudioContext.notes);
        records[index].unk_00.unk_08.unk_00 = &records[index];
        ((unk_func_80019DE4_note *)gAudioContext.notes)[index].unk_00.unk_00 = NULL;
        node_address = (index * 0x100);
        node_address += (u32)((unk_func_80019DE4_note *)gAudioContext.notes);
        AudioList_PushBack(D_80121F04, (void *)node_address);
    }
}

// Returns all four note lists to their corresponding shared free lists.
void AudioList_ClearNotePool(void *arg0) {
    typedef struct PoolNode { struct PoolNode *prev; struct PoolNode *next; union { void *value; s32 count; } u; void *pool; } PoolNode;
    typedef struct PoolHeads { PoolNode disabled; PoolNode decaying; PoolNode releasing; PoolNode active; } PoolHeads;
    s32 group;
    PoolNode *source;
    PoolNode *entry;
    PoolNode *destination;
    PoolHeads *pool;
    pool = arg0;
    for (group = 0; group != 4; group++) {
        switch (group) {
        case 0:
            source = &pool->disabled;
            destination = (PoolNode *)D_80121F04;
            break;
        case 1:
            source = &pool->decaying;
            destination = (PoolNode *)D_80121F14;
            break;
        case 2:
            source = &pool->releasing;
            destination = (PoolNode *)D_80121F24;
            break;
        case 3:
            source = &pool->active;
            destination = (PoolNode *)D_80121F34;
            break;
        }
        for (;;) {
            entry = source->next;
            if (entry == source) { break; }
            if (entry == NULL) { break; }
            AudioList_Remove(entry);
            AudioList_PushBack(destination, entry);
        }
    }
}

extern s32 AudioList_PopBack(void *);
// Returns existing entries before acquiring up to count entries from four shared lists.
void AudioList_FillNotePool(u8 *pool, u32 count) {
    u32 total;
    s32 group;
    s32 entry;
    u8 *source;
    u8 *destination;
    AudioList_ClearNotePool(pool);
    group = 0;
    total = 0;
    while (total < count) {
        if (group == 4) { break; }
        switch (group) {
        case 0:
            source = D_80121F04;
            destination = pool;
            break;
        case 1:
            source = D_80121F14;
            destination = pool + 16;
            break;
        case 2:
            source = D_80121F24;
            destination = pool + 32;
            break;
        case 3:
            source = D_80121F34;
            destination = pool + 48;
            break;
        }
        while (total < count) {
            entry = AudioList_PopBack(source);
            if (entry == 0) { break; }
            AudioList_PushBack(destination, (void *)entry);
            total++;
        }
        group++;
    }
}

void AudioList_PushFront(s32 *arg0, s32 *arg1) {
    if (((unk_func_8001A9D4 *)arg1)->unk_00 == NULL) {
        ((unk_func_8001A9D4 *)arg1)->unk_00 = (unk_func_8001A9D4 *)arg0;
        ((unk_func_8001A9D4 *)arg1)->unk_04 = ((unk_func_8001A9D4 *)arg0)->unk_04;
        ((unk_func_8001A9D4 *)arg0)->unk_04->unk_00 = (unk_func_8001A9D4 *)arg1;
        ((unk_func_8001A9D4 *)arg0)->unk_04 = (unk_func_8001A9D4 *)arg1;
        ((unk_func_8001A9D4 *)arg0)->unk_08.unk_04 = ((unk_func_8001A9D4 *)arg0)->unk_08.unk_04 + 1;
        ((unk_func_8001A9D4 *)arg1)->unk_0C = ((unk_func_8001A9D4 *)arg0)->unk_0C;
    }
}

void AudioList_Remove(void *arg0) {
    unk_func_8001A9D4 *temp_v0;

    temp_v0 = ((unk_func_8001A9D4 *)arg0)->unk_00;
    if (temp_v0 != NULL) {
        temp_v0->unk_04 = ((unk_func_8001A9D4 *)arg0)->unk_04;
        ((unk_func_8001A9D4 *)arg0)->unk_04->unk_00 = ((unk_func_8001A9D4 *)arg0)->unk_00;
        ((unk_func_8001A9D4 *)arg0)->unk_00 = NULL;
    }
}

void *AudioList_FindNodeWithPrioLessThan(ListNode1A360 *arg0, s32 arg1) {
    ListNode1A360 *cur;
    ListNode1A360 *best;
    u8 *result;
    cur = arg0->next;
    if (cur == arg0) {
        return NULL;
    }
    best = cur;
    while (cur != arg0) {
        if (best->data[0x30] >= cur->data[0x30]) {
            best = cur;
        }
        cur = cur->next;
    }
    if (best == NULL) {
        return NULL;
    }
    result = best->data;
    if (result[0x30] >= arg1) {
        return NULL;
    }
    return result;
}

// Same code as Majora's Mask AudioPlayback_NoteInitForLayer (src/audio/lib/playback.c)
// with the note's playback state at 0x30 and sample state at 0xD0; GS sets the
// synthetic-wave flag for instruments 0x80-0xBF but does not build a synthetic wave.
void AudioPlayback_NoteInitForLayer(u8 *note, u8 *layer) {
    typedef struct { u8 reverb_index:3; u8 book_offset:2; u8 is_synthetic_wave:1; u8 has_two_parts:1; u8 use_haas_effect:1; } SampleStateFlags;
    typedef struct { u32 unk_bits:5; u32 stereo_headset_effects:1; u32 unk_rest:26; } ChannelFlags;
    s32 pad[3];
    s16 inst_id;
    unk_func_80019DE4_chan *channel = ((unk_func_80019DE4_layer *)layer)->unk_60;
    unk_func_80019DE4_pb *playback = (unk_func_80019DE4_pb *)&((unk_func_80019DE4_note *)note)->unk_30;
    unk_func_8001AE60_ss *sample_state = &((unk_func_80019DE4_note *)note)->unk_D0;

    playback->unk_10 = (unk_func_80019DE4_layer *)-1;
    playback->unk_14 = (unk_func_80019DE4_layer *)layer;
    playback->unk_00 = channel->unk_05;
    ((unk_func_80019DE4_layer *)layer)->unk_00.bits.notePropertiesNeedInit = 1;
    ((unk_func_80019DE4_layer *)layer)->unk_00.bits.bit3 = 1;
    ((unk_func_80019DE4_layer *)layer)->unk_3C = (unk_func_80019DE4_note *)note;
    channel->unk_44 = (unk_func_80019DE4_note *)note;
    channel->unk_48 = (unk_func_80019DE4_layer *)layer;
    ((unk_func_80019DE4_layer *)layer)->unk_50 = 0.0f;
    AudioPlayback_NoteInit(note);
    inst_id = ((unk_func_80019DE4_layer *)layer)->unk_00.bytes.unk_02;

    if (inst_id == 0xFF) {
        inst_id = channel->unk_28;
    }
    sample_state->s.unk_10 = ((unk_func_80019DE4_layer *)layer)->unk_5C;

    if (inst_id >= 0x80 && inst_id < 0xC0) {
        ((SampleStateFlags *)&sample_state->s.unk_01)->is_synthetic_wave = 1;
    } else {
        ((SampleStateFlags *)&sample_state->s.unk_01)->is_synthetic_wave = 0;
    }

    if (channel->unk_E4 == 1) {
        playback->unk_80 = sample_state->s.unk_10->unk_00->unk_08->unk_00;
    } else {
        playback->unk_80 = channel->unk_E4;
        if (playback->unk_80 >= sample_state->s.unk_10->unk_00->unk_08->unk_04) {
            playback->unk_80 = 0;
        }
    }

    playback->unk_03 = channel->unk_07;
    playback->unk_05 = ((ChannelFlags *)channel)->stereo_headset_effects;
    ((SampleStateFlags *)&sample_state->s.unk_01)->reverb_index = channel->unk_08 & 3;
}
void func_8001AFAC(void *arg0, s32 arg1) {
    AudioPlayback_SeqLayerNoteRelease(((unk_func_80019DE4_note *)arg0)->unk_44);
    ((unk_func_80019DE4_note *)arg0)->unk_48 = (unk_func_80019DE4_layer *)arg1;
}

// AudioPlayback_NoteReleaseAndTakeOwnership's second half (MM inlines it as AudioPlayback_NoteReleaseAndTakeOwnership
// for a note already decaying)
void AudioPlayback_NoteReleaseAndTakeOwnership(void *voice, void *request) {
    ((unk_func_80019DE4_note *)voice)->unk_48 = (unk_func_80019DE4_layer *)request;
    ((unk_func_80019DE4_note *)voice)->unk_30 = ((unk_func_80019DE4_layer *)request)->unk_60->unk_05;
    ((unk_func_80019DE4_note *)voice)->unk_6C = D_8011EA88;
    ((unk_func_80019DE4_note *)voice)->unk_60.pendingBits.pending = 1;
}

s32 AudioPlayback_AllocNoteFromDisabled(s32 *arg0, s32 arg1) {
    s32 v = AudioList_PopBack(arg0);
    if (v) {
        AudioPlayback_NoteInitForLayer((u8 *)v, (u8 *)arg1);
        AudioList_PushFront((s32 *)&((unk_func_8001A9E4 *)arg0)->unk_30, (s32 *)v);
    }
    return v;
}

void *AudioPlayback_AllocNoteFromDecaying(void *arg0, void *arg1) {
    void *result = AudioList_FindNodeWithPrioLessThan((ListNode1A360 *)&((unk_func_8001A9E4 *)arg0)->unk_10,
        ((unk_func_80019DE4_layer *)arg1)->unk_60->unk_05);
    if (result != NULL) {
        AudioPlayback_NoteReleaseAndTakeOwnership(result, arg1);
        AudioList_PushBack(&((unk_func_8001A9E4 *)arg0)->unk_20, result);
    }
    return result;
}

/* mkdraft:AudioPlayback_AllocNoteFromActive begin */
void *AudioPlayback_AllocNoteFromActive(void *arg0, void *arg1) {
    unk_func_80019DE4_note *result1;
    unk_func_80019DE4_note *result2;
    s32 size1;
    s32 size2;

    size2 = 0x10, size1 = 0x10;
    result1 = AudioList_FindNodeWithPrioLessThan((ListNode1A360 *)&((unk_func_8001A9E4 *)arg0)->unk_20,
        ((unk_func_80019DE4_layer *)arg1)->unk_60->unk_05);
    if (result1 != NULL) {
        size1 = result1->unk_30;
    }
    result2 = AudioList_FindNodeWithPrioLessThan((ListNode1A360 *)&((unk_func_8001A9E4 *)arg0)->unk_30,
        ((unk_func_80019DE4_layer *)arg1)->unk_60->unk_05);
    if (result2 != NULL) {
        size2 = result2->unk_30;
    }
    if ((result1 == NULL) && (result2 == NULL)) {
        return NULL;
    }
    if (size2 < size1) {
        AudioList_Remove(result2);
        func_8001AFAC(result2, (s32)arg1);
        AudioList_PushBack(&((unk_func_8001A9E4 *)arg0)->unk_20, result2);
        result2->unk_30 =
            ((unk_func_80019DE4_layer *)arg1)->unk_60->unk_05;
        return result2;
    }
    result1->unk_48 = (unk_func_80019DE4_layer *)arg1;
    result1->unk_30 =
        ((unk_func_80019DE4_layer *)arg1)->unk_60->unk_05;
    return result1;
}
/* mkdraft:AudioPlayback_AllocNoteFromActive end */

// Stadium 2: takes a note from the active list only
void *func_8001B1A8(void *arg0, void *arg1) {
    unk_func_80019DE4_note *result = AudioList_FindNodeWithPrioLessThan((ListNode1A360 *)&((unk_func_8001A9E4 *)arg0)->unk_30,
        ((unk_func_80019DE4_layer *)arg1)->unk_60->unk_05);
    if (result != NULL) {
        func_8001AFAC(result, (s32)arg1);
        AudioList_PushBack(&((unk_func_8001A9E4 *)arg0)->unk_20, result);
        result->unk_30 =
            ((unk_func_80019DE4_layer *)arg1)->unk_60->unk_05;
    }
    return result;
}

// Same code as Majora's Mask AudioPlayback_AllocNote (note allocation policies 1, 2, 4, 8).
void *AudioPlayback_AllocNote(u8 *request) {
    unk_func_80019DE4_note *voice;
    if ((((unk_func_80019DE4_layer *)request)->unk_60->unk_02 & 1) && (voice = ((unk_func_80019DE4_layer *)request)->unk_3C) != NULL &&
        voice->unk_40 == (unk_func_80019DE4_layer *)request && (s32)voice->unk_48 == -1) {
        AudioPlayback_NoteReleaseAndTakeOwnership(voice, request);
        AudioList_Remove(voice);
        AudioList_PushBack(&voice->unk_00.unk_0C->unk_20, voice);
        return voice;
    }
    if ((((unk_func_80019DE4_layer *)request)->unk_60->unk_02 & 2)) {
        if ((voice = (unk_func_80019DE4_note *)AudioPlayback_AllocNoteFromDisabled((s32 *)&((unk_func_80019DE4_layer *)request)->unk_60->unk_90, (s32)request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromDecaying(&((unk_func_80019DE4_layer *)request)->unk_60->unk_90, request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromActive(&((unk_func_80019DE4_layer *)request)->unk_60->unk_90, request)) != NULL ||
            (voice = func_8001B1A8(&((unk_func_80019DE4_layer *)request)->unk_60->unk_90, request)) != NULL) {
            return voice;
        }
    } else if ((((unk_func_80019DE4_layer *)request)->unk_60->unk_02 & 4)) {
        if ((voice = (unk_func_80019DE4_note *)AudioPlayback_AllocNoteFromDisabled((s32 *)&((unk_func_80019DE4_layer *)request)->unk_60->unk_90, (s32)request)) != NULL ||
            (voice = (unk_func_80019DE4_note *)AudioPlayback_AllocNoteFromDisabled((s32 *)&((unk_func_80019DE4_layer *)request)->unk_60->unk_50->unk_9C, (s32)request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromDecaying(&((unk_func_80019DE4_layer *)request)->unk_60->unk_90, request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromDecaying(&((unk_func_80019DE4_layer *)request)->unk_60->unk_50->unk_9C, request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromActive(&((unk_func_80019DE4_layer *)request)->unk_60->unk_90, request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromActive(&((unk_func_80019DE4_layer *)request)->unk_60->unk_50->unk_9C, request)) != NULL ||
            (voice = func_8001B1A8(&((unk_func_80019DE4_layer *)request)->unk_60->unk_90, request)) != NULL ||
            (voice = func_8001B1A8(&((unk_func_80019DE4_layer *)request)->unk_60->unk_50->unk_9C, request)) != NULL) {
            return voice;
        }
    } else if ((((unk_func_80019DE4_layer *)request)->unk_60->unk_02 & 8)) {
        if ((voice = (unk_func_80019DE4_note *)AudioPlayback_AllocNoteFromDisabled((s32 *)D_80121F04, (s32)request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromDecaying(D_80121F04, request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromActive(D_80121F04, request)) != NULL ||
            (voice = func_8001B1A8(D_80121F04, request)) != NULL) {
            return voice;
        }
    } else {
        if ((voice = (unk_func_80019DE4_note *)AudioPlayback_AllocNoteFromDisabled((s32 *)&((unk_func_80019DE4_layer *)request)->unk_60->unk_90, (s32)request)) != NULL ||
            (voice = (unk_func_80019DE4_note *)AudioPlayback_AllocNoteFromDisabled((s32 *)&((unk_func_80019DE4_layer *)request)->unk_60->unk_50->unk_9C, (s32)request)) != NULL ||
            (voice = (unk_func_80019DE4_note *)AudioPlayback_AllocNoteFromDisabled((s32 *)D_80121F04, (s32)request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromDecaying(&((unk_func_80019DE4_layer *)request)->unk_60->unk_90, request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromDecaying(&((unk_func_80019DE4_layer *)request)->unk_60->unk_50->unk_9C, request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromDecaying(D_80121F04, request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromActive(&((unk_func_80019DE4_layer *)request)->unk_60->unk_90, request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromActive(&((unk_func_80019DE4_layer *)request)->unk_60->unk_50->unk_9C, request)) != NULL ||
            (voice = AudioPlayback_AllocNoteFromActive(D_80121F04, request)) != NULL ||
            (voice = func_8001B1A8(&((unk_func_80019DE4_layer *)request)->unk_60->unk_90, request)) != NULL ||
            (voice = func_8001B1A8(&((unk_func_80019DE4_layer *)request)->unk_60->unk_50->unk_9C, request)) != NULL ||
            (voice = func_8001B1A8(D_80121F04, request)) != NULL) {
            return voice;
        }
    }
    ((unk_func_80019DE4_layer *)request)->unk_00.bits.bit3 = 1;
    return NULL;
}

extern Copy32_1A360 D_8008F1C4;
extern s32 AudioHeap_AllocDmaMemory(void *, s32);
// Initializes each 0x100-byte voice record and allocates its 480-byte buffer.
void AudioPlayback_NoteInitAll(void) {
    s32 index;
    unk_func_80019DE4_note *voice;
    u32 voice_address;
    for (index = 0; index < (s32)gAudioContext.numNotes; index++) {
        voice_address = index * 0x100;
        voice_address += (u32)((unk_func_80019DE4_note *)gAudioContext.notes);
        voice = (unk_func_80019DE4_note *)voice_address;
        voice->unk_D0.raw = D_8008F1C4;
        voice->unk_30 = 0;
        voice->unk_34 = 0;
        voice->unk_44 = (unk_func_80019DE4_layer *)-1;
        voice->unk_48 = (unk_func_80019DE4_layer *)-1;
        voice->unk_40 = (unk_func_80019DE4_layer *)-1;
        voice->unk_31 = 0;
        voice->unk_4C.unk_0C = 0.0f;
        voice->unk_36 = 0;
        voice->unk_60.asByte = 0;
        voice->unk_A0 = 0;
        voice->unk_82 = 0;
        voice->unk_84 = 0;
        voice->unk_35 = 0;
        voice->unk_B0 = 0;
        voice->unk_20 = AudioHeap_AllocDmaMemory(D_8011EBF0, 480);
    }
}
