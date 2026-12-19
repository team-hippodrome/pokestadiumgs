#include "global.h"
#include "libaudio/seqplayer.h"
#include "libaudio/thread.h"
#include "libaudio/effects.h"
#include "libaudio/heap.h"
#include "libaudio/audio_context.h"


extern void AudioPlayback_ProcessNotes(void);
extern s32 AudioPlayback_GetInstrumentInner(s32, s32);
// Same code as Majora's Mask AudioScript_GetScriptControlFlowArgument.
s32 AudioScript_GetScriptControlFlowArgument(u8 **arg0, u8 arg1) {
    u8 value;
    u8 bits;
    s32 result;

    value = D_8008FB90[arg1];
    result = 0;
    bits = value & 3;
    if (bits == 1) {
        if (!(value & 0x80)) {
            result = AudioScript_ScriptReadU8(arg0) & 0xFFFF;
        } else {
            result = AudioScript_ScriptReadS16(arg0) & 0xFFFF;
        }
    }
    return result;
}

// Same code as Majora's Mask AudioScript_HandleScriptFlowControl (src/audio/lib/seqplayer.c),
// except that the delay opcodes are swapped: here 0xFD reads a delay and 0xFE delays one frame
// (jtbl_800A1FD0 entries 11 and 12).
s32 AudioScript_HandleScriptFlowControl(u8 *player, AudioScriptState *state, s32 cmd, s32 cmd_arg) {
    u32 depth;

    switch (cmd) {
        case 0xFF: // End script, or return from a call.
            if (state->depth == 0) {
                return -1;
            }
            state->pc = state->stack[--state->depth];
            break;

        case 0xFD: // Delay by a compressed u16 frame count.
            return AudioScript_ScriptReadCompressedU16(&state->pc);

        case 0xFE: // Delay one frame.
            return 1;

        case 0xFC: // Call.
            state->stack[depth = state->depth++] = state->pc;
            state->pc = ((SequencePlayer *)player)->seqData + (u16) cmd_arg;
            break;

        case 0xF8: // Loop start.
            state->remaining_loop_iterations[depth = state->depth] = cmd_arg;
            state->stack[state->depth++] = state->pc;
            break;

        case 0xF7: // Loop end.
            state->remaining_loop_iterations[state->depth - 1]--;
            if (state->remaining_loop_iterations[state->depth - 1] != 0) {
                state->pc = state->stack[state->depth - 1];
            } else {
                state->depth--;
            }
            break;

        case 0xF6: // Break out of a loop.
            state->depth--;
            break;

        case 0xF5: // Branch if value >= 0.
        case 0xF9: // Branch if value < 0.
        case 0xFA: // Branch if value == 0.
        case 0xFB: // Jump.
            if ((cmd == 0xFA) && (state->value != 0)) {
                break;
            }
            if ((cmd == 0xF9) && (state->value >= 0)) {
                break;
            }
            if ((cmd == 0xF5) && (state->value < 0)) {
                break;
            }
            state->pc = ((SequencePlayer *)player)->seqData + (u16) cmd_arg;
            break;

        case 0xF2: // Relative branch if value < 0.
        case 0xF3: // Relative branch if value == 0.
        case 0xF4: // Relative jump.
            if ((cmd == 0xF3) && (state->value != 0)) {
                break;
            }
            if ((cmd == 0xF2) && (state->value >= 0)) {
                break;
            }
            state->pc += (s8) (cmd_arg & 0xFF);
            break;
    }

    return 0;
}

extern void AudioList_InitNoteLists(void *);
// Same code as Majora's Mask AudioScript_InitSequenceChannel (src/audio/lib/seqplayer.c).
void AudioScript_InitSequenceChannel(s32 arg0) {
    SequenceChannel *channel = (SequenceChannel *) arg0;
    s32 i;

    if (channel == (SequenceChannel *)(gAudioContext.unk_3B4C + 0x2400)) {
        return;
    }

    channel->enabled = 0;
    channel->finished = 0;
    channel->stopScript = 0;
    channel->muted = 0;
    channel->hasInstrument = 0;
    channel->stereoHeadsetEffects = 0;
    channel->transposition = 0;
    channel->largeNotes = 0;
    channel->bookOffset = 0;
    channel->stereoData.asByte = 0;
    channel->changes.asByte = 0xFF;
    channel->scriptState.depth = 0;
    channel->newPan = 64;
    channel->panChannelWeight = 128;
    channel->surroundEffectIndex = 0xFF;
    channel->velocityRandomVariance = 0;
    channel->gateTimeRandomVariance = 0;
    channel->noteUnused = NULL;
    channel->reverbIndex = 0;
    channel->targetReverbVol = 0;
    channel->gain = 0;
    channel->notePriority = 3;
    channel->someOtherPriority = 1;
    channel->delay = 0;
    channel->adsr.envelope = D_8008F1B4;
    channel->adsr.decayIndex = 240;
    channel->adsr.sustain = 0;
    channel->vibrato.vibratoRateTarget = 0x800;
    channel->vibrato.vibratoRateStart = 0x800;
    channel->vibrato.vibratoDepthTarget = 0;
    channel->vibrato.vibratoDepthStart = 0;
    channel->vibrato.vibratoRateChangeDelay = 0;
    channel->vibrato.vibratoDepthChangeDelay = 0;
    channel->vibrato.vibratoDelay = 0;
    channel->filter = NULL;
    channel->combFilterGain = 0;
    channel->combFilterSize = 0;
    channel->volume = 1.0f;
    channel->volumeScale = 1.0f;
    channel->freqScale = 1.0f;

    for (i = 0; i < 8; i++) {
        channel->seqScriptIO[i] = -1;
    }

    channel->unused = 0;
    AudioList_InitNoteLists(&channel->notePool);
    channel->startSamplePos = 0;
    channel->unk_E0 = 0;
    channel->sfxState = NULL;
}

extern void AudioPlayback_SeqLayerNoteDecay(void *);
typedef struct AudioLayerAllocateChannel AudioLayerAllocateChannel;
typedef struct {
    AudioLayerAllocateFlags flags; u8 status; u8 instrument_id; u8 duration;
    u8 unknown04[2]; u8 pan; u8 unknown07; u8 value08; u8 policy;
    u16 unknown0A; u16 unknown0C; u16 unknown0E; u16 unknown10;
    u16 unknown12; u16 unknown14; u16 unknown16; u16 unknown18;
    s16 delay; s16 gate; s16 unknown1E; u8 unknown20[2]; s16 transposition;
    u8 unknown24[4]; AudioLayerAllocateAdsr adsr; u8 portamento; u8 unknown31[11];
    void *note; f32 frequency; f32 frequency_multiplier; f32 velocity;
    u8 unknown4C[12]; void *instrument; u8 unknown5C[4]; AudioLayerAllocateChannel *channel;
    u8 unknown64[24]; u8 script_depth;
} AudioLayerAllocateRecord;
struct AudioLayerAllocateChannel { u8 unknown00[4]; u8 policy; u8 unknown05[79]; AudioLayerAllocateRecord *layers[6]; u8 unknown6C[28]; AudioLayerAllocateAdsr adsr; };
// Same code as Majora's Mask AudioScript_SeqChannelSetLayer.
s32 AudioScript_SeqChannelSetLayer(AudioLayerAllocateChannel *channel, s32 index) {
    AudioLayerAllocateRecord *layer;
    if (channel->layers[index] == NULL) {
        AudioLayerAllocateRecord *layer;
        layer = (AudioLayerAllocateRecord *)AudioList_PopBack(D_80121EF4);
        channel->layers[index] = layer;
        if (layer == NULL) { channel->layers[index] = NULL; return -1; }
    } else {
        AudioPlayback_SeqLayerNoteDecay(channel->layers[index]);
    }
    layer = channel->layers[index];
    layer->channel = channel;
    layer->adsr = channel->adsr;
    layer->adsr.release = 0;
    layer->policy = channel->policy;
    layer->flags.enabled = 1;
    layer->flags.finished = 0;
    layer->flags.stop = 0;
    layer->flags.continuous = 0;
    layer->flags.bit27 = 0;
    layer->flags.bit26 = 0;
    layer->flags.bit25 = 0;
    layer->flags.bit24 = 0;
    layer->status = 0;
    layer->portamento = 0;
    layer->script_depth = 0;
    layer->duration = 0x80;
    layer->value08 = 0x80;
    layer->pan = 0x40;
    layer->transposition = 0;
    layer->delay = 0;
    layer->gate = 0;
    layer->unknown1E = 0;
    layer->note = NULL;
    layer->instrument = NULL;
    layer->instrument_id = 0xFF;
    layer->unknown0A = 0xFFFF;
    layer->unknown10 = 0x800;
    layer->unknown0C = 0x800;
    layer->unknown12 = 0;
    layer->unknown0E = 0;
    layer->unknown14 = 0;
    layer->unknown16 = 0;
    layer->unknown18 = 0;
    layer->frequency = 1.0f;
    layer->frequency_multiplier = 1.0f;
    layer->velocity = 0.0f;
    return 0;
}

extern AudioChannelPrefix D_80121DDC;
extern void AudioPlayback_SeqLayerNoteDecay(void *);
extern void AudioPlayback_SeqLayerNoteRelease(void *);
// Same code as Majora's Mask AudioScript_SeqLayerDisable.
void AudioScript_SeqLayerDisable(AudioLayerDisablePrefix *layer) {
    if (layer != NULL) {
        if (layer->channel != &D_80121DDC && (((*(u32 *)layer->channel->player << 1) >> 31) == 1)) {
            AudioPlayback_SeqLayerNoteRelease(layer);
        } else {
            AudioPlayback_SeqLayerNoteDecay(layer);
        }
        layer->flags.enabled = 0;
        layer->flags.finished = 1;
    }
}

// Same code as Majora's Mask AudioScript_SeqLayerFree.
void AudioScript_SeqLayerFree(void *arg0, s32 arg1) {
    SequenceLayer *temp_a2;
    temp_a2 = ((SequenceChannel *)arg0)->layers[arg1];
    if (temp_a2 != NULL) {
        AudioList_PushBack(D_80121EF4, &temp_a2->listItem);
        AudioScript_SeqLayerDisable((AudioLayerDisablePrefix *)temp_a2);
        ((SequenceChannel *)arg0)->layers[arg1] = NULL;
    }
}

void AudioScript_SeqLayerFree();
void func_8001AAD8();
// Same code as Majora's Mask AudioScript_SequenceChannelDisable.
void AudioScript_SequenceChannelDisable(s32 arg0)
{
  SequenceChannel *channel;
  s32 i;
  channel = (SequenceChannel *)arg0;
  i = 0;
  channel->finished = 1;
  do
  {
    AudioScript_SeqLayerFree(channel, i);
    i++;
  }
  while (i != 6);
  func_8001AAD8(&channel->notePool);
  channel->enabled = 0;
}

