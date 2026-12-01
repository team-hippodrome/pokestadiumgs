#ifndef _10BB0_H_
#define _10BB0_H_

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
    /* 0x020 */ s32 nextReverbBufPos;
    /* 0x024 */ s32 delayNumSamplesUnk;
    /* 0x028 */ s16 *leftReverbBuf;
    /* 0x02C */ s16 *rightReverbBuf;
    /* 0x030 */ s16 *leftLoadResampleBuf;
    /* 0x034 */ s16 *rightLoadResampleBuf;
    /* 0x038 */ s16 *leftSaveResampleBuf;
    /* 0x03C */ s16 *rightSaveResampleBuf;
    /* 0x040 */ u8 bufEntry[0x270 - 0x40];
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
    u8 numInstruments;
    u8 numDrums;
    u8 sampleBankId1;
    u8 sampleBankId2;
    u16 numSfx;
    u8 unk_6[0x14 - 6];
} AudioFontInfo;

typedef struct {
    u8 *addr;
    u32 size;
    s16 tableType;
    s16 id;
} AudioCacheEntryT;

typedef struct {
    u32 romAddr;
    u32 size;
    s8 medium;
    u8 unk_9[7];
} AudioTableEntryT;

typedef struct {
    s16 numEntries;
    u8 unk_2[0xE];
    AudioTableEntryT entries[1];
} AudioTableT;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 pad_05[0x15B];
} unk_func_80010334; // size = 0x160

typedef union {
    u8 raw[1];
    struct {
        /* 0x0000 */ s8 unk_00;
        /* 0x0001 */ s8 numSynthesisReverbs;
        /* 0x0002 */ u16 unk_02;
        /* 0x0004 */ u16 unk_04;
        /* 0x0006 */ u8 unk_06[0x14 - 6];
        /* 0x0014 */ void *unk_14;
        /* 0x0018 */ SynthesisReverb synthesisReverbs[3];
        /* 0x0888 */ u8 unk_888[0x14BC - 0x888];
        /* 0x14BC */ s32 preloadSampleStackTop;
        /* 0x14C0 */ u8 unk_14C0[0x29B0 - 0x14C0];
        /* 0x29B0 */ s32 sampleDmaCount;
        /* 0x29B4 */ u8 pad_29B4[0x2BC4 - 0x29B4];
        /* 0x2BC4 */ AudioTableT *unk_2BC4;
        /* 0x2BC8 */ AudioTableT *unk_2BC8;
        /* 0x2BCC */ u8 pad_2BCC[0x0C];
        /* 0x2BD8 */ AudioFontInfo *unk_2BD8;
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
        /* 0x2BF4 */ f32 resampleRate;
        /* 0x2BF8 */ f32 updatesPerFrameInv;
        /* 0x2BFC */ f32 updatesPerFrameInvScaled;
        /* 0x2C00 */ f32 updatesPerFrameScaled;
        /* 0x2C04 */ f32 unk_2C04;
        /* 0x2C08 */ s32 sampleDmaBufSize1;
        /* 0x2C0C */ s32 sampleDmaBufSize2;
        /* 0x2C10 */ u8 unk_2C10[0x2C24 - 0x2C10];
        /* 0x2C24 */ s32 maxAudioCmds;
        /* 0x2C28 */ s32 numNotes;
        /* 0x2C2C */ s16 maxTempoMultiplicative;
        /* 0x2C2E */ u8 pad_2C2E[0x0E];
        /* 0x2C3C */ s32 unk_2C3C;
        /* 0x2C40 */ s32 abiCmdBufs[2];
        /* 0x2C48 */ u8 unk_2C48[0x2CF0 - 0x2C48];
        /* 0x2CF0 */ f32 unk_2CF0;
        /* 0x2CF4 */ s32 refreshRate;
        /* 0x2CF8 */ s16 *unk_2CF8[3];
        /* 0x2D04 */ s16 unk_2D04[3];
        /* 0x2D0A */ u8 pad_2D0A[0x2D2C - 0x2D0A];
        /* 0x2D2C */ s32 unk_2D2C;
        /* 0x2D30 */ s32 unk_2D30;
        /* 0x2D34 */ s32 unk_2D34;
        /* 0x2D38 */ s32 audioSessionPoolSize;
        /* 0x2D3C */ s32 unk_2D3C;
        /* 0x2D40 */ s32 externalPoolStartAddr;
        /* 0x2D44 */ s32 externalPoolCurAddr;
        /* 0x2D48 */ u8 pad_2D48[0x2D90 - 0x2D48];
        /* 0x2D90 */ s32 unk_2D90;
        /* 0x2D94 */ s32 unk_2D94;
        /* 0x2D98 */ u8 pad_2D98[0x08];
        /* 0x2DA0 */ s32 unk_2DA0;
        /* 0x2DA4 */ s32 unk_2DA4;
        /* 0x2DA8 */ u8 pad_2DA8[0x08];
        /* 0x2DB0 */ s32 unk_2DB0;
        /* 0x2DB4 */ s32 unk_2DB4;
        /* 0x2DB8 */ u8 pad_2DB8[0x2FA4 - 0x2DB8];
        /* 0x2FA4 */ s32 unk_2FA4;
        /* 0x2FA8 */ u8 pad_2FA8[0x2FC2 - 0x2FA8];
        /* 0x2FC2 */ s16 unk_2FC2;
        /* 0x2FC4 */ u8 pad_2FC4[0x2FCE - 0x2FC4];
        /* 0x2FCE */ s16 unk_2FCE;
        /* 0x2FD0 */ u8 pad_2FD0[0x3100 - 0x2FD0];
        /* 0x3100 */ AudioCacheEntryT unk_3100[32];
        /* 0x3280 */ u8 pad_3280[0x08];
        /* 0x3288 */ s32 unk_3288;
        /* 0x328C */ u8 pad_328C[0x18];
        /* 0x32A4 */ s32 unk_32A4;
        /* 0x32A8 */ u8 pad_32A8[0x08];
        /* 0x32B0 */ s32 unk_32B0;
        /* 0x32B4 */ u8 pad_32B4[0x18];
        /* 0x32CC */ s32 unk_32CC;
        /* 0x32D0 */ AudioSessionPoolSplit sessionPoolSplit;
        /* 0x32E0 */ AudioCachePoolSplit cachePoolSplit;
        /* 0x32E8 */ AudioCommonPoolSplit persistentCommonPoolSplit;
        /* 0x32F4 */ AudioCommonPoolSplit temporaryCommonPoolSplit;
        /* 0x3300 */ u8 pad_3300[0x3454 - 0x3300];
        /* 0x3454 */ vu8 unk_3454;
        /* 0x3455 */ u8 specId;
        /* 0x3456 */ u8 pad_3456[0x02];
        /* 0x3458 */ s32 unk_3458;
        /* 0x345C */ s32 adsrDecayTable;
        /* 0x3460 */ s32 unk_3460;
        /* 0x3464 */ s32 unk_3464;
        /* 0x3468 */ s32 notes;
        /* 0x346C */ unk_func_80010334 unk_346C[5];
        /* 0x3B4C */ u8 pad_3B4C[0x604C - 0x3B4C];
        /* 0x604C */ void *seqPlayers[5];
        /* 0x6060 */ u32 unk_6060;
        /* 0x6064 */ u8 *unk_6064;
        /* 0x6068 */ u8 *unk_6068;
        /* 0x606C */ s32 unk_606C;
        /* 0x6070 */ void *unk_6070;
    } s;
} AudioContext;

