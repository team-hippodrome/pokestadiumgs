#include "global.h"
#include <PR/os_internal_reg.h>
#include "dp_intro.h"
#include "9E00.h"
#include "AC80.h"
#include "4420.h"
#include "7A50.h"


#define ALIGN16(val) (((val) + 0xFu) & ~0xFu)
UnkStruct800AA9E0 D_800AA9E0;
extern u64 D_800AB4A0[0x100 / sizeof(u64)];
extern u64 gSegments[];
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
    arg0->task.t.output_buff_size = gSegments;
    osCreateMesgQueue(&arg0->queue, &arg0->mesg, 1);
}


extern void Sched_SubmitTask(void *, s32);
/* Sets display task arg0's display list pointer and size from frame request arg1 (+0x04, +0x08) and submits it with
 * Sched_SubmitTask(arg0, arg2). Operation fully determined by the body. */
void DisplayTask_Submit(void *arg0, void *arg1, s32 arg2) {
    S1_UnkStruct80001380 *task = (S1_UnkStruct80001380 *)arg0;
    unk_func_80001FA8 *req = (unk_func_80001FA8 *)arg1;

    task->task.t.data_ptr = (u64 *)req->unk_04;
    task->task.t.data_size = req->unk_08;
    Sched_SubmitTask(arg0, arg2);
}


extern OSViMode osViModeTable[];

void Vi_SelectMode(s8 arg0, s8 arg1) {
    s32 index;
#ifdef VERSION_EU
    index = (arg0 << 1) + arg1 + 12;
#else
    if (osTvType == 2) {
        index = (arg0 << 1) + arg1 + 8;
    } else {
        index = (arg0 << 1) + arg1 + 4;
    }
#endif
    osViSetMode(&osViModeTable[D_800871D4[index]]);
    osViSetSpecialFeatures(0x40);
    osViSetSpecialFeatures(2);
    osViSetSpecialFeatures(0x10);
    if (osTvType == 0) {
        D_800AA9E0.unk_A8C = D_800A17F0;
        osViSetYScale(D_800AA9E0.unk_A8C);
    }
}


/* Copies a frame request (display list, framebuffer, resolution, anti-alias,
 * retraces per frame) into the display thread's pending frame; NULL clears the
 * request. Same as Stadium 1's DisplayWorker_SetBufferConfig. */
void DisplayWorker_SetBufferConfig(unk_func_80001FA8 *req) {
    if (req == NULL) {
        D_800AA9E0.unk_A90.unk_04 = 0;
        D_800AA9E0.unk_A90.unk_08 = 0;
        D_800AA9E0.unk_A90.unk_0C = 0;
        D_800AA9E0.unk_A90.unk_01 = D_800AA9E0.unk_AA0.unk_01;
        D_800AA9E0.unk_A90.unk_02 = D_800AA9E0.unk_AA0.unk_02;
        D_800AA9E0.unk_A90.unk_00 = D_800AA9E0.unk_AA0.unk_00;
    } else {
        D_800AA9E0.unk_A90.unk_01 = req->unk_01;
        D_800AA9E0.unk_A90.unk_02 = req->unk_02;
        D_800AA9E0.unk_A90.unk_00 = req->unk_00;
        D_800AA9E0.unk_A90.unk_04 = req->unk_04;
        D_800AA9E0.unk_A90.unk_08 = req->unk_08;
        D_800AA9E0.unk_A90.unk_0C = req->unk_0C;
        D_800AA9E0.unk_A90.unk_03 = req->unk_03;
    }
}


extern s32 D_800871D0;
extern void Sched_WaitForTaskMessage(void *);
extern s32 Sched_WaitClientQueue(void *);
extern s32 Sched_TryReceiveClientQueue(void *);


/* Runs one display frame: submits the pending display list, swaps the
 * framebuffer and returns the number of retraces it took. Same as Stadium 1's
 * DisplayWorker_ProcessFrame. */
