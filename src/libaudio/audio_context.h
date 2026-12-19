#ifndef AUDIO_CONTEXT_H
#define AUDIO_CONTEXT_H

#include "global.h"
#include "libaudio/synthesis.h"

// Sound font header, 0x14 bytes per font; AudioLoad_InitSoundFont fills the counts and bank IDs from the
// font table at D_8011BE90 + 0x2BC4, and AudioLoad_RelocateFont stores the relocated list pointers.
// Field names follow the Majora's Mask SoundFont struct.
typedef struct SoundFont {
    /* 0x00 */ u8 numInstruments;
    /* 0x01 */ u8 numDrums;
    /* 0x02 */ u8 sampleBankId1;
    /* 0x03 */ u8 sampleBankId2;
    /* 0x04 */ u16 numSfx;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ void **instruments;
    /* 0x0C */ void **drums;
    /* 0x10 */ void *soundEffects;
} SoundFont; // size = 0x14

// Sample header; AudioLoad_SyncLoadSample loads samples by it and AudioLoad_RelocateSample relocates its pointers.
// Bit positions are read from those functions' masks; names follow the Majora's Mask Sample struct.
typedef struct Sample {
    /* 0x00 */ u32 unk_0 : 1;
    /* 0x00 */ u32 codec : 3;
    /* 0x00 */ u32 medium : 2;
    /* 0x00 */ u32 unk_bit26 : 1;
    /* 0x00 */ u32 isRelocated : 1;
    /* 0x01 */ u32 size : 24;
    /* 0x04 */ u8 *sampleAddr;
    /* 0x08 */ void *loop;
    /* 0x0C */ void *book;
} Sample; // size = 0x10

// Audio table entry, 0x10 bytes each, following a 0x10-byte table header. AudioLoad_InitSoundFont
// reads the font table's entries; field names follow the Majora's Mask AudioTableEntry struct.
typedef struct AudioTableEntry {
    /* 0x00 */ u32 romAddr;
    /* 0x04 */ u32 size;
    /* 0x08 */ s8 medium;
    /* 0x09 */ s8 cachePolicy;
    /* 0x0A */ s16 shortData1;
    /* 0x0C */ s16 shortData2;
    /* 0x0E */ s16 shortData3;
} AudioTableEntry; // size = 0x10

// Audio table: a 0x10-byte header followed by AudioTableEntry records. AudioLoad_SyncLoadSample reads
// unkMediumParam from the sample bank table at D_8011EA58; names follow Majora's Mask AudioTable.
typedef struct AudioTable {
    /* 0x00 */ s16 numEntries;
    /* 0x02 */ s16 unkMediumParam;
    /* 0x04 */ u32 romAddr;
    /* 0x08 */ u8 pad[8];
    /* 0x10 */ AudioTableEntry entries[1];
} AudioTable;

// Sample bank IDs, base addresses and media for one font; AudioLoad_SyncLoadFont and AudioLoad_FinishAsyncLoad
// fill it and pass it to AudioLoad_RelocateFontAndPreloadSamples, which relocates the font's samples against it.
// Field names follow the Majora's Mask SampleBankRelocInfo struct.
typedef struct SampleBankRelocInfo {
    /* 0x00 */ s32 sampleBankId1;
    /* 0x04 */ s32 sampleBankId2;
    /* 0x08 */ s32 baseAddr1;
    /* 0x0C */ s32 baseAddr2;
    /* 0x10 */ s32 medium1;
    /* 0x14 */ s32 medium2;
} SampleBankRelocInfo; // size = 0x18

// Sample preload request; a stack of them starts at D_8011BE90 + 0xAB8 and the stack top
// count is at D_8011BE90 + 0x14BC. Field names follow the Majora's Mask AudioPreloadReq struct.
typedef struct AudioPreloadReq {
    /* 0x00 */ u32 endAndMediumKey;
    /* 0x04 */ Sample *sample;
    /* 0x08 */ u8 *ramAddr;
    /* 0x0C */ u32 encodedInfo;
    /* 0x10 */ s32 isFree;
} AudioPreloadReq; // size = 0x14


