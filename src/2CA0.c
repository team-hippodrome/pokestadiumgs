#include "global.h"
#include "2CA0.h"

extern void _bzero(void*, s32);

/* Sets the base virtual address and byte size for RDP segment slot id (0..15). */
void Memmap_SetSegmentMap(s32 id, s32 vaddr, s32 size) {
    MemoryMap* table = gSegments;

    table[id].base = (void*)vaddr;
    table[id].size = size;
}

/* Returns the base virtual address registered for RDP segment slot id (0..15). */
s32 Memmap_GetSegmentBaseVaddr(s32 id) {
    return (s32)gSegments[id].base;
}

/* Resolves a segmented address (0x0YZZZZZZ: nibble 7 must be 0, nibble 6 is segment id,
 * low 24 bits are byte offset) to its mapped RAM virtual address when that segment is set. */
u32 Memmap_GetSegmentVaddr(u32 mask) {
    if ((mask >> 28) == 0) {
        u32 id = (mask & 0x0F000000) >> 24;
        u32 offset = mask & 0x00FFFFFF;

        if ((u32)gSegments[id].base != 0) {
            mask = (u32)gSegments[id].base + offset;
        }
    }
    return mask;
}

/* Converts a RAM virtual address addr inside segment slot id into its segmented bitmask
 * (id << 24 | offset), or returns 0 if addr falls outside the mapped range. */
s32 Memmap_GetSegmentVaddrMask(s32 id, s32 addr) {
    MemoryMap* entry = &gSegments[id];
    u32 offset = (u32)addr - (u32)entry->base;

    if (offset >= entry->size) {
        return 0;
    }
    return (id << 24) | offset;
}

/* Clears the base virtual address and byte size of RDP segment slot id. */
void Memmap_ClearSegmentMemmap(s32 id) {
    MemoryMap* table = gSegments;

    table[id].base = 0;
    table[id].size = 0;
}

/* Emits 16 gSPSegment commands onto *gdl_p binding each RDP segment 0..15 to the physical
 * address of gSegments[segment].base. */
void Memmap_SetSegments(Gfx** gdl_p) {
    MemoryMap* entry;
    Gfx* gdl;
    u32 segment;

    gdl = *gdl_p;
    entry = gSegments;
    for (segment = 0; segment < 16; segment++) {
        gSPSegment(gdl++, segment, osVirtualToPhysical(entry[segment].base));
    }
    *gdl_p = gdl;
}

/* Registers fragment in gFragments[id], patches all R_MIPS_32/26/HI16/LO16 relocations in
 * place from its trailing MemmapRelocTable, zeroes the relocation table / BSS tail, and
 * flushes the data cache so the relocated fragment can be executed. */