s32 DisplayWorker_ProcessFrame(void) {
    s32 index;
    s32 retraceCount;
    s32 pendingStateCopied;

    retraceCount = 0;
    pendingStateCopied = 0;

    if (D_800AA9E0.unk_AA0.unk_04 != 0) {
        Sched_WaitForTaskMessage(&D_800AA9E0.unk_A20);
    }

    if ((D_800AA9E0.unk_A90.unk_04 != 0) &&
        (D_800AA9E0.unk_AB0.unk_0C != D_800AA9E0.unk_A90.unk_0C) &&
        (D_800AA9E0.unk_AB0.unk_03 != D_800AA9E0.unk_A90.unk_03)) {
        DisplayTask_Submit(&D_800AA9E0.unk_A20, &D_800AA9E0.unk_A90, 1);
        pendingStateCopied = 1;
    }

    for (index = 1; index < (s32)D_800AA9E0.unk_AB0.unk_00; index++) {
        if (Sched_WaitClientQueue(&D_800AA9E0) == 0x56545245) {
            retraceCount++;
        }
    }

    if (D_800AA9E0.client.queue.validCount > 0) {
        do {
            if (Sched_TryReceiveClientQueue(&D_800AA9E0) == 0x56545245) {
                retraceCount++;
            }
        } while (D_800AA9E0.client.queue.validCount > 0);
    }

    if (D_800AA9E0.unk_AA0.unk_0C != NULL) {
        osViSwapBuffer(D_800AA9E0.unk_AA0.unk_0C->unk8);
        osViRepeatLine(0);

        if ((D_800AA9E0.unk_AA0.unk_01 != D_800AA9E0.unk_AB0.unk_01) ||
            (D_800AA9E0.unk_AA0.unk_02 != D_800AA9E0.unk_AB0.unk_02)) {
            Vi_SelectMode((s8)D_800AA9E0.unk_AA0.unk_01, (s8)D_800AA9E0.unk_AA0.unk_02);
        }

        if (D_800871D0 != 0) {
            osViBlack(1);
            osViSetYScale(1.0f);
        } else {
            osViBlack(0);
            osViSetYScale(D_800AA9E0.unk_A8C);
        }

        crash_screen_set_framebuffer(D_800AA9E0.unk_AA0.unk_0C->unk8, D_800AA9E0.unk_AA0.unk_0C->unk4, 0x10);
    } else {
        if (((Display_GetFramebufferClearColor() | 1) & 0xFFFF) != 1) {
            osViRepeatLine(1);
        } else {
            osViBlack(1);
            osViSetYScale(1.0f);
        }

        osViSwapBuffer(D_800AA9E0.unk_9E0->unk8);

        if ((D_800AA9E0.unk_AA0.unk_01 != D_800AA9E0.unk_AB0.unk_01) ||
            (D_800AA9E0.unk_AA0.unk_02 != D_800AA9E0.unk_AB0.unk_02)) {
            Vi_SelectMode((s8)D_800AA9E0.unk_AA0.unk_01, (s8)D_800AA9E0.unk_AA0.unk_02);
        }
    }

    if ((pendingStateCopied == 0) && (D_800AA9E0.unk_A90.unk_04 != 0)) {
        DisplayTask_Submit(&D_800AA9E0.unk_A20, &D_800AA9E0.unk_A90, 0);
    }

    D_800AA9E0.unk_AB0 = D_800AA9E0.unk_AA0;
    D_800AA9E0.unk_AA0 = D_800AA9E0.unk_A90;

    profiler_log_worker_time(3);

    if (Sched_WaitClientQueue(&D_800AA9E0) == 0x56545245) {
        retraceCount++;
    }

    return retraceCount;
}



extern s32 Sched_WaitClientQueue(void *);
extern s32 Sched_TryReceiveClientQueue(void *);

void DisplayWorker_DrainEvents(void) {
    Sched_WaitClientQueue(&D_800AA9E0);
    if (D_800AA9E0.client.queue.validCount > 0) {
        do {
            Sched_TryReceiveClientQueue(&D_800AA9E0);
        } while (D_800AA9E0.client.queue.validCount > 0);
    }
    Sched_WaitClientQueue(&D_800AA9E0);
}

extern void Sched_InitClientQueue(void *, s32, s32);
extern void Sched_AddClient(void *);

/* Display thread entry: sets up the frame configs and scheduler queue, then
 * processes frames and requests forever. Same as Stadium 1's
 * DisplayWorker_ThreadMain. */
