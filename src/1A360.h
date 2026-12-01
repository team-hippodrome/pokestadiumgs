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

struct unk_func_8001A9E4;
struct unk_func_80019DE4_note;
struct unk_func_80019DE4_layer;
struct unk_func_80019DE4_chan;
struct unk_func_80019DE4_seq;

typedef struct unk_func_8001A9D4 {
    /* 0x00 */ struct unk_func_8001A9D4 *unk_00;
    /* 0x04 */ struct unk_func_8001A9D4 *unk_04;
    /* 0x08 */ union {
        void *unk_00;
        s32 unk_04;
    } unk_08;
    /* 0x0C */ struct unk_func_8001A9E4 *unk_0C;
} unk_func_8001A9D4; // size = 0x10

typedef struct unk_func_8001A9E4 {
    /* 0x00 */ unk_func_8001A9D4 unk_00;
    /* 0x10 */ unk_func_8001A9D4 unk_10;
    /* 0x20 */ unk_func_8001A9D4 unk_20;
    /* 0x30 */ unk_func_8001A9D4 unk_30;
} unk_func_8001A9E4; // size = 0x40

typedef struct unk_func_8001AE60_loop {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
} unk_func_8001AE60_loop;

typedef struct unk_func_8001AE60_sample {
    /* 0x00 */ u8 pad_00[0x08];
    /* 0x08 */ unk_func_8001AE60_loop *unk_08;
} unk_func_8001AE60_sample;

typedef struct unk_func_8001AE60_tuned {
    /* 0x00 */ unk_func_8001AE60_sample *unk_00;
} unk_func_8001AE60_tuned;

typedef struct unk_func_80019DE4_attrs {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ StereoData unk_04;
    /* 0x05 */ u8 pad_05[0x03];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 *unk_10;
} unk_func_80019DE4_attrs; // size = 0x14

typedef struct unk_func_80019DE4_pb {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ struct unk_func_80019DE4_layer *unk_10;
    /* 0x14 */ struct unk_func_80019DE4_layer *unk_14;
    /* 0x18 */ struct unk_func_80019DE4_layer *unk_18;
    /* 0x1C */ unk_func_80019DE4_attrs unk_1C;
    /* 0x30 */ union {
        u8 asByte;
        AdsrAction bits;
    } unk_30;
    /* 0x31 */ u8 pad_31[0x03];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 pad_38[0x04];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 pad_44[0x3C];
    /* 0x80 */ u32 unk_80;
    /* 0x84 */ u8 pad_84[0x1C];
} unk_func_80019DE4_pb; // size = 0xA0

typedef union unk_func_8001AE60_ss {
    Copy32_1A360 raw;
    NoteSampleStateBits bits;
    s32 word0;
    struct {
        volatile u8 unk_00;
        u8 unk_01;
        u8 pad_02[0x0A];
        s16 unk_0C;
        u8 pad_0E[0x02];
        unk_func_8001AE60_tuned *unk_10;
        u8 pad_14[0x0C];
    } s;
} unk_func_8001AE60_ss;

typedef struct unk_func_80019DE4_note {
    /* 0x00 */ unk_func_8001A9D4 unk_00;
    /* 0x10 */ u8 pad_10[0x10];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x0C];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32;
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ struct unk_func_80019DE4_layer *unk_40;
    /* 0x44 */ struct unk_func_80019DE4_layer *unk_44;
    /* 0x48 */ struct unk_func_80019DE4_layer *unk_48;
    /* 0x4C */ unk_func_80019DE4_attrs unk_4C;
    /* 0x60 */ union {
        u8 asByte;
        AdsrAction bits;
        struct {
            u16 high : 3;
            u16 pending : 1;
            u16 low : 12;
        } pendingBits;
        struct {
            u8 reserved : 2;
            u8 decay : 1;
            u8 release : 1;
            u8 state : 4;
        } decayBits;
    } unk_60;
    /* 0x62 */ u8 pad_62[0x02];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 pad_68[0x04];
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 pad_74[0x0E];
    /* 0x82 */ s16 unk_82;
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ u8 pad_86[0x1A];
    /* 0xA0 */ u8 unk_A0;
    /* 0xA1 */ u8 pad_A1[0x0F];
    /* 0xB0 */ u32 unk_B0;
    /* 0xB4 */ u8 pad_B4[0x1C];
    /* 0xD0 */ unk_func_8001AE60_ss unk_D0;
    /* 0xF0 */ u8 pad_F0[0x10];
} unk_func_80019DE4_note; // size = 0x100

