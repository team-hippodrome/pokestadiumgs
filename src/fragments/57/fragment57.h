#ifndef _FRAGMENT57_H_
#define _FRAGMENT57_H_

#include "global.h"

typedef struct Fragment57DialogContext {
    s32 x, y, draw_x, draw_y, width, height;
    s32 state, phase, frame, limit, counting;
    f32 fraction;
} Fragment57DialogContext;

#ifdef VERSION_US

typedef struct Func833003B0Blob {
    s32 words[12];
} Func833003B0Blob;

typedef struct Arg833005F0 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x2C - 0x20];
    /* 0x2C */ f32 unk_2C;
} Arg833005F0;

typedef struct unk_8330084C {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x2C - 0x18];
    /* 0x2C */ f32 unk_2C;
} unk_8330084C;

typedef struct unk_D_8330A2B0 {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ s32 frame;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30 - 0x14];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x40 - 0x34];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[0x5C - 0x4C];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ u8 unk_7C[0x80 - 0x7C];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ u8 unk_84[0x98 - 0x84];
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ u8 unk_9C[0xB8 - 0x9C];
    /* 0xB8 */ f32 unk_B8;
    /* 0xBC */ f32 unk_BC;
    /* 0xC0 */ f32 unk_C0;
    /* 0xC4 */ f32 cameraPos[3];
    /* 0xD0 */ f32 cameraAt[3];
    /* 0xDC */ f32 unk_DC;
    /* 0xE0 */ f32 unk_E0;
    /* 0xE4 */ u8 unk_E4[2][0x14];
    /* 0x10C */ u8 unk_10C[4];
} unk_D_8330A2B0;

typedef struct { s32 w[17]; } Func83300CB0Entry;

typedef struct unk_func_833018E8 {
    u8 unk_00[2];
    u8 unk_02[4];
    u8 unk_06[16];
    u16 unk_16;
} unk_func_833018E8;

typedef struct unk_D_8330907C {
    s32 words[12];
} unk_D_8330907C;

typedef struct {
    u8 unk_00[0x24];
    s32 counter;
    u8 unk_28[0xBC];
    u8 rows[3][0x14];
} Fragment57Fade;

typedef struct { s32 w[12]; } Func83307C7CBlob48;

typedef struct { s32 w[68]; } Func83307C7CBlob110;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_83300398(s32 arg0, s32 arg1);
void func_833005F0(Arg833005F0 *arg0);
void func_8330084C(unk_8330084C *arg0);
s32 func_83300CB0(s32 arg0, u8 *arg1);
s32 func_833015C8(s32 arg0, u8 *arg1);
s32 func_8330173C(s32 arg0, u8 *arg1);
s32 func_833018B8(s32 arg0, void *arg1);
void func_833018E8(void);
void func_833019CC(void);
void func_83302088(void *arg0);
void func_83302180(void *arg0);
void func_83302290(void);
void func_83302AC8(void);
void func_83302D8C(void);
void func_83303220(void);
void func_83303564(void);
void func_83303640();
void func_83306BF0(void);
void func_83306D0C(void);
void func_83306D0C_padding(void);
void func_833078C4(void);
s32 func_8330853C(s32 arg0, u8 *arg1);
#endif

#endif // _FRAGMENT57_H_
