#ifndef _LIBAUDIO_LOAD_H_
#define _LIBAUDIO_LOAD_H_

#include "global.h"
#include "libaudio/audio_context.h"
// Audio-frame DMA request queued by func_80013A40 and started by func_80013A8C.
typedef struct AudioFrameDmaReq {
    /* 0x00 */ u32 devAddr;
    /* 0x04 */ u8 *ramAddr;
    /* 0x08 */ u32 size;
    /* 0x0C */ s32 medium;
} AudioFrameDmaReq; // size = 0x10

extern AudioFrameDmaReq D_800D13B8[64];


typedef struct { u32 unk_7 : 1; u32 unk_6 : 1; u32 unk_0 : 6; } unk_func_80014AA8;

typedef struct AudioHeapInitSizes {
    /* 0x0 */ s32 heapSize;
    /* 0x4 */ s32 initPoolSize;
    /* 0x8 */ s32 permanentPoolSize;
} AudioHeapInitSizes; // size = 0xC

typedef struct F15E6CEntry { u32 flags; s32 address; u32 unk8; u32 unkC; } F15E6CEntry;

typedef struct F15E6CSlot { u8 type; u8 id; s16 index; s32 field4; s32 source; s32 buffer; s32 current; s32 state; u32 size; u8 *status; F15E6CEntry data; u8 padding[0x34]; } F15E6CSlot;

typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; } unk_func_800160D4;

typedef struct { u8 unknown[2]; s16 unknown_02; } BackgroundCopyHeader;

typedef struct TunedSample {
    /* 0x00 */ Sample *sample;
    /* 0x04 */ f32 tuning;
} TunedSample; // size = 0x8

typedef struct Instrument {
    /* 0x00 */ u8 isRelocated;
    /* 0x01 */ u8 normalRangeLo;
    /* 0x02 */ u8 normalRangeHi;
    /* 0x03 */ u8 adsrDecayIndex;
    /* 0x04 */ void *envelope;
    /* 0x08 */ TunedSample lowPitchTunedSample;
    /* 0x10 */ TunedSample normalPitchTunedSample;
    /* 0x18 */ TunedSample highPitchTunedSample;
} Instrument; // size = 0x20

typedef struct Drum {
    /* 0x00 */ u8 adsrDecayIndex;
    /* 0x01 */ u8 pan;
    /* 0x02 */ u8 isRelocated;
    /* 0x04 */ TunedSample tunedSample;
    /* 0x0C */ void *envelope;
} Drum; // size = 0x10

typedef struct SoundEffect {
    /* 0x00 */ TunedSample tunedSample;
} SoundEffect; // size = 0x8


