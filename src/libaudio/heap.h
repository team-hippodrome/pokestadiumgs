#ifndef _LIBAUDIO_HEAP_H_
#define _LIBAUDIO_HEAP_H_

#include "global.h"
#include "libaudio/audio_context.h"

/* Reverb configuration record passed to AudioHeap_InitReverb; layout matches
 * Majora's Mask ReverbSettings. */
typedef struct {
    /* 0x00 */ u8 downsampleRate;
    /* 0x02 */ u16 delayNumSamples;
    /* 0x04 */ u16 decayRatio;
    /* 0x06 */ u16 subDelay;
    /* 0x08 */ u16 subVolume;
    /* 0x0A */ u16 volume;
    /* 0x0C */ u16 leakRtl;
    /* 0x0E */ u16 leakLtr;
    /* 0x10 */ s8 mixReverbIndex;
    /* 0x12 */ u16 mixReverbStrength;
    /* 0x14 */ s16 lowPassFilterCutoffLeft;
    /* 0x16 */ s16 lowPassFilterCutoffRight;
} ReverbSettings; // size = 0x18

/* Bit 4 of a note's ADSR action byte (note + 0x60) requests release. */
typedef struct {
    u8 unk_0 : 3;
    u8 release : 1;
} AdsrActionBits;

/* Leading flag bits of a SequenceLayer: bit 7 = enabled, bit 6 = finished. */
typedef struct {
    u8 enabled : 1;
    u8 finished : 1;
} SeqLayerFlags;

/* Bit 31 enabled flag shared by sequence player records and note sample state (note + 0xD0). */
typedef struct {
    u32 enabled : 1;
} AudioEnabledBit;

/* Full ADSR action byte at note + 0x60; status 0 means disabled. */
typedef struct {
    u8 unused : 1;
    u8 hang : 1;
    u8 decay : 1;
    u8 release : 1;
    u8 status : 4;
} AdsrActionStatus;

/* Per-scene audio engine preset read from gAudioSpecs (0x80094658) by AudioHeap_ResetLoad. */
typedef struct {
    /* 0x00 */ u32 samplingFrequency;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 numNotes;
    /* 0x06 */ u8 numSequencePlayers;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 numReverbs;
    /* 0x0C */ ReverbSettings* reverbSettings;
    /* 0x10 */ u16 sampleDmaBufSize1;
    /* 0x12 */ u16 sampleDmaBufSize2;
    /* 0x14 */ u16 unk_14;
    /* 0x18 */ u32 persistentSeqCacheSize;
    /* 0x1C */ u32 persistentFontCacheSize;
    /* 0x20 */ u32 persistentSampleBankCacheSize;
    /* 0x24 */ u32 temporarySeqCacheSize;
    /* 0x28 */ u32 temporaryFontCacheSize;
    /* 0x2C */ u32 temporarySampleBankCacheSize;
    /* 0x30 */ s32 persistentSampleCacheSize;
    /* 0x34 */ s32 temporarySampleCacheSize;
} AudioSpec; // size = 0x38

/* Sample byte length stored in bits 23-0 of a Sample header's first word. */
typedef struct {
    u32 unk_0 : 8;
    u32 size : 24;
} AudioSampleSize;

/* Sample header subset read/updated when relocating samples between ROM and cache. */
typedef struct {
    u32 unk_0 : 4;
    u32 medium : 2;
    u32 unk_6 : 26;
    u8* sampleAddr;
} AudioSampleHeader;

/* Byte-range relocation descriptor passed to AudioHeap_ChangeStorage. */
typedef struct {
    u32 oldAddr;
    u32 newAddr;
    u32 size;
    u8 newMedium;
} AudioStorageChange;

/* Partial view of a 0x100-byte synthesis note in gAudioContext.notes. */
typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ SeqLayerFlags* layer;
    /* 0x48 */ u8 pad_48[0x18];
    /* 0x60 */ AdsrActionStatus adsrAction;
    /* 0x61 */ u8 pad_61[0x0B];
    /* 0x6C */ f32 adsrFadeOutVel;
    /* 0x70 */ u8 pad_70[0x60];
    /* 0xD0 */ AudioEnabledBit sampleState;
    /* 0xD4 */ u8 pad_D4[0x2C];
} AudioNote; // size = 0x100

/* Partial view of a note's playback state (note + 0x30) for fade-out velocity writes. */
typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ f32 adsrFadeOutVel;
} AudioNotePlaybackState;

/* Four consecutive 16-bit FIR filter taps (8 bytes) used by AudioHeap_ClearFilter. */
typedef struct {
    /* 0x00 */ s16 tap0;
    /* 0x02 */ s16 tap1;
    /* 0x04 */ s16 tap2;
    /* 0x06 */ s16 tap3;
} AudioFilterQuad; // size = 0x08