void Memmap_RelocateFragment(u32 id, MemmapFragment* fragment) {
    u32 is_lo_neg;
    u32* lui_refs[32];
    u32 lui_vals[32];
    u32* lui_inst_ref;
    u32* reloc_data_p;
    u32 reloc_size;
    MemmapRelocTable* reloc_info;
    UNUSED u32 reloc_offset; // FAKE: unused local preserves IDO stack frame layout.
    u32 reloc;
    u32 reloc_vaddr;
    u32 i;
    u32* reg_val_p;
    UNUSED s32 pad; // FAKE: unused stack slot preserves IDO frame layout.

    reloc_offset = fragment->relocOffset;
    reloc_size = fragment->sizeInRam - fragment->relocOffset;
    reloc_info = (MemmapRelocTable*)((u32)fragment->relocOffset + (u32)fragment);

    osInvalICache(fragment, fragment->sizeInRam);
    osInvalDCache(fragment, fragment->sizeInRam);
    Memmap_SetFragmentMap(id, (u32)fragment, fragment->sizeInRam);

    for (i = 0; i < reloc_info->nRelocations; i++) {
        reloc = reloc_info->relocations[i];
        reloc_data_p = (u32*)((reloc & 0x00FFFFFF) + (u32)fragment);

        switch ((reloc & 0x7F000000) >> 24) {
            case R_MIPS_32:
                *reloc_data_p = Memmap_GetFragmentVaddr(*reloc_data_p);
                break;
            case R_MIPS_26:
                *reloc_data_p =
                    (((u32)(Memmap_GetFragmentVaddr(((*reloc_data_p * 4) & 0x0FFFFFFC) + 0x80000000) & 0x0FFFFFFF) >>
                      2) |
                     (*reloc_data_p & 0xFC000000));
                break;
            case R_MIPS_HI16:
                lui_refs[(*reloc_data_p >> 16) & 0x1F] = reloc_data_p;
                lui_vals[(*reloc_data_p >> 16) & 0x1F] = *reloc_data_p;
                break;
            case R_MIPS_LO16:
                lui_inst_ref = lui_refs[(*reloc_data_p >> 21) & 0x1F];
                reg_val_p = &lui_vals[(*reloc_data_p >> 21) & 0x1F];

                reloc_vaddr = Memmap_GetFragmentVaddr((*reg_val_p << 16) + (s16)*reloc_data_p);
                is_lo_neg = (reloc_vaddr & 0x8000) ? 1 : 0;
                *lui_inst_ref = (*lui_inst_ref & 0xFFFF0000) | ((reloc_vaddr >> 16) + is_lo_neg);
                *reloc_data_p = (*reloc_data_p & 0xFFFF0000) | (reloc_vaddr & 0xFFFF);
                break;
        }
    }
    if (reloc_size != 0) {
        _bzero((void*)((u32)fragment->relocOffset + (u32)fragment), reloc_size);
    }
    osWritebackDCache(fragment, fragment->sizeInRam);
}

/* Sets the base virtual address and byte size for loaded fragment slot id (0..239). */
void Memmap_SetFragmentMap(s32 id, s32 vaddr, s32 size) {
    MemoryMap* table = gFragments;

    table[id].base = (void*)vaddr;
    table[id].size = size;
}

/* Returns the base virtual address registered for loaded fragment slot id (0..239). */
s32 Memmap_GetFragmentBaseVaddr(s32 id) {
    return (s32)gFragments[id].base;
}

/* Resolves a nominal fragment address in [0x81000000, 0x90000000) (slot = ((addr >> 20) & 0xFF) - 0x10,
 * offset = addr & 0xFFFFF) to its relocated RAM virtual address when that slot is loaded. */
u32 Memmap_GetFragmentVaddr(u32 addr) {
    u32 id;
    u32 offset;

    if ((addr >= 0x81000000U) && (addr < 0x90000000U)) {
        id = ((addr & 0x0FF00000) >> 20) - 0x10;
        offset = addr & 0x000FFFFF;
        if ((u32)gFragments[id].base != 0) {
            addr = (u32)gFragments[id].base + offset;
        }
    }
    return addr;
}

/* Converts a RAM virtual address addr inside fragment slot id into its nominal fragment
 * address (0x80000000 | ((id + 0x10) << 20) | offset), or returns 0 if out of bounds. */
s32 Memmap_GetFragmentVaddrMask(s32 id, s32 addr) {
    MemoryMap* entry = &gFragments[id];
    u32 offset = (u32)addr - (u32)entry->base;

    if (offset >= entry->size) {
        return 0;
    }
    return (((id + 0x10) << 20) | 0x80000000) | offset;
}

/* Clears the base virtual address and byte size of fragment slot id. */
void Memmap_ClearFragmentMemmap(s32 id) {
    MemoryMap* table = gFragments;

    table[id].base = 0;
    table[id].size = 0;
}

/* Searches all 240 fragment slots in gFragments for one containing RAM address addr and
 * returns its nominal fragment address (0x80000000 | ((id + 0x10) << 20) | diff), or 0 if none matches. */
u32 Memmap_GetLoadedFragmentVaddr(u32 addr) {
    MemoryMap* frag_list;
    s32 i;

    for (i = 0, frag_list = gFragments; i < 240; i++, frag_list++) {
        if (addr >= (u32)frag_list->base) {
            u32 diff = addr - (u32)frag_list->base;

            if (diff < frag_list->size) {
                return ((i + 0x10) << 20) | 0x80000000 | diff;
            }
        }
    }
    return 0;
}