void DisplayWorker_ThreadMain(UNUSED void *arg0) {
    OSMesg msg;

    __osSetFpcCsr(0x1000C01);
    Display_SetBufferConfig(&D_800AA9E0.unk_AB0, 0, 1, 2, 0xFF, 0, 0, 0);
    Display_SetBufferConfig(&D_800AA9E0.unk_AA0, 0, 1, 2, 0xFF, 0, 0, 0);
    Sched_InitClientQueue(&D_800AA9E0, 0, 4);
    Sched_AddClient(&D_800AA9E0);
    DisplayTask_Initialize(&D_800AA9E0.unk_A20);

    while (1) {
        if (((unk_D_800CD020 *)(void *)D_800CD020)->unk_A38 > 0) {
            DisplayWorker_DrainEvents();
        } else {
            profiler_log_worker_time(0);
            D_800AA9E0.unk_A8A = 1;
            osRecvMesg(&D_800AA9E0.unk_9EC, &msg, 1);
            D_800AA9E0.unk_A8A = 0;
            profiler_log_worker_time(1);
            profiler_log_worker_time(2);
            DisplayWorker_SetBufferConfig(msg);
            D_800AA9E0.unk_A8B = DisplayWorker_ProcessFrame();
            osSendMesg(&D_800AA9E0.unk_A04, (OSMesg)0x444F4E45, 0);
        }
    }
}

#ifndef VERSION_JP
/*
 * Empty function. No caller found in code or data statically.
 */
void func_80001CA8(void) {
}
#endif

#ifdef VERSION_EU
// Both empty functions stand before func_80001CB0 in the European ROM.
void func_80001CD4(void) {
}
#endif

#ifdef VERSION_JP
s32 func_80001CB0(s32 arg0) {
    s32 result = 0;

    if (arg0 == 1) {
        result = 1;
    }
    return result;
}

/*
 * Empty function. No caller found in code or data statically.
 */
void func_80001CA8(void) {
}
#else
s32 func_80001CB0(arg0)
s32 arg0;
{
    s32 result = 0;
#ifdef VERSION_EU
    if (arg0 == 0) {
        result = 1;
    }
#else
    if (arg0 == 1) {
        goto set_result;
    }
    if (arg0 != 2) {
        goto done;
    }
set_result:
    result = 1;
done:
#endif
    return result;
}
#endif

#ifndef VERSION_EU
/*
 * Empty function. No caller found in code or data statically.
 */
void func_80001CD4(void) {
}
#endif

/* Returns 1 when TV type arg0 is 1 (NTSC) or 2 (MPAL), else 0 (func_80001CB0). Thread5_CreateThread blanks the screen
 * and halts on a PAL console when it returns 0. The European build accepts only TV type 0 (PAL). */
s32 Display_IsTvTypeSupported(s32 arg0) { return func_80001CB0(arg0); }

extern void Display_ClearFramebufferLine(u16);
void Thread5_CreateThread(void) {
    OSThread *thread = &D_800AA9E0.client.thread;
    if (Display_IsTvTypeSupported(osTvType) == 0) {
        osViBlack(1);
        osViSetYScale(1.0f);
        while (1) {}
    }
    osCreateThread(thread, 5, DisplayWorker_ThreadMain, NULL, &D_800AA9E0.unk_9E0, 0x28);
    osStartThread(thread);
    osCreateMesgQueue(&D_800AA9E0.unk_9EC, &D_800AA9E0.unk_9E4, 1);
    osCreateMesgQueue(&D_800AA9E0.unk_A04, &D_800AA9E0.unk_9E8, 1);
    D_800AA9E0.unk_A88 = 0;
    D_800AA9E0.unk_A8A = 0;
    D_800AA9E0.unk_A8B = 0;
    D_800AA9E0.unk_A8C = 1.0f;
    D_800AA9E0.unk_9E0 = (FramebufferInfo *)GfxImage_Allocate(0, 2, 0x280, 1, 1);
    Display_ClearFramebufferLine(1);
    Dma_ReadRomChunks(D_800AB4A0, (u8 *)0xB0000B70, (u8 *)0xB0000C70, 0);
}

void Display_ClearFramebufferLine(u16 color) { s32 width = 640; u16 *buf = (u16 *)D_800AA9E0.unk_9E0->unk8; while (width-- > 0) { *buf++ = color; } osWritebackDCache(D_800AA9E0.unk_9E0->unk8, 0x500); }


/*
 * Returns 1 when all 0x280 u16 pixels of the framebuffer at D_800AA9E0.unk_9E0->unk8 equal the first pixel (a uniform fill), otherwise 0.
 * No caller found in code or data statically.
 */
s32 func_80001E70(void) {
    s32 result = 1;
    u16 *ptr = (u16 *)D_800AA9E0.unk_9E0->unk8;
    u16 expected = *ptr;
    s32 count = 0x27F;

    do {
        if (expected != *ptr++) {
            result = 0;
        }
    } while (count-- > 0);
    return result;
}

