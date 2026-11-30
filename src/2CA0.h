#ifndef _2CA0_H_
#define _2CA0_H_

#include "global.h"

#ifdef VERSION_US

typedef struct SegmentEntry2CA0 {
    void *base;
    u32 size;
} SegmentEntry2CA0;

typedef struct MemmapFragment {
    u32 inst[2];
    char magic[8];
    u32 headerSize;
    u32 relocOffset;
    u32 sizeInRom;
    u32 sizeInRam;
    char data[1];
} MemmapFragment;

typedef struct MemmapRelocTable {
    u32 nRelocations;
    u32 relocations[1];
} MemmapRelocTable;

#endif


/* Function prototypes */
#ifdef VERSION_US
u32 Memmap_GetSegmentVaddr(u32 mask);
s32 Memmap_GetSegmentVaddrMask(s32 arg0, s32 arg1);
void Memmap_SetSegments(Gfx **gdl_p);
void Memmap_RelocateFragment(u32 id, MemmapFragment *fragment);
s32 Memmap_GetFragmentVaddrMask(s32 arg0, s32 arg1);
u32 Memmap_GetLoadedFragmentVaddr(u32 addr);
#endif

#endif // _2CA0_H_