typedef struct {
    u8 unk_0 : 3;
    u8 release : 1;
} AdsrActionBits;

typedef struct {
    u8 *notes;
} AudioNoteArrayField;

typedef struct {
    u8 enabled : 1;
    u8 finished : 1;
} SeqLayerFlags;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} T_1056C_A;

typedef struct {
    u8 *startAddr;
    u8 *curAddr;
    s32 size;
    s32 numEntries;
} AudioAllocPoolT;

typedef struct {
    u32 numEntries;
    AudioAllocPoolT pool;
    AudioCacheEntryT entries[16];
} AudioPersistentCacheT;

typedef struct {
    u32 nextSide;
    AudioAllocPoolT pool;
    AudioCacheEntryT entries[2];
} AudioTemporaryCacheT;

typedef struct {
    AudioPersistentCacheT persistent;
    AudioTemporaryCacheT temporary;
} AudioCacheT;

typedef struct {
    u32 enabled : 1;
} AudioEnabledBit;

typedef struct {
    u8 unused : 1;
    u8 hang : 1;
    u8 decay : 1;
    u8 release : 1;
    u8 status : 4;
} AdsrActionStatus;

typedef struct {
    /* 0x00 */ u32 samplingFrequency;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 numNotes;
    /* 0x06 */ u8 numSequencePlayers;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 numReverbs;
    /* 0x0C */ ReverbSettings *reverbSettings;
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
    /* 0x00 */ AudioAllocPoolT pool;
    /* 0x10 */ SampleCacheEntry entries[1];
    /* 0x24 */ s32 numEntries;
} AudioSampleCache; // size = 0x28

