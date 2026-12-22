#include "global.h"
#include "AC80.h"
extern void _bzero(s32 *, s32);


/* mkdraft:profiler_log_worker_time begin */
void profiler_log_worker_time(s32 arg0) {
    typedef struct {
        s16 count;
        u8 pad[6];
        OSTime times[4];
        u8 tail[0xA0];
    } ProfilerRecordWorker;
    extern OSTime D_800CDA28;
    extern OSTime osGetTime(void);
    if (arg0 == 0) {
        ((ProfilerRecordWorker *)&D_800D0F90)[((ProfilerStateAC80 *)&D_800D0F90)->frameIdx1].times[arg0] = D_800CDA28;
    } else {
        ((ProfilerRecordWorker *)&D_800D0F90)[((ProfilerStateAC80 *)&D_800D0F90)->frameIdx1].times[arg0] = osGetTime();
    }
    if (arg0 == 3) {
        if (((ProfilerStateAC80 *)&D_800D0F90)->frameIdx1 == 2) {
            ((ProfilerStateAC80 *)&D_800D0F90)->frameIdx1 = 0;
        } else {
            ((ProfilerStateAC80 *)&D_800D0F90)->frameIdx1 += 1;
        }
        ((ProfilerRecordWorker *)&D_800D0F90)[((ProfilerStateAC80 *)&D_800D0F90)->frameIdx1].count = 0;
    }
}
/* mkdraft:profiler_log_worker_time end */

extern OSTime osGetTime(void);
void profiler_log_thread4_time(void) {
    ProfilerRecordA170 *record = (ProfilerRecordA170 *)&D_800D0F90;
    record += ((ProfilerStateAC80 *)&D_800D0F90)->frameIdx1;
    if (record->count < 8) {
        record->times[record->count] = osGetTime();
        record->count++;
    }
}

extern OSTime osGetTime(void);
OSTime profiler_log_gfx_time(s32 arg0) {
    OSTime time;
    if (arg0 == 0) {
        if (((ProfilerStateAC80 *)&D_800D0F90)->frameIdx2 == 2) {
            ((ProfilerStateAC80 *)&D_800D0F90)->frameIdx2 = 0;
        } else {
            ((ProfilerStateAC80 *)&D_800D0F90)->frameIdx2 += 1;
        }
        ((ProfilerRecordA1E8 *)&D_800D0F90 + ((ProfilerStateAC80 *)&D_800D0F90)->frameIdx2)->count = 0;
    }
    time = osGetTime();
    ((ProfilerRecordA1E8 *)&D_800D0F90 + ((ProfilerStateAC80 *)&D_800D0F90)->frameIdx2)->times[arg0] = time;
    return time;
}

extern OSTime osGetTime(void);
void profiler_log_vblank_time(void) {
    ProfilerRecord *record = (ProfilerRecord *)&D_800D0F90;
    record += ((ProfilerStateAC80 *)&D_800D0F90)->frameIdx2;
    if (record->count < 8) {
        record->times[record->count] = osGetTime();
        record->count++;
    }
}

void draw_profiler_rect(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 y;
    s32 y2;
    y2 = arg2 + 2;
    y = arg2;
    if (StageContext_IsHighResolution() != 0) {
        arg0 *= 2;
        arg1 *= 2;
        y = arg2 * 2;
        y2 *= 2;
    }
    gDPPipeSync(D_800D0510++);
    gDPSetFillColor(D_800D0510++, ((u16)arg3 << 16) | (u16)arg3);
    gDPFillRectangle(D_800D0510++, arg0, y, arg1, y2);
}

void draw_profiler_bar_cpu(u64 start, u64 endA, u64 endB, s16 y, u16 color) {
    u64 first;
    u64 second;
    s32 x0;
    s32 x1;
    first = endA - start;
    if ((s64)first < 0) first = 0;
    second = endB - start;
    if ((s64)second < 0) second = 0;
    x0 = (((first * 64) / 3000) * 3) / 1000 + 30;
    x1 = (((second * 64) / 3000) * 3) / 1000 + 30;
    if (x0 >= 226) x0 = 225;
    if (x1 >= 226) x1 = 225;
    if (x0 < x1) draw_profiler_rect(x0, x1, y, color);
}