/* Sample-pointer view of an Instrument record (low, normal, and high pitch ranges). */
typedef struct {
    /* 0x00 */ u8 pad_00[0x08];
    /* 0x08 */ void* lowPitchSample;
    /* 0x0C */ u8 pad_0C[0x04];
    /* 0x10 */ void* normalPitchSample;
    /* 0x14 */ u8 pad_14[0x04];
    /* 0x18 */ void* highPitchSample;
} InstrumentSampleView;

/* Sample-pointer view of a Drum record. */
typedef struct {
    /* 0x00 */ u8 pad_00[0x04];
    /* 0x04 */ void* sample;
} DrumSampleView;

/* Sample-pointer view of a SoundEffect record. */
typedef struct {
    /* 0x00 */ void* sample;
} SfxSampleView;

/* Leading flag byte and sample pointer of a Sample header; matches the byte mask
 * used in AudioHeap_UnapplySampleCache. */
typedef struct {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 pad_01[3];
    /* 0x04 */ u8* sampleAddr;
} SampleFlagsView;

/* Function prototypes */
void AudioHeap_InitAdsrDecayTable(void);
void AudioHeap_ResetLoadStatus(void);
void AudioHeap_DiscardFont(s32 font_id);
void AudioHeap_ReleaseNotesForFont(s32 font_id);
void AudioHeap_DiscardSequence(s32 seq_id);
s32 AudioHeap_AllocZeroedAttemptExternal(void* pool, s32 size);
s32 AudioHeap_AllocAttemptExternal(void* pool, s32 size);
s32 AudioHeap_AllocDmaMemory(void* pool, s32 size);
s32 AudioHeap_AllocDmaMemoryZeroed(void* pool, s32 size);
s32 AudioHeap_TestAlloc(AudioAllocPool* pool, s32 size);
void AudioHeap_InitPool(u8* pool, s32 start_addr, s32 size);
void AudioHeap_InitPersistentCache(u8* persistent);
void AudioHeap_ResetPool(u8* pool);
void AudioHeap_PopPersistentCache(s32 table_type);
void AudioHeap_InitMainPool(s32 init_pool_size);
void AudioHeap_InitSessionPool(void* split);
void AudioHeap_InitCachePool(void* split);
void AudioHeap_InitPersistentPoolsAndCaches(void* split);
void AudioHeap_InitTemporaryPoolsAndCaches(void* split);
void* AudioHeap_AllocCached(s32 table_type, s32 size, s32 cache, s32 id);
s32 AudioHeap_SearchCaches(s32 table_type, s32 cache, s32 id);
void AudioHeap_CalcTwoPoleFilter(f32 p, f32 q, u16* out);
void AudioHeap_ClearFilter(void* filter);
void AudioHeap_LoadLowPassFilter(s16* filter, s32 cutoff);
void AudioHeap_LoadHighPassFilter(s16* filter, s32 cutoff);
void AudioHeap_LoadFilter(s16* filter, s32 low_pass_cutoff, s32 high_pass_cutoff);
void AudioHeap_UpdateReverb(u8* reverb);
void AudioHeap_UpdateReverbs(void);
s32 AudioHeap_ResetStep(void);
void AudioHeap_ResetLoad(void);
s32 AudioHeap_SearchPermanentCache(s32 table_type, s32 id);
s32 AudioHeap_AllocPermanent(s32 table_type, s32 id, s32 size);
s32 AudioHeap_AllocSampleCache(s32 size, s32 sample_bank_id, s32 sample_addr, s8 medium, s32 cache);
void AudioHeap_InitSampleCaches(s32 persistent_size, s32 temporary_size);
void AudioHeap_DiscardSampleCacheEntry(u8* entry);
void AudioHeap_UnapplySampleCache(u8* entry, u8* sample);
void AudioHeap_DiscardSampleCacheForFont(u8* entry, s32 sample_bank_id1, s32 sample_bank_id2, s32 font_id);
void AudioHeap_DiscardSampleCaches(void);
void AudioHeap_ChangeStorage(AudioStorageChange* change, AudioSampleHeader* sample);
void AudioHeap_ApplySampleBankCache(s32 sample_bank_id);
void AudioHeap_ApplySampleBankCacheInternal(s32 apply, s32 sample_bank_id);
void AudioHeap_DiscardSampleBanks(void);
void AudioHeap_SetReverbData(s32 reverb_index, u32 data_type, s32 data, s32 is_first_init);
void AudioHeap_InitReverb(s32 reverb_index, ReverbSettings* settings, s32 is_first_init);

#endif // _LIBAUDIO_HEAP_H_
