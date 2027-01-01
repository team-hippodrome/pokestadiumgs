#ifndef _LIBAUDIO_SYNTHESIS_H_
#define _LIBAUDIO_SYNTHESIS_H_

#include "global.h"

typedef struct {
    u32 unk_0 : 1;
    u32 codec : 3;
    u32 medium : 2;
    u32 unk_bit26 : 1;
    u32 isRelocated : 1;
    u32 size : 24;
    u8 *sampleAddr;
    void *loop;
    void *book;
} ReverbSample; // size = 0x10

typedef struct {
    /* 0x00 */ s16 numSamplesAfterDownsampling;
    /* 0x02 */ s16 numSamples;
    /* 0x04 */ s16 *toDownsampleLeft;
    /* 0x08 */ s16 *toDownsampleRight;
    /* 0x0C */ s32 startPos;
    /* 0x10 */ s16 size;
    /* 0x12 */ s16 wrappedSize;
    /* 0x14 */ u16 loadResamplePitch;
    /* 0x16 */ u16 saveResamplePitch;
    /* 0x18 */ u16 saveResampleNumSamples;
} ReverbBufferEntry; // size = 0x1C

typedef struct {
    /* 0x000 */ u8 resampleFlags;
    /* 0x001 */ u8 useReverb;
    /* 0x002 */ u8 framesToIgnore;
    /* 0x003 */ u8 curFrame;
    /* 0x004 */ u8 downsampleRate;
    /* 0x005 */ s8 mixReverbIndex;
    /* 0x006 */ u16 delayNumSamples;
    /* 0x008 */ s16 mixReverbStrength;
    /* 0x00A */ s16 volume;
    /* 0x00C */ u16 decayRatio;
    /* 0x00E */ u16 downsamplePitch;
    /* 0x010 */ s16 leakRtl;
    /* 0x012 */ s16 leakLtr;
    /* 0x014 */ u16 subDelay;
    /* 0x016 */ s16 subVolume;
    /* 0x018 */ u8 resampleEffectOn;
    /* 0x019 */ s8 resampleEffectExtraSamples;
    /* 0x01A */ u16 resampleEffectLoadUnk;
    /* 0x01C */ u16 resampleEffectSaveUnk;
    /* 0x01E */ u8 delayNumSamplesAfterDownsampling;
    /* 0x01F */ u8 pad_01F[1];
    /* 0x020 */ s32 nextReverbBufPos;
    /* 0x024 */ s32 delayNumSamplesUnk;
    /* 0x028 */ s16 *leftReverbBuf;
    /* 0x02C */ s16 *rightReverbBuf;
    /* 0x030 */ s16 *leftLoadResampleBuf;
    /* 0x034 */ s16 *rightLoadResampleBuf;
    /* 0x038 */ s16 *leftSaveResampleBuf;
    /* 0x03C */ s16 *rightSaveResampleBuf;
    /* 0x040 */ ReverbBufferEntry bufEntry[2][5];
    /* 0x158 */ ReverbBufferEntry subBufEntry[2][5];
    /* 0x270 */ s16 *filterLeft;
    /* 0x274 */ s16 *filterRight;
    /* 0x278 */ s16 *filterLeftInit;
    /* 0x27C */ s16 *filterRightInit;
    /* 0x280 */ s16 *filterLeftState;
    /* 0x284 */ s16 *filterRightState;
    /* 0x288 */ ReverbSample *tunedSampleSample;
    /* 0x28C */ f32 tunedSampleTuning;
    /* 0x290 */ ReverbSample sample;
    /* 0x2A0 */ struct {
        u32 start;
        u32 loopEnd;
        u32 count;
        u32 sampleEnd;
    } loop;
    /* 0x2B0 */ u8 unk_2B0[0x2D0 - 0x2B0];
} SynthesisReverb; // size = 0x2D0

typedef struct unk_func_8000C6D8 {
    /* 0x0000 */ u8 pad_0000[0x25C8];
    /* 0x25C8 */ s32 unk_25C8;
    /* 0x25CC */ s32 unk_25CC;
    /* 0x25D0 */ u8 pad_25D0[1];
    /* 0x25D1 */ s8 unk_25D1;
} unk_func_8000C6D8;

