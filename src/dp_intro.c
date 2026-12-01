#include "global.h"
#include "dp_intro.h"
#include "9E00.h"
#include "AC80.h"
#include "4420.h"
#include "7A50.h"


#define ALIGN16(val) (((val) + 0xFu) & ~0xFu)
extern u64 D_800AB4A0[0x100 / sizeof(u64)];
extern u64 D_800CC5B0[];
void DisplayTask_Initialize(S1_UnkStruct80001380* arg0) {
    arg0->task.t.type = M_GFXTASK;
    arg0->task.t.flags = 0;
    arg0->task.t.ucode_boot = D_800AB4A0;
    arg0->task.t.ucode_boot_size = 0x100;
    arg0->task.t.ucode = D_800A63D0;
    arg0->task.t.ucode_data = D_800A7A00;
    arg0->task.t.ucode_size = 0x1000;
    arg0->task.t.ucode_data_size = 0x800;
    arg0->task.t.dram_stack = (void*)ALIGN16((S1_uintptr_t)D_800AB5A0);
    arg0->task.t.dram_stack_size = 0x400;
    arg0->task.t.yield_data_ptr = (void*)ALIGN16((S1_uintptr_t)D_800AB9A8);
    arg0->task.t.yield_data_size = 0xC00;
    arg0->task.t.output_buff = (D_800AC5B0);
    arg0->task.t.output_buff_size = D_800CC5B0;
    osCreateMesgQueue(&arg0->queue, &arg0->mesg, 1);
}


extern void Sched_SubmitTask(void *, s32);
void func_80001684(void *arg0, void *arg1, s32 arg2) {
    S1_UnkStruct80001380 *task = (S1_UnkStruct80001380 *)arg0;
    unk_func_80001FA8 *req = (unk_func_80001FA8 *)arg1;

    task->task.t.data_ptr = (u64 *)req->unk_04;
    task->task.t.data_size = req->unk_08;
    Sched_SubmitTask(arg0, arg2);
}


extern OSViMode osViModeTable[];
extern u8 leoDiskID[];

void Vi_SelectMode(s8 arg0, s8 arg1) {
    s32 index;
    if (osTvType == 2) {
        index = (arg0 << 1) + arg1 + 8;
    } else {
        index = (arg0 << 1) + arg1 + 4;
    }
    osViSetMode(&osViModeTable[D_800871D4[index]]);
    osViSetSpecialFeatures(0x40);
    osViSetSpecialFeatures(2);
    osViSetSpecialFeatures(0x10);
    if (osTvType == 0) {
        ((ProvisionalContext *)(void *)leoDiskID)->unkA8C = D_800A17F0;
        osViSetYScale(((ProvisionalContext *)(void *)leoDiskID)->unkA8C);
    }
}


void func_8000177C(u8 *arg0) {
    unk_func_80001FA8 *req = (unk_func_80001FA8 *)arg0;

    if (req == NULL) {
        ((ProvisionalContext *)(u32)leoDiskID)->unkA94 = 0;
        ((ProvisionalContext *)(u32)leoDiskID)->unkA98 = 0;
        ((ProvisionalContext *)(u32)leoDiskID)->unkA9C = 0;
        ((ProvisionalContext *)(u32)leoDiskID)->unkA91 = ((ProvisionalContext *)(u32)leoDiskID)->unkAA1;
        ((ProvisionalContext *)(u32)leoDiskID)->unkA92 = ((ProvisionalContext *)(u32)leoDiskID)->unkAA2;
        ((ProvisionalContext *)(u32)leoDiskID)->unkA90 = ((ProvisionalContext *)(u32)leoDiskID)->unkAA0;
    } else {
        ((ProvisionalContext *)(u32)leoDiskID)->unkA91 = req->unk_01;
        ((ProvisionalContext *)(u32)leoDiskID)->unkA92 = req->unk_02;
        ((ProvisionalContext *)(u32)leoDiskID)->unkA90 = req->unk_00;
        ((ProvisionalContext *)(u32)leoDiskID)->unkA94 = req->unk_04;
        ((ProvisionalContext *)(u32)leoDiskID)->unkA98 = req->unk_08;
        ((ProvisionalContext *)(u32)leoDiskID)->unkA9C = req->unk_0C;
        ((ProvisionalContext *)(u32)leoDiskID)->unkA93 = req->unk_03;
    }
}


extern FourWords D_800AB470;
extern FourWords D_800AB480;
extern FourWords D_800AB490;
extern s32 D_800871D0;
extern void func_80004BEC(void *);
extern s32 func_80004F34(void *);
extern s32 Sched_TryReceiveClientQueue(void *);

/* A local `ctx` variable holding this cast (computed once) makes IDO
 * spill/rematerialize the pointer across calls instead of keeping it live
 * in one register the way retail does. A macro that re-expands the same
 * cast expression at every use site gets IDO to treat it the same way
 * retail's compiler did. */
