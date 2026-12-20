#ifndef _AC80_H_
#define _AC80_H_

#include "global.h"


typedef struct {
    s16 count;
    u8 pad[0x46];
    OSTime times[8];
    u8 tail[0x40];
} ProfilerRecordA170;

typedef struct {
    s16 pad0;
    s16 count;
    u8 pad[0x2C];
    OSTime times[8];
    u8 tail[0x58];
} ProfilerRecordA1E8;

typedef struct {
    s16 pad0;
    s16 count;
    u8 pad[0x84];
    OSTime times[8];
} ProfilerRecord;

typedef struct ProfilerFrameDataAC80 {
    s16 numSoundTimes;
    s16 numVblankTimes;
    OSTime gameTimes[5];
    OSTime gfxTimes[3];
    OSTime soundTimes[8];
    OSTime vblankTimes[8];
} ProfilerFrameDataAC80;

typedef struct ProfilerStateAC80 {
    /* 0x000 */ ProfilerFrameDataAC80 data[3];
    /* 0x258 */ s16 unk_258;
    /* 0x25A */ s16 frameIdx1;
    /* 0x25C */ s16 frameIdx2;
} ProfilerStateAC80;

typedef struct ProfilerFrameDataB0F0 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ OSTime gameTimes[3];
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ OSTime gfxTimes[3];
    /* 0x48 */ u8 unk_48[0x80];
} ProfilerFrameDataB0F0; // size = 0xC8

typedef struct ProfilerB0F0 {
    /* 0x000 */ ProfilerFrameDataB0F0 data[3];
    /* 0x258 */ s16 unk_258;
    /* 0x25A */ s16 frameIdx1;
    /* 0x25C */ s16 frameIdx2;
} ProfilerB0F0;


/* Function prototypes */
void profiler_log_worker_time(s32 arg0);
OSTime profiler_log_gfx_time(s32 arg0);
void profiler_log_vblank_time(void);
void draw_profiler_bar_cpu(u64 start, u64 endA, u64 endB, s16 y, u16 color);
void draw_profiler_bar_cpu_keep_max(OSTime start, OSTime end, s16 posY, s16 *last_max, s16 *reset_ctr);
void draw_reference_profiler_bars(void);
void draw_profiler_mode_1(void);
void draw_profiler_mode_0(void);
void draw_profiler(s32 profiler_mode);
void print_profiler_metrics(void);
void clear_profiler_data(void);
void func_8000B28C(void);
u32 set_get_time_diff(s32 arg0);


void draw_profiler_rect(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

#endif // _AC80_H_