void draw_profiler_bar_cpu_keep_max(OSTime start, OSTime end, s16 posY, s16 *last_max, s16 *reset_ctr) {
    u64 duration;
    s32 ulx;
    s32 lrx;
    duration = end - start;
    if ((s64)duration < 0) duration = 0;
    lrx = (((duration * 64) / 3000) * 3) / 1000 + 30;
    if (lrx > 225) lrx = 225;
    if (++*reset_ctr > 15 || *last_max < lrx) {
        *reset_ctr = 0;
        *last_max = lrx;
    }
    lrx = *last_max;
    ulx = lrx - 4;
    if (ulx < 30) ulx = 30;
    if (ulx < lrx) draw_profiler_rect(ulx, lrx, posY, 0xA67F);
}

void draw_reference_profiler_bars(void) {
    draw_profiler_rect(0x1E, 0x4F, 0xDC, 0x2ABF);
    draw_profiler_rect(0x4F, 0x80, 0xDC, 0xFFCB);
    draw_profiler_rect(0x80, 0xB1, 0xDC, 0xFBCB);
    draw_profiler_rect(0xB1, 0xE2, 0xDC, 0xF94B);
}


/* Profiler mode 1: draws one bar per recorded CPU, audio and graphics task
 * duration of the last frame. Same as Stadium 1's draw_profiler_mode_1.
 * pj64 (Dec 20 hunt on a382167): verified rendering profiler bar mode 1 via D_80087230 in RAM. */
void draw_profiler_mode_1(void) {
    s32 i;
    ProfilerFrameDataAC80 *profiler =
        &((ProfilerStateAC80 *)&D_800D0F90)->data[(((ProfilerStateAC80 *)&D_800D0F90)->frameIdx1 == 0) ? 2 : ((ProfilerStateAC80 *)&D_800D0F90)->frameIdx1 - 1];
    ProfilerFrameDataAC80 *profiler_2 =
        &((ProfilerStateAC80 *)&D_800D0F90)->data[(((ProfilerStateAC80 *)&D_800D0F90)->frameIdx2 == 0) ? 2 : ((ProfilerStateAC80 *)&D_800D0F90)->frameIdx2 - 1];
    OSTime clockStart = profiler->gameTimes[0] - 0xBC0F8;

    draw_profiler_bar_cpu(clockStart, profiler->gameTimes[0], profiler->gameTimes[1], 212, 0xFFCB);
    draw_profiler_bar_cpu(clockStart, profiler->gameTimes[1], profiler->gameTimes[2], 212, 0xFBCB);

    profiler->numSoundTimes &= 0xFFFE;
    for (i = 0; i < profiler->numSoundTimes; i += 2) {
        OSTime duration = profiler->soundTimes[i + 1] - profiler->soundTimes[i];
        if (*(OSTime *)&D_80087E30 < duration) {
            *(OSTime *)&D_80087E30 = duration;
        }
        draw_profiler_bar_cpu(clockStart, profiler->soundTimes[i], profiler->soundTimes[i + 1], 212, 0xF94B);
    }

    draw_profiler_bar_cpu(clockStart, profiler_2->gfxTimes[0], profiler_2->gfxTimes[1], 216, 0xFFCB);
    draw_profiler_bar_cpu(clockStart, profiler_2->gfxTimes[1], profiler_2->gfxTimes[2], 216, 0xFBCB);

    profiler_2->numVblankTimes &= 0xFFFE;
    for (i = 0; i < profiler_2->numVblankTimes; i += 2) {
        draw_profiler_bar_cpu(clockStart, profiler_2->vblankTimes[i], profiler_2->vblankTimes[i + 1], 216, 0xF94B);
    }

    draw_reference_profiler_bars();
}

