#ifndef _FRAGMENT41_H_
#define _FRAGMENT41_H_

#include "global.h"

#ifdef VERSION_US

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
} Frag41_Clock;

typedef float Frag41_MtxF_t[4][4];

typedef union {
    Frag41_MtxF_t mf;
    struct {
        f32 xx, yx, zx, wx;
        f32 xy, yy, zy, wy;
        f32 xz, yz, zz, wz;
        f32 xw, yw, zw, ww;
    };
} Frag41_MtxF;

typedef struct { u8 r; u8 g; u8 b; } Frag41_ColorRGB;

typedef struct {
    u16 unk00;      // days, as reported by GbSave_ReadRtcTimeWithSavedOffset
    u8 unk02;       // hours
    u8 unk03;       // minutes
    u8 unk04;       // seconds
    u8 pad05[3];
    s32 unk08;      // D_800CDA34 plus 0x20
    s16 unk0C;
    s16 pad0E;
    u16 unk10;      // days, as reported by func_8005F3B0
    u8 unk12;       // hours
    u8 unk13;       // minutes
    u8 unk14;       // seconds
    u8 pad15[0x13];
    s32 unk28;      // 2 when the saved RTC time could not be read, 1 when the
                    // time source is busy, 0 when a time was read
    s16 unk2C;      // days elapsed since the saved time, or 0
    u16 unk2E;      // 0x1FF plus the elapsed days; the day text's printf value
} Frag41_SaveState;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_88C00020(Frag41_Input *arg0);
s32 func_88C00084(void);
void func_88C006B8(void);
void func_88C00AB0(s32 arg0);
void func_88C00CE4(f32 arg0, s32 arg1);
void func_88C01398(void);
void func_88C01494(void);
void func_88C014D8(void);
s32 fragment41_main(s32 arg0, s32 arg1);
#endif

#endif // _FRAGMENT41_H_
