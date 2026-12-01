#ifndef _1A360_H_
#define _1A360_H_

#include "global.h"


typedef struct Copy32_1A360 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} Copy32_1A360;

typedef struct NoteSampleStateBits {
    /* 0x00 */ u32 enabled : 1;
    /* 0x00 */ u32 needsInit : 1;
    /* 0x00 */ u32 finished : 1;
    /* 0x00 */ u32 unused : 1;
    /* 0x00 */ u32 strongRight : 1;
    /* 0x00 */ u32 strongLeft : 1;
    /* 0x00 */ u32 strongReverbRight : 1;
    /* 0x00 */ u32 strongReverbLeft : 1;
    /* 0x01 */ u32 reverbIndex : 3;
    /* 0x01 */ u32 bookOffset : 2;
    /* 0x01 */ u32 isSyntheticWave : 1;
    /* 0x01 */ u32 hasTwoParts : 1;
    /* 0x01 */ u32 useHaasEffect : 1;
} NoteSampleStateBits;

typedef struct AdsrAction {
    /* 0x00 */ u8 unk_7 : 1;
    /* 0x00 */ u8 unk_6 : 1;
    /* 0x00 */ u8 unk_5 : 1;
    /* 0x00 */ u8 release : 1;
    /* 0x00 */ u8 status : 4;
} AdsrAction;

typedef struct LayerFlags {
    /* 0x00 */ u32 enabled : 1;
    /* 0x00 */ u32 finished : 1;
    /* 0x00 */ u32 muted : 1;
    /* 0x00 */ u32 continuousNotes : 1;
    /* 0x00 */ u32 bit3 : 1;
    /* 0x00 */ u32 ignoreDrumPan : 1;
    /* 0x00 */ u32 bit1 : 1;
    /* 0x00 */ u32 notePropertiesNeedInit : 1;
} LayerFlags;

typedef struct StereoData {
    /* 0x00 */ u8 asByte;
} StereoData;

typedef struct NoteSubAttributes {
    /* 0x00 */ u8 targetReverbVol;
    /* 0x01 */ u8 gain;
    /* 0x02 */ u8 pan;
    /* 0x03 */ u8 surroundEffectIndex;
    /* 0x04 */ StereoData stereoData;
    /* 0x08 */ f32 frequency;
    /* 0x0C */ f32 velocity;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 *filter;
} NoteSubAttributes; // size = 0x18

typedef struct NoteArrayField {
    /* 0x00 */ u8 *notes;
} NoteArrayField;

typedef struct ListNode1A360 {
    void *unk0;
    struct ListNode1A360 *next;
    u8 *data;
} ListNode1A360;


/* Function prototypes */
void AudioNote_UpdateSynthesisParameters(u8 *note, void *arg1);
void func_80019CC0(void *arg0);
void func_80019D80(u8 *arg0);
void func_80019DE4(void);
void * func_8001A2CC(void *arg0, s32 arg1);
s32 func_8001A308(s32 arg0, s32 arg1);
s32 func_8001A3DC(s32 arg0, s32 arg1);
s32 * func_8001A4C0(s32 arg0, s32 arg1);
s32 ResourceCatalog_SetEntry(s32 kind, s32 catalog_id, s32 index, void *value);
void AudioLayer_DecayRelease(void *request, s32 reason);
void func_8001A994(void *arg0);
void func_8001A9B4(void *arg0);
void func_8001A9D4(u32 *arg0);
void func_8001A9E4(void *arg0);
void ResourcePool_InitLists(void);
void AudioNotePool_Clear(void *arg0);
void ResourcePool_AcquireEntries(u8 *pool, u32 count);
void func_8001AD74(s32 *arg0, s32 *arg1);
void func_8001ADB4(void *arg0);
void * func_8001ADE0(ListNode1A360 *arg0, s32 arg1);
void func_8001AE60(u8 *note, u8 *layer);
void func_8001AFAC(void *arg0, s32 arg1);
void AudioVoice_SetPendingRequest(void *voice, void *request);
s32 func_8001B00C(s32 *arg0, s32 arg1);
void * func_8001B058(void *arg0, void *arg1);
void * func_8001B0B0(void *arg0, void *arg1);
void * func_8001B1A8(void *arg0, void *arg1);
void * AudioVoice_AcquireForRequest(u8 *request);
void AudioVoicePool_Init(void);


void AudioNote_SetResamplingRate(u8 *note, f32 rate);

#endif // _1A360_H_