typedef struct SampleDma {
    /* 0x00 */ u8 *ramAddr;
    /* 0x04 */ u32 devAddr;
    /* 0x08 */ u16 sizeUnused;
    /* 0x0A */ u16 size;
    /* 0x0C */ u8 unused;
    /* 0x0D */ u8 reuseIndex;
    /* 0x0E */ u8 ttl;
} SampleDma; // size = 0x10

// Leading part of a sequence player (the full layout is in src/libaudio/seqplayer.c).
typedef struct SequencePlayerHead {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 pad_02[0x02];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 pad_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x02];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u8 pad_16[0x02];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 pad_28[0x04];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 pad_30[0x04];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 *channels[16];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 pad_7C[0x14];
    /* 0x90 */ u8 unk_90;
    /* 0x91 */ u8 pad_91[0x4B];
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ u8 pad_E0[0x78];
    /* 0x158 */ s8 unk_158[8];
} SequencePlayerHead; // size = 0x160

typedef struct AudioSlowLoad {
    /* 0x00 */ u8 medium;
    /* 0x01 */ u8 seqOrFontId;
    /* 0x02 */ u16 instId;
    /* 0x04 */ s32 unkMediumParam;
    /* 0x08 */ s32 curDevAddr;
    /* 0x0C */ u8 *curRamAddr;
    /* 0x10 */ u8 *ramAddr;
    /* 0x14 */ s32 status;
    /* 0x18 */ s32 bytesRemaining;
    /* 0x1C */ s8 *isDone;
    /* 0x20 */ u32 sampleBits;
    /* 0x24 */ u8 *sampleAddr;
    /* 0x28 */ u8 pad_28[0x08];
    /* 0x30 */ OSMesgQueue unk_30;
    /* 0x48 */ OSMesg unk_48;
    /* 0x4C */ OSIoMesg unk_4C;
} AudioSlowLoad; // size = 0x64

typedef struct unk_func_80015AB8 {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 pad_38[0x18];
} unk_func_80015AB8; // size = 0x50

typedef struct unk_func_80014900_entry {
    /* 0x00 */ u8 pad_00[0x0A];
    /* 0x0A */ s16 unk_0A;
} unk_func_80014900_entry; // size = 0x0C

typedef struct unk_func_80014900 {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u8 pad_04[0x10];
    /* 0x14 */ unk_func_80014900_entry unk_14[16];
    /* 0xD4 */ s32 unk_D4;
    /* 0xD8 */ u8 pad_D8[0x10];
    /* 0xE8 */ unk_func_80014900_entry unk_E8[2];
} unk_func_80014900; // size = 0x100

typedef struct AudioCacheEntry {
    /* 0x00 */ u8 *addr;
    /* 0x04 */ u32 size;
    /* 0x08 */ s16 tableType;
    /* 0x0A */ s16 id;
} AudioCacheEntry; // size = 0x0C

// Audio thread command queued by AudioThread_QueueCmd: opcode, three argument bytes and a data word.
// AudioThread_ProcessChannelCmd reads channel commands through it.
typedef struct AudioCmd {
    /* 0x0 */ u8 op;
    /* 0x1 */ u8 arg0;
    /* 0x2 */ u8 arg1;
    /* 0x3 */ u8 arg2;
    union {
        /* 0x4 */ f32 asFloat;
        /* 0x4 */ s32 asInt;
        /* 0x4 */ u16 asUShort;
        /* 0x4 */ s8 asSbyte;
        /* 0x4 */ u8 asUbyte;
        /* 0x4 */ void *asPtr;
    } data;
} AudioCmd; // size = 0x8

// The audio context (Ocarina of Time / Majora's Mask gAudioContext), shared by every audio
// source file. Names follow Majora's Mask where the layout matches; unknown ranges are unk_/pad_.
// linker_scripts/us/aliases.ld defines gAudioContext at 0x8011BE90.
// Initialized by AudioLoad_StartAsyncLoad; queue and I/O request begin at 0x24 and 0x40.
typedef struct BackgroundCopyRequest {
    s8 active, delay, copy_type; u8 unknown_03;
    s32 destination_base, source, destination;
    s32 remaining;
    s32 chunk_size;
    u32 unknown_18, completion_message;
    OSMesgQueue *completion_queue;
    OSMesgQueue queue;
    OSMesg message;
    OSIoMesg request;
} BackgroundCopyRequest;

