#ifndef _LIBAUDIO_SEQPLAYER_H_
#define _LIBAUDIO_SEQPLAYER_H_

#include "global.h"

typedef struct {
    u8 *pc;
    u8 *stack[4];
    u8 remaining_loop_iterations[4];
    u8 depth;
    s8 value;
} AudioScriptState;

typedef struct { u8 release; u8 unknown01[3]; void *envelope; } AudioLayerAllocateAdsr;

typedef struct { u8 enabled:1; u8 finished:1; u8 stop:1; u8 continuous:1; u8 bit27:1; u8 bit26:1; u8 bit25:1; u8 bit24:1; } AudioLayerAllocateFlags;

typedef struct { u8 unknown[80]; void *player; } AudioChannelPrefix;

typedef struct { u8 enabled:1; u8 finished:1; u8 low:6; } AudioLayerDisableFlags;

typedef struct { AudioLayerDisableFlags flags; u8 unknown01[95]; AudioChannelPrefix *channel; } AudioLayerDisablePrefix;

typedef struct { u32 enabled:1; u32 finished:1; u32 stop:1; u32 continuous_notes:1; u32 low:28; } AudioLayerUpdateWordFlags;

typedef struct { AudioLayerUpdateWordFlags flags; u8 unknown04[22]; s16 delay; s16 gate; u8 unknown1E[30]; void *note; } AudioLayerUpdatePrefix;

typedef struct {
    /* 0x0 */ u16 vibratoRateStart;
    /* 0x2 */ u16 vibratoDepthStart;
    /* 0x4 */ u16 vibratoRateTarget;
    /* 0x6 */ u16 vibratoDepthTarget;
    /* 0x8 */ u16 vibratoRateChangeDelay;
    /* 0xA */ u16 vibratoDepthChangeDelay;
    /* 0xC */ u16 vibratoDelay;
} VibratoSubStruct; // size = 0xE

typedef struct {
    /* 0x0 */ u8 decayIndex;
    /* 0x1 */ u8 sustain;
    /* 0x4 */ u8 *envelope;
} AdsrSettings; // size = 0x8

typedef struct {
    /* 0x0 */ u8 mode; // bit 0x80: special; the rest an index 0-5
    /* 0x2 */ u16 cur;
    /* 0x4 */ u16 speed;
    /* 0x8 */ f32 extent;
} Portamento; // size = 0xC

typedef struct AudioListItem {
    /* 0x0 */ struct AudioListItem *prev;
    /* 0x4 */ struct AudioListItem *next;
    /* 0x8 */ void *value; // Note * or SequenceLayer *
    /* 0xC */ void *pool;
} AudioListItem; // size = 0x10

typedef struct {
    /* 0x00 */ AudioListItem disabled;
    /* 0x10 */ AudioListItem decaying;
    /* 0x20 */ AudioListItem releasing;
    /* 0x30 */ AudioListItem active;
} NotePool; // size = 0x40

typedef union {
    struct {
        u8 unused : 2;
        u8 type : 2;
        u8 strongRight : 1;
        u8 strongLeft : 1;
        u8 strongReverbRight : 1;
        u8 strongReverbLeft : 1;
    } s;
    u8 asByte;
} StereoData; // size = 0x1

