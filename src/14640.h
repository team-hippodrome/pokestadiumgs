#ifndef _14640_H
#define _14640_H

#include "global.h"
#include "CE80.h"

// Sound font header, 0x14 bytes per font; func_80015A58 fills the counts and bank IDs from the
// font table at D_8011BE90 + 0x2BC4, and func_800151E0 stores the relocated list pointers.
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

// Sample header; func_8001454C loads samples by it and func_80016B38 relocates its pointers.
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

// Audio table entry, 0x10 bytes each, following a 0x10-byte table header. func_80015A58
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

// Audio table: a 0x10-byte header followed by AudioTableEntry records. func_8001454C reads
// unkMediumParam from the sample bank table at D_8011EA58; names follow Majora's Mask AudioTable.
typedef struct AudioTable {
    /* 0x00 */ s16 numEntries;
    /* 0x02 */ s16 unkMediumParam;
    /* 0x04 */ u32 romAddr;
    /* 0x08 */ u8 pad[8];
    /* 0x10 */ AudioTableEntry entries[1];
} AudioTable;

// Sample bank IDs, base addresses and media for one font; func_80014D64 and func_80016754
// fill it and pass it to func_80016C78, which relocates the font's samples against it.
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

// Leading part of a sequence player (the full layout is in src/1CDC0.c).
typedef struct SequencePlayer {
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
} SequencePlayer; // size = 0x160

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
    /* 0xD4 */ u8 pad_D4[0x14];
    /* 0xE8 */ unk_func_80014900_entry unk_E8[2];
} unk_func_80014900; // size = 0x100

typedef struct unk_func_80017874 {
    /* 0x00 */ u8 pad_00[0x08];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
} unk_func_80017874; // size = 0x0C

// Audio thread command queued by func_800186B8: opcode, three argument bytes and a data word.
// func_80018ED4 reads channel commands through it.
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

// The audio context (Ocarina of Time / Majora's Mask gAudioContext). Only the fields the
// C functions in this file use are named; the rest of the file still reads it as the raw
// byte array D_8011BE90. linker_scripts/us/aliases.ld defines gAudioContext there.
// Initialized by func_80016500; queue and I/O request begin at 0x24 and 0x40.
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