// Same code as Majora's Mask AudioScript_SequencePlayerSetupChannels (no check for the empty channel).
void AudioScript_SequencePlayerSetupChannels(void *arg0, u16 arg1) {
    s32 i;
    SequenceChannel *dst;

    i = 0;
    do {
        if (arg1 & 1) {
            dst = ((SequencePlayer *)arg0)->channels[i];
            dst->fontId = ((SequencePlayer *)arg0)->defaultFont;
            dst->muteFlags = ((SequencePlayer *)arg0)->muteFlags;
            dst->noteAllocPolicy = ((SequencePlayer *)arg0)->noteAllocPolicy;
        }
        arg1 = (arg1 >> 1) & 0xFFFF;
        if (arg1 & 1) {
            dst = ((SequencePlayer *)arg0)->channels[i + 1];
            dst->fontId = ((SequencePlayer *)arg0)->defaultFont;
            dst->muteFlags = ((SequencePlayer *)arg0)->muteFlags;
            dst->noteAllocPolicy = ((SequencePlayer *)arg0)->noteAllocPolicy;
        }
        arg1 = (arg1 >> 1) & 0xFFFF;
        if (arg1 & 1) {
            dst = ((SequencePlayer *)arg0)->channels[i + 2];
            dst->fontId = ((SequencePlayer *)arg0)->defaultFont;
            dst->muteFlags = ((SequencePlayer *)arg0)->muteFlags;
            dst->noteAllocPolicy = ((SequencePlayer *)arg0)->noteAllocPolicy;
        }
        arg1 = (arg1 >> 1) & 0xFFFF;
        if (arg1 & 1) {
            dst = ((SequencePlayer *)arg0)->channels[i + 3];
            dst->fontId = ((SequencePlayer *)arg0)->defaultFont;
            dst->muteFlags = ((SequencePlayer *)arg0)->muteFlags;
            dst->noteAllocPolicy = ((SequencePlayer *)arg0)->noteAllocPolicy;
        }
        i += 4;
        arg1 = (arg1 >> 1) & 0xFFFF;
    } while (i != 0x10);
}

extern AudioChannelPrefix D_80121DDC;
// Same code as Majora's Mask AudioScript_SequencePlayerDisableChannels (the channel mask is ignored).
void AudioScript_SequencePlayerDisableChannels(void *arg0, s32 arg1)
{
  s32 i;
  SequencePlayer *entry;
  s32 value;
  s32 different;
  i = ((s32) ((u32) (&D_80121DDC))) * 0;
  entry = (SequencePlayer *) arg0;
  do
  {
    value = (s32) entry->channels[0];
    different = value != ((s32) ((u32) (&D_80121DDC)));
    if (different == 1)
    {
      AudioScript_SequenceChannelDisable(value);
    }
    i += 4;
    entry = (SequencePlayer *)((u8 *)entry + 4);
  }
  while (i != 0x40);
}

// Same code as Majora's Mask AudioScript_SequenceChannelEnable (no check for the empty channel).
void AudioScript_SequenceChannelEnable(u8 *player, u8 index, u8 *script) {
    SequenceChannel *channel;
    s32 i;
    channel = ((SequencePlayer *)player)->channels[index];
    channel->scriptState.depth = 0;
    channel->scriptState.pc = script;
    channel->enabled = 1;
    channel->finished = 0;
    channel->delay = 0;
    for (i = 0; i != 6; i++) {
        if (channel->layers[i] != NULL) { AudioScript_SeqLayerFree(channel, i); }
    }
}

// Same code as Majora's Mask AudioScript_SequencePlayerDisableAsFinished.
void AudioScript_SequencePlayerDisableAsFinished(u8 *arg0) {
    *arg0 = ((*arg0) & 0xFF) | 0x40;
    AudioScript_SequencePlayerDisable(arg0);
}

extern void AudioList_ClearNotePool(void *);
extern s32 AudioLoad_IsSeqLoadComplete(s32);
extern void AudioLoad_SetSeqLoadStatus(s32, s32);
extern s32 AudioLoad_IsFontLoadComplete(s32);
extern void AudioLoad_SetFontLoadStatus(s32, s32);
// Same code as Majora's Mask AudioScript_SequencePlayerDisable, without its external-pool reset.
void AudioScript_SequencePlayerDisable(u8 *player) {
    typedef struct { u8 enabled:1; u8 finished:1; u8 low:6; } PlayerFlags;
    s32 was_finished;
    was_finished = ((*(u32 *)player << 1) >> 31);
    AudioScript_SequencePlayerDisableChannels(player, 0xFFFF);
    AudioList_ClearNotePool(&((SequencePlayer *)player)->notePool);
    if ((*(u32 *)player >> 31) != 0) {
        ((PlayerFlags *)player)->enabled = 0;
        ((PlayerFlags *)player)->finished = 1;
        if (AudioLoad_IsSeqLoadComplete(player[4])) { AudioLoad_SetSeqLoadStatus(player[4], 3); }
        if (AudioLoad_IsFontLoadComplete(player[5])) {
            AudioLoad_SetFontLoadStatus(player[5], 4);
            if (was_finished) { AudioHeap_ReleaseNotesForFont(player[5]); }
        }
        if (gAudioContext.unk_2ED0.unk_E8[0].unk_0A == ((SequencePlayer *)player)->defaultFont) {
            gAudioContext.unk_2ED0.unk_D4 = 1;
        } else if (gAudioContext.unk_2ED0.unk_E8[1].unk_0A == ((SequencePlayer *)player)->defaultFont) {
            gAudioContext.unk_2ED0.unk_D4 = 0;
        }
    }
}

// Same code as Majora's Mask AudioList_PushBack.
void AudioList_PushBack(void *arg0, void *arg1)
{
  AudioListItem *list = arg0;
  AudioListItem *item = arg1;
  if (item->prev == NULL)
  {
    list->prev->next = item;
    item->prev = list->prev;
    item->next = list;
    list->prev = item;
    list->value = (void *)((s32)list->value + 1);
    item->pool = list->pool;
  }
}

// Same code as Majora's Mask AudioList_PopBack: the item's value (a Note or SequenceLayer), or NULL.
s32 AudioList_PopBack(void *arg0) {
    AudioListItem *list = arg0;
    AudioListItem *node = list->prev;
    if (node == list) return 0;
    node->prev->next = list;
    list->prev = node->prev;
    node->prev = NULL;
    list->value = (void *)((s32)list->value - 1);
    return (s32)node->value;
}

// Same code as Majora's Mask AudioScript_InitLayerFreelist.
void AudioScript_InitLayerFreelist(void) {
    s32 i;
    gAudioContext.unk_6064 = D_80121EF4;
    gAudioContext.unk_6068 = D_80121EF4;
    gAudioContext.unk_606C = 0;
    gAudioContext.unk_6070 = NULL;
    i = 0;
    do {
        ((SequenceLayer *)gAudioContext.unk_3B4C)[i].listItem.value = D_8011F9DC + i * 144;
        ((SequenceLayer *)gAudioContext.unk_3B4C)[i].listItem.prev = NULL;
        AudioList_PushBack(D_80121EF4, D_8011FA5C + i * 144);
        i += 1;
    } while (i != 64);
}

u8 AudioScript_ScriptReadU8(u8 **arg0) { u8 result = **arg0; (*arg0)++; return result; }

s16 AudioScript_ScriptReadS16(u8 **arg0) {
    s16 value;
    value = (*(*arg0)) << 8;
    (*arg0)++;
    value = (0, (*(*arg0)) | value); (*arg0)++;
    return value;
}

u32 AudioScript_ScriptReadCompressedU16(u8 **arg0) {
    struct { u16 value; } result;
    result.value = *(*arg0)++;
    if (result.value & 0x80) {
        result.value <<= 8;
        result.value &= 0x7F00;
        result.value = *(*arg0)++ | result.value;
    }
    return result.value;
}

extern void AudioPlayback_SeqLayerNoteDecay(void *);
typedef struct AudioLayerPreparePrefix AudioLayerPreparePrefix;
extern void AudioScript_SeqLayerProcessScriptStep1(AudioLayerPreparePrefix *);
struct SequenceLayer;
// Same code as Majora's Mask AudioScript_SeqLayerProcessScript.
void AudioScript_SeqLayerProcessScript(AudioLayerUpdatePrefix *layer) {
    typedef struct { u8 high:2; u8 stop:1; u8 low:5; } LayerStopFlags;
    s32 command;
    if (layer->flags.enabled != 0) {
        if (layer->delay >= 2) {
            layer->delay--;
            if (layer->flags.stop == 0 && layer->delay <= layer->gate) {
                AudioPlayback_SeqLayerNoteDecay(layer);
                ((LayerStopFlags *)layer)->stop = 1;
            }
        } else {
            AudioScript_SeqLayerProcessScriptStep1((AudioLayerPreparePrefix *)layer);
            do {
                command = AudioScript_SeqLayerProcessScriptStep2(layer);
                if (command == -1) { return; }
                command = AudioScript_SeqLayerProcessScriptStep3(layer, command);
            } while (command == -1 && layer->delay == 0);
            if (command != -1) { command = AudioScript_SeqLayerProcessScriptStep4(layer, command); }
            if (command != -1) { AudioScript_SeqLayerProcessScriptStep5((struct SequenceLayer *)layer, command); }
            if (layer->flags.stop == 1 && (layer->note != NULL || layer->flags.continuous_notes != 0)) {
                AudioPlayback_SeqLayerNoteDecay(layer);
            }
        }
    }
}

extern void AudioPlayback_SeqLayerNoteDecay(void *);
typedef struct { u8 unknown[72]; AudioLayerPreparePrefix *previous_layer; } AudioNotePreviousPrefix;
struct AudioLayerPreparePrefix { AudioLayerUpdateWordFlags flags; u8 unknown04[44]; u8 portamento; u8 unknown31[11]; AudioNotePreviousPrefix *note; };
// Same code as Majora's Mask AudioScript_SeqLayerProcessScriptStep1.
void AudioScript_SeqLayerProcessScriptStep1(AudioLayerPreparePrefix *layer) {
    typedef struct { u8 high:7; u8 bit0:1; } LayerLowFlags;
    s32 mode;
    if (layer->flags.continuous_notes == 0) {
        AudioPlayback_SeqLayerNoteDecay(layer);
    } else {
        if (layer->note != NULL && layer->note->previous_layer == layer) { AudioPlayback_SeqLayerNoteDecay(layer); }
    }
    mode = layer->portamento & ~0x80;
    if (mode == 1 || mode == 2) { layer->portamento = 0; }
    ((LayerLowFlags *)layer)->bit0 = 1;
}

// Sequence player, channel and layer records, laid out like Majora's Mask
// SequencePlayer, SequenceChannel and SequenceLayer (include/audio/seqplayer.h),
// except that GS's channel has two more bytes at 0x12 and six layers
// (AudioScript_InitSequenceChannel and AudioScript_SequenceChannelDisable use the shifted offsets and the layer count).
// The players are the 0x160-byte records at D_8011BE90 + 0x346C that
// AudioScript_ProcessSequences steps. Only the members that the script
// interpreters below use are typed; pointers to notes, instruments and samples
// are left as u8 *.