typedef struct unk_func_80019DE4_layer {
    /* 0x00 */ union {
        u32 word;
        LayerFlags bits;
        struct {
            u8 unk_00;
            StereoData unk_01;
            u8 unk_02;
            u8 unk_03;
        } bytes;
    } unk_00;
    /* 0x04 */ u8 pad_04[0x03];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ union {
        u32 word;
        struct {
            u8 unk_08;
            u8 unk_09;
            u8 unk_0A;
            u8 unk_0B;
        } bytes;
    } unk_08;
    /* 0x0C */ u8 pad_0C[0x1C];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 pad_29[0x03];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x0C];
    /* 0x3C */ unk_func_80019DE4_note *unk_3C;
    /* 0x40 */ u8 pad_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 pad_58[0x04];
    /* 0x5C */ unk_func_8001AE60_tuned *unk_5C;
    /* 0x60 */ struct unk_func_80019DE4_chan *unk_60;
} unk_func_80019DE4_layer;

typedef struct unk_func_80019DE4_chan {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 pad_0A[0x02];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 pad_0D[0x03];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 pad_11[0x17];
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ u8 pad_2A[0x1A];
    /* 0x44 */ unk_func_80019DE4_note *unk_44;
    /* 0x48 */ unk_func_80019DE4_layer *unk_48;
    /* 0x4C */ u8 pad_4C[0x04];
    /* 0x50 */ struct unk_func_80019DE4_seq *unk_50;
    /* 0x54 */ u8 pad_54[0x34];
    /* 0x88 */ u8 unk_88;
    /* 0x89 */ u8 unk_89;
    /* 0x8A */ u8 pad_8A[0x02];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ unk_func_8001A9E4 unk_90;
    /* 0xD0 */ u8 pad_D0[0x0C];
    /* 0xDC */ s16 *unk_DC;
    /* 0xE0 */ StereoData unk_E0;
    /* 0xE1 */ u8 pad_E1[0x03];
    /* 0xE4 */ u32 unk_E4;
} unk_func_80019DE4_chan;

typedef struct unk_func_80019DE4_seq {
    /* 0x00 */ union {
        u32 word;
        struct {
            u32 reserved : 2;
            u32 muted : 1;
            u32 tail : 29;
        } bits;
    } unk_00;
    /* 0x04 */ u8 pad_04[0x98];
    /* 0x9C */ unk_func_8001A9E4 unk_9C;
} unk_func_80019DE4_seq;

typedef struct unk_func_8001A308_font {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ s32 *unk_08;
    /* 0x0C */ s32 *unk_0C;
    /* 0x10 */ u8 *unk_10;
} unk_func_8001A308_font; // size = 0x14

typedef struct unk_D_8011BE90_1A360 {
    /* 0x0000 */ u8 pad_0000[0x2BD8];
    /* 0x2BD8 */ unk_func_8001A308_font *unk_2BD8;
    /* 0x2BDC */ u8 pad_2BDC[0x18];
    /* 0x2BF4 */ f32 unk_2BF4;
    /* 0x2BF8 */ f32 unk_2BF8;
    /* 0x2BFC */ u8 pad_2BFC[0x2C];
    /* 0x2C28 */ u32 unk_2C28;
    /* 0x2C2C */ u8 pad_2C2C[0xE4];
    /* 0x2D10 */ s32 unk_2D10;
    /* 0x2D14 */ u8 pad_2D14[0x754];
    /* 0x3468 */ unk_func_80019DE4_note *unk_3468;
} unk_D_8011BE90_1A360;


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