typedef struct AudioContext {
    /* 0x0000 */ u8 unk_0000;
    /* 0x0001 */ s8 numSynthesisReverbs;
    /* 0x0002 */ u8 pad_0002[0x0E];
    /* 0x0010 */ s32 unk_0010;
    /* 0x0014 */ u8 *unk_0014;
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
    /* 0x2BDE */ u8 pad_2BDE[0x4];
    /* 0x2BE2 */ s16 unk_2BE2;
    /* 0x2BE4 */ s16 unk_2BE4;
    /* 0x2BE6 */ s16 unk_2BE6;
    /* 0x2BE8 */ s16 updatesPerFrame;
    /* 0x2BEA */ s16 samplesPerUpdate;
    /* 0x2BEC */ s16 samplesPerUpdateMax;
    /* 0x2BEE */ s16 samplesPerUpdateMin;
    /* 0x2BF0 */ s16 numSequencePlayers;
    /* 0x2BF2 */ u8 unk_2BF2[0x2BF8 - 0x2BF2];
    /* 0x2BF8 */ f32 ticksPerUpdateInv;
    /* 0x2BFC */ u8 unk_2BFC[0x2C08 - 0x2BFC];
    /* 0x2C08 */ s32 sampleDmaBufSize1;
    /* 0x2C0C */ s32 sampleDmaBufSize2;
    /* 0x2C10 */ u8 unk_2C10[0x2C20 - 0x2C10];
    /* 0x2C20 */ s32 sampleDmaBufSize;
    /* 0x2C24 */ u8 unk_2C24[4];
    /* 0x2C28 */ s32 numNotes;
    /* 0x2C2C */ u8 pad_2C2C[2];
    /* 0x2C2E */ s8 unk_2C2E;
    /* 0x2C2F */ u8 pad_2C2F[1];
    /* 0x2C30 */ s32 totalTaskCount;
    /* 0x2C34 */ s32 curAudioFrameDmaCount;
    /* 0x2C38 */ s32 unk_2C38;
    /* 0x2C3C */ s32 unk_2C3C;
    /* 0x2C40 */ s32 unk_2C40[2];
    /* 0x2C48 */ s32 unk_2C48;
    /* 0x2C4C */ void *unk_2C4C;
    /* 0x2C50 */ unk_func_80015AB8 unk_2C50[2];
    /* 0x2CF0 */ f32 unk_2CF0;
    /* 0x2CF4 */ s32 unk_2CF4;
    /* 0x2CF8 */ s16 *unk_2CF8[3];
    /* 0x2D04 */ s16 unk_2D04[3];
    /* 0x2D0A */ u8 pad_2D0A[0x2];
    /* 0x2D0C */ s32 audioRandom;
    /* 0x2D10 */ u8 unk_2D10[4];
    /* 0x2D14 */ u32 resetTimer;
    /* 0x2D18 */ void *unk_2D18[5];
    /* 0x2D2C */ s32 unk_2D2C;
    /* 0x2D30 */ u8 pad_2D30[0x2ED0 - 0x2D30];
    /* 0x2ED0 */ unk_func_80014900 unk_2ED0;
    /* 0x2FD0 */ u8 pad_2FD0[0x30FC - 0x2FD0];
    /* 0x30FC */ s32 unk_30FC;
    /* 0x3100 */ unk_func_80017874 unk_3100[32];
    /* 0x3280 */ u8 pad_3280[0x3454 - 0x3280];
    /* 0x3454 */ u8 unk_3454;
    /* 0x3455 */ u8 unk_3455;
    /* 0x3456 */ u8 pad_3456[0x0A];
    /* 0x3460 */ void *unk_3460;
    /* 0x3464 */ s32 unk_3464;
    /* 0x3468 */ u8 *notes; // Note array, 0x100 bytes per note
    /* 0x346C */ SequencePlayer seqPlayerRecords[5];
    /* 0x3B4C */ u8 unk_3B4C[0x604C - 0x3B4C];
    /* 0x604C */ SequencePlayer *seqPlayers[5];
    /* 0x6060 */ u8 unk_6060[0x60EC - 0x6060];
    /* 0x60EC */ void *unk_60EC;
    /* 0x60F0 */ u8 pad_60F0[0x6314 - 0x60F0];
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
void func_80013B54(void);
void * func_80013C40(u32 devAddr, u32 size, s32 arg2, u8 *dmaIndexRef, s32 medium);
void func_80013EF8(s32 numNotes);
s32 func_80014190(s32 arg0);
s32 func_80014208(s32 arg0);
s32 func_80014280(s32 arg0);
void func_800143B8(s32 arg0, s32 arg1);
void func_800143E8(void *arg0, s32 arg1, u16 arg2);
void func_800144E4(s32 arg0, s32 arg1, s32 arg2, OSMesgQueue *arg3);
s32 func_80014638(s32 arg0, s32 arg1, s32 arg2);
void func_80014740(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80014784(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800147C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80014850(s32 arg0);
void func_800149A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80014A18(s32 arg0, s32 arg1, s32 arg2);
s32 func_80014A5C(s32 arg0, s32 arg1, s32 arg2);
void func_800151E0(s32 arg0, u32 *arg1, SampleBankRelocInfo *arg2);
void func_8001565C(void);
void func_80015664(s32 arg0, s32 arg1);
void func_80015A10(s32 arg0);
void func_80015AB8(void *heap, s32 heapSize);
s32 func_80015E6C(s32 arg0, s32 arg1, u8 *arg2);
s32 func_8001603C(s32 arg0, s32 arg1);
void func_8001603C_padding(void);
void func_800160D4(u8 *arg0);
s32 func_80016368(s32 seqId, u8 *ramAddr, s8 *isDone);
void GbApu_ResetSlotFlags(void);
void func_80016748(BackgroundCopyRequest *asyncLoad, s32 resetStatus);
void func_80016754(u8 *async_load);
void BackgroundCopy_ServiceRequest(BackgroundCopyRequest *job, s32 stop_after_receive);
s32 func_80017224(void *arg0, s32 arg1, void **arg2);
s32 func_8001726C(s32 arg0, void **arg1);
void func_800173A0(void *arg0);
void func_80017874(void);
void func_800179B4(void);
void func_800179B4_padding(void);
void func_800179B4_padding2(void);
void func_800179CC(s32 arg0, s32 arg1, s8 *arg2);
void func_80017A38(void);


s32 func_80013A40(u32 devAddr, u8 *ramAddr, u32 size, s32 medium);
void func_800142F8(s32 arg0, s32 arg1);
void func_80014328(s32 arg0, s32 arg1);
void func_80014358(s32 arg0, s32 arg1);
s32 func_80014448(s32 arg0, void *arg1);
s32 func_8001454C(Sample *arg0, s32 arg1);
void func_80014708(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80014900(s32 arg0);
s32 func_80014AA8(s32 arg0, s32 arg1, s32 arg2);
s32 func_80014BD4(s32 arg0);
s32 func_80014C28(s32 arg0, s32 arg1);
s32 func_80014C48(s32 arg0, s32 arg1, s32 arg2);
s32 func_80014D64(s32 arg0);
s32 func_80014E68(s32 arg0, s32 arg1, void *arg2);
s32 func_8001510C(s32 arg0, s32 arg1);
s32 func_80015148(s32 arg0, s32 arg1);
s32 func_8001519C(s32 arg0);
void func_8001544C(u32 arg0, u8 *arg1, u32 arg2, s32 arg3);
void func_80015570(s32 a0, s32 a1, s32 a2, s32 a3);
s32 func_80015584(void *arg0, s32 priority, s32 direction, s32 devAddr, s32 ramAddr, s32 size, void *reqQueue, s32 medium, void *dmaFuncType);
s32 func_80015684(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80015A58(s32 fontId);
void func_80016148(s32 arg0);
void * func_8001647C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void * func_80016500(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_80016624(s32 resetStatus);
void func_80016A24(u8 *arg0, s32 arg1);
void func_80016AB4(BackgroundCopyRequest *arg0, s32 arg1);
void func_80016B24(s32 a0, s32 a1, s32 a2, s32 a3);
void func_80016C78(s32 fontId, s32 fontData, SampleBankRelocInfo *sampleBankReloc, s32 isAsync);
s32 func_80017070(s32 resetStatus);
void func_800173F8(s32 fontId, s32 async, SampleBankRelocInfo *sampleBankReloc);

#endif
