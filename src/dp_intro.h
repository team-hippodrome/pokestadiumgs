#ifndef _DP_INTRO_H_
#define _DP_INTRO_H_

#include "global.h"


typedef unsigned int S1_uintptr_t;

typedef struct FramebufferInfo {
    u8 padding00[4];
    u16 unk4;
    u8 padding06[2];
    void *unk8;
} FramebufferInfo;

typedef struct ProvisionalContext {
    u8 padding000[0x1C8];
    s32 unk1C8;

    u8 padding1CC[0x814];
    FramebufferInfo *unk9E0;

    u8 padding9E4[0x48];
    s32 unkA2C;

    u8 paddingA30[0x58];
    s16 unkA88;
    u8 unkA8A;
    u8 unkA8B;
    f32 unkA8C;

    u8 unkA90;
    u8 unkA91;
    u8 unkA92;
    u8 unkA93;
    s32 unkA94;
    s32 unkA98;
    s32 unkA9C;

    u8 unkAA0;
    u8 unkAA1;
    u8 unkAA2;
    u8 paddingAA3;
    s32 unkAA4;

    u8 paddingAA8[4];
    FramebufferInfo *unkAAC;

    u8 unkAB0;
    u8 unkAB1;
    u8 unkAB2;
    u8 unkAB3;

    u8 paddingAB4[8];
    s32 unkABC;
} ProvisionalContext;

typedef struct unk_func_80001FA8 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} unk_func_80001FA8;

typedef struct unk_D_800CD020 {
    u8 pad_00[0xA38];
    s16 unk_A38;
} unk_D_800CD020;

typedef struct FourWords {
    u32 word0;
    u32 word4;
    u32 word8;
    u32 wordC;
} FourWords;


/* Function prototypes */
void func_80001684(void *arg0, void *arg1, s32 arg2);
void Vi_SelectMode(s8 arg0, s8 arg1);
void func_8000177C(u8 *arg0);
s32 func_800017F8(void);
void DisplayWorker_DrainEvents(void);
void func_80001CA8(void);
void func_80001CD4(void);
void Thread5_CreateThread(void);
s32 func_80001E70(void);
s32 Display_GetFramebufferClearColor(void);
s32 Display_IsCurrentFramebuffer(void);
void Display_WaitForCompletion(void);
void Display_QueueFramebufferRequest(s32 arg0);
void Display_WaitForFrames(s32 arg0);
s32 func_80001FE4(void);
s32 func_80001FF0(void);
u8 func_80002014(void);
void Display_ApplyPendingVideoMode(void);
s32 func_8000204C(void);
void Display_EnableBlackout(void);
void func_80002084(void);
f32 func_80002090(void);


void func_80001B20(UNUSED void *arg0);
s32 func_80001CDC(s32 arg0);
void func_80001FA8(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, s32 arg5, s32 arg6, s32 arg7);

#endif // _DP_INTRO_H_