extern void *AudioPlayback_AllocNote(u8 *request);

// Same code as Ocarina of Time AudioSeq_SeqLayerProcessScriptStep5 (src/code/audio_seqplayer.c),
// without the synthetic-wave reinit. A note's parent layer is at note + 0x44.
s32 AudioScript_SeqLayerProcessScriptStep5(SequenceLayer *layer, s32 sameSound) {
    u8 *note;

    if ((layer->continuousNotes == 1) && (layer->bit1 == 1)) {
        return 0;
    }

    if ((layer->continuousNotes == 1) && (layer->note != NULL) && layer->bit3 && (sameSound == 1U) &&
        (((unk_func_8001CE70 *)layer->note)->unk_44 == layer)) {
        // OoT reinitializes a synthetic wave here; GS has no such call.
    } else {
        if (sameSound == 0) {
            AudioPlayback_SeqLayerNoteDecay(layer);
        }
        layer->note = AudioPlayback_AllocNote((u8 *)layer);
        if ((layer->note != NULL) && (((unk_func_8001CE70 *)layer->note)->unk_44 == layer)) {
            AudioEffects_InitVibrato(layer->note);
        }
    }

    if ((layer->note != NULL) && (((unk_func_8001CE70 *)layer->note)->unk_44 == layer)) {
        note = layer->note;
        AudioEffects_InitPortamento(note);
    }
    return 0;
}

// Same code as Majora's Mask AudioScript_SeqLayerProcessScriptStep2 (src/audio/lib/seqplayer.c).
s32 AudioScript_SeqLayerProcessScriptStep2(void *arg0) {
    typedef struct {
        u8 enabled:1; u8 finished:1; u8 stop:1; u8 continuous_notes:1;
        u8 bit3:1; u8 ignore_drum_pan:1; u8 bit1:1; u8 bit0:1;
    } LayerFlags;
    u8 *layer = arg0;
    SequenceChannel *channel = ((SequenceLayer *)layer)->channel;
    u8 **state = &((SequenceLayer *)layer)->scriptState.pc;
    SequencePlayer *player = channel->seqPlayer;
    u8 cmd;
    u8 cmd_arg8;
    u16 cmd_arg16;
    u16 velocity;

    while (TRUE) {
        cmd = AudioScript_ScriptReadU8(state);

        // Note commands, handled by AudioScript_SeqLayerProcessScriptStep3 and later steps.
        if (cmd <= 0xC0) {
            return cmd;
        }

        // Control-flow commands.
        if (cmd >= 0xF2) {
            // AudioScript_GetScriptControlFlowArgument already masks its result to 16 bits.
            if (AudioScript_HandleScriptFlowControl((u8 *)player, (AudioScriptState *) state, cmd, AudioScript_GetScriptControlFlowArgument(state, cmd)) == 0) {
                continue;
            }
            AudioScript_SeqLayerDisable((AudioLayerDisablePrefix *) layer);
            return -1;
        }

        switch (cmd) {
            case 0xC1: // Set short-note velocity.
            case 0xCA: // Set pan.
                cmd_arg8 = *((*state)++);
                if (cmd == 0xC1) {
                    ((SequenceLayer *)layer)->velocitySquare = (cmd_arg8 * cmd_arg8) / (127.0f * 127.0f);
                } else {
                    ((SequenceLayer *)layer)->pan = cmd_arg8;
                }
                break;

            case 0xC9: // Set short-note gate time.
            case 0xC2: // Set transposition in semitones.
                cmd_arg8 = *((*state)++);
                if (cmd == 0xC9) {
                    ((SequenceLayer *)layer)->gateTime = cmd_arg8;
                } else {
                    ((SequenceLayer *)layer)->transposition = cmd_arg8;
                }
                break;

            case 0xC4: // Continuous notes on.
            case 0xC5: // Continuous notes off.
                if (cmd == 0xC4) {
                    ((LayerFlags *) layer)->continuous_notes = TRUE;
                } else {
                    ((LayerFlags *) layer)->continuous_notes = FALSE;
                }
                ((LayerFlags *) layer)->bit1 = FALSE;
                AudioPlayback_SeqLayerNoteDecay(layer);
                break;

            case 0xC3: // Set short-note default delay.
                cmd_arg16 = AudioScript_ScriptReadCompressedU16(state);
                ((SequenceLayer *)layer)->shortNoteDefaultDelay = cmd_arg16;
                break;

            case 0xC6: // Set instrument.
                cmd = AudioScript_ScriptReadU8(state);
                if (cmd >= 0x7E) {
                    if (cmd == 0x7E) {
                        ((SequenceLayer *)layer)->instOrWave = 1;
                    } else if (cmd == 0x7F) {
                        ((SequenceLayer *)layer)->instOrWave = 0;
                    } else {
                        ((SequenceLayer *)layer)->instOrWave = cmd;
                        ((SequenceLayer *)layer)->instrument = NULL;
                    }

                    if (cmd == 0xFF) {
                        ((SequenceLayer *)layer)->adsr.decayIndex = 0;
                    }
                } else {
                    if ((((SequenceLayer *)layer)->instOrWave = AudioScript_GetInstrument((u8 *)channel, cmd, &((SequenceLayer *)layer)->instrument,
                                                                     (u8 *)&((SequenceLayer *)layer)->adsr)) == 0) {
                        ((SequenceLayer *)layer)->instOrWave = 0xFF;
                    }
                }
                break;

            case 0xC7: // Enable portamento.
                ((SequenceLayer *)layer)->portamento.mode = AudioScript_ScriptReadU8(state);

                cmd = AudioScript_ScriptReadU8(state);
                cmd += channel->transposition;
                cmd += ((SequenceLayer *)layer)->transposition;
                cmd += player->transposition;

                if (cmd >= 0x80) {
                    cmd = 0;
                }

                ((SequenceLayer *)layer)->portamentoTargetNote = cmd;

                // Bit 7 of the portamento mode selects a u8 time instead of a compressed u16.
                if (((SequenceLayer *)layer)->portamento.mode & 0x80) {
                    ((SequenceLayer *)layer)->portamentoTime = *((*state)++);
                    break;
                }

                cmd_arg16 = AudioScript_ScriptReadCompressedU16(state);
                ((SequenceLayer *)layer)->portamentoTime = cmd_arg16;
                break;

            case 0xC8: // Disable portamento.
                ((SequenceLayer *)layer)->portamento.mode = 0;
                break;

            case 0xCB: // Set envelope, then fall through to set the release rate.
                cmd_arg16 = AudioScript_ScriptReadS16(state);
                ((SequenceLayer *)layer)->adsr.envelope = player->seqData + cmd_arg16;
            case 0xCF: // Set release rate.
                ((SequenceLayer *)layer)->adsr.decayIndex = AudioScript_ScriptReadU8(state);
                break;

            case 0xCC: // Ignore drum pan.
                ((LayerFlags *) layer)->ignore_drum_pan = TRUE;
                break;

            case 0xCD: // Set stereo effects.
                ((SequenceLayer *)layer)->stereoData.asByte = AudioScript_ScriptReadU8(state);
                break;

            case 0xCE: // Bend pitch.
                cmd_arg8 = AudioScript_ScriptReadU8(state);
                ((SequenceLayer *)layer)->bend = D_8008EB94[(u8) (cmd_arg8 + 0x80)];
                break;

            case 0xF0:
                cmd_arg16 = AudioScript_ScriptReadS16(state);
                ((SequenceLayer *)layer)->unk_0A &= (cmd_arg16 ^ 0xFFFF);
                break;

            case 0xF1:
                ((SequenceLayer *)layer)->surroundEffectIndex = AudioScript_ScriptReadU8(state);
                break;

            default:
                switch (cmd & 0xF0) {
                    case 0xD0: // Set short-note velocity from the player's table.
                        velocity = player->shortNoteVelocityTable[cmd & 0xF];
                        ((SequenceLayer *)layer)->velocitySquare = (velocity * velocity) / (127.0f * 127.0f);
                        break;

                    case 0xE0: // Set short-note gate time from the player's table.
                        ((SequenceLayer *)layer)->gateTime = player->shortNoteGateTimeTable[cmd & 0xF];
                        break;
                }
                break;
        }
    }
}

