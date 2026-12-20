#ifndef _FRAGMENT41_H_
#define _FRAGMENT41_H_

#include "global.h"

typedef struct { u16 unk00; u8 unk02; u8 unk03; u8 unk04; } Frag41_Input;

typedef struct {
    u8 pad00[0x20];
    u16 unk20;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    s16 unk26;
    s32 unk28;
    u8 pad2C[0x2];
    u16 unk2E;
} Frag41_State;

typedef struct {
    u16 unk00;
    u8 unk02;
    u8 unk03;
    u8 unk04;
    u8 pad05[3];
    u32 unk08;
    u16 unk0C;
    u8 pad0E[0x12];
    u16 unk20;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    s16 unk26;
    s32 unk28;
    u16 unk2C;
    u16 unk2E;
} Frag41_Rtc;

typedef float Frag41_MtxF_t[4][4];

typedef struct {
    u16 unk00;      // days, as reported by GbSave_ReadRtcTimeWithSavedOffset
    u8 unk02;       // hours
    u8 unk03;       // minutes
    u8 unk04;       // seconds
    u8 pad05[3];
    s32 unk08;      // D_800CDA34 plus 0x20
    s16 unk0C;
    s16 pad0E;
    u16 unk10;      // days, as reported by GbSave_ReadClock
    u8 unk12;       // hours
    u8 unk13;       // minutes
    u8 unk14;       // seconds
    u8 pad15[0x13];
    s32 unk28;      // 2 when the saved RTC time could not be read, 1 when the
                    // time source is busy, 0 when a time was read
    s16 unk2C;      // days elapsed since the saved time, or 0
    u16 unk2E;      // 0x1FF plus the elapsed days; the day text's printf value
} Frag41_SaveState;

/* Function prototypes */
void func_88C00020(Frag41_Input *arg0);
s32 func_88C00084(void);
void func_88C006B8(void);
void func_88C00AB0(s32 arg0);
void func_88C00CE4(f32 arg0, s32 arg1);
void func_88C01398(void);
void func_88C01494(void);
void func_88C014D8(void);
s32 fragment41_main(s32 arg0, s32 arg1);


void MathUtil_BuildTransformMtx_fragment41(Mtx* arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 argA);
void func_88C0107C(s32 arg0);
void func_88C015DC(void);

#endif // _FRAGMENT41_H_
