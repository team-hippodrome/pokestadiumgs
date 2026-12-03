#include "global.h"
#include "gb_tower_emulator.h"

// Audio output settings, filled in by func_8150DD20.
typedef struct GbAudioOutputConfig {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u16 frequency; // requested AI sample rate (48000 Hz)
    /* 0x04 */ s16 actualFrequency; // rate returned by osAiSetFrequency
    /* 0x06 */ s16 samplesPerFrame; // frequency / D_81535E1C, rounded up to 16
    /* 0x08 */ s16 maxSamplesPerFrame; // samplesPerFrame + 16
    /* 0x0A */ s16 minSamplesPerFrame; // samplesPerFrame - 16
} GbAudioOutputConfig;

// These still live in the fragment's asm data and bss segments.
extern s32 D_8152C25C; // size in bytes of D_81535E50 to clear
extern s32 D_8152C260; // usable size of D_81535E50 for D_81535DC0
extern f32 D_8152E6E0;
extern f32 D_8152E6E4;
extern f32 D_8152E6E8;
extern u64 D_81535D90[];
extern GbAudioHeap D_81535DC0;
extern GbAudioOutputConfig D_81535DD0;
extern volatile s32 D_81535E08;
extern s32 D_81535E14;
extern f32 D_81535E18;
extern s32 D_81535E1C; // video frame rate; divides the AI rate into samplesPerFrame
extern s16* D_81535E20[3]; // triple-buffered stereo output, 0xFC0 bytes each
extern s16 D_81535E2C[3];
extern s16 D_81535E32;
extern volatile s32 D_81535E3C;
extern u64 D_81535E40;
extern u64 D_81535E50[]; // arena for D_81535DC0


// Like alHeapDBAlloc: carves a 16-byte aligned block and zeroes it. Returns 0 when the
// arena is full.
u32 func_8150DC20(GbAudioHeap* heap, s32 size) {
    s32 aligned_size;
    u32 allocation;
    u32 cursor;

    aligned_size = ALIGN16(size);
    allocation = heap->cur;
    if ((heap->base + heap->len) >= (allocation + aligned_size)) {
        heap->cur += aligned_size;
        cursor = allocation;
        while (cursor < heap->cur) {
            *((u8*)cursor++) = 0;
        }
    } else {
        return 0;
    }
    heap->count++;
    return allocation;
}

// func_8150DC20 without the clear.
s32 func_8150DCA0(GbAudioHeap* heap, s32 size) {
    s32 allocation;
    u32 aligned_size;

    aligned_size = ALIGN16(size);
    allocation = heap->cur;
    if ((heap->base + heap->len) >= (heap->cur + aligned_size)) {
        heap->cur = aligned_size + allocation;
    } else {
        return 0;
    }
    heap->count++;
    return allocation;
}

// Like alHeapInit.
void func_8150DCF8(GbAudioHeap* heap, s32 base, s32 len) {
    heap->base = ALIGN16(base);
    heap->cur = ALIGN16(base);
    heap->len = (s32)(len - (base & 0xF));
    heap->count = 0;
}

// Clears the audio arena and state, sets the AI to 48 kHz, derives the per-frame sample
// budget from the TV type's frame rate and allocates the three output buffers.
void func_8150DD20(void) {
    u64* bss_cursor;
    s16* length_cursor;
    s32 sample_index;
    u32 remaining;
    s16* buffer_cursor;
    s32 i;

    D_81535E3C = 0;
    for (i = 0; i < D_8152C25C / 8; i++) {
        D_81535E50[i] = 0;
    }
    bss_cursor = D_81535D90;
    remaining = (u32)((s32)&D_81535E40 - (s32)D_81535D90) >> 3;
    if ((s32)remaining >= 0) {
        do {
            remaining--;
            *bss_cursor = 0;
            ++bss_cursor;
        } while ((s32)remaining >= 0);
    }
    switch (osTvType) {
        case OS_TV_PAL:
            D_81535E18 = D_8152E6E0;
            D_81535E1C = 50;
            break;
        case OS_TV_MPAL:
            D_81535E18 = D_8152E6E4;
            D_81535E1C = 60;
            break;
        case OS_TV_NTSC:
        default:
            D_81535E18 = D_8152E6E8;
            D_81535E1C = 60;
            break;
    }
    D_81535DD0.frequency = 48000;
    D_81535DD0.actualFrequency = osAiSetFrequency(D_81535DD0.frequency);
    D_81535DD0.samplesPerFrame = (s16)(((D_81535DD0.frequency / D_81535E1C) + 0xF) & ~0xF);
    length_cursor = D_81535E2C;
    D_81535DD0.minSamplesPerFrame = (s16)(D_81535DD0.samplesPerFrame - 16);
    D_81535DD0.maxSamplesPerFrame = (s16)(D_81535DD0.samplesPerFrame + 16);
    do {
        *length_cursor = 160;
        length_cursor++;
    } while (length_cursor < &D_81535E32);
    D_81535E08 = 0;
    D_81535E14 = 0;
    func_8150DCF8(&D_81535DC0, (s32)D_81535E50, D_8152C260);
    for (i = 0; i < 3; i++) {
        D_81535E20[i] = (s16*)func_8150DCA0(&D_81535DC0, 0xFC0);
        buffer_cursor = D_81535E20[i];
        for (sample_index = 0; sample_index != 0xFC0 / 2; sample_index++) {
            *buffer_cursor = 0;
            buffer_cursor++;
        }
    }
}