// Note setup for a sequence layer (OoT/MM SeqLayerProcessScriptStep4 equivalent).
extern L340Drum *AudioPlayback_GetDrum(s32, s32);
extern L340Tuned *AudioPlayback_GetSoundEffect(u8, s32);
extern L340Tuned *AudioPlayback_GetInstrumentTunedSample(void *, s32);
#define CTX_REVERB_TS(i) ((L340Tuned *)&gAudioContext.synthesisReverbs[i].tunedSampleSample)
#define CTX_TEMPO_EXT (gAudioContext.maxTempoMultiplicative)
#define CTX_UPF (gAudioContext.updatesPerFrame)
#define CTX_2C04 (gAudioContext.unk_2C04)
// Same code as Majora's Mask AudioScript_SeqLayerProcessScriptStep4 (note setup for a sequence layer).
s32 AudioScript_SeqLayerProcessScriptStep4(L340Layer *layer, s32 cmd) {
    s32 sameTunedSample = 1;
    s32 instOrWave;
    s32 speed;
    f32 temp_f14;
    f32 temp_f2;
    L340Porta *portamento;
    f32 freqScale;
    f32 freqScale2;
    L340Tuned *tunedSample;
    void *instrument;
    L340Drum *drum;
    L340Tuned *sfx;
    L340Channel *channel;
    L340Player *seqPlayer;
    u8 semitone = cmd;
    u16 sfxId;
    s32 semitone2;
    s32 vel;
    f32 tuning;
    f32 time;
    s32 pad; // FAKE: frame size

    instOrWave = layer->instOrWave;
    channel = layer->channel;
    seqPlayer = channel->seqPlayer;

    if (instOrWave == 0xFF) {
        if (!channel->hasInstrument) {
            return -1;
        }
        instOrWave = channel->instOrWave;
    }

    switch (instOrWave) {
        case 0:
            semitone += layer->transposition;
            if (layer->useChanTransp) {
                semitone += channel->transposition;
            }
            layer->semitone = semitone;
            drum = AudioPlayback_GetDrum(channel->fontId, semitone);
            if (drum == NULL) {
                layer->stop = 1;
                layer->delay2 = layer->delay;
                return -1;
            }
            tunedSample = &drum->tunedSample;
            layer->envelope = drum->envelope;
            layer->decayIndex = drum->decayIndex;
            if (!layer->ignoreDrumPan) {
                layer->pan = drum->pan;
            }
            layer->tunedSample = tunedSample;
            layer->freqScale = tunedSample->tuning;
            break;

        case 1:
            layer->semitone = semitone;
            sfxId = (layer->transposition << 6) + semitone;
            sfx = AudioPlayback_GetSoundEffect(channel->fontId, sfxId);
            if (sfx == NULL) {
                layer->stop = 1;
                layer->delay2 = layer->delay + 1;
                return -1;
            }
            tunedSample = sfx;
            layer->tunedSample = tunedSample;
            layer->freqScale = tunedSample->tuning;
            break;

        default:
            semitone += seqPlayer->transposition + layer->transposition;
            if (layer->useChanTransp) {
                semitone += channel->transposition;
            }
            semitone2 = semitone;
            layer->semitone = semitone;
            if (semitone >= 0x80 || channel->bit3) {
                layer->stop = 1;
                if (channel->bit3) {
                    channel->lastSemitone = layer->semitone;
                }
                return -1;
            }
            if (layer->instOrWave == 0xFF) {
                instrument = channel->instrument;
            } else {
                instrument = layer->instrument;
            }

            if (layer->portamento.mode != 0) {
                portamento = &layer->portamento;
                vel = (semitone > layer->portamentoTargetNote) ? semitone : layer->portamentoTargetNote;

                if (instrument != NULL) {
                    tunedSample = AudioPlayback_GetInstrumentTunedSample(instrument, vel);
                    sameTunedSample = (layer->tunedSample == tunedSample);
                    layer->tunedSample = tunedSample;
                    tuning = tunedSample->tuning;
                } else {
                    layer->tunedSample = NULL;
                    tuning = 1.0f;
                    if (instOrWave >= 0xC0) {
                        layer->tunedSample = CTX_REVERB_TS(instOrWave - 0xC0);
                    }
                }

                temp_f2 = D_8008EF94[semitone2] * tuning;
                temp_f14 = D_8008EF94[layer->portamentoTargetNote] * tuning;

                switch (portamento->mode & ~0x80) {
                    case 1:
                    case 3:
                    case 5:
                        freqScale2 = temp_f2;
                        freqScale = temp_f14;
                        break;
                    case 2:
                    case 4:
                        freqScale = temp_f2;
                        freqScale2 = temp_f14;
                        break;
                    default:
                        freqScale = temp_f2;
                        freqScale2 = temp_f2;
                        break;
                }

                portamento->extent = (freqScale2 / freqScale) - 1.0f;

                if (portamento->mode & 0x80) {
                    speed = seqPlayer->tempo * 0x8000 / CTX_TEMPO_EXT;
                    if (layer->delay != 0) {
                        speed = speed * 0x100 / (layer->delay * layer->portamentoTime);
                    }
                } else {
                    speed = 0x20000 / (layer->portamentoTime * CTX_UPF);
                }

                if (speed >= 0x7FFF) {
                    speed = 0x7FFF;
                } else if (speed < 1) {
                    speed = 1;
                }

                portamento->speed = speed;
                portamento->cur = 0;
                layer->freqScale = freqScale;
                if ((portamento->mode & ~0x80) == 5) {
                    layer->portamentoTargetNote = semitone;
                }
                break;
            }

            if (instrument != NULL) {
                tunedSample = AudioPlayback_GetInstrumentTunedSample(instrument, semitone2);
                sameTunedSample = (tunedSample == layer->tunedSample);
                layer->tunedSample = tunedSample;
                layer->freqScale = D_8008EF94[semitone2] * tunedSample->tuning;
            } else {
                layer->tunedSample = NULL;
                layer->freqScale = D_8008EF94[semitone2];
                if (instOrWave >= 0xC0) {
                    layer->tunedSample = CTX_REVERB_TS(instOrWave - 0xC0);
                }
            }
            break;
    }

    layer->delay2 = layer->delay;
    layer->freqScale *= layer->bend;

    if (layer->delay == 0) {
        if (layer->tunedSample != NULL) {
            time = layer->tunedSample->sample->loop->sampleEnd;
        } else {
            time = 0.0f;
        }
        time *= seqPlayer->tempo;
        time *= CTX_2C04;
        time /= layer->freqScale;
        do {} while (0); // FAKE: block boundary; keeps the 32766.0f load after the multiplies
        if (time > 0x7FFE) {
            time = 0x7FFE;
        }
        layer->gateDelay = 0;
        layer->delay = (u16)(s32)time + 1;
        if (layer->portamento.mode != 0) {
            if (portamento->mode & 0x80) {
                // semitone2 reused as the speed temp (a separate variable changes v0/v1)
                semitone2 = (seqPlayer->tempo << 15) / CTX_TEMPO_EXT;
                semitone2 = (semitone2 << 8) / (layer->delay * layer->portamentoTime);
                if (semitone2 >= 0x7FFF) {
                    semitone2 = 0x7FFF;
                } else if (semitone2 < 1) {
                    semitone2 = 1;
                }
                portamento->speed = semitone2;
            }
        }
    }
    channel->lastSemitone = layer->semitone;
    return sameTunedSample;
}


// Close to Majora's Mask AudioScript_SeqLayerProcessScriptStep3 (src/audio/lib/seqplayer.c);
// GS does not check the channel's muted flag before the skip-ticks check.
// D_8011EB9C is the audio random value (D_8011BE90 + 0x2D0C).
s32 AudioScript_SeqLayerProcessScriptStep3(SequenceLayer *layer, s32 cmd) {
    AudioScriptState *state = &layer->scriptState;
    u16 delay;
    s32 velocity;
    SequenceChannel *channel = layer->channel;
    SequencePlayer *seq_player = channel->seqPlayer;
    s32 int_delta;
    f32 float_delta;

    if (cmd == 0xC0) { // Layer delay.
        layer->delay = AudioScript_ScriptReadCompressedU16(&state->pc);
        layer->muted = TRUE;
        layer->bit1 = FALSE;
        return -1;
    }

    layer->muted = FALSE;

    if (channel->largeNotes == TRUE) {
        switch (cmd & 0xC0) {
            case 0x00: // Large note with delay, velocity and gate time.
                delay = AudioScript_ScriptReadCompressedU16(&state->pc);
                velocity = *(state->pc++);
                layer->gateTime = *(state->pc++);
                layer->lastDelay = delay;
                break;

            case 0x40: // Large note with delay and velocity.
                delay = AudioScript_ScriptReadCompressedU16(&state->pc);
                velocity = *(state->pc++);
                layer->gateTime = 0;
                layer->lastDelay = delay;
                break;

            case 0x80: // Large note with velocity and gate time.
                delay = layer->lastDelay;
                velocity = *(state->pc++);
                layer->gateTime = *(state->pc++);
                break;
        }

        if ((velocity > 0x7F) || (velocity < 0)) {
            velocity = 0x7F;
        }
        layer->velocitySquare = ((f32)velocity * (f32)velocity) / (127.0f * 127.0f);
        cmd -= (cmd & 0xC0);
    } else {
        switch (cmd & 0xC0) {
            case 0x00: // Small note with a delay.
                delay = AudioScript_ScriptReadCompressedU16(&state->pc);
                layer->lastDelay = delay;
                break;

            case 0x40: // Small note with the default delay.
                delay = layer->shortNoteDefaultDelay;
                break;

            case 0x80: // Small note with the previous delay.
                delay = layer->lastDelay;
                break;
        }
        cmd -= (cmd & 0xC0);
    }

    if (channel->velocityRandomVariance != 0) {
        float_delta = layer->velocitySquare * (D_8011EB9C % channel->velocityRandomVariance) / 100.0f;
        if ((D_8011EB9C & 0x8000) != 0) {
            float_delta = -float_delta;
        }

        layer->velocitySquare2 = layer->velocitySquare + float_delta;

        if (layer->velocitySquare2 < 0.0f) {
            layer->velocitySquare2 = 0.0f;
        } else if (layer->velocitySquare2 > 1.0f) {
            layer->velocitySquare2 = 1.0f;
        }
    } else {
        layer->velocitySquare2 = layer->velocitySquare;
    }

    layer->delay = delay;
    layer->gateDelay = (layer->gateTime * delay) >> 8;

    if (channel->gateTimeRandomVariance != 0) {
        //!bug the gate-time variance check scales by velocityRandomVariance, as in Majora's Mask
        int_delta = (layer->gateDelay * (D_8011EB9C % channel->velocityRandomVariance)) / 100;
        if ((D_8011EB9C & 0x4000) != 0) {
            int_delta = -int_delta;
        }

        layer->gateDelay += int_delta;
        if (layer->gateDelay < 0) {
            layer->gateDelay = 0;
        } else if (layer->gateDelay > layer->delay) {
            layer->gateDelay = layer->delay;
        }
    }

    // Mute flags 0x40 and 0x10 stop notes and layers.
    if (seq_player->muted && (channel->muteFlags & 0x50)) {
        layer->muted = TRUE;
        return -1;
    }

    if (seq_player->skipTicks != 0) {
        layer->muted = TRUE;
        return -1;
    }

    return cmd;
}

// Close to Majora's Mask AudioScript_SetChannelPriorities, with Stadium 2's clamps: a note priority below 2 becomes
// 2, and a zero second priority makes the note priority 1.
void AudioScript_SetChannelPriorities(u8 *arg0, u8 arg1) {
    s32 value;
    s32 low;
    s32 high;
    value = arg1 & 0xFF;
    low = value & 0xF;
    if (low != 0) {
        arg0[5] = low;
    }
    high = (value >> 4) & 0xFF;
    if (high != 0) {
        arg0[6] = high;
    }
    if (arg0[5] < 2) {
        arg0[5] = 2;
    }
    if (arg0[6] <= (low * 0)) {
        arg0[5] = 1;
    }
}

// Same code as Majora's Mask AudioScript_GetInstrument.
u8 AudioScript_GetInstrument(u8 *channel, u8 program, u8 **out_instrument, u8 *adsr) {
    u8 *instrument;
    instrument = (u8 *)AudioPlayback_GetInstrumentInner(((SequenceChannel *)channel)->fontId, program);
    if (instrument == NULL) { *out_instrument = NULL; return 0; }
    ((AdsrSettings *)adsr)->envelope = ((unk_func_8001DEB0 *)instrument)->unk_04;
    ((AdsrSettings *)adsr)->decayIndex = ((unk_func_8001DEB0 *)instrument)->unk_03;
    *out_instrument = instrument;
    program += 2;
    return program;
}

void AudioScript_SetInstrument(u8 *channel, u8 program) {
    if (program >= 0x80) {
        ((SequenceChannel *)channel)->instOrWave = program;
        ((SequenceChannel *)channel)->instrument = NULL;
    } else if (program == 0x7F) {
        ((SequenceChannel *)channel)->instOrWave = 0;
        ((SequenceChannel *)channel)->instrument = (u8 *)1;
    } else if (program == 126) {
        ((SequenceChannel *)channel)->instOrWave = 1;
        ((SequenceChannel *)channel)->instrument = (u8 *)2;
    } else {
        if ((((SequenceChannel *)channel)->instOrWave = AudioScript_GetInstrument(channel, program, &((SequenceChannel *)channel)->instrument, (u8 *)&((SequenceChannel *)channel)->adsr)) == 0) { ((SequenceChannel *)channel)->hasInstrument = 0; goto done; }
    }
    ((SequenceChannel *)channel)->hasInstrument = 1;
done:
    return;
}

// Same code as Majora's Mask AudioScript_SequenceChannelSetVolume.
void AudioScript_SequenceChannelSetVolume(void *arg0, u8 arg1) {
    s32 value = arg1;
    ((SequenceChannel *)arg0)->volume = (f32)value / 127.0f;
}