typedef struct {
    /* 0x00 */ u32 endAndMediumKey;
    /* 0x04 */ void *sample;
    /* 0x08 */ u8 *ramAddr;
    /* 0x0C */ u32 encodedInfo;
    /* 0x10 */ s32 isFree;
} AudioPreloadReq; // size = 0x14

typedef struct {
    u32 unk_0 : 8;
    u32 size : 24;
} AudioSampleSize;

typedef struct {
    u32 unk_0 : 4;
    u32 medium : 2;
    u32 unk_6 : 26;
    u8 *sampleAddr;
} AudioSampleHeader;

typedef struct {
    u32 oldAddr;
    u32 newAddr;
    u32 size;
    u8 newMedium;
} AudioStorageChange;

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ SeqLayerFlags *unk_44;
    /* 0x48 */ u8 pad_48[0x18];
    /* 0x60 */ AdsrActionStatus unk_60;
    /* 0x61 */ u8 pad_61[0x0B];
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ u8 pad_70[0x60];
    /* 0xD0 */ AudioEnabledBit unk_D0;
    /* 0xD4 */ u8 pad_D4[0x2C];
} unk_func_800101D8; // size = 0x100

typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ f32 unk_3C;
} unk_func_800102BC;

typedef struct {
    /* 0x00 */ u8 pad_00[0x04];
    /* 0x04 */ u32 unk_04;
} unk_func_80010510;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
} unk_func_80011788; // size = 0x08

typedef struct {
    /* 0x00 */ u8 pad_00[0x08];
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 pad_0C[0x04];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ u8 pad_14[0x04];
    /* 0x18 */ void *unk_18;
} unk_func_8001291C_inst;

typedef struct {
    /* 0x00 */ u8 pad_00[0x04];
    /* 0x04 */ void *unk_04;
} unk_func_8001291C_drum;

typedef struct {
    /* 0x00 */ void *unk_00;
} unk_func_8001291C_sfx;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 pad_01[3];
    /* 0x04 */ u8 *unk_04;
} unk_func_80012B80;


/* Function prototypes */
void func_8000FFCC(void);
void func_80010110(void);
void func_800102BC(s32 arg0);
s32 func_800103F0(void *arg0, s32 arg1);
s32 func_80010448(void *arg0, s32 arg1);
s32 func_800104A0(void *arg0, s32 arg1);
s32 func_800104D8(void *arg0, s32 arg1);
s32 func_8001056C(T_1056C_A *arg0, s32 arg1);
void GbApu_InitAllocator(u8 *arg0, s32 arg1, s32 arg2);
void func_80010638(u8 *arg0);
void func_8001067C(u8 *arg0);
void func_800107CC(s32 arg0);
void func_8001082C(void *arg0);
void func_800108B0(void *arg0);
void func_80010934(void *arg0);
void func_800109F8(void *arg0);
void * func_80010ABC(s32 tableType, s32 size, s32 cache, s32 id);
s32 func_80011250(s32 arg0, s32 arg1, s32 arg2);
void func_800113B4(f32 p, f32 q, u16 *out);
void func_80011788(void *arg0);
void func_800117B8(s16 *arg0, s32 arg1);
void func_8001180C(s16 *arg0, s32 arg1);
void func_80011864(s16 *filter, s32 lowPassCutoff, s32 highPassCutoff);
void func_80011A40(u8 *arg0);
void func_80011A48(void);
s32 func_80011B78(void);
void func_80011E7C(void);
s32 func_80012528(s32 arg0, s32 arg1, s32 arg2, s8 arg3, s32 arg4);
void func_80012598(s32 persistentSize, s32 temporarySize);
void func_80012A90(u8 *entry);
void func_80012B80(u8 *arg0, u8 *arg1);
void func_80012C64(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80012CA0(void);
void func_80012DF0(AudioStorageChange *change, AudioSampleHeader *sample);
void func_80012ED8(s32 arg0);
void func_80012F08(s32 apply, s32 sampleBankId);
void func_80013174(void);
void func_80013210(s32 reverb_index, u32 data_type, s32 data, s32 is_first_init);
void func_800137AC(s32 reverb_index, ReverbSettings *settings, s32 is_first_init);


void func_800101D8(s32 arg0);
void func_80010334(s32 arg0);
void func_8001068C(s32 arg0);
s32 func_8001244C(s32 arg0, s32 arg1);
s32 func_800124A4(s32 arg0, s32 arg1, s32 arg2);

#endif // _10BB0_H_
