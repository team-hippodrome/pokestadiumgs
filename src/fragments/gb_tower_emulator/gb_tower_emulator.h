#ifndef _GB_TOWER_EMULATOR_H_
#define _GB_TOWER_EMULATOR_H_

#include "global.h"

// Per-session emulator state. The Transfer Pak functions pass &pfs and &status to the
// libultra osGbpak* calls, and the handwritten core (gb_tower_emulator_core) keeps a
// pointer to it in $gp. Stadium 1's equivalent is unk_D_8122B2C0 (different layout).
typedef struct GbEmuContext {
    /* 0x0000 */ u8 unk_0000[0x5BE4];
    /* 0x5BE4 */ OSGbpakId cartridgeId; // cartridge header read at startup; later reads must match it
    /* 0x5C34 */ OSGbpakId gbpakId; // cartridge header read before each transfer
    /* 0x5C84 */ OSPfs pfs;
    /* 0x5CEC */ u8* transferBuffer;
    /* 0x5CF0 */ u32 gbAddress; // cartridge address of the current Transfer Pak transfer
    /* 0x5CF4 */ s32 transferSize;
    /* 0x5CF8 */ u32 romChecksum; // running byte sum of the ROM read through the Transfer Pak
    /* 0x5CFC */ u8 unk_5CFC[0x4];
    /* 0x5D00 */ u32 probePattern[8]; // 32-byte block written to cartridge RAM and read back
    /* 0x5D20 */ u16 probeAddress; // cartridge RAM offset of the probe block
    /* 0x5D22 */ u16 pakRomBank; // MBC ROM bank last written through the Transfer Pak
    /* 0x5D24 */ u8 unk_5D24[0x20];
    /* 0x5D44 */ u8 probeValid; // set once the probe block has been written and verified
    /* 0x5D45 */ u8 unk_5D45;
    /* 0x5D46 */ u8 unk_5D46[0x5];
    /* 0x5D4B */ u8 status;
    /* 0x5D4C */ u8 unk_5D4C[0x2];
    /* 0x5D4E */ u8 pakRamBank; // MBC RAM bank last written through the Transfer Pak
    /* 0x5D4F */ u8 pakMbcMode; // MBC banking mode last written through the Transfer Pak
    /* 0x5D50 */ u8 unk_5D50[0xA];
    /* 0x5D5A */ u8 rtcRegisters[5]; // cartridge MBC3 clock registers 0x08-0x0C, latched by func_815009E0
} GbEmuContext;

// Bump allocator for the audio output buffers. Same shape and semantics as libultra's
// ALHeap (base, cur, len, count) and alHeapInit/alHeapDBAlloc, with integer addresses.
typedef struct GbAudioHeap {
    /* 0x00 */ s32 base; // 16-byte aligned start of the arena
    /* 0x04 */ s32 cur; // next free address
    /* 0x08 */ s32 len; // usable size in bytes
    /* 0x0C */ s32 count; // number of successful allocations
} GbAudioHeap; // size = 0x10

// Audio output settings, filled in by func_8150DD20.
typedef struct GbAudioOutputConfig {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u16 frequency; // requested AI sample rate (48000 Hz)
    /* 0x04 */ s16 actualFrequency; // rate returned by osAiSetFrequency
    /* 0x06 */ s16 samplesPerFrame; // frequency / D_81535E1C, rounded up to 16
    /* 0x08 */ s16 maxSamplesPerFrame; // samplesPerFrame + 16
    /* 0x0A */ s16 minSamplesPerFrame; // samplesPerFrame - 16
} GbAudioOutputConfig;

#endif