extern void AudioList_FillNotePool(void *pool, s32 count);
extern s32 AudioLoad_SlowLoadSample(s32 font_id, s32 sample_id, s8 *status);
extern u8 (*D_8011EBA8[])(s8 value, SequenceChannel *channel);
extern u8 (*D_80122A24)(s8 value, SequenceChannel *channel);
// Close to Majora's Mask AudioScript_SequenceChannelProcessScript (src/audio/lib/seqplayer.c);
// GS has no commands 0xA7 (shift value) and 0xA8 (random pointer), draws the random values of
// commands 0xB7 and 0xB8 from AudioThread_NextRandom (the generator Majora's Mask calls
// AudioThread_NextRandom) instead of the stored audio random value, and its
// layer commands accept layer indices 0-5. D_8011EA60 is the sequence font
// table, D_8008E794 and D_8008EB94 are the one-octave and two-semitone bend
// tables, and D_8011EBA8 holds five custom sequence functions, the one being
// called is stored in D_80122A24.
void AudioScript_SequenceChannelProcessScript(SequenceChannel *channel) {
    s32 i;
    u8 *data;
    SequencePlayer *seq_player;

    if (channel->stopScript) {
        goto exit_loop;
    }

    seq_player = channel->seqPlayer;
    if (seq_player->muted && (channel->muteFlags & 0x80)) {
        return;
    }

    if (channel->delay >= 2) {
        channel->delay--;
        goto exit_loop;
    }

    while (TRUE) {
        AudioScriptState *script_state = &channel->scriptState;
        s16 temp1;
        u16 cmd_arg_u16;
        s8 cmd_arg_s8;
        u8 cmd = AudioScript_ScriptReadU8(&script_state->pc);
        u8 low_bits;
        u8 high_bits;
        s32 delay;
        u32 cmd_args[3];
        u8 depth;
        u8 *seq_data = seq_player->seqData;

        // Commands 0xA0 - 0xFF
        if (cmd >= 0xA0) {
            // The argument table for commands 0xA0-0xFF starts at 0x8008FC30,
            // D_8008FB90 + 0xA0 (entry 0x81 for command 0xA0: one s16 argument).
            high_bits = (D_8008FB90 + 0xA0)[cmd - 0xA0];
            low_bits = high_bits & 3;

            // Read the command's arguments.
            for (i = 0; i < low_bits; i++, high_bits <<= 1) {
                if (!(high_bits & 0x80)) {
                    cmd_args[i] = AudioScript_ScriptReadU8(&script_state->pc);
                } else {
                    cmd_args[i] = AudioScript_ScriptReadS16(&script_state->pc);
                }
            }

            // Control-flow commands
            if (cmd >= 0xF2) {
                delay = AudioScript_HandleScriptFlowControl((u8 *)seq_player, script_state, cmd, cmd_args[0]);

                if (delay != 0) {
                    if (delay == -1) {
                        AudioScript_SequenceChannelDisable((s32)channel);
                    } else {
                        channel->delay = delay;
                    }
                    break;
                }
                continue;
            }

            switch (cmd) {
                case 0xEA: // Stop the script.
                    channel->stopScript = TRUE;
                    goto exit_loop;

                case 0xF1: // Reserve notes.
                    AudioList_ClearNotePool(&channel->notePool);
                    cmd = (u8)cmd_args[0];
                    AudioList_FillNotePool(&channel->notePool, cmd);
                    break;

                case 0xF0: // Release reserved notes.
                    AudioList_ClearNotePool(&channel->notePool);
                    break;

                case 0xC2: // Set the dynamic table.
                    cmd_arg_u16 = (u16)cmd_args[0];
                    channel->dynTable = (void *)&seq_player->seqData[cmd_arg_u16];
                    break;

                case 0xC5: // Set the dynamic table from the dynamic table.
                    if (script_state->value != -1) {
                        data = (*channel->dynTable)[script_state->value];
                        cmd_arg_u16 = (u16)((data[0] << 8) + data[1]);
                        script_state->pc = (void *)&seq_player->seqData[cmd_arg_u16];
                    }
                    break;

                case 0xEB: // Set sound font and instrument.
                    cmd = (u8)cmd_args[0];

                    if (seq_player->defaultFont != 0xFF) {
                        cmd_arg_u16 = ((u16 *)D_8011EA60)[seq_player->seqId];
                        low_bits = D_8011EA60[cmd_arg_u16];
                        cmd = D_8011EA60[cmd_arg_u16 + low_bits - cmd];
                    }

                    if (AudioHeap_SearchCaches(1, 2, cmd)) {
                        channel->fontId = cmd;
                    }

                    cmd_args[0] = cmd_args[1];
                    // fallthrough
                case 0xC1: // Set instrument.
                    cmd = (u8)cmd_args[0];
                    AudioScript_SetInstrument((u8 *)channel, cmd);
                    break;

                case 0xC3: // Large notes off.
                    channel->largeNotes = FALSE;
                    break;

                case 0xC4: // Large notes on.
                    channel->largeNotes = TRUE;
                    break;

                case 0xDF: // Set volume.
                    cmd = (u8)cmd_args[0];
                    AudioScript_SequenceChannelSetVolume(channel, cmd);
                    channel->changes.s.volume = TRUE;
                    break;

                case 0xE0: // Set volume scale.
                    cmd = (u8)cmd_args[0];
                    channel->volumeScale = (f32)(s32)cmd / 128.0f;
                    channel->changes.s.volume = TRUE;
                    break;

                case 0xDE: // Set frequency scale.
                    cmd_arg_u16 = (u16)cmd_args[0];
                    channel->freqScale = (f32)(s32)cmd_arg_u16 / 0x8000;
                    channel->changes.s.freqScale = TRUE;
                    break;

                case 0xD3: // Bend pitch by up to one octave.
                    cmd = (u8)cmd_args[0];
                    cmd += 0x80;
                    channel->freqScale = D_8008E794[cmd];
                    channel->changes.s.freqScale = TRUE;
                    break;

                case 0xEE: // Bend pitch by up to two semitones.
                    cmd = (u8)cmd_args[0];
                    cmd += 0x80;
                    channel->freqScale = D_8008EB94[cmd];
                    channel->changes.s.freqScale = TRUE;
                    break;

                case 0xDD: // Set pan.
                    cmd = (u8)cmd_args[0];
                    channel->newPan = cmd;
                    channel->changes.s.pan = TRUE;
                    break;

                case 0xDC: // Set pan weight.
                    cmd = (u8)cmd_args[0];
                    channel->panChannelWeight = cmd;
                    channel->changes.s.pan = TRUE;
                    break;

                case 0xDB: // Set transposition.
                    cmd_arg_s8 = (s8)cmd_args[0];
                    channel->transposition = cmd_arg_s8;
                    break;

                case 0xDA: // Set envelope.
                    cmd_arg_u16 = (u16)cmd_args[0];
                    channel->adsr.envelope = &seq_player->seqData[cmd_arg_u16];
                    break;

                case 0xD9: // Set release rate.
                    cmd = (u8)cmd_args[0];
                    channel->adsr.decayIndex = cmd;
                    break;

                case 0xD8: // Set vibrato depth.
                    cmd = (u8)cmd_args[0];
                    channel->vibrato.vibratoDepthTarget = cmd * 8;
                    channel->vibrato.vibratoDepthStart = 0;
                    channel->vibrato.vibratoDepthChangeDelay = 0;
                    break;

                case 0xD7: // Set vibrato rate.
                    cmd = (u8)cmd_args[0];
                    channel->vibrato.vibratoRateChangeDelay = 0;
                    channel->vibrato.vibratoRateTarget = cmd * 32;
                    channel->vibrato.vibratoRateStart = cmd * 32;
                    break;

                case 0xE2: // Set a vibrato depth ramp.
                    cmd = (u8)cmd_args[0];
                    channel->vibrato.vibratoDepthStart = cmd * 8;
                    cmd = (u8)cmd_args[1];
                    channel->vibrato.vibratoDepthTarget = cmd * 8;
                    cmd = (u8)cmd_args[2];
                    channel->vibrato.vibratoDepthChangeDelay = cmd * 16;
                    break;

                case 0xE1: // Set a vibrato rate ramp.
                    cmd = (u8)cmd_args[0];
                    channel->vibrato.vibratoRateStart = cmd * 32;
                    cmd = (u8)cmd_args[1];
                    channel->vibrato.vibratoRateTarget = cmd * 32;
                    cmd = (u8)cmd_args[2];
                    channel->vibrato.vibratoRateChangeDelay = cmd * 16;
                    break;

                case 0xE3: // Set vibrato delay.
                    cmd = (u8)cmd_args[0];
                    channel->vibrato.vibratoDelay = cmd * 16;
                    break;

                case 0xD4: // Set reverb volume.
                    cmd = (u8)cmd_args[0];
                    channel->targetReverbVol = cmd;
                    break;

                case 0xC6: // Set sound font.
                    cmd = (u8)cmd_args[0];

                    if (seq_player->defaultFont != 0xFF) {
                        cmd_arg_u16 = ((u16 *)D_8011EA60)[seq_player->seqId];
                        low_bits = D_8011EA60[cmd_arg_u16];
                        cmd = D_8011EA60[cmd_arg_u16 + low_bits - cmd];
                    }

                    if (AudioHeap_SearchCaches(1, 2, cmd)) {
                        channel->fontId = cmd;
                    }
                    break;

                case 0xC7: // Write into the sequence data.
                    cmd = (u8)cmd_args[0];
                    cmd_arg_u16 = (u16)cmd_args[1];
                    seq_data = &seq_player->seqData[cmd_arg_u16];
                    seq_data[0] = (u8)script_state->value + cmd;
                    break;

                case 0xC8: // Subtract from value.
                case 0xCC: // Set value.
                case 0xC9: // Bitwise AND with value.
                    cmd_arg_s8 = (s8)cmd_args[0];

                    if (cmd == 0xC8) {
                        script_state->value -= cmd_arg_s8;
                    } else if (cmd == 0xCC) {
                        script_state->value = cmd_arg_s8;
                    } else {
                        script_state->value &= cmd_arg_s8;
                    }
                    break;

                case 0xCD: // Disable a channel.
                    cmd = (u8)cmd_args[0];
                    AudioScript_SequenceChannelDisable((s32)seq_player->channels[cmd]);
                    break;

                case 0xCA: // Set mute behavior.
                    cmd = (u8)cmd_args[0];
                    channel->muteFlags = cmd;
                    channel->changes.s.volume = TRUE;
                    break;

                case 0xCB: // Read the sequence data into value.
                    cmd_arg_u16 = (u16)cmd_args[0];
                    script_state->value = *(seq_player->seqData + (u32)(cmd_arg_u16 + script_state->value));
                    break;

                case 0xCE: // Set the pointer register.
                    cmd_arg_u16 = (u16)cmd_args[0];
                    channel->unk_22 = cmd_arg_u16;
                    break;

                case 0xCF: // Write the pointer register into the sequence data.
                    cmd_arg_u16 = (u16)cmd_args[0];
                    seq_data = &seq_player->seqData[cmd_arg_u16];
                    seq_data[0] = (channel->unk_22 >> 8) & 0xFF;
                    seq_data[1] = channel->unk_22 & 0xFF;
                    break;

                case 0xD0: // Stereo headset effects.
                    cmd = (u8)cmd_args[0];
                    if (cmd & 0x80) {
                        channel->stereoHeadsetEffects = TRUE;
                    } else {
                        channel->stereoHeadsetEffects = FALSE;
                    }
                    channel->stereoData.asByte = cmd & 0x7F;
                    break;

                case 0xD1: // Set note allocation policy.
                    cmd = (u8)cmd_args[0];
                    channel->noteAllocPolicy = cmd;
                    break;

                case 0xD2: // Set sustain.
                    cmd = (u8)cmd_args[0];
                    channel->adsr.sustain = cmd;
                    break;

                case 0xE5: // Set reverb index.
                    cmd = (u8)cmd_args[0];
                    channel->reverbIndex = cmd;
                    break;

                case 0xE4: // Call through the dynamic table.
                    if (script_state->value != -1) {
                        data = (*channel->dynTable)[script_state->value];
                        depth = script_state->depth;
                        //!bug no stack depth check
                        script_state->stack[depth] = script_state->pc;
                        script_state->depth++;
                        cmd_arg_u16 = (u16)((data[0] << 8) + data[1]);
                        script_state->pc = seq_player->seqData + cmd_arg_u16;
                    }
                    break;

                case 0xE6: // Set sample book offset.
                    cmd = (u8)cmd_args[0];
                    channel->bookOffset = cmd;
                    break;

                case 0xE7: // Load channel parameters from the sequence data.
                    cmd_arg_u16 = (u16)cmd_args[0];
                    data = &seq_player->seqData[cmd_arg_u16];
                    channel->muteFlags = *data++;
                    channel->noteAllocPolicy = *data++;
                    AudioScript_SetChannelPriorities((u8 *)channel, *data++);
                    channel->transposition = (s8)*data++;
                    channel->newPan = *data++;
                    channel->panChannelWeight = *data++;
                    channel->targetReverbVol = *data++;
                    channel->reverbIndex = *data++;
                    //!bug the reverb change is not flagged
                    channel->changes.s.pan = TRUE;
                    break;

                case 0xE8: // Set channel parameters.
                    channel->muteFlags = cmd_args[0];
                    channel->noteAllocPolicy = cmd_args[1];
                    cmd = (u8)cmd_args[2];
                    AudioScript_SetChannelPriorities((u8 *)channel, cmd);
                    channel->transposition = (s8)AudioScript_ScriptReadU8(&script_state->pc);
                    channel->newPan = AudioScript_ScriptReadU8(&script_state->pc);
                    channel->panChannelWeight = AudioScript_ScriptReadU8(&script_state->pc);
                    channel->targetReverbVol = AudioScript_ScriptReadU8(&script_state->pc);
                    channel->reverbIndex = AudioScript_ScriptReadU8(&script_state->pc);
                    //!bug the reverb change is not flagged
                    channel->changes.s.pan = TRUE;
                    break;

                case 0xEC: // Reset vibrato and other effects.
                    channel->vibrato.vibratoDepthTarget = 0;
                    channel->vibrato.vibratoDepthStart = 0;
                    channel->vibrato.vibratoDepthChangeDelay = 0;
                    channel->vibrato.vibratoRateTarget = 0;
                    channel->vibrato.vibratoRateStart = 0;
                    channel->vibrato.vibratoRateChangeDelay = 0;
                    channel->filter = NULL;
                    channel->gain = 0;
                    channel->adsr.sustain = 0;
                    channel->velocityRandomVariance = 0;
                    channel->gateTimeRandomVariance = 0;
                    channel->combFilterSize = 0;
                    channel->combFilterGain = 0;
                    channel->bookOffset = 0;
                    channel->startSamplePos = 0;
                    channel->unk_E0 = 0;
                    channel->freqScale = 1.0f;
                    break;

                case 0xE9: // Set note priority.
                    AudioScript_SetChannelPriorities((u8 *)channel, (u8)cmd_args[0]);
                    break;

                case 0xED: // Set gain.
                    cmd = (u8)cmd_args[0];
                    channel->gain = cmd;
                    break;

                case 0xB0: // Set filter.
                    cmd_arg_u16 = (u16)cmd_args[0];
                    data = seq_player->seqData + cmd_arg_u16;
                    channel->filter = (s16 *)data;
                    break;

                case 0xB1: // Clear filter.
                    channel->filter = NULL;
                    break;

                case 0xB3: // Load filter coefficients.
                    cmd = cmd_args[0];

                    if (channel->filter != NULL) {
                        low_bits = (cmd >> 4) & 0xF; // Low-pass cutoff
                        cmd &= 0xF;                  // High-pass cutoff
                        AudioHeap_LoadFilter(channel->filter, low_bits, cmd);
                    }
                    break;

                case 0xB2: // Read a u16 from the sequence data into the pointer register.
                    cmd_arg_u16 = (u16)cmd_args[0];
                    channel->unk_22 = *(u16 *)(seq_player->seqData + (u32)(cmd_arg_u16 + script_state->value * 2));
                    break;

                case 0xB4: // Set the dynamic table from the pointer register.
                    channel->dynTable = (void *)&seq_player->seqData[channel->unk_22];
                    break;

                case 0xB5: // Read the dynamic table into the pointer register.
                    channel->unk_22 = ((u16 *)(channel->dynTable))[script_state->value];
                    break;

                case 0xB6: // Read the dynamic table into value.
                    script_state->value = (*channel->dynTable)[0][script_state->value];
                    break;

                case 0xB7: // Random pointer register.
                    channel->unk_22 = (cmd_args[0] == 0) ? (AudioThread_NextRandom() & 0xFFFF) : (AudioThread_NextRandom() % cmd_args[0]);
                    break;

                case 0xB8: // Random value.
                    script_state->value = (cmd_args[0] == 0) ? (AudioThread_NextRandom() & 0xFFFF) : (AudioThread_NextRandom() % cmd_args[0]);
                    break;

                case 0xB9: // Set velocity random variance.
                    channel->velocityRandomVariance = cmd_args[0];
                    break;

                case 0xBA: // Set gate time random variance.
                    channel->gateTimeRandomVariance = cmd_args[0];
                    break;

                case 0xBB: // Set comb filter.
                    channel->combFilterSize = cmd_args[0];
                    channel->combFilterGain = cmd_args[1];
                    break;

                case 0xBC: // Add to the pointer register.
                    channel->unk_22 += cmd_args[0];
                    break;

                case 0xBD: // Set sample start position.
                    channel->startSamplePos = cmd_args[0];
                    break;

                case 0xBE: // Call a custom sequence function.
                    if (cmd_args[0] < 5) {
                        if (1) {} // karodo: also in Majora's Mask; diff score 1725 without it.
                        if (D_8011EBA8[cmd_args[0]] != NULL) {
                            D_80122A24 = D_8011EBA8[cmd_args[0]];
                            script_state->value = D_80122A24(script_state->value, channel);
                        }
                    }
                    break;

                case 0xA0: // Read from the sound effect state at an argument offset.
                case 0xA1: // Read from the sound effect state at the pointer register.
                case 0xA2: // Write to the sound effect state at an argument offset.
                case 0xA3: // Write to the sound effect state at the pointer register.
                    if ((cmd == 0xA0) || (cmd == 0xA2)) {
                        cmd_arg_u16 = (u16)cmd_args[0];
                    } else {
                        cmd_arg_u16 = channel->unk_22;
                    }

                    if (channel->sfxState != NULL) {
                        if ((cmd == 0xA0) || (cmd == 0xA1)) {
                            script_state->value = channel->sfxState[cmd_arg_u16];
                        } else {
                            channel->sfxState[cmd_arg_u16] = script_state->value;
                        }
                    }
                    break;

                case 0xA4: // Set surround effect index.
                    channel->surroundEffectIndex = cmd_args[0];
                    break;

                case 0xA5: // Add the channel index to value.
                    script_state->value += channel->channelIndex;
                    break;

                case 0xA6: // Write into the sequence data at an offset by the channel index.
                    cmd = (u8)cmd_args[0];
                    cmd_arg_u16 = (u16)cmd_args[1];
                    seq_data = seq_player->seqData + (u32)(cmd_arg_u16 + channel->channelIndex);
                    seq_data[0] = (u8)script_state->value + cmd;
                    break;
            }
            continue;
        }

        // Commands 0x70 - 0x9F
        if (cmd >= 0x70) {
            low_bits = cmd & 0x7;

            if (((cmd & 0xF8) != 0x70) && (low_bits >= 6)) {
                low_bits = 0;
            }

            switch (cmd & 0xF8) {
                case 0x80: // Test whether a layer is finished.
                    if (channel->layers[low_bits] != NULL) {
                        script_state->value = channel->layers[low_bits]->finished;
                    } else {
                        script_state->value = -1;
                    }
                    break;

                case 0x88: // Start a layer.
                    cmd_arg_u16 = AudioScript_ScriptReadS16(&script_state->pc);
                    if (!AudioScript_SeqChannelSetLayer((AudioLayerAllocateChannel *)channel, low_bits)) {
                        channel->layers[low_bits]->scriptState.pc = &seq_player->seqData[cmd_arg_u16];
                    }
                    break;

                case 0x90: // Free a layer.
                    AudioScript_SeqLayerFree(channel, low_bits);
                    break;

                case 0x98: // Start a layer through the dynamic table.
                    if ((script_state->value != -1) &&
                        (AudioScript_SeqChannelSetLayer((AudioLayerAllocateChannel *)channel, low_bits) != -1)) {
                        data = (*channel->dynTable)[script_state->value];
                        cmd_arg_u16 = (data[0] << 8) + data[1];
                        channel->layers[low_bits]->scriptState.pc = &seq_player->seqData[cmd_arg_u16];
                    }
                    break;

                case 0x70: // Write an IO value.
                    channel->seqScriptIO[low_bits] = script_state->value;
                    break;

                case 0x78: // Start a layer at a relative offset.
                    temp1 = AudioScript_ScriptReadS16(&script_state->pc);
                    if (!AudioScript_SeqChannelSetLayer((AudioLayerAllocateChannel *)channel, low_bits)) {
                        channel->layers[low_bits]->scriptState.pc = &script_state->pc[temp1];
                    }
                    break;
            }
            continue;
        }

        // Commands 0x00 - 0x6F
        low_bits = cmd & 0xF;

        switch (cmd & 0xF0) {
            case 0x00: // Short delay.
                channel->delay = low_bits;
                if (low_bits == 0) {
                    break;
                }
                goto exit_loop;

            case 0x10: // Load a sample.
                if (low_bits < 8) {
                    channel->seqScriptIO[low_bits] = -1;
                    // karodo: the empty result check is also in Majora's Mask; diff score 1360 without both.
                    if (AudioLoad_SlowLoadSample(channel->fontId, script_state->value, &channel->seqScriptIO[low_bits]) == -1) {}
                } else {
                    low_bits -= 8;
                    channel->seqScriptIO[low_bits] = -1;
                    if (AudioLoad_SlowLoadSample(channel->fontId, channel->unk_22 + 0x100, &channel->seqScriptIO[low_bits]) ==
                        -1) {} // karodo
                }
                break;

            case 0x60: // Read an IO value.
                script_state->value = channel->seqScriptIO[low_bits];
                if (low_bits < 2) {
                    channel->seqScriptIO[low_bits] = -1;
                }
                break;

            case 0x50: // Subtract an IO value.
                script_state->value -= channel->seqScriptIO[low_bits];
                break;

            case 0x20: // Start a channel.
                cmd_arg_u16 = AudioScript_ScriptReadS16(&script_state->pc);
                AudioScript_SequenceChannelEnable((u8 *)seq_player, low_bits, &seq_player->seqData[cmd_arg_u16]);
                break;

            case 0x30: // Write another channel's IO value.
                cmd = AudioScript_ScriptReadU8(&script_state->pc);
                seq_player->channels[low_bits]->seqScriptIO[cmd] = script_state->value;
                break;

            case 0x40: // Read another channel's IO value.
                cmd = AudioScript_ScriptReadU8(&script_state->pc);
                script_state->value = seq_player->channels[low_bits]->seqScriptIO[cmd];
                break;
        }
    }
exit_loop:

    for (i = 0; i < 6; i++) {
        if (channel->layers[i] != NULL) {
            AudioScript_SeqLayerProcessScript((AudioLayerUpdatePrefix *)channel->layers[i]);
        }
    }
}

