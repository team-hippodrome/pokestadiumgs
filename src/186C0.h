#ifndef _186C0_H_
#define _186C0_H_

#include "global.h"


typedef struct { u32 enabled : 1; u32 finished : 1; u32 muted : 1; u32 seqDmaInProgress : 1; u32 fontDmaInProgress : 1; u32 recalculateVolume : 1; u32 stopScript : 1; u32 applyBend : 1; } F78Flags;

typedef struct { u32 pad : 8; u32 hi : 1; } FDBits;

typedef unsigned char AccByte;

typedef struct {
    s32 leading_pad;
    s32 message;
} Func80018B78Locals;

typedef struct SequencePlayerFlags {
    /* 0x00 */ u8 enabled : 1;
    /* 0x00 */ u8 finished : 1;
    /* 0x00 */ u8 muted : 1;
    /* 0x00 */ u8 seqDmaInProgress : 1;
    /* 0x00 */ u8 fontDmaInProgress : 1;
    /* 0x00 */ u8 recalculateVolume : 1;
    /* 0x00 */ u8 stopScript : 1;
    /* 0x00 */ u8 applyBend : 1;
} SequencePlayerFlags;

typedef struct SequenceChannelFlags {
    /* 0x00 */ u8 enabled : 1;
    /* 0x00 */ u8 finished : 1;
    /* 0x00 */ u8 stopScript : 1;
    /* 0x00 */ u8 muted : 1;
    /* 0x00 */ u8 hasInstrument : 1;
    /* 0x00 */ u8 stereoHeadsetEffects : 1;
    /* 0x00 */ u8 largeNotes : 1;
    /* 0x00 */ u8 unused : 1;
    /* 0x01 */ u8 changeFreqScale : 1;
    /* 0x01 */ u8 changeVolume : 1;
    /* 0x01 */ u8 changePan : 1;
} SequenceChannelFlags;


/* Function prototypes */
s32 func_80017AC0(void);
s32 func_80017B00(void);
void func_80018620(void);
void func_800186B8(u32 arg0, void **arg1);
void func_8001877C(s32 arg0, s16 arg1);
void func_80018810(void);
u32 func_80018A10(s32 *arg0);
void func_80018A74(void);
void func_80018A94(s32 arg0, s32 *arg1, s32 *arg2);
void func_80018B24();
s32 func_80018B78(s32 arg0);
void func_80018CC0(s32 arg0, s32 arg1);
void func_80018CFC(u8 *arg0, u8 *arg1);
void func_8001911C(s32 arg0, s32 arg1, s32 arg2);
void func_80019164(void);
void func_80019188(s32 arg0, s32 arg1);
s32 func_800191FC(s32 arg0, s32 arg1, s32 arg2);
void func_80019398(void);
u32 func_800194A0(void);
void func_8001951C(void);


void func_800185A8(s32 arg0, s32 arg1);
void func_800185E8(s32 arg0, s32 arg1);
void func_80018704(s32 arg0, f32 arg1);
s32 func_800187AC(void);
void func_8001895C(u32 msg);
s32 func_8001926C(s32 arg0, s32 arg1, s32 arg2, s32 *loopEnd, s32 *samplePosInt);
s32 func_800193B8(s32 flags);

#endif // _186C0_H_
