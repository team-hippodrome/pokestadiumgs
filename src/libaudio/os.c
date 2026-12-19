#include "global.h"
#include "libaudio/os.h"

/* Invalidates CPU data cache lines for [buf, buf + size) with interrupts disabled.
 * Matches Majora's Mask Audio_InvalDCache (src/audio/lib/dcache.c) and Ocarina of Time
 * Audio_InvalDCache (src/audio/internal/os.c). */
void Audio_InvalDCache(void* buf, s32 size) {
    u32 prev_mask;

    prev_mask = osSetIntMask(1U);
    osInvalDCache(buf, size);
    osSetIntMask(prev_mask);
}

/* Flushes CPU data cache lines for [buf, buf + size) to RDRAM with interrupts disabled.
 * Matches Majora's Mask Audio_WritebackDCache (src/audio/lib/dcache.c) and Ocarina of Time
 * Audio_WritebackDCache (src/audio/internal/os.c). */
void Audio_WritebackDCache(void* buf, s32 size) {
    u32 prev_mask;

    prev_mask = osSetIntMask(1U);
    osWritebackDCache(buf, size);
    osSetIntMask(prev_mask);
}

/* Submits the next stereo PCM DMA buffer (KSEG0 address, byte length) to the N64 Audio
 * Interface, applying the 8 KiB (0x2000) hardware-boundary address workaround.
 * Matches Majora's Mask / Ocarina of Time's custom osAiSetNextBuffer (aisetnextbuf.c / os.c),
 * which replaces osVirtualToPhysical with OS_K0_TO_PHYSICAL and inlines the AI FIFO check.
 * //!bug: updates Audio_AiHdwrBugFlag before checking AI_STATUS_FIFO_FULL, so a rejected
 * transfer (-1) still mutates the workaround flag for the next call. */
s32 Audio_AiSetNextBuffer(void* buf_ptr, s32 size) {
    char* bptr = buf_ptr;
    register s32 status;

    // FAKE: D_8008FAA0 is an alias of Audio_AiHdwrBugFlag; separate symbol names prevent
    // IDO from caching the address in a register across the read and store.
    if (D_8008FAA0 != 0) {
        bptr = (char*)buf_ptr - 0x2000;
    }

    if ((((u32)buf_ptr + size) & 0x1FFF) == 0) {
        Audio_AiHdwrBugFlag = 1;
    } else {
        Audio_AiHdwrBugFlag = 0;
    }

    status = IO_READ(AI_STATUS_REG);
    if (status & AI_STATUS_FIFO_FULL) {
        return -1;
    }

    IO_WRITE(AI_DRAM_ADDR_REG, OS_K0_TO_PHYSICAL(bptr));
    IO_WRITE(AI_LEN_REG, size);
    return 0;
}

/* Selects the active 64DD disk type (0..6) for LBA byte-size lookups by pointing
 * sAudioDiskZoneLbaStarts into sAudioDiskZoneLbaTable (stride 17 s16 = 0x22 bytes) and
 * sAudioDiskZoneSizeIndices into sAudioDiskZoneSizeIndexTable (stride 16 s8 = 0x10 bytes).
 * Unused in retail; identical to Majora's Mask func_80194804 (src/audio/lib/aisetnextbuf.c). */
void AudioDisk_SelectDiskType(s32 disk_type) {
    sAudioDiskZoneLbaStarts = (disk_type * 0x22) + &sAudioDiskZoneLbaTable;
    sAudioDiskZoneSizeIndices = (disk_type * 0x10) + &sAudioDiskZoneSizeIndexTable;
}

/* Returns the byte size (19720 down to 9520 bytes) of 64DD user-area logical block lba
 * for the currently selected disk type, or 0 if out of range. Table values match libleo
 * LEOBYTE_TBL2 / LEOVZONE_PZONEHD_TBL / (LEOVZONE_TBL - 0x18). Unused in retail; identical
 * to Majora's Mask func_80194840 (src/audio/lib/aisetnextbuf.c).
 * //!bug: loop bound i < 16 stops before boundary entry 16 (LBA 4292), so virtual zone 15
 * falls through and returns 0. */
s32 AudioDisk_GetLbaByteSize(s32 lba) {
    s32 zone_index = 0;
    s32 i;

    for (i = 1; i < 16; i++) {
        if (lba < ((s16*)sAudioDiskZoneLbaStarts)[i]) {
            break;
        }
        zone_index++;
    }
    if (i == 16) {
        return 0;
    }
    zone_index = ((s8*)sAudioDiskZoneSizeIndices)[zone_index];
    return sAudioDiskZoneBlockSizes[zone_index];
}

/* Normalizes a 64DD (*lba, *byte_offset) position by repeatedly subtracting the current
 * logical block's byte size and advancing *lba until *byte_offset fits within one block.
 * Returns 0 on success or -1 if lba reaches an out-of-range block (size 0). Unused in retail;
 * identical to Majora's Mask func_801948B0 (src/audio/lib/aisetnextbuf.c). */
s32 AudioDisk_AdvanceLbaByBytes(s32* lba, s32* byte_offset) {
    s32 block_size;
    s32 cur_lba;
    s32 cur_offset;

    cur_lba = *lba;
    cur_offset = *byte_offset;
loop_1:
    block_size = AudioDisk_GetLbaByteSize(cur_lba);
    if (block_size == 0) {
        return -1;
    }
    if (cur_offset >= block_size) {
        cur_offset -= block_size;
        cur_lba += 1;
        goto loop_1;
    }
    *lba = cur_lba;
    *byte_offset = cur_offset;
    return 0;
}