typedef struct unk_func_8000C85C {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ s32 unk_04;
} unk_func_8000C85C;



typedef struct {
    /* 0x00 */ u8 *apu;
    /* 0x04 */ s32 active;
    /* 0x08 */ s32 mode;
    /* 0x0C */ u8 *unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 *unk_14;
} GbApuChannelSlot; // size = 0x18

typedef struct {
    /* 0x00 */ u32 start;
    /* 0x04 */ u32 loopEnd;
    /* 0x08 */ u32 count;
    /* 0x0C */ u32 sampleEnd;
    /* 0x10 */ s16 predictorState[16];
} AdpcmLoopGS;

typedef struct {
    /* 0x00 */ s32 order;
    /* 0x04 */ s32 numPredictors;
    /* 0x08 */ s16 codeBook[1];
} AdpcmBookGS;

typedef struct {
    /* 0x00 */ u32 unk_0 : 1;
    /* 0x00 */ u32 codec : 3;
    /* 0x00 */ u32 medium : 2;
    /* 0x00 */ u32 unk_bit26 : 1;
    /* 0x00 */ u32 isRelocated : 1;
    /* 0x01 */ u32 size : 24;
    /* 0x04 */ u8 *sampleAddr;
    /* 0x08 */ AdpcmLoopGS *loop;
    /* 0x0C */ AdpcmBookGS *book;
} SampleGS;

typedef struct {
    /* 0x00 */ SampleGS *sample;
    /* 0x04 */ f32 tuning;
} TunedSampleGS;

typedef struct {
    /* 0x00 */ struct {
        u8 enabled : 1;
        u8 needsInit : 1;
        u8 finished : 1;
        u8 unused : 1;
        u8 strongRight : 1;
        u8 strongLeft : 1;
        u8 strongReverbRight : 1;
        u8 strongReverbLeft : 1;
    } bitField0;
    /* 0x01 */ struct {
        u8 reverbIndex : 3;
        u8 bookOffset : 2;
        u8 isSyntheticWave : 1;
        u8 hasTwoParts : 1;
        u8 useHaasEffect : 1;
    } bitField1;
    /* 0x02 */ u8 gain;
    /* 0x03 */ u8 haasEffectLeftDelaySize;
    /* 0x04 */ u8 haasEffectRightDelaySize;
    /* 0x05 */ u8 targetReverbVol;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ u16 targetVolLeft;
    /* 0x0A */ u16 targetVolRight;
    /* 0x0C */ u16 frequencyFixedPoint;
    /* 0x0E */ u8 unk_0E[2];
    /* 0x10 */ TunedSampleGS *tunedSample;
    /* 0x14 */ s16 *filter;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 surroundEffectIndex;
    /* 0x1A */ u8 unk_1A[6];
} NoteSampleStateGS; // size = 0x20

typedef struct {
    /* 0x000 */ s16 adpcmState[16];
    /* 0x020 */ s16 finalResampleState[16];
    /* 0x040 */ s16 filterState[32];
} NoteSynthesisBuffersGS;

typedef struct {
    /* 0x00 */ u8 atLoopPoint : 1;
    /* 0x00 */ u8 stopLoop : 1;
    /* 0x01 */ u8 sampleDmaIndex;
    /* 0x02 */ u8 prevHaasEffectLeftDelaySize;
    /* 0x03 */ u8 prevHaasEffectRightDelaySize;
    /* 0x04 */ u8 curReverbVol;
    /* 0x05 */ u8 numParts;
    /* 0x06 */ u8 combFilterNeedsInit;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u16 samplePosFrac;
    /* 0x0C */ s32 samplePosInt;
    /* 0x10 */ NoteSynthesisBuffersGS *synthesisBuffers;
    /* 0x14 */ s16 curVolLeft;
    /* 0x16 */ s16 curVolRight;
} NoteSynthesisStateGS;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u8 status;
    /* 0x35 */ u8 unk_35[0x60 - 0x35];
    /* 0x60 */ struct {
        u32 unk_0 : 1;
    } unk_60;
    /* 0x64 */ u8 unk_64[0xAC - 0x64];
    /* 0xAC */ u8 unk_AC;
    /* 0xB0 */ s32 startSamplePos;
    /* 0xB4 */ u8 unk_B4[0xD0 - 0xB4];
    /* 0xD0 */ NoteSampleStateGS sampleState;
    /* 0xF0 */ u8 unk_F0[0x10];
} NoteGS; // size = 0x100

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u16 targetVolLeft;
    /* 0x0A */ u16 targetVolRight;
    /* 0x0C */ u8 unk_0C[0xD];
    /* 0x19 */ u8 surroundEffectIndex;
} NoteSampleStateSurround;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 curReverbVol;
    /* 0x05 */ u8 unk_05[5];
    /* 0x0A */ u16 surroundVolume;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ void *unk_10;
} NoteSynthesisStateSurround;