extern s32 AudioLoad_SyncInitSeqPlayer(s32 player_index, s32 seq_id, s32 arg2);
extern void AudioLoad_SlowLoadSeq(s32 seq_id, u8 *ram_addr, s8 *status);
extern void AudioLoad_ScriptLoad(s32 arg0, s32 arg1, s8 *arg2);
// Close to Majora's Mask AudioScript_SequencePlayerProcessSequence (src/audio/lib/seqplayer.c);
// GS's start-sequence command (0xC4) with player 0xFF restarts the current
// player even while it fades out. D_8011BE90 + 0x2C2C is the maximum tempo; D_8011EB9C is the audio random value.
void AudioScript_SequencePlayerProcessSequence(SequencePlayer *seq_player) {
    u8 cmd;
    u8 cmd_low_bits;
    AudioScriptState *seq_script = &seq_player->scriptState;
    s16 temp_s;
    u16 temp;
    s32 i;
    s32 value;
    u8 *data1;
    u8 *data2;
    u8 *data3;
    u8 *data4;
    s32 tempo_change;
    s32 j;
    SequenceChannel *channel;
    u16 *new_var;
    s32 delay;

    if (!seq_player->enabled) {
        return;
    }

    if (!AudioLoad_IsSeqLoadComplete(seq_player->seqId) || !AudioLoad_IsFontLoadComplete(seq_player->defaultFont)) {
        // These calls have no effect.
        if (AudioLoad_IsSeqLoadComplete(seq_player->seqId)) {}
        if (AudioLoad_IsSeqLoadComplete(seq_player->defaultFont)) {}

        AudioScript_SequencePlayerDisable((u8 *)seq_player);
        return;
    }

    AudioLoad_SetSeqLoadStatus(seq_player->seqId, 2);
    AudioLoad_SetFontLoadStatus(seq_player->defaultFont, 2);

    if (seq_player->muted && (seq_player->muteFlags & 0x80)) {
        return;
    }

    seq_player->scriptCounter++;

    tempo_change = seq_player->tempo + seq_player->tempoChange;
    if (tempo_change > gAudioContext.maxTempoMultiplicative) {
        tempo_change = gAudioContext.maxTempoMultiplicative;
    }

    seq_player->tempoAcc += tempo_change;

    if (seq_player->tempoAcc < gAudioContext.maxTempoMultiplicative) {
        return;
    }

    seq_player->tempoAcc -= (u16)gAudioContext.maxTempoMultiplicative;
    seq_player->unk_16++;

    if (seq_player->stopScript == TRUE) {
        return;
    }

    if (seq_player->delay > 1) {
        seq_player->delay--;
    } else {
        seq_player->recalculateVolume = TRUE;

        while (TRUE) {
            cmd = AudioScript_ScriptReadU8(&seq_script->pc);

            // 0xF2 and above are control-flow commands, including termination.
            if (cmd >= 0xF2) {
                delay = AudioScript_HandleScriptFlowControl((u8 *)seq_player, seq_script, cmd,
                                      AudioScript_GetScriptControlFlowArgument(&seq_player->scriptState.pc, cmd));

                if (delay != 0) {
                    if (delay == -1) {
                        AudioScript_SequencePlayerDisable((u8 *)seq_player);
                    } else {
                        seq_player->delay = delay;
                    }
                    break;
                }
                continue;
            }

            // Commands 0xC0 - 0xF1
            if (cmd >= 0xC0) {
                switch (cmd) {
                    case 0xF1: // Reserve notes.
                        AudioList_ClearNotePool(&seq_player->notePool);
                        cmd = AudioScript_ScriptReadU8(&seq_script->pc);
                        AudioList_FillNotePool(&seq_player->notePool, cmd);
                        break;

                    case 0xF0: // Release reserved notes.
                        AudioList_ClearNotePool(&seq_player->notePool);
                        break;

                    case 0xDF: // Set transposition.
                        seq_player->transposition = 0;
                        // fallthrough
                    case 0xDE: // Add to transposition.
                        seq_player->transposition += (s8)AudioScript_ScriptReadU8(&seq_script->pc);
                        break;

                    case 0xDD: // Set tempo in beats per minute.
                        seq_player->tempo = AudioScript_ScriptReadU8(&seq_script->pc) * 48;
                        if (seq_player->tempo > gAudioContext.maxTempoMultiplicative) {
                            seq_player->tempo = gAudioContext.maxTempoMultiplicative;
                        }

                        if ((s16)seq_player->tempo <= 0) {
                            seq_player->tempo = 1;
                        }
                        break;

                    case 0xDC: // Set tempo change.
                        seq_player->tempoChange = (s8)AudioScript_ScriptReadU8(&seq_script->pc) * 48;
                        break;

                    case 0xDA: // Set fade mode and time.
                        cmd = AudioScript_ScriptReadU8(&seq_script->pc);
                        temp = AudioScript_ScriptReadS16(&seq_script->pc);
                        switch (cmd) {
                            case 0:
                            case 1:
                                if (seq_player->state != 2) {
                                    seq_player->storedFadeTimer = temp;
                                    seq_player->state = cmd;
                                }
                                break;

                            case 2: // Fade out.
                                seq_player->fadeTimer = temp;
                                seq_player->state = cmd;
                                seq_player->fadeVelocity = (0.0f - seq_player->fadeVolume) / (s32)seq_player->fadeTimer;
                                break;
                        }
                        break;

                    case 0xDB: // Set volume.
                        value = AudioScript_ScriptReadU8(&seq_script->pc);
                        switch (seq_player->state) {
                            case 1: // Fade in.
                                seq_player->state = 0;
                                seq_player->fadeVolume = 0.0f;
                                // fallthrough
                            case 0:
                                seq_player->fadeTimer = seq_player->storedFadeTimer;
                                if (seq_player->storedFadeTimer != 0) {
                                    seq_player->fadeVelocity =
                                        ((value / 127.0f) - seq_player->fadeVolume) / (s32)seq_player->fadeTimer;
                                } else {
                                    seq_player->fadeVolume = value / 127.0f;
                                }
                                break;

                            case 2: // Fade out.
                                break;
                        }
                        break;

                    case 0xD9: // Set volume scale.
                        seq_player->fadeVolumeScale = (s8)AudioScript_ScriptReadU8(&seq_script->pc) / 127.0f;
                        break;

                    case 0xD7: // Initialize channels.
                        temp = AudioScript_ScriptReadS16(&seq_script->pc);
                        AudioScript_SequencePlayerSetupChannels(seq_player, temp);
                        break;

                    case 0xD6: // Disable channels (argument ignored).
                        AudioScript_ScriptReadS16(&seq_script->pc);
                        break;

                    case 0xD5: // Set mute volume scale.
                        seq_player->muteVolumeScale = (s8)AudioScript_ScriptReadU8(&seq_script->pc) / 127.0f;
                        break;

                    case 0xD4: // Mute.
                        seq_player->muted = TRUE;
                        break;

                    case 0xD3: // Set mute behavior.
                        seq_player->muteFlags = AudioScript_ScriptReadU8(&seq_script->pc);
                        break;

                    case 0xD1: // Set short-note gate time table.
                    case 0xD2: // Set short-note velocity table.
                        temp = AudioScript_ScriptReadS16(&seq_script->pc);
                        data3 = &seq_player->seqData[temp];
                        if (cmd == 0xD2) {
                            seq_player->shortNoteVelocityTable = data3;
                        } else {
                            seq_player->shortNoteGateTimeTable = data3;
                        }
                        break;

                    case 0xD0: // Set note allocation policy.
                        seq_player->noteAllocPolicy = AudioScript_ScriptReadU8(&seq_script->pc);
                        break;

                    case 0xCE: // Random value.
                        cmd = AudioScript_ScriptReadU8(&seq_script->pc);
                        if (cmd == 0) {
                            seq_script->value = (D_8011EB9C >> 2) & 0xFF;
                        } else {
                            seq_script->value = (D_8011EB9C >> 2) % cmd;
                        }
                        break;

                    case 0xCD: // Call through a table indexed by the script value.
                        temp = AudioScript_ScriptReadS16(&seq_script->pc);
                        if ((seq_script->value != -1) && (seq_script->depth != 3)) {
                            data1 = seq_player->seqData + (u32)(temp + (seq_script->value << 1));
                            seq_script->stack[seq_script->depth] = seq_script->pc;
                            seq_script->depth++;
                            temp = (data1[0] << 8) + data1[1];
                            seq_script->pc = &seq_player->seqData[temp];
                        }
                        break;

                    case 0xCC: // Set value.
                        seq_script->value = AudioScript_ScriptReadU8(&seq_script->pc);
                        break;

                    case 0xC9: // Bitwise AND with value.
                        seq_script->value &= AudioScript_ScriptReadU8(&seq_script->pc);
                        break;

                    case 0xC8: // Subtract from value.
                        seq_script->value -= AudioScript_ScriptReadU8(&seq_script->pc);
                        break;

                    case 0xC7: // Write into the sequence data.
                        cmd = AudioScript_ScriptReadU8(&seq_script->pc);
                        temp = AudioScript_ScriptReadS16(&seq_script->pc);
                        data2 = &seq_player->seqData[temp];
                        *data2 = (u8)seq_script->value + cmd;
                        break;

                    case 0xC2: // Jump through a table indexed by the script value.
                        temp = AudioScript_ScriptReadS16(&seq_script->pc);
                        if (seq_script->value != -1) {
                            data4 = seq_player->seqData + (u32)(temp + (seq_script->value << 1));

                            temp = (data4[0] << 8) + data4[1];
                            seq_script->pc = &seq_player->seqData[temp];
                        }
                        break;

                    case 0xC6: // Stop the script.
                        seq_player->stopScript = TRUE;
                        return;

                    case 0xC5: // Set the script counter.
                        seq_player->unk_16 = AudioScript_ScriptReadS16(&seq_script->pc);
                        break;

                    case 0xEF: // Arguments ignored.
                        AudioScript_ScriptReadS16(&seq_script->pc);
                        AudioScript_ScriptReadU8(&seq_script->pc);
                        break;

                    case 0xC4: // Start a sequence.
                        cmd = AudioScript_ScriptReadU8(&seq_script->pc);
                        if (cmd == 0xFF) {
                            cmd = seq_player->playerIndex;
                        }

                        cmd_low_bits = AudioScript_ScriptReadU8(&seq_script->pc);
                        AudioLoad_SyncInitSeqPlayer(cmd, cmd_low_bits, 0);
                        if (cmd == (u8)seq_player->playerIndex) {
                            return;
                        }
                        break;

                    case 0xC3: // Mute channels from a bit mask in the sequence data.
                        temp = AudioScript_ScriptReadS16(&seq_script->pc);
                        if (seq_script->value != -1) {
                            new_var = (u16 *)(seq_player->seqData + (u32)(temp + seq_script->value * 2));
                            temp = *new_var;

                            for (i = 0; i < 16; i++) {
                                seq_player->channels[i]->muted = temp & 1;
                                temp = temp >> 1;
                            }
                        }
                        break;
                }
                continue;
            }

            // Commands 0x00 - 0xBF
            cmd_low_bits = cmd & 0x0F;

            switch (cmd & 0xF0) {
                case 0x00: // Test whether a channel is disabled.
                    seq_script->value = seq_player->channels[cmd_low_bits]->enabled ^ 1;
                    break;

                case 0x50: // Subtract an IO value.
                    seq_script->value -= seq_player->seqScriptIO[cmd_low_bits];
                    break;

                case 0x70: // Write an IO value.
                    seq_player->seqScriptIO[cmd_low_bits] = seq_script->value;
                    break;

                case 0x80: // Read an IO value.
                    seq_script->value = seq_player->seqScriptIO[cmd_low_bits];
                    if (cmd_low_bits < 2) {
                        seq_player->seqScriptIO[cmd_low_bits] = -1;
                    }
                    break;

                case 0x40: // Disable a channel.
                    AudioScript_SequenceChannelDisable((s32)seq_player->channels[cmd_low_bits]);
                    break;

                case 0x90: // Start a channel.
                    temp = AudioScript_ScriptReadS16(&seq_script->pc);
                    AudioScript_SequenceChannelEnable((u8 *)seq_player, cmd_low_bits, (void *)&seq_player->seqData[temp]);
                    break;

                case 0xA0: // Start a channel at a relative offset.
                    temp_s = AudioScript_ScriptReadS16(&seq_script->pc);
                    AudioScript_SequenceChannelEnable((u8 *)seq_player, cmd_low_bits, (void *)&seq_script->pc[temp_s]);
                    break;

                case 0xB0: // Load a sequence.
                    cmd = AudioScript_ScriptReadU8(&seq_script->pc);
                    temp = AudioScript_ScriptReadS16(&seq_script->pc);
                    data2 = &seq_player->seqData[temp];
                    AudioLoad_SlowLoadSeq(cmd, data2, &seq_player->seqScriptIO[cmd_low_bits]);
                    break;

                case 0x60: // Asynchronous load.
                    cmd = AudioScript_ScriptReadU8(&seq_script->pc);
                    value = cmd;
                    temp = AudioScript_ScriptReadU8(&seq_script->pc);
                    AudioLoad_ScriptLoad(value, temp, &seq_player->seqScriptIO[cmd_low_bits]);
                    break;
            }
        }
    }

    for (j = 0; j < 16; j++) {
        channel = seq_player->channels[j];
        if (channel->enabled) {
            AudioScript_SequenceChannelProcessScript(channel);
        }
    }
}