/* Profiler mode 0: draws the game, render, RSP and RDP durations of the last
 * frame as overlapping bars. Same as Stadium 1's draw_profiler_mode_0.
 * pj64 (Dec 20 hunt on a382167): verified rendering profiler bar mode 0 via D_80087230 in RAM. */
void draw_profiler_mode_0(void) {
    s32 i;
    ProfilerFrameDataAC80 *profiler =
        &((ProfilerStateAC80 *)&D_800D0F90)->data[(((ProfilerStateAC80 *)&D_800D0F90)->frameIdx1 == 0) ? 2 : ((ProfilerStateAC80 *)&D_800D0F90)->frameIdx1 - 1];
    OSTime clockStart = profiler->gameTimes[0] <= profiler->soundTimes[0] ? profiler->gameTimes[0] : profiler->soundTimes[0];
    OSTime gameDuration = profiler->gameTimes[1] - clockStart;
    OSTime renderDuration = profiler->gameTimes[2] - profiler->gameTimes[1];
    OSTime taskStart = 0;
    ProfilerFrameDataAC80 *profiler_2 =
        &((ProfilerStateAC80 *)&D_800D0F90)->data[(((ProfilerStateAC80 *)&D_800D0F90)->frameIdx2 == 0) ? 2 : ((ProfilerStateAC80 *)&D_800D0F90)->frameIdx2 - 1];
    OSTime rspDuration = profiler_2->gfxTimes[1] - profiler_2->gfxTimes[0];
    OSTime rdpDuration = profiler_2->gfxTimes[2] - profiler_2->gfxTimes[0];
    OSTime vblank = 0;
    static s16 sRenderLastMax = 0;
    static s16 sRenderResetCtr = 0;
    static s16 sRDPLastMax = 0;
    static s16 sRDPResetCtr = 0;

    profiler->numSoundTimes &= 0xFFFE;

    for (i = 0; i < profiler->numSoundTimes; i += 2) {
        u64 soundDuration = profiler->soundTimes[i + 1] - profiler->soundTimes[i];
        taskStart += soundDuration;
        if (profiler->soundTimes[i] < profiler->gameTimes[1]) {
            gameDuration -= soundDuration;
        } else if (profiler->soundTimes[i] < profiler->gameTimes[2]) {
            renderDuration -= soundDuration;
        }
    }

    profiler_2->numVblankTimes &= 0xFFFE;

    for (i = 0; i < profiler_2->numVblankTimes; i += 2) {
        vblank += (profiler_2->vblankTimes[i + 1] - profiler_2->vblankTimes[i]);
    }

    clockStart = 0;
    draw_profiler_bar_cpu(0, clockStart, clockStart + taskStart, 212, 0xF94B);

    clockStart += taskStart;
    draw_profiler_bar_cpu(0, clockStart, clockStart + gameDuration, 212, 0xFFCB);

    clockStart += gameDuration;
    draw_profiler_bar_cpu(0, clockStart, clockStart + renderDuration, 212, 0xFBCB);

    draw_profiler_bar_cpu_keep_max(0, clockStart + renderDuration, 212, &sRenderLastMax, &sRenderResetCtr);

    draw_profiler_bar_cpu(0, 0, rdpDuration, 216, 0xFBCB);

    draw_profiler_bar_cpu(0, 0, rspDuration, 216, 0xFFCB);

    draw_profiler_bar_cpu(0, 0, vblank, 216, 0xF94B);

    draw_profiler_bar_cpu_keep_max(0, rdpDuration, 216, &sRDPLastMax, &sRDPResetCtr);

    draw_reference_profiler_bars();
}
void draw_profiler(s32 profiler_mode) {
    s32 ulx;
    s32 uly;
    s32 ulx_off;
    s32 uly_off;

    gDPPipeSync(D_800D0510++);
    gDPSetCycleType(D_800D0510++, G_CYC_FILL);
    gDPSetRenderMode(D_800D0510++, G_RM_NOOP, G_RM_NOOP2);

    ulx = 30;
    uly = 211;
    ulx_off = 196;
    uly_off = 9;

    if (StageContext_IsHighResolution() != 0) {
        ulx <<= 1;
        uly <<= 1;
        ulx_off <<= 1;
        uly_off <<= 1;
    }

    gDPPipeSync(D_800D0510++);
    gDPSetFillColor(D_800D0510++, 0x00010001);
    gDPFillRectangle(D_800D0510++, ulx, uly, ulx + ulx_off, uly + uly_off);

    if (profiler_mode == 0) {
        draw_profiler_mode_0();
    } else {
        draw_profiler_mode_1();
    }
}