typedef struct {
    /* 0x00 */ struct {
        u8 unk_0 : 4;
        u8 strongRight : 1;
        u8 strongLeft : 1;
        u8 strongReverbRight : 1;
        u8 strongReverbLeft : 1;
    } bitField0;
    /* 0x01 */ struct {
        u8 unk_0 : 7;
        u8 useHaasEffect : 1;
    } bitField1;
    /* 0x02 */ u8 unk_02[3];
    /* 0x05 */ u8 targetReverbVol;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ u16 targetVolLeft;
    /* 0x0A */ u16 targetVolRight;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ void *unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 surroundEffectIndex;
    /* 0x1A */ u8 unk_1A[6];
} NoteSampleState; // size = 0x20

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 curReverbVol;
    /* 0x05 */ u8 unk_05[0x10 - 0x05];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ s16 curVolLeft;
    /* 0x16 */ s16 curVolRight;
} NoteSynthesisState;


/* Function prototypes */
void func_8000C6D8(void);
s32 func_8000C85C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8000D7B8_padding(void);
void AudioSynth_ClearBuffer(u8 *arg0, s32 arg1, s32 arg2);
void func_8000D8A0(void);
void func_8000D8A0_padding(void);
void func_8000D8A0_padding2(void);
void func_8000D8A0_padding3(void);
void func_8000D8A0_padding4(void);
void func_8000D8A0_padding5(void);
void func_8000D8A0_padding6(void);
void func_8000D90C(void);
void func_8000D90C_padding(void);
void func_8000D948(void);
void func_8000D948_padding(void);
void func_8000D948_padding2(void);
void func_8000D948_padding3(void);
void func_8000D9C0(void);
void AudioSynth_LoadBuffer(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8000D9F0(void);
void func_8000DA14(void);
void func_8000DA14_padding(void);
void func_8000DA14_padding2(void);
void AudioSynth_S8Dec(u8 *arg0, s32 arg1, s32 arg2);
void AudioSynth_HiLoGain(u32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void AudioSynth_Noop18(void);
void func_8000DAA8_padding(void);
void func_8000DAA8_padding2(void);
void func_8000DAA8_padding3(void);
void func_8000DAA8_padding4(void);
void func_8000DAA8_padding5(void);
void func_8000DAA8_padding6(void);
void func_8000DAA8_padding7(void);
void AudioSynth_LoadFilterBuffer(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void AudioSynth_LoadFilterSize(u8 *arg0, s32 arg1, s32 arg2);
void func_8000DEA0(void);


Acmd * AudioSynth_SaveResampledReverbSamplesImpl(Acmd *cmd, u16 dmem, u16 size, u32 start_addr);
Acmd * AudioSynth_LoadReverbSamplesImpl(Acmd *cmd, u16 dmem, u16 start_pos, s32 size, SynthesisReverb *reverb);
Acmd * AudioSynth_SaveReverbSamplesImpl(Acmd *cmd, u16 dmem, u16 start_pos, s32 size, SynthesisReverb *reverb);
Acmd * AudioSynth_ProcessSamples(s16 *ai_buf, s32 num_samples_per_update, Acmd *cmd, s32 update_index);
Acmd * AudioSynth_ProcessSample(u32 noteIndex, NoteSampleStateGS *sampleState, NoteSynthesisStateGS *synthState, s16 *aiBuf, s32 numSamplesPerUpdate, Acmd *cmd, s32 updateIndex);

#endif // _LIBAUDIO_SYNTHESIS_H_
