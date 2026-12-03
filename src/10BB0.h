#ifndef _10BB0_H_
#define _10BB0_H_

#include "global.h"
#include "audio_context.h"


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
    u8 numInstruments;
    u8 numDrums;
    u8 sampleBankId1;
    u8 sampleBankId2;
    u16 numSfx;
    u8 unk_6[0x14 - 6];
} AudioFontInfo;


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