#define ctx ((ProvisionalContext *)(void *)leoDiskID)

s32 func_800017F8(void) {
    s32 index;
    s32 retraceCount;
    s32 pendingStateCopied;

    retraceCount = 0;
    pendingStateCopied = 0;

    if (ctx->unkAA4 != 0) {
        func_80004BEC(&D_800AB400);
    }

    if ((ctx->unkA94 != 0) &&
        (ctx->unkABC != ctx->unkA9C) &&
        (ctx->unkAB3 != ctx->unkA93)) {
        func_80001684(&D_800AB400, &D_800AB470, 1);
        pendingStateCopied = 1;
    }

    for (index = 1; index < (s32)ctx->unkAB0; index++) {
        if (func_80004F34(ctx) == 0x56545245) {
            retraceCount++;
        }
    }

    if (ctx->unk1C8 > 0) {
        do {
            if (Sched_TryReceiveClientQueue(ctx) == 0x56545245) {
                retraceCount++;
            }
        } while (ctx->unk1C8 > 0);
    }

    if (ctx->unkAAC != NULL) {
        osViSwapBuffer(ctx->unkAAC->unk8);
        osViRepeatLine(0);

        if ((ctx->unkAA1 != ctx->unkAB1) ||
            (ctx->unkAA2 != ctx->unkAB2)) {
            Vi_SelectMode((s8)ctx->unkAA1, (s8)ctx->unkAA2);
        }

        if (D_800871D0 != 0) {
            osViBlack(1);
            osViSetYScale(1.0f);
        } else {
            osViBlack(0);
            osViSetYScale(ctx->unkA8C);
        }

        func_80009EB4(ctx->unkAAC->unk8, ctx->unkAAC->unk4, 0x10);
    } else {
        if (((Display_GetFramebufferClearColor() | 1) & 0xFFFF) != 1) {
            osViRepeatLine(1);
        } else {
            osViBlack(1);
            osViSetYScale(1.0f);
        }

        osViSwapBuffer(ctx->unk9E0->unk8);

        if ((ctx->unkAA1 != ctx->unkAB1) ||
            (ctx->unkAA2 != ctx->unkAB2)) {
            Vi_SelectMode((s8)ctx->unkAA1, (s8)ctx->unkAA2);
        }
    }

    if ((pendingStateCopied == 0) && (ctx->unkA94 != 0)) {
        func_80001684(&D_800AB400, &D_800AB470, 0);
    }

    D_800AB490 = D_800AB480;
    D_800AB480 = D_800AB470;

    profiler_log_worker_time(3);

    if (func_80004F34(ctx) == 0x56545245) {
        retraceCount++;
    }

    return retraceCount;
}

#undef ctx


extern s32 func_80004F34(void *);
extern s32 Sched_TryReceiveClientQueue(void *);

void DisplayWorker_DrainEvents(void) {
    func_80004F34(leoDiskID);
    if (((ProvisionalContext *)(void *)leoDiskID)->unk1C8 > 0) {
        do {
            Sched_TryReceiveClientQueue(leoDiskID);
        } while (((ProvisionalContext *)(void *)leoDiskID)->unk1C8 > 0);
    }
    func_80004F34(leoDiskID);
}

extern void __osSetFpcCsr(u32);
extern void Sched_InitClientQueue(void *, s32, s32);
extern void func_80005568(void *);
extern u8 D_800CD020[];

void func_80001B20(UNUSED void *arg0) {
    OSMesg msg;

    __osSetFpcCsr(0x1000C01);
    func_80001FA8((u8 *)&D_800AB490, 0, 1, 2, 0xFF, 0, 0, 0);
    func_80001FA8((u8 *)&D_800AB480, 0, 1, 2, 0xFF, 0, 0, 0);
    Sched_InitClientQueue(leoDiskID, 0, 4);
    func_80005568(leoDiskID);
    DisplayTask_Initialize((S1_UnkStruct80001380 *)&D_800AB400);

    while (1) {
        if (((unk_D_800CD020 *)(void *)D_800CD020)->unk_A38 > 0) {
            DisplayWorker_DrainEvents();
        } else {
            profiler_log_worker_time(0);
            ((ProvisionalContext *)(void *)leoDiskID)->unkA8A = 1;
            osRecvMesg(&D_800AB3CC, &msg, 1);
            ((ProvisionalContext *)(void *)leoDiskID)->unkA8A = 0;
            profiler_log_worker_time(1);
            profiler_log_worker_time(2);
            func_8000177C(msg);
            ((ProvisionalContext *)(void *)leoDiskID)->unkA8B = func_800017F8();
            osSendMesg(&D_800AB3E4, (OSMesg)0x444F4E45, 0);
        }
    }
}

void func_80001CA8(void) {
}