typedef struct {
    /* 0x00 */ u32 wantSeq;
    /* 0x04 */ u32 wantFont;
    /* 0x08 */ u32 wantSample;
    /* 0x0C */ u32 wantCustom;
} AudioSessionPoolSplit; // size = 0x10

typedef struct {
    /* 0x00 */ u32 persistentCommonPoolSize;
    /* 0x04 */ u32 temporaryCommonPoolSize;
} AudioCachePoolSplit; // size = 0x8

typedef struct {
    /* 0x00 */ u32 seqCacheSize;
    /* 0x04 */ u32 fontCacheSize;
    /* 0x08 */ u32 sampleBankCacheSize;
} AudioCommonPoolSplit; // size = 0xC

typedef struct {
    u8 *startAddr;
    u8 *curAddr;
    s32 size;
    s32 numEntries;
} AudioAllocPool;

typedef struct {
    u32 numEntries;
    AudioAllocPool pool;
    AudioCacheEntry entries[16];
} AudioPersistentCache;

typedef struct {
    u32 nextSide;
    AudioAllocPool pool;
    AudioCacheEntry entries[2];
} AudioTemporaryCache;

typedef struct {
    AudioPersistentCache persistent;
    AudioTemporaryCache temporary;
} AudioCache;

typedef struct {
    /* 0x00 */ s8 inUse;
    /* 0x01 */ s8 origMedium;
    /* 0x02 */ u8 sampleBankId;
    /* 0x03 */ u8 pad03[5];
    /* 0x08 */ u8 *allocatedAddr;
    /* 0x0C */ void *sampleAddr;
    /* 0x10 */ u32 size;
} SampleCacheEntry; // size = 0x14

typedef struct {
    /* 0x00 */ AudioAllocPool pool;
    /* 0x10 */ SampleCacheEntry entries[1];
    /* 0x24 */ s32 numEntries;
} AudioSampleCache; // size = 0x28