typedef struct SequencePlayer {
    /* 0x000 */ u8 enabled : 1;
    /* 0x000 */ u8 finished : 1;
    /* 0x000 */ u8 muted : 1;
    /* 0x000 */ u8 seqDmaInProgress : 1;
    /* 0x000 */ u8 fontDmaInProgress : 1;
    /* 0x000 */ u8 recalculateVolume : 1;
    /* 0x000 */ u8 stopScript : 1;
    /* 0x000 */ u8 applyBend : 1;
    /* 0x001 */ u8 state;
    /* 0x002 */ u8 noteAllocPolicy;
    /* 0x003 */ u8 muteFlags;
    /* 0x004 */ u8 seqId;
    /* 0x005 */ u8 defaultFont;
    /* 0x006 */ u8 unk_06[1];
    /* 0x007 */ s8 playerIndex;
    /* 0x008 */ u16 tempo;
    /* 0x00A */ u16 tempoAcc;
    /* 0x00C */ s16 tempoChange;
    /* 0x00E */ s16 transposition;
    /* 0x010 */ u16 delay;
    /* 0x012 */ u16 fadeTimer;
    /* 0x014 */ u16 storedFadeTimer;
    /* 0x016 */ u16 unk_16;
    /* 0x018 */ u8 *seqData;
    /* 0x01C */ f32 fadeVolume;
    /* 0x020 */ f32 fadeVelocity;
    /* 0x024 */ f32 volume;
    /* 0x028 */ f32 muteVolumeScale;
    /* 0x02C */ f32 fadeVolumeScale;
    /* 0x030 */ f32 appliedFadeVolume;
    /* 0x034 */ f32 bend;
    /* 0x038 */ struct SequenceChannel *channels[16];
    /* 0x078 */ AudioScriptState scriptState;
    /* 0x094 */ u8 *shortNoteVelocityTable;
    /* 0x098 */ u8 *shortNoteGateTimeTable;
    /* 0x09C */ NotePool notePool;
    /* 0x0DC */ s32 skipTicks;
    /* 0x0E0 */ u32 scriptCounter;
    /* 0x0E4 */ u8 unk_E4[0x74];
    /* 0x158 */ s8 seqScriptIO[8];
} SequencePlayer; // size = 0x160

typedef struct SequenceChannel {
    /* 0x00 */ u8 enabled : 1;
    /* 0x00 */ u8 finished : 1;
    /* 0x00 */ u8 stopScript : 1;
    /* 0x00 */ u8 muted : 1;
    /* 0x00 */ u8 hasInstrument : 1;
    /* 0x00 */ u8 stereoHeadsetEffects : 1;
    /* 0x00 */ u8 largeNotes : 1;
    /* 0x00 */ u8 unused : 1;
    union {
        struct {
            /* 0x01 */ u8 freqScale : 1;
            /* 0x01 */ u8 volume : 1;
            /* 0x01 */ u8 pan : 1;
        } s;
        /* 0x01 */ u8 asByte;
    } changes;
    /* 0x02 */ u8 noteAllocPolicy;
    /* 0x03 */ u8 muteFlags;
    /* 0x04 */ u8 targetReverbVol;
    /* 0x05 */ u8 notePriority;
    /* 0x06 */ u8 someOtherPriority;
    /* 0x07 */ u8 fontId;
    /* 0x08 */ u8 reverbIndex;
    /* 0x09 */ u8 bookOffset;
    /* 0x0A */ u8 newPan;
    /* 0x0B */ u8 panChannelWeight;
    /* 0x0C */ u8 gain;
    /* 0x0D */ u8 velocityRandomVariance;
    /* 0x0E */ u8 gateTimeRandomVariance;
    /* 0x0F */ u8 combFilterSize;
    /* 0x10 */ u8 surroundEffectIndex;
    /* 0x11 */ u8 channelIndex;
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ VibratoSubStruct vibrato;
    /* 0x22 */ u16 delay;
    /* 0x24 */ u16 combFilterGain;
    /* 0x26 */ u16 unk_22;
    /* 0x28 */ s16 instOrWave;
    /* 0x2A */ s16 transposition;
    /* 0x2C */ f32 volumeScale;
    /* 0x30 */ f32 volume;
    /* 0x34 */ s32 pan;
    /* 0x38 */ f32 appliedVolume;
    /* 0x3C */ f32 freqScale;
    /* 0x40 */ u8 (*dynTable)[][2];
    /* 0x44 */ u8 *noteUnused;
    /* 0x48 */ struct SequenceLayer *layerUnused;
    /* 0x4C */ u8 *instrument;
    /* 0x50 */ SequencePlayer *seqPlayer;
    /* 0x54 */ struct SequenceLayer *layers[6];
    /* 0x6C */ AudioScriptState scriptState;
    /* 0x88 */ AdsrSettings adsr;
    /* 0x90 */ NotePool notePool;
    /* 0xD0 */ s8 seqScriptIO[8];
    /* 0xD8 */ u8 *sfxState;
    /* 0xDC */ s16 *filter;
    /* 0xE0 */ StereoData stereoData;
    /* 0xE4 */ s32 startSamplePos;
    /* 0xE8 */ s32 unk_E0;
} SequenceChannel; // size = 0xEC