s32 func_80001CB0(arg0)
s32 arg0;
{
    s32 result = 0;
    if (arg0 == 1) {
        goto set_result;
    }
    if (arg0 != 2) {
        goto done;
    }
set_result:
    result = 1;
done:
    return result;
}

void func_80001CD4(void) {
}

s32 func_80001CDC(s32 arg0) { return func_80001CB0(arg0); }

extern void Display_ClearFramebufferLine(u16);
void Thread5_CreateThread(void) {
    OSThread *thread = (OSThread *)leoDiskID;
    if (func_80001CDC(osTvType) == 0) {
        osViBlack(1);
        osViSetYScale(1.0f);
        while (1) {}
    }
    osCreateThread(thread, 5, func_80001B20, NULL, &D_800AB3C0, 0x28);
    osStartThread(thread);
    osCreateMesgQueue(&D_800AB3CC, (OSMesg *)D_800AB3C4, 1);
    osCreateMesgQueue(&D_800AB3E4, (OSMesg *)D_800AB3C8, 1);
    ((ProvisionalContext *)(void *)leoDiskID)->unkA88 = 0;
    ((ProvisionalContext *)(void *)leoDiskID)->unkA8A = 0;
    ((ProvisionalContext *)(void *)leoDiskID)->unkA8B = 0;
    ((ProvisionalContext *)(void *)leoDiskID)->unkA8C = 1.0f;
    ((ProvisionalContext *)(void *)leoDiskID)->unk9E0 = (FramebufferInfo *)func_800071A4(0, 2, 0x280, 1, 1);
    Display_ClearFramebufferLine(1);
    func_80003F74(D_800AB4A0, (u8 *)0xB0000B70, (u8 *)0xB0000C70, 0);
}

void Display_ClearFramebufferLine(u16 color) { s32 width = 640; u16 *buf = (u16 *)((ProvisionalContext *)(void *)leoDiskID)->unk9E0->unk8; while (width-- > 0) { *buf++ = color; } osWritebackDCache(((ProvisionalContext *)(void *)leoDiskID)->unk9E0->unk8, 0x500); }


s32 func_80001E70(void) {
    s32 result = 1;
    u16 *ptr = (u16 *)((FramebufferInfo *)D_800AB3C0)->unk8;
    u16 expected = *ptr;
    s32 count = 0x27F;

    do {
        if (expected != *ptr++) {
            result = 0;
        }
    } while (count-- > 0);
    return result;
}

s32 Display_GetFramebufferClearColor(void) { u8 *ptr = (u8 *)((FramebufferInfo *)D_800AB3C0)->unk8; return *(u16 *)ptr; }

extern u8 *D_800AB3C0; extern void *osViGetCurrentFramebuffer(void);
s32 Display_IsCurrentFramebuffer(void) { s32 result = 0; if (osViGetCurrentFramebuffer() == ((FramebufferInfo *)D_800AB3C0)->unk8) result = 1; return result; }

void Display_WaitForCompletion(void) { extern OSMesgQueue D_800AB3E4; osRecvMesg(&D_800AB3E4, NULL, OS_MESG_BLOCK); }


void Display_QueueFramebufferRequest(s32 arg0) {
    osSendMesg(&D_800AB3CC, (OSMesg)arg0, NULL);
}

void Display_WaitForFrames(s32 arg0) {
    while (arg0-- > 0) {
        Display_QueueFramebufferRequest(0);
        Display_WaitForCompletion();
    }
}

void func_80001FA8(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, s32 arg5, s32 arg6, s32 arg7) {
    unk_func_80001FA8 *req = (unk_func_80001FA8 *)arg0;

    req->unk_01 = arg1;
    req->unk_02 = arg2;
    req->unk_00 = arg3;
    req->unk_03 = arg4;
    req->unk_04 = arg5;
    req->unk_08 = arg6;
    req->unk_0C = arg7;
}

s32 func_80001FE4(void) {
    return D_800AB49C;
}

s32 func_80001FF0(void) { extern s32 osTvType; return osTvType == 0 ? 0x32 : 0x3C; }

u8 func_80002014(void) {
    return D_800AB46B;
}

void Display_ApplyPendingVideoMode(void) { extern u8 leoDiskID[]; Vi_SelectMode((s8)((ProvisionalContext *)(void *)leoDiskID)->unkAB1, (s8)((ProvisionalContext *)(void *)leoDiskID)->unkAB2); }

s32 func_8000204C(void) { extern u8 leoDiskID[]; s32 ready = 1; if (((ProvisionalContext *)(void *)leoDiskID)->unkAA4 != 0) ready = ((ProvisionalContext *)(void *)leoDiskID)->unkA2C > 0; return ready; }

extern s32 D_800871D0;
void Display_EnableBlackout(void) {
    D_800871D0 = 1;
}

void func_80002084(void) {
    D_800871D0 = 0;
}

f32 func_80002090(void) {
    return D_800AB46C;
}