typedef struct AudioContext {
    /* 0x0000 */ s8 unk_0000;
    /* 0x0001 */ s8 numSynthesisReverbs;
    /* 0x0002 */ u16 unk_0002;
    /* 0x0004 */ u16 unk_0004;
    /* 0x0006 */ u8 unk_0006[0x10 - 6];
    /* 0x0010 */ s32 unk_0010;
    /* 0x0014 */ u8 *sampleStateList;
    /* 0x0018 */ SynthesisReverb synthesisReverbs[3];
    /* 0x0888 */ u8 unk_0888[0x8B8 - 0x888];
    /* 0x08B8 */ Sample *usedSamples[128];
    /* 0x0AB8 */ AudioPreloadReq preloadSampleStack[128];
    /* 0x14B8 */ s32 numUsedSamples;
    /* 0x14BC */ s32 preloadSampleStackTop;
    /* 0x14C0 */ BackgroundCopyRequest asyncLoads[32];
    /* 0x1FC0 */ OSMesgQueue asyncLoadUnkMediumQueue;
    /* 0x1FD8 */ u8 unk_1FD8[0x2058 - 0x1FD8];
    /* 0x2058 */ BackgroundCopyRequest *curUnkMediumLoad;
    /* 0x205C */ s32 slowLoadPos;
    /* 0x2060 */ AudioSlowLoad slowLoads[2];
    /* 0x2128 */ OSPiHandle *unk_2128;
    /* 0x212C */ OSPiHandle *unk_212C;
    /* 0x2130 */ u8 unk_2130[0x21C8 - 0x2130];
    /* 0x21C8 */ OSMesgQueue preloadSampleQueue;
    /* 0x21E0 */ u8 unk_21E0[0x2260 - 0x21E0];
    /* 0x2260 */ OSMesgQueue unk_2260;
    /* 0x2278 */ u8 unk_2278[0x29AC - 0x2278];
    /* 0x29AC */ SampleDma *sampleDmas;
    /* 0x29B0 */ u32 sampleDmaCount;
    /* 0x29B4 */ u32 sampleDmaListSize1;
    /* 0x29B8 */ u32 unk_29B8;
    /* 0x29BC */ u8 sampleDmaReuseQueue1[0x100];
    /* 0x2ABC */ u8 sampleDmaReuseQueue2[0x100];
    /* 0x2BBC */ u8 sampleDmaReuseQueue1RdPos;
    /* 0x2BBD */ u8 sampleDmaReuseQueue2RdPos;
    /* 0x2BBE */ u8 sampleDmaReuseQueue1WrPos;
    /* 0x2BBF */ u8 sampleDmaReuseQueue2WrPos;
    /* 0x2BC0 */ AudioTable *sequenceTable;
    /* 0x2BC4 */ AudioTable *soundFontTable;
    /* 0x2BC8 */ AudioTable *sampleBankTable;
    /* 0x2BCC */ u8 unk_2BCC[4];
    /* 0x2BD0 */ u8 *sequenceFontTable;
    /* 0x2BD4 */ u16 numSequences;
    /* 0x2BD8 */ SoundFont *soundFonts;
    /* 0x2BDC */ s16 specUnk4;
    /* 0x2BDE */ u16 samplingFrequency;
    /* 0x2BE0 */ u16 aiFrequency;
    /* 0x2BE2 */ s16 samplesPerFrameTarget;
    /* 0x2BE4 */ s16 maxAiBufferLength;
    /* 0x2BE6 */ s16 minAiBufferLength;
    /* 0x2BE8 */ s16 updatesPerFrame;
    /* 0x2BEA */ s16 samplesPerUpdate;
    /* 0x2BEC */ s16 samplesPerUpdateMax;
    /* 0x2BEE */ s16 samplesPerUpdateMin;
    /* 0x2BF0 */ s16 numSequencePlayers;
    /* 0x2BF2 */ u8 unk_2BF2[0x2BF4 - 0x2BF2];
    /* 0x2BF4 */ f32 resampleRate;
    /* 0x2BF8 */ f32 updatesPerFrameInv;
    /* 0x2BFC */ f32 updatesPerFrameInvScaled;
    /* 0x2C00 */ f32 updatesPerFrameScaled;
    /* 0x2C04 */ f32 unk_2C04;
    /* 0x2C08 */ s32 sampleDmaBufSize1;
    /* 0x2C0C */ s32 sampleDmaBufSize2;
    /* 0x2C10 */ u8 unk_2C10[0x2C20 - 0x2C10];
    /* 0x2C20 */ s32 sampleDmaBufSize;
    /* 0x2C24 */ s32 maxAudioCmds;
    /* 0x2C28 */ s32 numNotes;
    /* 0x2C2C */ s16 maxTempoMultiplicative;
    /* 0x2C2E */ s8 unk_2C2E;
    /* 0x2C2F */ u8 pad_2C2F[1];
    /* 0x2C30 */ s32 totalTaskCount;
    /* 0x2C34 */ s32 curAudioFrameDmaCount;
    /* 0x2C38 */ s32 unk_2C38;
    /* 0x2C3C */ s32 curAiBufferIndex;
    /* 0x2C40 */ s32 abiCmdBufs[2];
    /* 0x2C48 */ s32 unk_2C48;
    /* 0x2C4C */ void *unk_2C4C;
    /* 0x2C50 */ unk_func_80015AB8 unk_2C50[2];
    /* 0x2CF0 */ f32 unk_2CF0;
    /* 0x2CF4 */ s32 refreshRate;
    /* 0x2CF8 */ s16 *aiBuffers[3];
    /* 0x2D04 */ s16 numSamplesPerFrame[3];
    /* 0x2D0A */ u8 pad_2D0A[0x2];
    /* 0x2D0C */ s32 audioRandom;
    /* 0x2D10 */ s32 unk_2D10;
    /* 0x2D14 */ u32 resetTimer;
    /* 0x2D18 */ void *unk_2D18[4];
    /* 0x2D28 */ u8 unk_2D28;
    /* 0x2D29 */ u8 pad_2D29[3];
    /* 0x2D2C */ s32 numAbiCmdsMax;
    /* 0x2D30 */ s32 sessionPoolStartAddr;
    /* 0x2D34 */ s32 sessionPoolCurAddr;
    /* 0x2D38 */ s32 audioSessionPoolSize;
    /* 0x2D3C */ s32 unk_2D3C;
    /* 0x2D40 */ s32 externalPoolStartAddr;
    /* 0x2D44 */ s32 externalPoolCurAddr;
    /* 0x2D48 */ u8 pad_2D48[0x2D90 - 0x2D48];
    /* 0x2D90 */ s32 cachePoolStartAddr;
    /* 0x2D94 */ s32 cachePoolCurAddr;
    /* 0x2D98 */ u8 pad_2D98[0x08];
    /* 0x2DA0 */ s32 persistentCommonPoolStartAddr;
    /* 0x2DA4 */ s32 persistentCommonPoolCurAddr;
    /* 0x2DA8 */ u8 pad_2DA8[0x08];
    /* 0x2DB0 */ s32 temporaryCommonPoolStartAddr;
    /* 0x2DB4 */ s32 temporaryCommonPoolCurAddr;
    /* 0x2DB8 */ u8 pad_2DB8[0x2ED0 - 0x2DB8];
    /* 0x2ED0 */ unk_func_80014900 unk_2ED0;
    /* 0x2FD0 */ u8 pad_2FD0[0x2FE0 - 0x2FD0];
    /* 0x2FE0 */ AudioCache sampleBankCache;
    /* 0x30E0 */ u8 pad_30E0[0x30FC - 0x30E0];
    /* 0x30FC */ s32 numPermanentEntries;
    /* 0x3100 */ AudioCacheEntry permanentEntries[32];
    /* 0x3280 */ AudioSampleCache persistentSampleCache;
    /* 0x32A8 */ AudioSampleCache temporarySampleCache;
    /* 0x32D0 */ AudioSessionPoolSplit sessionPoolSplit;
    /* 0x32E0 */ AudioCachePoolSplit cachePoolSplit;
    /* 0x32E8 */ AudioCommonPoolSplit persistentCommonPoolSplit;
    /* 0x32F4 */ AudioCommonPoolSplit temporaryCommonPoolSplit;
    /* 0x3300 */ u8 sampleBankLoadStatus[100];
    /* 0x3364 */ u8 fontLoadStatus[100];
    /* 0x33C8 */ u8 seqLoadStatus[140];
    /* 0x3454 */ vu8 resetStatus;
    /* 0x3455 */ u8 specId;
    /* 0x3456 */ u8 pad_3456[0x02];
    /* 0x3458 */ s32 audioResetFadeOutFramesLeft;
    /* 0x345C */ s32 adsrDecayTable;
    /* 0x3460 */ void *audioHeap;
    /* 0x3464 */ s32 audioHeapSize;
    /* 0x3468 */ u8 *notes; // Note array, 0x100 bytes per note
    /* 0x346C */ SequencePlayerHead seqPlayerRecords[5];
    /* 0x3B4C */ u8 unk_3B4C[0x604C - 0x3B4C];
    /* 0x604C */ SequencePlayerHead *seqPlayers[5];
    /* 0x6060 */ u32 unk_6060;
    /* 0x6064 */ u8 *unk_6064;
    /* 0x6068 */ u8 *unk_6068;
    /* 0x606C */ s32 unk_606C;
    /* 0x6070 */ void *unk_6070;
    /* 0x6074 */ u8 unk_6074[0x60EC - 0x6074];
    /* 0x60EC */ void *unk_60EC;
    /* 0x60F0 */ u8 pad_60F0[0x6214 - 0x60F0];
    /* 0x6214 */ u8 unk_6214;
    /* 0x6215 */ u8 pad_6215[0x6314 - 0x6215];
    /* 0x6314 */ u8 cmdWrPos;
    /* 0x6315 */ u8 cmdRdPos;
    /* 0x6316 */ u8 cmdQueueFinished;
    /* 0x6317 */ u8 unk_6317;
    /* 0x6318 */ u16 activeChannelMasks[6];
    /* 0x6324 */ OSMesgQueue *unk_6324;
    /* 0x6328 */ OSMesgQueue *unk_6328;
    /* 0x632C */ OSMesgQueue *cmdProcQueueP;
    /* 0x6330 */ u8 unk_6330[0x6390 - 0x6330];
    /* 0x6390 */ AudioCmd cmdBuf[0x100];
} AudioContext;

extern AudioContext gAudioContext;

#endif
