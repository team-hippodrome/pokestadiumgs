#ifndef _LIBAUDIO_EFFECTS_H_
#define _LIBAUDIO_EFFECTS_H_

#include "global.h"

struct unk_func_8001B6D0;
struct unk_func_8001B8D0;

typedef struct unk_func_8001BDF0 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} unk_func_8001BDF0; // size = 0x0C

typedef struct unk_func_8001B6D0_54 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 pad_01[5];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u32 unk_08_0 : 17;
    /* 0x08 */ u32 unk_08_17 : 1;
    /* 0x08 */ u32 unk_08_18 : 14;
    /* 0x0C */ u8 pad_0C[0x24];
    /* 0x30 */ unk_func_8001BDF0 unk_30;
    /* 0x3C */ void *unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 pad_44[4];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 pad_4C[4];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
} unk_func_8001B6D0_54;

typedef struct unk_func_8001B6D0 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 pad_04[6];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 pad_0C[0x20];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad_40[0x10];
    /* 0x50 */ struct unk_func_8001B8D0 *unk_50;
    /* 0x54 */ unk_func_8001B6D0_54 *unk_54[6];
} unk_func_8001B6D0;

typedef struct unk_func_8001B8D0 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 pad_02[0x10];
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u8 pad_14[8];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[4];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ unk_func_8001B6D0 *unk_38[16];
    /* 0x78 */ u8 pad_78[0x64];
    /* 0xDC */ u32 unk_DC;
} unk_func_8001B8D0;

typedef struct unk_func_8001BA84 {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ s16 *unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
} unk_func_8001BA84;

typedef struct unk_func_8001BCA4 {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad_40[4];
    /* 0x44 */ unk_func_8001B6D0_54 *unk_44;
    /* 0x48 */ u8 pad_48[0x38];
    /* 0x80 */ unk_func_8001BDF0 unk_80;
    /* 0x8C */ u8 unk_8C[0x14];
    /* 0xA0 */ u8 unk_A0;
} unk_func_8001BCA4;

typedef struct unk_func_8001BE1C {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ u8 pad_01[1];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[8];
    /* 0x1C */ s32 unk_1C;
} unk_func_8001BE1C;

/* Function prototypes */
void AudioScript_SequenceChannelProcessSound(unk_func_8001B6D0 *arg0, s32 updateVolume, s32 updateFrequency);
void AudioScript_SequencePlayerProcessSound(u8 *sequence);
s32 AudioEffects_GetVibratoPitchChange(u8 *arg0);
f32 AudioEffects_UpdateVibrato(void *arg0);
void AudioEffects_UpdatePortamentoAndVibrato(u8 *arg0);
void AudioEffects_InitVibrato(void *arg0);
void AudioEffects_InitPortamento(u8 *arg0);
void AudioEffects_InitAdsr(void *arg0, s32 arg1, s32 arg2);
f32 AudioEffects_UpdateAdsr(void *arg0);


f32 AudioEffects_UpdatePortamento(void *arg0);

#endif // _LIBAUDIO_EFFECTS_H_