s32 Display_GetFramebufferClearColor(void) { u8 *ptr = (u8 *)D_800AA9E0.unk_9E0->unk8; return *(u16 *)ptr; }

extern void *osViGetCurrentFramebuffer(void);
s32 Display_IsCurrentFramebuffer(void) { s32 result = 0; if (osViGetCurrentFramebuffer() == D_800AA9E0.unk_9E0->unk8) result = 1; return result; }

void Display_WaitForCompletion(void) { osRecvMesg(&D_800AA9E0.unk_A04, NULL, OS_MESG_BLOCK); }


void Display_QueueFramebufferRequest(s32 arg0) {
    osSendMesg(&D_800AA9E0.unk_9EC, (OSMesg)arg0, NULL);
}

void Display_WaitForFrames(s32 arg0) {
    while (arg0-- > 0) {
        Display_QueueFramebufferRequest(0);
        Display_WaitForCompletion();
    }
}

/* Fills frame request arg0: bytes +0x01, +0x02, +0x00 and +0x03 from arg1-arg4 (+0x00 is the buffer mode), display
 * list arg5, its size arg6 and framebuffer info arg7. Operation fully determined by the body; DisplayTask_Submit sends
 * the display list from it. */
void Display_SetBufferConfig(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, s32 arg5, s32 arg6, s32 arg7) {
    unk_func_80001FA8 *req = (unk_func_80001FA8 *)arg0;

    req->unk_01 = arg1;
    req->unk_02 = arg2;
    req->unk_00 = arg3;
    req->unk_03 = arg4;
    req->unk_04 = arg5;
    req->unk_08 = arg6;
    req->unk_0C = (FramebufferInfo *)arg7;
}

/*
 * Returns D_800AA9E0.unk_AB0.unk_0C as s32.
 * Called by SoftReset_ThreadMain (//@src/62E0.c).
 * pj64 (Dec 20 hunt on a382167): hit in scene "soft reset prenmi", called from SoftReset_ThreadMain+0x78. */
s32 func_80001FE4(void) {
    return (s32)D_800AA9E0.unk_AB0.unk_0C;
}

/* Returns the TV refresh rate: 50 for PAL (osTvType 0), else 60. */
s32 Display_GetRefreshRate(void) { extern s32 osTvType; return osTvType == 0 ? 0x32 : 0x3C; }

/*
 * Returns the u8 field D_800AA9E0.unk_A8B.
 * Called by StageContext_Activate, StageContext_Deactivate, BgStage_AdvanceFrame and StageLoader_RunFrames (//@src/8470.c) and Battle_UpdateTimers
 * (//@src/fragments/battle_engine/fragment79_3A4250.c).
 * PC port note (xcheck.c): this value is the retrace count of the last game frame, 2 on the port.
 */
u8 func_80002014(void) {
    return D_800AA9E0.unk_A8B;
}

void Display_ApplyPendingVideoMode(void) { Vi_SelectMode((s8)D_800AA9E0.unk_AB0.unk_01, (s8)D_800AA9E0.unk_AB0.unk_02); }

/* Returns 1 when the display thread can take a new frame (always, while no
 * display list is pending). StageLoader_WaitForRetrace spins on it. Same as
 * Stadium 1's Display_IsFrameReady. */
s32 Display_IsFrameReady(void) { s32 ready = 1; if (D_800AA9E0.unk_AA0.unk_04 != 0) ready = D_800AA9E0.unk_A20.queue.validCount > 0; return ready; }

extern s32 D_800871D0;
void Display_EnableBlackout(void) {
    D_800871D0 = 1;
}

/* Clears D_800871D0, the flag the VI swap path above tests (dp_intro.c, after Vi_SelectMode): while it is nonzero
 * each swap calls osViBlack(1) and osViSetYScale(1.0), so the screen stays black; when 0 it calls osViBlack(0) and
 * restores the Y scale. Display_EnableBlackout (same file) sets it to 1. No caller found in code or data statically. */
void Display_DisableBlackout(void) {
    D_800871D0 = 0;
}

/* Returns the VI Y scale D_800AA9E0.unk_A8C (1.0, or D_800A17F0 after Vi_SelectMode on a PAL console). The crash
 * screen reapplies it with osViSetYScale. Operation fully determined by the body. */
f32 Display_GetViYScale(void) {
    return D_800AA9E0.unk_A8C;
}