// Profiler frame record, 0xC8 bytes, as in Pokemon Stadium's ProfilerFrameData
// (src/profiler.h); three of them start at D_800D0F90.
// 1 / 770296.0f each, the scale Pokemon Stadium's print_profiler_metrics applies.

// Same code as Pokemon Stadium's print_profiler_metrics (src/profiler.c); GS first
// prints the OSTime at D_80087E30 as "MAXA" on the line above.
/* pj64 (Dec 20 hunt on a382167): verified rendering MAXA/CPU/RCP readouts by enabling profiler flag D_80087230 in RAM. */
void print_profiler_metrics(void) {
    // FAKE: pad and pad2 place the spilled profiler pointer and index like the original;
    // diff score 20 without pad and 18 without pad2.
    s32 pad[2];
    ProfilerFrameDataB0F0 *profiler =
        &((ProfilerB0F0 *)&D_800D0F90)->data[(((ProfilerB0F0 *)&D_800D0F90)->frameIdx1 == 0) ? 2 : ((ProfilerB0F0 *)&D_800D0F90)->frameIdx1 - 1];
    ProfilerFrameDataB0F0 *profiler_2 =
        &((ProfilerB0F0 *)&D_800D0F90)->data[(((ProfilerB0F0 *)&D_800D0F90)->frameIdx2 == 0) ? 2 : ((ProfilerB0F0 *)&D_800D0F90)->frameIdx2 - 1];
    s32 pad2;

    HAL_Printf(240, 200, D_800A1CD0, *(OSTime *)&D_80087E30 * D_800A1CF4);
    HAL_Printf(240, 210, D_800A1CDC, (profiler->gameTimes[2] - profiler->gameTimes[0]) * D_800A1CF8);
    HAL_Printf(240, 220, D_800A1CE8, (profiler_2->gfxTimes[2] - profiler_2->gfxTimes[0]) * D_800A1CFC);
}


void clear_profiler_data(void) {
    _bzero(&D_800D0F90, 0xC8);
    (*(s16 *)((u8 *)(&D_800D0F90) + (0x25A))) = 1;
    (*(s16 *)((u8 *)(&D_800D0F90) + (0x25C))) = 1;
}

/* mkdraft:func_8000B28C begin */

/*
 * Sets the OSTime at D_80087E30 to 0. No caller found in code or data statically.
 */
void func_8000B28C(void) {
    *(OSTime *)&D_80087E30 = 0;
}
/* mkdraft:func_8000B28C end */

s16 D_80087E30 = 0;
s16 D_80087E34 = 0;
/* Mode 1 stores the current time; mode 2 returns the microseconds since then.
 * Same as Stadium 1's set_get_time_diff.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
u32 set_get_time_diff(s32 arg0) {
    u32 ret = 0;
    static OSTime sBackupTime = 0ULL;

    switch (arg0) {
        case 1:
            sBackupTime = osGetTime();
            ret = 0;
            break;
        case 2:
            ret = OS_CYCLES_TO_USEC(osGetTime() - sBackupTime);
            break;
    }
    return ret;
}
