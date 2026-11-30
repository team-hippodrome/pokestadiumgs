#ifndef _325D0_H_
#define _325D0_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {
    u32 time;
    u16 freq;
    u8 pad6[2];
    u32 sweepPeriod;
    u32 sweepNext;
    s16 volume;
    s16 step;
    u32 envPeriod;
    u32 envNext;
    u16 duty_ticks[2];
    s16 unk20;
    u8 phase;
    u8 pad23;
    u32 nextPhase;
    u32 period;
    u32 length;
    u8 enabled;
} GbPulse1State;

typedef struct {
    u32 time;
    u8 sampleId;
    u8 pad5[3];
    u32 pos;
    f32 pitchStep;
    f32 frac;
    f32 volume;
    f32 step;
    u32 envPeriod;
    u32 envNext;
    u32 length;
    u8 enabled;
} GbNoiseState;

typedef struct {
    u8 sampleId;
    f32 pitchStep;
} GbNoiseEntry;

typedef struct {
    u32 rom;
    u32 size;
} GbNoiseSample;

#endif

#endif // _325D0_H_
