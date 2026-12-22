#ifndef _2CA0_H_
#define _2CA0_H_

#include "global.h"

/* MIPS relocation types processed by Memmap_RelocateFragment. */
#define R_MIPS_32 2
#define R_MIPS_26 4
#define R_MIPS_HI16 5
#define R_MIPS_LO16 6

/* Base virtual address and byte size for one RDP segment or loaded fragment slot. */
typedef struct MemoryMap {
    /* 0x00 */ void* base;
    /* 0x04 */ u32 size;
} MemoryMap; // size = 0x08

/* Leading header of a dynamically loaded fragment binary ("FRAGMENT"). */
typedef struct MemmapFragment {
    /* 0x00 */ u32 inst[2];
    /* 0x08 */ char magic[8];
    /* 0x10 */ u32 headerSize;
    /* 0x14 */ u32 relocOffset;
    /* 0x18 */ u32 sizeInRom;
    /* 0x1C */ u32 sizeInRam;
    /* 0x20 */ char data[1];
} MemmapFragment; // size = 0x20

/* Relocation table appended at fragment + fragment->relocOffset before BSS zeroing. */
typedef struct MemmapRelocTable {
    /* 0x00 */ u32 nRelocations;
    /* 0x04 */ u32 relocations[1];
} MemmapRelocTable;

extern MemoryMap gSegments[16];   /* D_800CC5B0 */
extern MemoryMap gFragments[240]; /* D_800CC630 */

/* Function prototypes */
void Memmap_SetSegmentMap(s32 id, s32 vaddr, s32 size);
s32 Memmap_GetSegmentBaseVaddr(s32 id);
u32 Memmap_GetSegmentVaddr(u32 mask);
s32 Memmap_GetSegmentVaddrMask(s32 id, s32 addr);
void Memmap_ClearSegmentMemmap(s32 id);
void Memmap_SetSegments(Gfx** gdl_p);
void Memmap_RelocateFragment(u32 id, MemmapFragment* fragment);
void Memmap_SetFragmentMap(s32 id, s32 vaddr, s32 size);
s32 Memmap_GetFragmentBaseVaddr(s32 id);
u32 Memmap_GetFragmentVaddr(u32 addr);
s32 Memmap_GetFragmentVaddrMask(s32 id, s32 addr);
void Memmap_ClearFragmentMemmap(s32 id);
u32 Memmap_GetLoadedFragmentVaddr(u32 addr);

#endif // _2CA0_H_