// Same code as Majora's Mask AudioScript_ProcessSequences, with the sound effect player (sfxSeqPlayer) stepped after
// the five sequence players.
void AudioScript_ProcessSequences(s32 update_index) {
    u32 i;
    u8 *sequence;
    gAudioContext.unk_6060 = (gAudioContext.updatesPerFrame - update_index - 1) * (u32)gAudioContext.numNotes;
    for (i = 0; i < gAudioContext.numSequencePlayers; i++) {
        sequence = (u8 *)&gAudioContext.seqPlayerRecords[i];
        if ((*(u32 *)sequence >> 31) == 1) {
            AudioScript_SequencePlayerProcessSequence(sequence);
            AudioScript_SequencePlayerProcessSound(sequence);
        }
    }
    AudioScript_SequencePlayerProcessSequence(D_80121F44);
    AudioScript_SequencePlayerProcessSound(D_80121F44);
    AudioPlayback_ProcessNotes();
}

extern void func_8001B8D0(void *);
// Same code as Majora's Mask AudioScript_SkipForwardSequence.
void AudioScript_SkipForwardSequence(void *arg0) {
    s32 temp_t8;

    if (((SequencePlayer *)arg0)->skipTicks > 0) {
        do {
            AudioScript_SequencePlayerProcessSequence(arg0);
            func_8001B8D0(arg0);
            temp_t8 = --(((SequencePlayer *)arg0)->skipTicks);
        } while (temp_t8 > 0);
    }
}