typedef struct SequenceLayer {
    /* 0x00 */ u32 enabled : 1;
    /* 0x00 */ u32 finished : 1;
    /* 0x00 */ u32 muted : 1;
    /* 0x00 */ u32 continuousNotes : 1;
    /* 0x00 */ u32 bit3 : 1;
    /* 0x00 */ u32 ignoreDrumPan : 1;
    /* 0x00 */ u32 bit1 : 1;
    /* 0x00 */ u32 notePropertiesNeedInit : 1;
    /* 0x01 */ StereoData stereoData;
    /* 0x02 */ u8 instOrWave;
    /* 0x03 */ u8 gateTime;
    /* 0x04 */ u8 semitone;
    /* 0x05 */ u8 portamentoTargetNote;
    /* 0x06 */ u8 pan;
    /* 0x07 */ u8 notePan;
    /* 0x08 */ u8 surroundEffectIndex;
    /* 0x09 */ u8 targetReverbVol;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ VibratoSubStruct vibrato;
    /* 0x1A */ s16 delay;
    /* 0x1C */ s16 gateDelay;
    /* 0x1E */ s16 delay2;
    /* 0x20 */ u16 portamentoTime;
    /* 0x22 */ s16 transposition;
    /* 0x24 */ s16 shortNoteDefaultDelay;
    /* 0x26 */ s16 lastDelay;
    /* 0x28 */ AdsrSettings adsr;
    /* 0x30 */ Portamento portamento;
    /* 0x3C */ u8 *note;
    /* 0x40 */ f32 freqScale;
    /* 0x44 */ f32 bend;
    /* 0x48 */ f32 velocitySquare2;
    /* 0x4C */ f32 velocitySquare;
    /* 0x50 */ f32 noteVelocity;
    /* 0x54 */ f32 noteFreqScale;
    /* 0x58 */ u8 *instrument;
    /* 0x5C */ u8 *tunedSample;
    /* 0x60 */ SequenceChannel *channel;
    /* 0x64 */ AudioScriptState scriptState;
    /* 0x80 */ AudioListItem listItem;
} SequenceLayer; // size = 0x90


typedef struct { struct { u32 pad0; u32 pad4; struct { u32 pad0; u32 sampleEnd; } *loop; } *sample; f32 tuning; } L340Tuned;

typedef struct { u8 decayIndex; u8 pan; u8 pad2[2]; L340Tuned tunedSample; void *envelope; } L340Drum;

typedef struct { u8 pad[0x8]; u16 tempo; u8 padA[4]; s16 transposition; } L340Player;

typedef struct {
    u32 b0:3; u32 bit3:1; u32 hasInstrument:1; u32 rest:27;
    u8 pad4[3]; u8 fontId;
    u8 pad8[0xA]; u8 lastSemitone; u8 pad13[0x15];
    s16 instOrWave; s16 transposition;
    u8 pad2C[0x20]; void *instrument; L340Player *seqPlayer;
} L340Channel;

typedef struct { u8 mode; u8 pad1; s16 cur; s16 speed; s16 pad6; f32 extent; } L340Porta;