/* Function prototypes */
void func_80013A8C(void);
void AudioLoad_DecreaseSampleDmaTtls(void);
void * AudioLoad_DmaSampleData(u32 devAddr, u32 size, s32 arg2, u8 *dmaIndexRef, s32 medium);
void AudioLoad_InitSampleDmaBuffers(s32 numNotes);
s32 AudioLoad_IsFontLoadComplete(s32 arg0);
s32 AudioLoad_IsSeqLoadComplete(s32 arg0);
s32 AudioLoad_IsSampleLoadComplete(s32 arg0);
void AudioLoad_SetSampleFontLoadStatus(s32 arg0, s32 arg1);
void AudioLoad_InitTable(void *arg0, s32 arg1, u16 arg2);
void AudioLoad_SyncLoadSeqParts(s32 arg0, s32 arg1, s32 arg2, OSMesgQueue *arg3);
s32 AudioLoad_SyncLoadInstrument(s32 arg0, s32 arg1, s32 arg2);
void AudioLoad_AsyncLoadSeq(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void AudioLoad_AsyncLoadSampleBank(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void AudioLoad_AsyncLoadFont(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void AudioLoad_DiscardSeqFonts(s32 arg0);
void func_800149A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 AudioLoad_SyncInitSeqPlayer(s32 arg0, s32 arg1, s32 arg2);
s32 AudioLoad_SyncInitSeqPlayerSkipTicks(s32 arg0, s32 arg1, s32 arg2);
void AudioLoad_RelocateFont(s32 arg0, u32 *arg1, SampleBankRelocInfo *arg2);
void AudioLoad_Unused1(void);
void AudioLoad_SyncLoadSimple(s32 arg0, s32 arg1);
void AudioLoad_ProcessLoads(s32 arg0);
void AudioLoad_Init(void *heap, s32 heapSize);
s32 AudioLoad_SlowLoadSample(s32 arg0, s32 arg1, u8 *arg2);
s32 AudioLoad_GetFontSample(s32 arg0, s32 arg1);
void func_8001603C_padding(void);
void AudioLoad_FinishSlowLoad(u8 *arg0);
s32 AudioLoad_SlowLoadSeq(s32 seqId, u8 *ramAddr, s8 *isDone);
void AudioLoad_InitAsyncLoads(void);
void AudioLoad_ProcessAsyncLoadUnkMedium(BackgroundCopyRequest *asyncLoad, s32 resetStatus);
void AudioLoad_FinishAsyncLoad(u8 *async_load);
void AudioLoad_ProcessAsyncLoad(BackgroundCopyRequest *job, s32 stop_after_receive);
s32 AudioLoad_AddToSampleSet(void *arg0, s32 arg1, void **arg2);
s32 AudioLoad_GetSamplesForFont(s32 arg0, void **arg1);
void AudioLoad_AddUsedSample(void *arg0);
void AudioLoad_LoadPermanentSamples(void);
void AudioLoad_Unused3(void);
void func_800179B4_padding(void);
void func_800179B4_padding2(void);
void AudioLoad_ScriptLoad(s32 arg0, s32 arg1, s8 *arg2);
void AudioLoad_ProcessScriptLoads(void);


s32 func_80013A40(u32 devAddr, u8 *ramAddr, u32 size, s32 medium);
void AudioLoad_SetFontLoadStatus(s32 arg0, s32 arg1);
void AudioLoad_SetSeqLoadStatus(s32 arg0, s32 arg1);
void AudioLoad_SetSampleFontLoadStatusAndApplyCaches(s32 arg0, s32 arg1);
s32 AudioLoad_SyncLoadSeqFonts(s32 arg0, void *arg1);
s32 AudioLoad_SyncLoadSample(Sample *arg0, s32 arg1);
void AudioLoad_AsyncLoad(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void AudioLoad_DiscardFont(s32 arg0);
s32 AudioLoad_SyncInitSeqPlayerInternal(s32 arg0, s32 arg1, s32 arg2);
s32 AudioLoad_SyncLoadSeq(s32 arg0);
s32 AudioLoad_GetSampleBank(s32 arg0, s32 arg1);
s32 AudioLoad_TrySyncLoadSampleBank(s32 arg0, s32 arg1, s32 arg2);
s32 AudioLoad_SyncLoadFont(s32 arg0);
s32 AudioLoad_SyncLoad(s32 arg0, s32 arg1, void *arg2);
s32 AudioLoad_GetRealTableIndex(s32 arg0, s32 arg1);
s32 AudioLoad_SearchCaches(s32 arg0, s32 arg1);
s32 AudioLoad_GetLoadTable(s32 arg0);
void AudioLoad_SyncDma(u32 arg0, u8 *arg1, u32 arg2, s32 arg3);
void AudioLoad_SyncDmaUnkMedium(s32 a0, s32 a1, s32 a2, s32 a3);
s32 AudioLoad_Dma(void *arg0, s32 priority, s32 direction, s32 devAddr, s32 ramAddr, s32 size, void *reqQueue, s32 medium, void *dmaFuncType);
s32 AudioLoad_AsyncLoadInner(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void AudioLoad_InitSoundFont(s32 fontId);
void AudioLoad_ProcessSlowLoads(s32 arg0);
void * AudioLoad_StartAsyncLoadUnkMedium(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void * AudioLoad_StartAsyncLoad(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void AudioLoad_ProcessAsyncLoads(s32 resetStatus);
void AudioLoad_AsyncDma(u8 *arg0, s32 arg1);
void AudioLoad_AsyncDmaRamUnloaded(BackgroundCopyRequest *arg0, s32 arg1);
void AudioLoad_AsyncDmaUnkMedium(s32 a0, s32 a1, s32 a2, s32 a3);
void AudioLoad_RelocateFontAndPreloadSamples(s32 fontId, s32 fontData, SampleBankRelocInfo *sampleBankReloc, s32 isAsync);
s32 AudioLoad_ProcessSamplePreloads(s32 resetStatus);
void AudioLoad_PreloadSamplesForFont(s32 fontId, s32 async, SampleBankRelocInfo *sampleBankReloc);

#endif