// Same code as Majora's Mask AudioScript_ResetSequencePlayer, without the external-pool and pan fields.
void AudioScript_ResetSequencePlayer(void *arg0) {
    SequencePlayer *player;
    s32 var_s0;

    AudioScript_SequencePlayerDisable((u8 *)arg0);
    player = (SequencePlayer *)arg0;
    var_s0 = 0;
    player = player;

    player->stopScript = 0;
    player->delay = 0;
    player->state = 1;
    player->fadeTimer = 0;
    player->storedFadeTimer = 0;
    player->tempoAcc = 0;
    player->tempo = 0x1680;
    player->tempoChange = 0;
    player->transposition = 0;
    player->noteAllocPolicy = 0;
    player->shortNoteVelocityTable = D_8008F194;
    player->shortNoteGateTimeTable = D_8008F1A4;
    player->scriptCounter = 0;
    player->unk_16 = 0;
    player->fadeVolume = 1.0f;
    player->fadeVelocity = 0.0f;
    player->volume = 0.0f;
    player->muteVolumeScale = 0.5f;

    do {
        AudioScript_InitSequenceChannel((s32)player->channels[0]);
        var_s0 += 4;
        player = (SequencePlayer *)((u8 *)player + 4);
    } while (var_s0 != 0x40);
}

extern s32 AudioHeap_AllocZeroed(u8 *, s32);
void AudioScript_InitSequencePlayerChannels(s32 player_index) {
    typedef struct { u8 enabled:1; u8 low:7; } ChannelEnabledFlag;
    AudioPreallocatePlayer *player;
    AudioPreallocatedChannel *channel;
    s32 i;
    s32 j;
    player = (AudioPreallocatePlayer *)&gAudioContext.seqPlayerRecords[player_index];
    for (i = 0; i < 16; i++) {
        player->channels[i] = (AudioPreallocatedChannel *)AudioHeap_AllocZeroed(D_8011EBF0, 256);
        if (player->channels[i] == NULL) {
            player->channels[i] = (AudioPreallocatedChannel *)&D_80121DDC;
        } else {
            channel = player->channels[i];
            channel->player = player;
            channel->index = i;
            ((ChannelEnabledFlag *)channel)->enabled = 0;
            for (j = 0; j < 6; j++) {
                channel->layers[j] = NULL;
            }
        }
        AudioScript_InitSequenceChannel((s32)player->channels[i]);
    }
}

extern void AudioList_InitNoteLists(void *);
extern AudioChannelPrefix D_80121DDC;
// Same code as Majora's Mask AudioScript_InitSequencePlayer.
void AudioScript_InitSequencePlayer(void *arg0) {
    SequencePlayer *player = (SequencePlayer *)arg0;
    s32 i;
    s32 j;
    for (i = 0; i != 16; i++) {
        player->channels[i] = (SequenceChannel *)&D_80121DDC;
    }
    player->enabled = 0;
    player->muted = 0;
    player->fontDmaInProgress = 0;
    player->seqDmaInProgress = 0;
    player->applyBend = 0;
    for (j = 0; j != 8; j++) {
        player->seqScriptIO[j] = -1;
    }
    player->muteFlags = 0x60;
    player->fadeVolumeScale = 1.0f;
    player->bend = 1.0f;
    AudioList_InitNoteLists(&player->notePool);
    AudioScript_ResetSequencePlayer(player);
}

/* mkdraft:AudioScript_InitSequencePlayers begin */
// Initialize the sequence player pool: clear the 64 layer records at
// D_8011BE90 + 0x3B4C, hand the five players at D_8011F2FC to
// AudioScript_InitSequencePlayer, then reset the extra player at D_80121F44 and its channel
// at D_801220A4. The layer bound is D_8011E290 (D_8011BE90 + 0x2400) and the
// player bound is D_8011BEA4 (D_8011BE90 + 0x14).


void AudioScript_InitSequencePlayers(void) {
    SequencePlayer *player;
    SequenceChannel *channel;
    s32 i;
    s32 j;

    AudioScript_InitLayerFreelist();
    for (i = 0; i < 64; i++) {
        ((SequenceLayer *)gAudioContext.unk_3B4C)[i].channel = NULL;
        ((SequenceLayer *)gAudioContext.unk_3B4C)[i].enabled = 0;
    }
    for (i = 0, player = (SequencePlayer *)D_8011F2FC; i < 5; i++) {
        gAudioContext.seqPlayers[i] = player;
        AudioScript_InitSequencePlayer(player);
        player = (SequencePlayer *)((u8 *)player + 0x160);
    }
    player = (SequencePlayer *)D_80121F44;
    AudioScript_InitSequencePlayer(player);
    channel = (SequenceChannel *)D_801220A4;
    channel->seqPlayer = player;
    gAudioContext.unk_6214 &= 0xFF7F;
    for (j = 0; j < 6; j++) {
        channel->layers[j] = NULL;
    }
    AudioScript_InitSequenceChannel((s32)channel);
    player->enabled = 1;
    player->finished = 0;
    player->channels[0] = channel;
    player->seqId = 0xFF;
    player->defaultFont = 0xFF;
    player->seqData = D_8008F988;
    player->scriptState.pc = D_8008F988;
    player->scriptState.depth = 0;
    player->delay = 0;
    player->skipTicks = 0;
}
/* mkdraft:AudioScript_InitSequencePlayers end */

#pragma GLOBAL_ASM("hand_asm/1CDC0/func_8001FBE0.s")