typedef struct {
    u8 enabled:1; u8 finished:1; u8 stop:1; u8 continuousNotes:1; u8 bit3:1; u8 ignoreDrumPan:1; u8 bit1:1; u8 bit0:1;
    u8 pad1; u8 instOrWave; u8 pad3; u8 semitone; u8 portamentoTargetNote; u8 pan; u8 pad7;
    u32 f8a:20; u32 useChanTransp:1; u32 f8b:11;
    u8 padC[0xE]; s16 delay; s16 gateDelay; s16 delay2; u16 portamentoTime; s16 transposition;
    u8 pad24[4]; u8 decayIndex; u8 pad29[3]; void *envelope;
    L340Porta portamento; u8 pad3C[4]; f32 freqScale; f32 bend; u8 pad48[0x10]; void *instrument; L340Tuned *tunedSample; L340Channel *channel;
} L340Layer;

typedef struct {
 u8 unknown00[17]; u8 index; u8 unknown12[62]; void *player; void *layers[6];
} AudioPreallocatedChannel;

typedef struct { u8 unknown00[56]; AudioPreallocatedChannel *channels[16]; } AudioPreallocatePlayer;

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ void *unk_44;
} unk_func_8001CE70;

typedef struct {
    /* 0x00 */ u8 pad_00[0x03];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 *unk_04;
} unk_func_8001DEB0;

/* Function prototypes */
s32 AudioScript_GetScriptControlFlowArgument(u8 **arg0, u8 arg1);
s32 AudioScript_HandleScriptFlowControl(u8 *player, AudioScriptState *state, s32 cmd, s32 cmd_arg);
void AudioScript_SequencePlayerSetupChannels(void *arg0, u16 arg1);
void AudioScript_SequenceChannelEnable(u8 *player, u8 index, u8 *script);
void AudioScript_SequencePlayerDisableAsFinished(u8 *arg0);
void AudioScript_SequencePlayerDisable(u8 *player);
s32 AudioList_PopBack(void *arg0);
void AudioScript_InitLayerFreelist(void);
u8 AudioScript_ScriptReadU8(u8 **arg0);
s16 AudioScript_ScriptReadS16(u8 **arg0);
u32 AudioScript_ScriptReadCompressedU16(u8 **arg0);
void AudioScript_SeqLayerProcessScript(AudioLayerUpdatePrefix *layer);
s32 AudioScript_SeqLayerProcessScriptStep2(void *arg0);
void AudioScript_SetChannelPriorities(u8 *arg0, u8 arg1);
u8 AudioScript_GetInstrument(u8 *channel, u8 program, u8 **out_instrument, u8 *adsr);
void AudioScript_SetInstrument(u8 *channel, u8 program);
void AudioScript_SequenceChannelSetVolume(void *arg0, u8 arg1);
void AudioScript_SequenceChannelProcessScript(SequenceChannel *channel);
void AudioScript_ProcessSequences(s32 update_index);
void AudioScript_SkipForwardSequence(void *arg0);
void AudioScript_ResetSequencePlayer(void *arg0);
void AudioScript_InitSequencePlayerChannels(s32 player_index);
void AudioScript_InitSequencePlayer(void *arg0);
void AudioScript_InitSequencePlayers(void);


void AudioScript_InitSequenceChannel(s32 arg0);
void AudioScript_SeqLayerDisable(AudioLayerDisablePrefix *layer);
void AudioScript_SeqLayerFree(void *arg0, s32 arg1);
void AudioScript_SequenceChannelDisable(s32 arg0);
void AudioScript_SequencePlayerDisableChannels(void *arg0, s32 arg1);
void AudioList_PushBack(void *arg0, void *arg1);
s32 AudioScript_SeqLayerProcessScriptStep5(SequenceLayer *layer, s32 sameSound);
s32 AudioScript_SeqLayerProcessScriptStep4(L340Layer *layer, s32 cmd);
s32 AudioScript_SeqLayerProcessScriptStep3(SequenceLayer *layer, s32 cmd);
void AudioScript_SequencePlayerProcessSequence(SequencePlayer *seq_player);

#endif // _LIBAUDIO_SEQPLAYER_H_
