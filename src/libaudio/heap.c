#include "global.h"
#include "libaudio/heap.h"
#include "libaudio/seqplayer.h"

// Reverb buffer sample header, laid out like Majora's Mask Sample
// (include/audio/soundfont.h).

// Reverb settings record passed to AudioHeap_InitReverb, laid out like Majora's Mask
// ReverbSettings (include/audio/reverb.h).

// Reverb state, laid out like Majora's Mask SynthesisReverb
// (include/audio/reverb.h); D_8011BE90 + 0x18 holds an array of these.
// src/libaudio/synthesis.c declares the synthesis-side view of the same records.
//@src/libaudio/synthesis.c

// Bit 4 of a note's ADSR action byte (playback state + 0x30) requests release.

// Pointer to the 0x100-byte note array, stored at D_8011BE90 + 0x3468.

// 0x14-byte sound font entries; the array pointer is at D_8011BE90 + 0x2BD8.

// First byte of a sequence layer: bit 7 = enabled, bit 6 = finished.

/* Computes one ADSR decay-table entry as 256.0f * updatesPerFrameInvScaled / scale_inv.
 * Matches Majora's Mask AudioHeap_CalculateAdsrDecay. Called by AudioHeap_InitAdsrDecayTable. */
extern f32 D_8011EA8C;
f32 AudioHeap_CalculateAdsrDecay(f32 scale_inv) {
    return 256.0f * D_8011EA8C / scale_inv;
}

// Same code as Majora's Mask AudioHeap_InitAdsrDecayTable (src/audio/lib/heap.c).
// Fills the 256-entry f32 ADSR decay table whose pointer is at D_8011BE90 + 0x345C.
/* Populates the 256-entry f32 ADSR decay curve at gAudioContext.adsrDecayTable.
 * Matches Majora's Mask AudioHeap_InitAdsrDecayTable. Index 0 is 0.0f; 251..255 use fractional divisors. */
void AudioHeap_InitAdsrDecayTable(void) {
    s32 i;

    ((f32*)gAudioContext.adsrDecayTable)[255] = AudioHeap_CalculateAdsrDecay(0.25f);
    ((f32*)gAudioContext.adsrDecayTable)[254] = AudioHeap_CalculateAdsrDecay(0.33f);
    ((f32*)gAudioContext.adsrDecayTable)[253] = AudioHeap_CalculateAdsrDecay(0.5f);
    ((f32*)gAudioContext.adsrDecayTable)[252] = AudioHeap_CalculateAdsrDecay(0.66f);
    ((f32*)gAudioContext.adsrDecayTable)[251] = AudioHeap_CalculateAdsrDecay(0.75f);

    for (i = 128; i < 251; i++) {
        ((f32*)gAudioContext.adsrDecayTable)[i] = AudioHeap_CalculateAdsrDecay(251 - i);
    }

    for (i = 16; i < 128; i++) {
        ((f32*)gAudioContext.adsrDecayTable)[i] = AudioHeap_CalculateAdsrDecay(4 * (143 - i));
    }

    for (i = 1; i < 16; i++) {
        ((f32*)gAudioContext.adsrDecayTable)[i] = AudioHeap_CalculateAdsrDecay(60 * (23 - i));
    }

    ((f32*)gAudioContext.adsrDecayTable)[0] = 0.0f;
}

// Same code as Star Fox 64 AudioHeap_ResetLoadStatus (src/audio/audio_heap.c).
// Load-status arrays: fonts at +0x3364 (100), sample banks at +0x3300 (100),
// sequences at +0x33C8 (140); status 5 is permanent and is kept.
/* Clears non-permanent (status != 5) entries in fontLoadStatus[100], sampleBankLoadStatus[100],
 * and seqLoadStatus[140]. Matches Star Fox 64 AudioHeap_ResetLoadStatus. */
void AudioHeap_ResetLoadStatus(void) {
    s32 i;

    for (i = 0; i < 100; i++) {
        if (gAudioContext.fontLoadStatus[i] != 5) {
            gAudioContext.fontLoadStatus[i] = 0;
        }
    }

    for (i = 0; i < 100; i++) {
        if (gAudioContext.sampleBankLoadStatus[i] != 5) {
            gAudioContext.sampleBankLoadStatus[i] = 0;
        }
    }

    for (i = 0; i < 140; i++) {
        if (gAudioContext.seqLoadStatus[i] != 5) {
            gAudioContext.seqLoadStatus[i] = 0;
        }
    }
}

extern void AudioPlayback_NoteDisable(u8* note);
extern void AudioList_Remove(u8* list_item);
// Same code as Majora's Mask AudioHeap_DiscardFont (src/audio/lib/heap.c).
/* Stops and frees every active note owned by font_id, marking its sequence layer disabled and finished.
 * Matches Majora's Mask AudioHeap_DiscardFont. */
void AudioHeap_DiscardFont(s32 font_id) {
    s32 i;

    for (i = 0; i < gAudioContext.numNotes; i++) {
        u8* note = gAudioContext.notes + i * 0x100;

        if (note[0x33] == font_id) {
            if ((note[0x34] == 0) && (note[0x30] != 0)) {
                ((AudioNote*)note)->layer->enabled = 0;
                ((AudioNote*)note)->layer->finished = 1;
            }

            AudioPlayback_NoteDisable(note);
            AudioList_Remove(note);
            AudioList_PushBack(&D_80121F04, note);
        }
    }
}

// Same code as Majora's Mask AudioHeap_ReleaseNotesForFont (src/audio/lib/heap.c).
/* Triggers an ADSR release on every active note owned by font_id using updatesPerFrameInv.
 * Matches Majora's Mask AudioHeap_ReleaseNotesForFont. */
void AudioHeap_ReleaseNotesForFont(s32 font_id) {
    s32 i;

    for (i = 0; i < gAudioContext.numNotes; i++) {
        u8* note = gAudioContext.notes + i * 0x100;
        u8* playback_state = note + 0x30;

        if (playback_state[3] == font_id) {
            if (playback_state[0] != 0) {
                playback_state[0] = 1;
                ((AudioNotePlaybackState*)playback_state)->adsrFadeOutVel = gAudioContext.updatesPerFrameInv;
                ((AdsrActionBits*)(playback_state + 0x30))->release = 1;
            }
        }
    }
}

// Same code as Majora's Mask AudioHeap_DiscardSequence.
/* Disables every active sequence player currently playing seq_id via AudioScript_SequencePlayerDisable.
 * Matches Majora's Mask AudioHeap_DiscardSequence. */
void AudioHeap_DiscardSequence(s32 seq_id) {
    s32 index;
    index = 0;
    if (gAudioContext.numSequencePlayers > 0) {
        do {
            if ((((AudioEnabledBit*)&gAudioContext.seqPlayerRecords[index])->enabled) &&
                (seq_id == gAudioContext.seqPlayerRecords[index].unk_04)) {
                AudioScript_SequencePlayerDisable((u8 *)gAudioContext.seqPlayers[index]);
            }
            index++;
        } while (index < gAudioContext.numSequencePlayers);
    }
}

extern void Audio_WritebackDCache(s32);
/* Flushes the data cache range via Audio_WritebackDCache (osWritebackDCache wrapper) and returns
 * the KSEG1 uncached alias (addr + 0x20000000) for safe DMA access. //@src/libaudio/os.c */
#ifdef CC_CHECK
s32 AudioHeap_WritebackAndUncache(s32 addr, s32 size) {
    Audio_WritebackDCache(addr);
    addr += 0x20000000;
    return addr;
}
#else
s32 AudioHeap_WritebackAndUncache(s32 addr) {
    Audio_WritebackDCache(addr);
    addr += 0x20000000;
    return addr;
}
#endif

s32 AudioHeap_AllocZeroed();
// Same code as Majora's Mask AudioHeap_AllocZeroedAttemptExternal.
/* Allocates zero-initialized bytes from gAudioContext's external pool (0x8011EBD0) when configured,
 * falling back to the given pool. Matches Majora's Mask AudioHeap_AllocZeroedAttemptExternal. */
s32 AudioHeap_AllocZeroedAttemptExternal(void* pool, s32 size) {
    s32 addr;

    addr = 0;
    if (D_8011EBD0 != 0) {
        addr = AudioHeap_AllocZeroed(
            (void*)((u8*)&D_8011EBC0 + 0x10)); // FAKE: omits size so $a1 carries the size argument unchanged.
    }
    if (addr == 0) {
        addr = AudioHeap_AllocZeroed(pool, size);
    }
    return addr;
}
s32 AudioHeap_Alloc();
// Same code as Majora's Mask AudioHeap_AllocAttemptExternal.
/* Allocates uninitialized bytes from the external pool (0x8011EBD0) when configured,
 * falling back to the given pool. Matches Majora's Mask AudioHeap_AllocAttemptExternal. */
s32 AudioHeap_AllocAttemptExternal(void* pool, s32 size) {
    s32 addr;

    addr = 0;
    if (D_8011EBD0 != 0) {
        addr = AudioHeap_Alloc((void*)((u8*)&D_8011EBC0 + 0x10), size);
    }
    if (addr == 0) {
        addr = AudioHeap_Alloc(pool, size);
    }
    return addr;
}
s32 AudioHeap_Alloc();
s32 AudioHeap_AllocZeroed();
// Same code as Majora's Mask AudioHeap_AllocDmaMemory.
/* Allocates from pool and returns the writeback-flushed KSEG1 uncached address (or 0 on failure).
 * Matches Majora's Mask AudioHeap_AllocDmaMemory. */
s32 AudioHeap_AllocDmaMemory(void* pool, s32 size) {
#ifndef CC_CHECK
    s32 AudioHeap_WritebackAndUncache();
#endif
    s32 result = AudioHeap_Alloc(pool, size);
    if (result != 0) {
        result = AudioHeap_WritebackAndUncache(result, size);
    }
    return result;
}

// Same code as Majora's Mask AudioHeap_AllocDmaMemoryZeroed.
/* Allocates zeroed memory from pool and returns the writeback-flushed KSEG1 uncached address.
 * Matches Majora's Mask AudioHeap_AllocDmaMemoryZeroed. */
s32 AudioHeap_AllocDmaMemoryZeroed(void* pool, s32 size) {
#ifndef CC_CHECK
    s32 AudioHeap_WritebackAndUncache();
#endif
    s32 result = AudioHeap_AllocZeroed(pool, size);
    if (result != 0) {
        result = AudioHeap_WritebackAndUncache(result, size);
    }
    return result;
}

// Same code as Majora's Mask AudioHeap_AllocZeroed.
/* Allocates 16-byte-aligned memory from pool and clears every byte up to the new cursor to zero.
 * Matches Majora's Mask AudioHeap_AllocZeroed. */
s32 AudioHeap_AllocZeroed(u8* pool, s32 size) {
    s32 addr;
    u8* cursor;
    addr = AudioHeap_Alloc(pool, size);
    if (addr != 0) {
        cursor = (u8*)addr;
        if ((u32)addr < (u32)((AudioAllocPool*)pool)->curAddr) {
            do {
                *cursor = 0;
                cursor += 1;
            } while ((u32)cursor < (u32)((AudioAllocPool*)pool)->curAddr);
        }
    }
    return addr;
}

// Same code as Majora's Mask AudioHeap_TestAlloc: allocates, then gives the space back.
/* Probes whether pool can satisfy size bytes, rolling curAddr and numEntries back on success.
 * Unused in the US ROM. Matches Majora's Mask AudioHeap_TestAlloc. */
s32 AudioHeap_TestAlloc(AudioAllocPool* pool, s32 size) {
    s32 saved;
    s32 result;
    saved = (s32)pool->curAddr;
    result = AudioHeap_Alloc(pool, size);
    if (result != 0) {
        pool->curAddr = (u8*)saved;
        pool->numEntries -= 1;
    }
    return result;
}

#define ALIGN16(val) (((val) + 0xFu) & ~0xFu)
// Same code as Majora's Mask AudioHeap_Alloc (16-byte aligned bump allocation).
/* Performs a 16-byte-aligned bump allocation from an AudioAllocPool, returning 0 if full.
 * Shared by the entire N64 audio driver (notes, fonts, sequences, reverb, and GB APU). */
s32 AudioHeap_Alloc(AudioAllocPool* pool, s32 size) {
    s32 cur_addr;
    u32 aligned_size;

    aligned_size = ALIGN16(size);
    cur_addr = (s32)pool->curAddr;
    if ((u32)(pool->startAddr + pool->size) >= (u32)(pool->curAddr + aligned_size)) {
        pool->curAddr = (u8*)(aligned_size + cur_addr);
    } else {
        return 0;
    }
    pool->numEntries++;
    return cur_addr;
}

// Same code as Majora's Mask AudioHeap_InitPool.
/* Initializes an AudioAllocPool header aligned up to 16 bytes with size reduced by the alignment.
 * Matches Majora's Mask AudioHeap_InitPool. */
void AudioHeap_InitPool(u8* pool, s32 start_addr, s32 size) {
    s32 aligned = (start_addr + 0xF) & ~0xF;
    ((AudioAllocPool*)pool)->startAddr = (u8*)aligned;
    ((AudioAllocPool*)pool)->curAddr = (u8*)aligned;
    ((AudioAllocPool*)pool)->size = size - (start_addr & 0xF);
    ((AudioAllocPool*)pool)->numEntries = 0;
}

// Same code as Majora's Mask AudioHeap_InitPersistentCache.
/* Resets a persistent audio cache's entry count and underlying pool cursor.
 * Matches Majora's Mask AudioHeap_InitPersistentCache. */
void AudioHeap_InitPersistentCache(u8* persistent) {
    ((AudioPersistentCache*)persistent)->pool.numEntries = 0;
    ((AudioPersistentCache*)persistent)->numEntries = 0;
    ((AudioPersistentCache*)persistent)->pool.curAddr = ((AudioPersistentCache*)persistent)->pool.startAddr;
}

// Same code as Majora's Mask AudioHeap_InitTemporaryCache.
/* Resets a two-sided temporary audio cache (slot 0 grows up from start, slot 1 down from end).
 * Matches Majora's Mask AudioHeap_InitTemporaryCache. */
void AudioHeap_InitTemporaryCache(void* temporary) {
    AudioTemporaryCache* p = (AudioTemporaryCache*)temporary;
    u8* value = p->pool.startAddr;
    p->pool.numEntries = 0;
    p->nextSide = 0;
    p->entries[1].addr = value;
    p->entries[1].addr += p->pool.size;
    p->entries[0].id = -1;
    p->entries[1].id = -1;
    p->pool.curAddr = value;
    p->entries[0].addr = value;
}

// Same code as Majora's Mask AudioHeap_ResetPool.
/* Resets an AudioAllocPool's entry count and cursor back to startAddr.
 * Unused in the US ROM. Matches Majora's Mask AudioHeap_ResetPool. */
void AudioHeap_ResetPool(u8* pool) {
    ((AudioAllocPool*)pool)->numEntries = 0;
    ((AudioAllocPool*)pool)->curAddr = ((AudioAllocPool*)pool)->startAddr;
}

extern void AudioHeap_UnapplySampleBankCache(s32 sample_bank_id);
// Same code as Majora's Mask AudioHeap_PopPersistentCache.
/* Removes the most recently appended entry from the persistent cache (0 = seq, 1 = font, 2 = bank),
 * discarding its font notes or sample-bank cache mapping and clearing its load status. */
void AudioHeap_PopPersistentCache(s32 table_type) {
    AudioPersistentCache* state;
    u32 count;
    AudioAllocPool* first;
    u8* value;
    u8* flags;

    switch (table_type) {
        case 0:
            state = (AudioPersistentCache*)&D_8011EC50;
            flags = &D_8011F258;
            break;
        case 1:
            state = (AudioPersistentCache*)&D_8011ED60;
            flags = &D_8011F1F4;
            break;
        case 2:
            state = (AudioPersistentCache*)&D_8011EE70;
            flags = &D_8011F190;
            break;
    }
    count = state->numEntries;
    first = &state->pool;
    if (count != 0) {
        value = state->entries[count - 1].addr;
        first->numEntries--;
        first->curAddr = value;
        if (table_type == 2) {
            AudioHeap_UnapplySampleBankCache(state->entries[state->numEntries - 1].id);
        }
        if (table_type == 1) {
            AudioHeap_DiscardFont(state->entries[state->numEntries - 1].id);
        }
        flags[state->entries[state->numEntries - 1].id] = 0;
        state->numEntries--;
    }
}

extern u8 D_8011EBE0;

// Same code as Majora's Mask AudioHeap_InitMainPool.
/* Splits the raw audio heap into initPool (0x8011EBE0) and sessionPool (0x8011EBC0) and clears
 * externalPool.startAddr. Called once during audio driver startup. //@src/libaudio/load.c */
void AudioHeap_InitMainPool(s32 init_pool_size) {
    AudioHeap_InitPool(&D_8011EBE0, D_8011F2F0, init_pool_size);
    AudioHeap_InitPool(&D_8011EBC0, (s32)gAudioContext.audioHeap + init_pool_size,
                       gAudioContext.audioHeapSize - init_pool_size);
    D_8011EBD0 = 0;
}

extern AudioAllocPool D_8011EC20;
u8* AudioHeap_AllocTemporarySampleCacheEntry();
u8* AudioHeap_AllocPersistentSampleCacheEntry(u32);
// Same code as Majora's Mask AudioHeap_InitSessionPool.
/* Carves miscPool (0x8011EBF0) and cachePool (0x8011EC20) out of sessionPool.
 * Matches Majora's Mask AudioHeap_InitSessionPool. */
void AudioHeap_InitSessionPool(void* split) {
    gAudioContext.sessionPoolCurAddr = gAudioContext.sessionPoolStartAddr;
    AudioHeap_InitPool(&D_8011EBF0, AudioHeap_Alloc(&D_8011EBC0, ((AudioSessionPoolSplit*)split)->wantSeq),
                       ((AudioSessionPoolSplit*)split)->wantSeq);
    AudioHeap_InitPool((u8*)&D_8011EC20, AudioHeap_Alloc(&D_8011EBC0, ((AudioSessionPoolSplit*)split)->wantCustom),
                       ((AudioSessionPoolSplit*)split)->wantCustom);
}

// Same code as Majora's Mask AudioHeap_InitCachePool.
/* Carves persistentCommonPool (0x8011EC30) and temporaryCommonPool (0x8011EC40) out of cachePool.
 * Matches Majora's Mask AudioHeap_InitCachePool. */
void AudioHeap_InitCachePool(void* split) {
    gAudioContext.cachePoolCurAddr = gAudioContext.cachePoolStartAddr;
    AudioHeap_InitPool(&D_8011EC30,
                       AudioHeap_Alloc(&D_8011EC20, ((AudioCachePoolSplit*)split)->persistentCommonPoolSize),
                       ((AudioCachePoolSplit*)split)->persistentCommonPoolSize);
    AudioHeap_InitPool(&D_8011EC40,
                       AudioHeap_Alloc(&D_8011EC20, ((AudioCachePoolSplit*)split)->temporaryCommonPoolSize),
                       ((AudioCachePoolSplit*)split)->temporaryCommonPoolSize);
}

// Same code as Majora's Mask AudioHeap_InitPersistentPoolsAndCaches.
/* Allocates and initializes the persistent sequence, font, and sample-bank cache pools.
 * Matches Majora's Mask AudioHeap_InitPersistentPoolsAndCaches. */
void AudioHeap_InitPersistentPoolsAndCaches(void* split) {
    gAudioContext.persistentCommonPoolCurAddr = gAudioContext.persistentCommonPoolStartAddr;
    AudioHeap_InitPool(&D_8011EC54, AudioHeap_Alloc(&D_8011EC30, ((AudioCommonPoolSplit*)split)->seqCacheSize),
                       ((AudioCommonPoolSplit*)split)->seqCacheSize);
    AudioHeap_InitPool(&D_8011ED64, AudioHeap_Alloc(&D_8011EC30, ((AudioCommonPoolSplit*)split)->fontCacheSize),
                       ((AudioCommonPoolSplit*)split)->fontCacheSize);
    AudioHeap_InitPool(&D_8011EE74, AudioHeap_Alloc(&D_8011EC30, ((AudioCommonPoolSplit*)split)->sampleBankCacheSize),
                       ((AudioCommonPoolSplit*)split)->sampleBankCacheSize);
    AudioHeap_InitPersistentCache(&D_8011EC50);
    AudioHeap_InitPersistentCache(&D_8011ED60);
    AudioHeap_InitPersistentCache(&D_8011EE70);
}

// Same code as Majora's Mask AudioHeap_InitTemporaryPoolsAndCaches.
/* Allocates and initializes the temporary sequence, font, and sample-bank cache pools.
 * Matches Majora's Mask AudioHeap_InitTemporaryPoolsAndCaches. */
void AudioHeap_InitTemporaryPoolsAndCaches(void* split) {
    gAudioContext.temporaryCommonPoolCurAddr = gAudioContext.temporaryCommonPoolStartAddr;
    AudioHeap_InitPool(&D_8011ED28, AudioHeap_Alloc(&D_8011EC40, ((AudioCommonPoolSplit*)split)->seqCacheSize),
                       ((AudioCommonPoolSplit*)split)->seqCacheSize);
    AudioHeap_InitPool(&D_8011EE38, AudioHeap_Alloc(&D_8011EC40, ((AudioCommonPoolSplit*)split)->fontCacheSize),
                       ((AudioCommonPoolSplit*)split)->fontCacheSize);
    AudioHeap_InitPool(&D_8011EF48, AudioHeap_Alloc(&D_8011EC40, ((AudioCommonPoolSplit*)split)->sampleBankCacheSize),
                       ((AudioCommonPoolSplit*)split)->sampleBankCacheSize);
    AudioHeap_InitTemporaryCache(&D_8011ED24);
    AudioHeap_InitTemporaryCache(&D_8011EE34);
    AudioHeap_InitTemporaryCache(&D_8011EF44);
}

// Allocation pool header used by AudioHeap_Alloc and AudioHeap_InitPool.

// Caches at D_8011EC50 (sequences), D_8011ED60 (fonts) and D_8011EE70 (sample banks).

// Bit 31 of a word: the enabled flag of a sequence player (+0x346C) or of a
// note's sample state (note + 0xD0).

extern u8* D_8011F2F8;
extern void AudioLoad_SetFontLoadStatus(s32 font_id, s32 status);

// Same code as Majora's Mask AudioHeap_AllocCached (src/audio/lib/heap.c).
// table_type: 0 = sequence, 1 = font, 2 = sample bank. cache: 0 = temporary,
// 1 = persistent, 2 = either. Load status values: 0 = not loaded, 1 = in progress,
// 2 = complete, 3 = discardable, 4 = maybe discardable.
// D_8011EAB8 is the note count (D_8011BE90 + 0x2C28), D_8011F2F8 the note array
// (D_8011BE90 + 0x3468), and D_8011EA80 the sequence player count.
/* Allocates space for a sequence (0), sound font (1), or sample bank (2) in temporary (0),
 * persistent (1), or either (2) cache, evicting inactive or opposite-side temporary entries as needed.
 * Matches Majora's Mask AudioHeap_AllocCached. */
void* AudioHeap_AllocCached(s32 table_type, s32 size, s32 cache, s32 id) {
    AudioCache* loaded_cache;
    AudioTemporaryCache* temporary_cache;
    AudioAllocPool* temporary_pool;
    void* persistent_addr;
    void* temporary_addr;
    u8 load_status_entry0;
    u8 load_status_entry1;
    s32 i;
    u8* load_status;
    s32 side;

    switch (table_type) {
        case 0:
            loaded_cache = (AudioCache*)&D_8011EC50;
            load_status = &D_8011F258;
            break;

        case 1:
            loaded_cache = (AudioCache*)&D_8011ED60;
            load_status = &D_8011F1F4;
            break;

        case 2:
            loaded_cache = (AudioCache*)&D_8011EE70;
            load_status = &D_8011F190;
            break;
    }

    if (cache == 0) {
        temporary_cache = &loaded_cache->temporary;
        temporary_pool = &temporary_cache->pool;

        if ((s32)temporary_pool->size < (s32)size) {
            return NULL;
        }

        load_status_entry0 = (temporary_cache->entries[0].id == -1) ? 0 : load_status[temporary_cache->entries[0].id];
        load_status_entry1 = (temporary_cache->entries[1].id == -1) ? 0 : load_status[temporary_cache->entries[1].id];

        if (table_type == 1) {
            if (load_status_entry0 == 4) {
                for (i = 0; i < D_8011EAB8; i++) {
                    if ((D_8011F2F8[i * 0x100 + 0x33] == temporary_cache->entries[0].id) &&
                        ((AudioEnabledBit*)(D_8011F2F8 + i * 0x100 + 0xD0))->enabled) {
                        break;
                    }
                }

                if (i == D_8011EAB8) {
                    AudioLoad_SetFontLoadStatus(temporary_cache->entries[0].id, 3);
                    load_status_entry0 = 3;
                }
            }

            if (load_status_entry1 == 4) {
                for (i = 0; i < D_8011EAB8; i++) {
                    if ((D_8011F2F8[i * 0x100 + 0x33] == temporary_cache->entries[1].id) &&
                        ((AudioEnabledBit*)(D_8011F2F8 + i * 0x100 + 0xD0))->enabled) {
                        break;
                    }
                }

                if (i == D_8011EAB8) {
                    AudioLoad_SetFontLoadStatus(temporary_cache->entries[1].id, 3);
                    load_status_entry1 = 3;
                }
            }
        }

        if (load_status_entry0 == 0) {
            temporary_cache->nextSide = 0;
        } else if (load_status_entry1 == 0) {
            temporary_cache->nextSide = 1;
        } else if ((load_status_entry0 == 3) && (load_status_entry1 == 3)) {
            // Use the opposite side from last time.
        } else if (load_status_entry0 == 3) {
            temporary_cache->nextSide = 0;
        } else if (load_status_entry1 == 3) {
            temporary_cache->nextSide = 1;
        } else {
            // Check if there is a side which isn't in active use, if so, evict that one.
            if (table_type == 0) {
                if (load_status_entry0 == 2) {
                    for (i = 0; i < D_8011EA80; i++) {
                        if (((AudioEnabledBit*)&gAudioContext.seqPlayerRecords[i])->enabled &&
                            gAudioContext.seqPlayerRecords[i].unk_04 == temporary_cache->entries[0].id) {
                            break;
                        }
                    }

                    if (i == D_8011EA80) {
                        temporary_cache->nextSide = 0;
                        goto done;
                    }
                }

                if (load_status_entry1 == 2) {
                    for (i = 0; i < D_8011EA80; i++) {
                        if (((AudioEnabledBit*)&gAudioContext.seqPlayerRecords[i])->enabled &&
                            gAudioContext.seqPlayerRecords[i].unk_04 == temporary_cache->entries[1].id) {
                            break;
                        }
                    }

                    if (i == D_8011EA80) {
                        temporary_cache->nextSide = 1;
                        goto done;
                    }
                }
            } else if (table_type == 1) {
                if (load_status_entry0 == 2) {
                    for (i = 0; i < D_8011EAB8; i++) {
                        if ((D_8011F2F8[i * 0x100 + 0x33] == temporary_cache->entries[0].id) &&
                            ((AudioEnabledBit*)(D_8011F2F8 + i * 0x100 + 0xD0))->enabled) {
                            break;
                        }
                    }
                    if (i == D_8011EAB8) {
                        temporary_cache->nextSide = 0;
                        goto done;
                    }
                }

                if (load_status_entry1 == 2) {
                    for (i = 0; i < D_8011EAB8; i++) {
                        if ((D_8011F2F8[i * 0x100 + 0x33] == temporary_cache->entries[1].id) &&
                            ((AudioEnabledBit*)(D_8011F2F8 + i * 0x100 + 0xD0))->enabled) {
                            break;
                        }
                    }
                    if (i == D_8011EAB8) {
                        temporary_cache->nextSide = 1;
                        goto done;
                    }
                }
            }

            // No such luck. Evict the side that wasn't chosen last time, except
            // if it is being loaded into.
            if (temporary_cache->nextSide == 0) {
                if (load_status_entry0 == 1) {
                    if (load_status_entry1 == 1) {
                        goto fail;
                    }
                    temporary_cache->nextSide = 1;
                }
            } else {
                if (load_status_entry1 == 1) {
                    if (load_status_entry0 == 1) {
                        goto fail;
                    }
                    temporary_cache->nextSide = 0;
                }
            }

            if (0) {
            fail:
                // Both sides are being loaded into.
                return NULL;
            }
        }
    done:

        side = temporary_cache->nextSide;

        if (temporary_cache->entries[side].id != -1) {
            if (table_type == 2) {
                AudioHeap_UnapplySampleBankCache(temporary_cache->entries[side].id);
            }

            load_status[temporary_cache->entries[side].id] = 0;

            if (table_type == 1) {
                AudioHeap_DiscardFont(temporary_cache->entries[side].id);
            }
        }

        switch (side) {
            case 0:
                temporary_cache->entries[0].addr = temporary_pool->startAddr;
                temporary_cache->entries[0].id = id;
                temporary_cache->entries[0].size = size;
                temporary_pool->curAddr = temporary_pool->startAddr + size;

                if ((temporary_cache->entries[1].id != -1) &&
                    (temporary_cache->entries[1].addr < temporary_pool->curAddr)) {
                    if (table_type == 2) {
                        AudioHeap_UnapplySampleBankCache(temporary_cache->entries[1].id);
                    }

                    load_status[temporary_cache->entries[1].id] = 0;

                    switch (table_type) {
                        case 0:
                            AudioHeap_DiscardSequence((s32)temporary_cache->entries[1].id);
                            break;

                        case 1:
                            AudioHeap_DiscardFont((s32)temporary_cache->entries[1].id);
                            break;
                    }

                    temporary_cache->entries[1].id = -1;
                    temporary_cache->entries[1].addr = temporary_pool->startAddr + temporary_pool->size;
                }

                temporary_addr = temporary_cache->entries[0].addr;
                break;

            case 1:
                temporary_cache->entries[1].addr =
                    (u8*)((u32)(temporary_pool->startAddr + temporary_pool->size - size) & ~0xF);
                temporary_cache->entries[1].id = id;
                temporary_cache->entries[1].size = size;
                if ((temporary_cache->entries[0].id != -1) &&
                    (temporary_cache->entries[1].addr < temporary_pool->curAddr)) {
                    if (table_type == 2) {
                        AudioHeap_UnapplySampleBankCache(temporary_cache->entries[0].id);
                    }

                    load_status[temporary_cache->entries[0].id] = 0;

                    switch (table_type) {
                        case 0:
                            AudioHeap_DiscardSequence(temporary_cache->entries[0].id);
                            break;

                        case 1:
                            AudioHeap_DiscardFont(temporary_cache->entries[0].id);
                            break;
                    }

                    temporary_cache->entries[0].id = -1;
                    temporary_pool->curAddr = temporary_pool->startAddr;
                }

                temporary_addr = temporary_cache->entries[1].addr;
                break;

            default:
                return NULL;
        }

        temporary_cache->nextSide ^= 1;
        return temporary_addr;
    }

    persistent_addr = (void*)AudioHeap_Alloc(&loaded_cache->persistent.pool, size);
    loaded_cache->persistent.entries[loaded_cache->persistent.numEntries].addr = persistent_addr;

    if (persistent_addr == NULL) {
        switch (cache) {
            case 2:
                return AudioHeap_AllocCached(table_type, size, 0, id);

            case 0:
            case 1:
                return NULL;
        }
    }

    loaded_cache->persistent.entries[loaded_cache->persistent.numEntries].id = id;
    loaded_cache->persistent.entries[loaded_cache->persistent.numEntries].size = size;

    return loaded_cache->persistent.entries[loaded_cache->persistent.numEntries++].addr;
}

s32 AudioHeap_SearchRegularCaches();
s32 AudioHeap_SearchPermanentCache();
void AudioHeap_UnapplySampleCacheForFont();
// Same code as Majora's Mask AudioHeap_SearchCaches (cache 3: the permanent cache only).
/* Looks up an asset in the permanent cache first, then (unless cache == 3) in regular caches.
 * Matches Majora's Mask AudioHeap_SearchCaches. */
s32 AudioHeap_SearchCaches(s32 table_type, s32 cache, s32 id) {
    s32 result = AudioHeap_SearchPermanentCache(table_type, id);
    if (result != 0) {
        return result;
    }
    if (cache == 3) {
        return 0;
    }
    return AudioHeap_SearchRegularCaches(table_type, cache, id);
}

// Same code as Majora's Mask AudioHeap_SearchRegularCaches.
/* Searches the temporary (0), persistent (1), or both (2) caches for (table_type, id).
 * Matches Majora's Mask AudioHeap_SearchRegularCaches. */
s32 AudioHeap_SearchRegularCaches(s32 table_type, s32 cache, s32 id) {
    AudioTemporaryCache* temp;
    AudioCache* base;
    u32 i;
    AudioPersistentCache* persistent;

    switch (table_type) {
        case 0:
            base = (AudioCache*)&D_8011EC50;
            break;
        case 1:
            base = (AudioCache*)&D_8011ED60;
            break;
        case 2:
            base = (AudioCache*)&D_8011EE70;
            break;
    }
    temp = &base->temporary;
    if (cache == 0) {
        if (id == temp->entries[0].id) {
            temp->nextSide = 1;
            return (s32)temp->entries[0].addr;
        }
        if (id == temp->entries[1].id) {
            temp->nextSide = 0;
            return (s32)temp->entries[1].addr;
        }
        return 0;
    }
    persistent = &base->persistent;
    for (i = 0; i < persistent->numEntries; i++) {
        if (id == persistent->entries[i].id) {
            return (s32)persistent->entries[i].addr;
        }
    }
    if (cache == 2) {
        return AudioHeap_SearchCaches(table_type, 0, id);
    }
    return 0;
}

// Same code as Star Fox 64 func_8000CAF4 (src/audio/audio_heap.c).
// Unused here as well. The loop stores into out instead of tmp, so later
// iterations read uninitialized tmp entries.
/* Unused two-pole filter coefficient helper matching Star Fox 64 func_8000CAF4.
 * Contains an original store-target bug writing to out instead of tmp inside the recurrence loop. */
void AudioHeap_CalcTwoPoleFilter(f32 p, f32 q, u16* out) {
    s32 i;
    f32 tmp[16];

    tmp[0] = (f32)(q * 262159.0f);
    tmp[8] = (f32)(p * 262159.0f);
    tmp[1] = (f32)((q * p) * 262159.0f);
    tmp[9] = (f32)(((p * p) + q) * 262159.0f);

    for (i = 2; i < 8; i++) {
        out[i] = q * tmp[i - 2] +
                 p * tmp[i - 1]; //!bug: stores into out instead of tmp, so later iterations read uninitialized tmp.
        out[8 + i] = q * tmp[6 + i] + p * tmp[7 + i];
    }

    for (i = 0; i < 16; i++) {
        out[i] = tmp[i];
    }
}

// Same code as Majora's Mask AudioHeap_ClearFilter.
// clang-format off
/* Zeroes an 8-tap (16-byte) s16 FIR filter buffer in two 4-tap stores.
 * Unused in the US ROM. Matches Majora's Mask AudioHeap_ClearFilter.
 * Kept on one line because IDO's scheduler swaps li a0,8 / move v0,zero when split across lines. */
void AudioHeap_ClearFilter(void* filter) { s32 count = 0; AudioFilterQuad* quad = (AudioFilterQuad*)filter; do { count += 4; quad->tap1 = 0; quad->tap2 = 0; quad->tap3 = 0; quad++; (quad - 1)->tap0 = 0; } while (count != 8); }
// clang-format on

/* Copies an 8-tap s16 low-pass FIR kernel (index 0 is identity) from sLowPassFilterData.
 * Matches Majora's Mask AudioHeap_LoadLowPassFilter. */
void AudioHeap_LoadLowPassFilter(s16* filter, s32 cutoff) {
    s32 i;

    for (i = 0; i < 8; i += 4) {
        filter[i] = ((s16*)sLowPassFilterData)[cutoff * 8 + i];
        filter[i + 1] = ((s16*)sLowPassFilterData)[cutoff * 8 + i + 1];
        filter[i + 2] = ((s16*)sLowPassFilterData)[cutoff * 8 + i + 2];
        filter[i + 3] = ((s16*)sLowPassFilterData)[cutoff * 8 + i + 3];
    }
}

// Same code as Majora's Mask AudioHeap_LoadHighPassFilter (sHighPassFilterData, big-endian like sLowPassFilterData).
/* Copies an 8-tap s16 high-pass FIR kernel (1-indexed) from sHighPassFilterData.
 * Matches Majora's Mask AudioHeap_LoadHighPassFilter. */
void AudioHeap_LoadHighPassFilter(s16* filter, s32 cutoff) {
    s32 i;
    s32 offset = (cutoff - 1) * 8;

    for (i = 0; i < 8; i += 4) {
        filter[i] = ((s16*)sHighPassFilterData)[offset + i];
        filter[i + 1] = ((s16*)sHighPassFilterData)[offset + i + 1];
        filter[i + 2] = ((s16*)sHighPassFilterData)[offset + i + 2];
        filter[i + 3] = ((s16*)sHighPassFilterData)[offset + i + 3];
    }
}

// Same code as Majora's Mask AudioHeap_LoadFilter (src/audio/lib/heap.c).
// sBandStopFilterData holds band-stop and sBandPassFilterData band-pass filter coefficients.
/* Loads an 8-tap FIR filter kernel (identity, low-pass, high-pass, band-stop, or band-pass).
 * Leaves filter untouched when both cutoffs are equal and nonzero. Matches MM AudioHeap_LoadFilter. */
void AudioHeap_LoadFilter(s16* filter, s32 low_pass_cutoff, s32 high_pass_cutoff) {
    s32 i;
    s32 j;
    s32 k;
    s32 cut_off;

    // The filter is left unset when both cutoffs are equal and nonzero.
    if ((low_pass_cutoff == 0) && (high_pass_cutoff == 0)) {
        // Identity filter.
        AudioHeap_LoadLowPassFilter(filter, 0);
    } else if (high_pass_cutoff == 0) {
        AudioHeap_LoadLowPassFilter(filter, low_pass_cutoff);
    } else if (low_pass_cutoff == 0) {
        AudioHeap_LoadHighPassFilter(filter, high_pass_cutoff);
    } else {
        k = 0;
        j = 14;

        cut_off = low_pass_cutoff;
        if (low_pass_cutoff < high_pass_cutoff) {

            for (i = 1; i < cut_off; i++) {
                k += j;
                j--;
            }

            k += high_pass_cutoff - low_pass_cutoff - 1;
            for (i = 0; i < 8; i++) {
                //!bug: reads sBandStopFilterData[k + i] instead of sBandStopFilterData[8 * k + i].
                filter[i] = sBandStopFilterData[k + i];
            }
        } else if (high_pass_cutoff < low_pass_cutoff) {

            cut_off = high_pass_cutoff;
            for (i = 1; i < cut_off; i++) {
                k += j;
                j--;
            }

            k += low_pass_cutoff - high_pass_cutoff - 1;
            for (i = 0; i < 8; i++) {
                //!bug: reads sBandPassFilterData[k + i] instead of sBandPassFilterData[8 * k + i].
                filter[i] = sBandPassFilterData[k + i];
            }
        }
    }
}

// Same code as Majora's Mask AudioHeap_UpdateReverb (empty).
/* Empty per-reverb update stub matching Majora's Mask AudioHeap_UpdateReverb. */
void AudioHeap_UpdateReverb(u8* reverb) {
}

// Same code as Majora's Mask AudioHeap_UpdateReverbs.
/* Calls AudioHeap_UpdateReverb on each active SynthesisReverb (twice per frame when specUnk4 == 2).
 * Matches Majora's Mask AudioHeap_UpdateReverbs. */
void AudioHeap_UpdateReverbs(void) {
    s32 mode;
    s32 i;
    s32 j;
    if (gAudioContext.specUnk4 == 2)
        mode = 2;
    else
        mode = 1;
    i = 0;
    while (i < gAudioContext.numSynthesisReverbs) {
        j = 0;
        while (j < mode) {
            AudioHeap_UpdateReverb((u8*)&gAudioContext.synthesisReverbs[i]);
            j++;
        }
        i++;
    }
}

// Same code as Majora's Mask AudioHeap_ClearAiBuffers (0x540 samples per buffer).
/* Zeroes all 1344 s16 samples of the current AI output buffer and resets its length to minAiBufferLength.
 * Matches Majora's Mask AudioHeap_ClearAiBuffers. */
void AudioHeap_ClearAiBuffers(void) {
    s32 index;
    s32 i;

    index = gAudioContext.curAiBufferIndex;
    i = 0;
    gAudioContext.numSamplesPerFrame[index] = gAudioContext.minAiBufferLength;
    do {
        gAudioContext.aiBuffers[index][i] = 0;
        i++;
    } while (i != 1344);
}

// ADSR action byte of a note (note + 0x60), laid out like Majora's Mask
// AdsrState action.s (include/audio/effects.h); status 0 is disabled.

// Close to Majora's Mask AudioHeap_ResetStep (src/audio/lib/heap.c); GS keeps
// sequence player pointers at D_8011BE90 + 0x604C instead of an inline array.
// Offsets from D_8011BE90: 0x2BDC specUnk4, 0x2BE4 numSamplesPerFrameMax,
// 0x2BF0 sequence player count, 0x2BF8 updatesPerFrameInv, 0x2C28 note count,
// 0x2CF8 AI buffer pointers, 0x2D04 samples per AI buffer, 0x3454 reset status
// (volatile, as in Majora's Mask AudioContext), 0x3458 fade-out frames left,
// 0x3468 note array.
/* Advances the 5-stage audio engine reset state machine (resetStatus 5 -> 0): disables sequence players,
 * releases active notes, waits out fade-out frames, clears AI buffers, discards caches, and calls
 * AudioHeap_ResetLoad. Returns TRUE while resetStatus >= 3 (still synthesizing fade-out). */
s32 AudioHeap_ResetStep(void) {
    s32 i;
    s32 j;
    s32 count;

    if (gAudioContext.specUnk4 == 2) {
        count = 2;
    } else {
        count = 1;
    }

    switch (gAudioContext.resetStatus) {
        case 5:
            for (i = 0; i < gAudioContext.numSequencePlayers; i++) {
                AudioScript_SequencePlayerDisableAsFinished(gAudioContext.seqPlayers[i]);
            }
            gAudioContext.audioResetFadeOutFramesLeft = 2 / count;
            gAudioContext.resetStatus--;
            break;

        case 4:
            if (gAudioContext.audioResetFadeOutFramesLeft != 0) {
                gAudioContext.audioResetFadeOutFramesLeft--;
                AudioHeap_UpdateReverbs();
            } else {
                for (i = 0; i < gAudioContext.numNotes; i++) {
                    if (((AudioNote*)gAudioContext.notes)[i].sampleState.enabled &&
                        ((AudioNote*)gAudioContext.notes)[i].adsrAction.status != 0) {
                        ((AudioNote*)gAudioContext.notes)[i].adsrFadeOutVel = gAudioContext.updatesPerFrameInv;
                        ((AudioNote*)gAudioContext.notes)[i].adsrAction.release = TRUE;
                    }
                }
                gAudioContext.audioResetFadeOutFramesLeft = 8 / count;
                gAudioContext.resetStatus--;
            }
            break;

        case 3:
            if (gAudioContext.audioResetFadeOutFramesLeft != 0) {
                gAudioContext.audioResetFadeOutFramesLeft--;
                AudioHeap_UpdateReverbs();
            } else {
                gAudioContext.audioResetFadeOutFramesLeft = 2 / count;
                gAudioContext.resetStatus--;
            }
            break;

        case 2:
            AudioHeap_ClearAiBuffers();
            if (gAudioContext.audioResetFadeOutFramesLeft != 0) {
                gAudioContext.audioResetFadeOutFramesLeft--;
            } else {
                gAudioContext.resetStatus--;
                AudioHeap_DiscardSampleCaches();
                AudioHeap_DiscardSampleBanks();
            }
            break;

        case 1:
            AudioHeap_ResetLoad();
            gAudioContext.resetStatus = 0;
            for (i = 0; i < 3; i++) {
                gAudioContext.numSamplesPerFrame[i] = gAudioContext.maxAiBufferLength;
                for (j = 0; j < 1344; j++) {
                    gAudioContext.aiBuffers[i][j] = 0;
                }
            }
            break;
    }

    if (gAudioContext.resetStatus < 3) {
        return FALSE;
    }

    return TRUE;
}

extern AudioSpec gAudioSpecs[];

void AudioPlayback_NoteInitAll(void);
void AudioList_InitNoteFreeList(void);
void AudioScript_InitSequencePlayers(void);
void AudioScript_InitSequencePlayerChannels(s32 player_index);
void AudioScript_ResetSequencePlayer(void* seq_player);
void func_8000C614(u32 arg0);
void AudioLoad_InitSampleDmaBuffers(s32 num_notes);
void AudioLoad_InitSlowLoads(void);
void AudioLoad_InitScriptLoads(void);
void AudioLoad_InitAsyncLoads(void);
void AudioLoad_LoadPermanentSamples(void);

// Same code as Majora's Mask AudioHeap_ResetLoad (src/audio/lib/heap.c).
/* Reconfigures the audio engine for gAudioSpecs[gAudioContext.specId]: sets AI sample rate, frame
 * timing, heap pool splits, note and ABI command buffers, ADSR decay table, reverbs, and sequence
 * players, then writes back the entire data cache. Matches Majora's Mask AudioHeap_ResetLoad. */
void AudioHeap_ResetLoad(void) {
    s32 i;
    s32 j;
    AudioSpec* spec;
    s32 persistent_size;
    s32 temporary_size;
    s32 total_size;
    s32 session_pool_size;
    OSIntMask int_mask;

    spec = &gAudioSpecs[gAudioContext.specId];
    gAudioContext.sampleDmaCount = 0;

    gAudioContext.samplingFrequency = spec->samplingFrequency;
    gAudioContext.aiFrequency = osAiSetFrequency(gAudioContext.samplingFrequency);

    gAudioContext.samplesPerFrameTarget =
        ((gAudioContext.samplingFrequency / gAudioContext.refreshRate) + 0xF) & 0xFFF0;
    gAudioContext.minAiBufferLength = gAudioContext.samplesPerFrameTarget - 0x10;
    gAudioContext.maxAiBufferLength = gAudioContext.samplesPerFrameTarget + 0x10;
    gAudioContext.updatesPerFrame = ((gAudioContext.samplesPerFrameTarget + 0x10) / 0xD0) + 1;
    gAudioContext.samplesPerUpdate = (gAudioContext.samplesPerFrameTarget / gAudioContext.updatesPerFrame) & ~7;
    gAudioContext.samplesPerUpdateMax = gAudioContext.samplesPerUpdate + 8;
    gAudioContext.samplesPerUpdateMin = gAudioContext.samplesPerUpdate - 8;

    gAudioContext.resampleRate = 32000.0f / (s32)gAudioContext.samplingFrequency;
    gAudioContext.updatesPerFrameInvScaled = (1.0f / 256.0f) / gAudioContext.updatesPerFrame;
    gAudioContext.updatesPerFrameScaled = gAudioContext.updatesPerFrame / 4.0f;
    gAudioContext.updatesPerFrameInv = 1.0f / gAudioContext.updatesPerFrame;

    gAudioContext.sampleDmaBufSize1 = spec->sampleDmaBufSize1;
    gAudioContext.sampleDmaBufSize2 = spec->sampleDmaBufSize2;

    gAudioContext.numNotes = spec->numNotes;
    gAudioContext.numSequencePlayers = spec->numSequencePlayers;
    if (gAudioContext.numSequencePlayers > 5) {
        gAudioContext.numSequencePlayers = 5;
    }

    gAudioContext.numAbiCmdsMax = 8;
    gAudioContext.unk_0002 = spec->unk_14;

    gAudioContext.maxTempoMultiplicative =
        (u16)(gAudioContext.updatesPerFrame * 2880000.0f / sAudioTicksPerBeat / gAudioContext.unk_2CF0);

    gAudioContext.unk_2C04 = gAudioContext.refreshRate;
    gAudioContext.unk_2C04 *= gAudioContext.updatesPerFrame;
    gAudioContext.unk_2C04 /= (u32)gAudioContext.aiFrequency;
    gAudioContext.unk_2C04 /= gAudioContext.maxTempoMultiplicative;

    gAudioContext.specUnk4 = spec->unk_04;
    gAudioContext.samplesPerFrameTarget *= gAudioContext.specUnk4;
    gAudioContext.maxAiBufferLength *= gAudioContext.specUnk4;
    gAudioContext.minAiBufferLength *= gAudioContext.specUnk4;
    gAudioContext.updatesPerFrame *= gAudioContext.specUnk4;

    if (gAudioContext.specUnk4 >= 2) {
        gAudioContext.maxAiBufferLength -= 0x10;
    }

    gAudioContext.maxAudioCmds =
        gAudioContext.numNotes * 20 * gAudioContext.updatesPerFrame + spec->numReverbs * 30 + 0x190;

    persistent_size =
        spec->persistentSeqCacheSize + spec->persistentFontCacheSize + spec->persistentSampleBankCacheSize + 0x10;
    temporary_size =
        spec->temporarySeqCacheSize + spec->temporaryFontCacheSize + spec->temporarySampleBankCacheSize + 0x10;
    total_size = persistent_size + temporary_size;
    session_pool_size = gAudioContext.audioSessionPoolSize - total_size - 0x100;

    if (gAudioContext.externalPoolStartAddr != 0) {
        gAudioContext.externalPoolCurAddr = gAudioContext.externalPoolStartAddr;
    }

    gAudioContext.sessionPoolSplit.wantSeq = session_pool_size;
    gAudioContext.sessionPoolSplit.wantCustom = total_size;
    AudioHeap_InitSessionPool(&gAudioContext.sessionPoolSplit);

    gAudioContext.cachePoolSplit.persistentCommonPoolSize = persistent_size;
    gAudioContext.cachePoolSplit.temporaryCommonPoolSize = temporary_size;
    AudioHeap_InitCachePool(&gAudioContext.cachePoolSplit);

    gAudioContext.persistentCommonPoolSplit.seqCacheSize = spec->persistentSeqCacheSize;
    gAudioContext.persistentCommonPoolSplit.fontCacheSize = spec->persistentFontCacheSize;
    gAudioContext.persistentCommonPoolSplit.sampleBankCacheSize = spec->persistentSampleBankCacheSize;
    AudioHeap_InitPersistentPoolsAndCaches(&gAudioContext.persistentCommonPoolSplit);

    gAudioContext.temporaryCommonPoolSplit.seqCacheSize = spec->temporarySeqCacheSize;
    gAudioContext.temporaryCommonPoolSplit.fontCacheSize = spec->temporaryFontCacheSize;
    gAudioContext.temporaryCommonPoolSplit.sampleBankCacheSize = spec->temporarySampleBankCacheSize;
    AudioHeap_InitTemporaryPoolsAndCaches(&gAudioContext.temporaryCommonPoolSplit);

    AudioHeap_ResetLoadStatus();

    gAudioContext.notes = AudioHeap_AllocZeroed(&D_8011EBF0, gAudioContext.numNotes * 0x100);
    AudioPlayback_NoteInitAll();
    AudioList_InitNoteFreeList();
    gAudioContext.sampleStateList =
        (void*)AudioHeap_AllocZeroed(&D_8011EBF0, gAudioContext.updatesPerFrame * gAudioContext.numNotes * 0x20);

    for (i = 0; i < 2; i++) {
        gAudioContext.abiCmdBufs[i] = AudioHeap_AllocDmaMemoryZeroed(&D_8011EBF0, gAudioContext.maxAudioCmds * 8);
    }

    gAudioContext.adsrDecayTable = AudioHeap_Alloc((AudioAllocPool*)&D_8011EBF0, 0x400);
    AudioHeap_InitAdsrDecayTable();

    for (j = 0; j < 3; j++) {
        gAudioContext.synthesisReverbs[j].useReverb = 0;
    }

    gAudioContext.numSynthesisReverbs = spec->numReverbs;
    for (j = 0; j < gAudioContext.numSynthesisReverbs; j++) {
        AudioHeap_InitReverb(j, &spec->reverbSettings[j], 1);
    }

    AudioScript_InitSequencePlayers();

    for (i = 0; i < gAudioContext.numSequencePlayers; i++) {
        AudioScript_InitSequencePlayerChannels(i);
        AudioScript_ResetSequencePlayer(gAudioContext.seqPlayers[i]);
    }

    AudioHeap_InitSampleCaches(spec->persistentSampleCacheSize, spec->temporarySampleCacheSize);
    func_8000C614(spec->unk_07 & 7);
    AudioLoad_InitSampleDmaBuffers(gAudioContext.numNotes);
    gAudioContext.preloadSampleStackTop = 0;
    AudioLoad_InitSlowLoads();
    AudioLoad_InitScriptLoads();
    AudioLoad_InitAsyncLoads();
    gAudioContext.unk_0004 = 0x1000;
    AudioLoad_LoadPermanentSamples();

    int_mask = osSetIntMask(OS_IM_NONE);
    osWritebackDCacheAll();
    osSetIntMask(int_mask);
}

// Same code as Majora's Mask AudioHeap_SearchPermanentCache.
/* Linearly searches gAudioContext.permanentEntries for (table_type, id), returning its address or 0.
 * Matches Majora's Mask AudioHeap_SearchPermanentCache. */
s32 AudioHeap_SearchPermanentCache(s32 table_type, s32 id) {
    s32 i;
    for (i = 0; i < D_8011EF8C; i++) {
        if (table_type == gAudioContext.permanentEntries[i].tableType && id == gAudioContext.permanentEntries[i].id) {
            return (s32)gAudioContext.permanentEntries[i].addr;
        }
    }
    return 0;
}

extern AudioAllocPool D_8011EF80;
// Same code as Majora's Mask AudioHeap_AllocPermanent.
/* Allocates size bytes from permanentPool (0x8011EF80) and records metadata in permanentEntries.
 * Matches Majora's Mask AudioHeap_AllocPermanent. */
s32 AudioHeap_AllocPermanent(s32 table_type, s32 id, s32 size) {
    s32 locals[2];
    s32 result;
    locals[0] = D_8011EF8C;
    result = AudioHeap_Alloc(&D_8011EF80, size);
    gAudioContext.permanentEntries[locals[0]].addr = (u8*)result;
    if (result == 0) {
        return 0;
        return result; // FAKE: unreachable return preserves IDO codegen.
    }
    gAudioContext.permanentEntries[locals[0]].tableType = table_type;
    gAudioContext.permanentEntries[locals[0]].id = id;
    gAudioContext.permanentEntries[locals[0]].size = size;
    //!bug: falls off end without returning result; callers receive whatever remains in $v0.
}

// Same code as Majora's Mask AudioHeap_AllocSampleCache.
/* Allocates a temporary (cache == 0) or persistent (cache != 0) sample-cache entry and fills its
 * bank ID, original sample address, and original medium. Matches MM AudioHeap_AllocSampleCache. */
s32 AudioHeap_AllocSampleCache(s32 size, s32 sample_bank_id, s32 sample_addr, s8 medium, s32 cache) {
    SampleCacheEntry* result;
    if (cache == 0) {
        result = (SampleCacheEntry*)AudioHeap_AllocTemporarySampleCacheEntry(size);
    } else {
        result = (SampleCacheEntry*)AudioHeap_AllocPersistentSampleCacheEntry(size);
    }
    if (result != NULL) {
        result->sampleBankId = sample_bank_id;
        result->sampleAddr = (void*)sample_addr;
        result->origMedium = medium;
        return (s32)result->allocatedAddr;
    }
    return 0;
}

// Same code as Majora's Mask AudioHeap_InitSampleCaches (src/audio/lib/heap.c).
// Persistent sample cache: pool D_8011F110 (size at +0x3288), entry count at +0x32A4.
// Temporary sample cache: pool D_8011F138 (size at +0x32B0), entry count at +0x32CC.
/* Allocates and initializes the persistent and temporary sample caches from miscPool.
 * All 9 retail AudioSpec presets pass 0 for both sizes. Matches MM AudioHeap_InitSampleCaches. */
void AudioHeap_InitSampleCaches(s32 persistent_size, s32 temporary_size) {
    s32 addr;

    addr = AudioHeap_AllocAttemptExternal(&D_8011EBF0, persistent_size);
    if (addr == 0) {
        gAudioContext.persistentSampleCache.pool.size = 0;
    } else {
        AudioHeap_InitPool(&D_8011F110, addr, persistent_size);
    }

    addr = AudioHeap_AllocAttemptExternal(&D_8011EBF0, temporary_size);
    if (addr == 0) {
        gAudioContext.temporarySampleCache.pool.size = 0;
    } else {
        AudioHeap_InitPool(&D_8011F138, addr, temporary_size);
    }

    gAudioContext.persistentSampleCache.numEntries = 0;
    gAudioContext.temporarySampleCache.numEntries = 0;
}

// Sample cache entry, laid out like Majora's Mask SampleCacheEntry
// (include/audio/heap.h).

// Sample cache; Majora's Mask AudioSampleCache (include/audio/heap.h) has 128
// entries, while GS's caches at D_8011F110 and D_8011F138 have one each.

// Sample preload request, laid out like Majora's Mask AudioPreloadReq
// (include/audio/load.h); the stack is at D_8011BE90 + 0xAB8 and its top index
// at D_8011BE90 + 0x14BC.

// Sample size bit field of a sample header (bits 23-0 of the first word).

// Close to Majora's Mask AudioHeap_AllocTemporarySampleCacheEntry (src/audio/lib/heap.c);
// GS's temporary sample cache (D_8011F138) holds one entry instead of 128.
/* Allocates an entry in the 1-slot temporary sample cache, wrapping the pool and evicting overlapping
 * preload requests and cache entries as needed. Matches MM AudioHeap_AllocTemporarySampleCacheEntry. */
u8* AudioHeap_AllocTemporarySampleCacheEntry(u32 size) {
    s32 pad2[2]; // FAKE: pad2, pad3 and pad1 are unused stack slots, also in the Majora's Mask twin; diff score 358
                 // without them.
    void* addr;
    s32 pad3[2];
    u8* alloc_after;
    u8* alloc_before;
    s32 pad1;
    s32 index;
    s32 i;
    SampleCacheEntry* entry;
    AudioPreloadReq* preload;
    AudioSampleCache* cache;
    u8* start_addr;
    u8* end_addr;

    cache = &gAudioContext.temporarySampleCache;
    alloc_before = cache->pool.curAddr;
    addr = (void*)AudioHeap_Alloc(&cache->pool, size);
    if (addr == NULL) {
        // Reset the heap and try again. Pointers into the heap are still held,
        // so overlapping allocations are discarded below.
        u8* old_addr = cache->pool.curAddr;

        cache->pool.curAddr = cache->pool.startAddr;
        addr = (void*)AudioHeap_Alloc(&cache->pool, size);
        if (addr == NULL) {
            cache->pool.curAddr = old_addr;
            return NULL;
        }
        alloc_before = cache->pool.startAddr;
    }

    alloc_after = cache->pool.curAddr;

    index = -1;
    for (i = 0; i < gAudioContext.preloadSampleStackTop; i++) {
        preload = &gAudioContext.preloadSampleStack[i];
        if (preload->isFree == FALSE) {
            start_addr = preload->ramAddr;
            end_addr = preload->ramAddr + ((AudioSampleSize*)preload->sample)->size - 1;

            if ((end_addr < alloc_before) && (start_addr < alloc_before)) {
                continue;
            }
            if ((end_addr >= alloc_after) && (start_addr >= alloc_after)) {
                continue;
            }

            // Overlap, skip this preload.
            preload->isFree = TRUE;
        }
    }

    for (i = 0; i < cache->numEntries; i++) {
        if (!cache->entries[i].inUse) {
            continue;
        }

        start_addr = cache->entries[i].allocatedAddr;
        end_addr = start_addr + cache->entries[i].size - 1;

        if ((end_addr < alloc_before) && (start_addr < alloc_before)) {
            continue;
        }
        if ((end_addr >= alloc_after) && (start_addr >= alloc_after)) {
            continue;
        }

        // Overlap, discard the existing entry.
        AudioHeap_DiscardSampleCacheEntry((u8*)&cache->entries[i]);
        cache->entries[i].inUse = FALSE;
        if (index == -1) {
            index = i;
        }
    }

    if (index == -1) {
        for (i = 0; i < cache->numEntries; i++) {
            if (!cache->entries[i].inUse) {
                break;
            }
        }

        index = i;
        if (index == cache->numEntries) {
            if (cache->numEntries == 1) {
                return NULL;
            }
            cache->numEntries++;
        }
    }

    entry = &cache->entries[index];
    entry->inUse = 1;
    entry->allocatedAddr = addr;
    entry->size = size;

    return (u8*)entry;
}

extern u8* AudioPlayback_GetInstrumentInner(s32 font_id, s32 inst_id);
extern u8* AudioPlayback_GetDrum(s32 font_id, s32 drum_id);
extern u8* AudioPlayback_GetSoundEffect(s32 font_id, s32 sfx_id);
// Same code as Majora's Mask AudioHeap_UnapplySampleCacheForFont (src/audio/lib/heap.c).
// Instruments: range low/high at +1/+2, sample pointers at +8 (low), +0x10 (normal),
// +0x18 (high). Drums keep their sample at +4, sound effects at +0.
/* Reverts every instrument, drum, and sound effect sample in font_id that points at entry.
 * Matches Majora's Mask AudioHeap_UnapplySampleCacheForFont. */
void AudioHeap_UnapplySampleCacheForFont(u8* entry, s32 font_id) {
    u8* drum;
    u8* inst;
    u8* sound_effect;
    s32 inst_id;
    s32 drum_id;
    s32 sfx_id;

    for (inst_id = 0; inst_id < gAudioContext.soundFonts[font_id].numInstruments; inst_id++) {
        inst = AudioPlayback_GetInstrumentInner(font_id, inst_id);
        if (inst != NULL) {
            if (inst[1] != 0) {
                AudioHeap_UnapplySampleCache(entry, ((InstrumentSampleView*)inst)->lowPitchSample);
            }
            if (inst[2] != 0x7F) {
                AudioHeap_UnapplySampleCache(entry, ((InstrumentSampleView*)inst)->highPitchSample);
            }
            AudioHeap_UnapplySampleCache(entry, ((InstrumentSampleView*)inst)->normalPitchSample);
        }
    }

    for (drum_id = 0; drum_id < gAudioContext.soundFonts[font_id].numDrums; drum_id++) {
        drum = AudioPlayback_GetDrum(font_id, drum_id);
        if (drum != NULL) {
            AudioHeap_UnapplySampleCache(entry, ((DrumSampleView*)drum)->sample);
        }
    }

    for (sfx_id = 0; sfx_id < gAudioContext.soundFonts[font_id].numSfx; sfx_id++) {
        sound_effect = AudioPlayback_GetSoundEffect(font_id, sfx_id);
        if (sound_effect != NULL) {
            AudioHeap_UnapplySampleCache(entry, ((SfxSampleView*)sound_effect)->sample);
        }
    }
}

extern s32 AudioLoad_IsFontLoadComplete(s32 font_id);
// Same code as Majora's Mask AudioHeap_DiscardSampleCacheEntry (src/audio/lib/heap.c).
// entry + 2 holds the sample bank id; the font table pointer is at D_8011BE90 + 0x2BC4.
/* Scans all loaded fonts matching entry's sample bank ID and reverts cached sample pointers.
 * Matches Majora's Mask AudioHeap_DiscardSampleCacheEntry. */
void AudioHeap_DiscardSampleCacheEntry(u8* entry) {
    s32 num_fonts;
    s32 sample_bank_id1;
    s32 sample_bank_id2;
    s32 font_id;

    num_fonts = gAudioContext.soundFontTable->numEntries;
    for (font_id = 0; font_id < num_fonts; font_id++) {
        sample_bank_id1 = gAudioContext.soundFonts[font_id].sampleBankId1;
        sample_bank_id2 = gAudioContext.soundFonts[font_id].sampleBankId2;
        if (((sample_bank_id1 != 0xFF) && (entry[2] == sample_bank_id1)) ||
            ((sample_bank_id2 != 0xFF) && (entry[2] == sample_bank_id2)) || (entry[2] == 0) || (entry[2] == 0xFE)) {
            if (AudioHeap_SearchCaches(1, 2, font_id) == 0) {
                continue;
            }
            if (AudioLoad_IsFontLoadComplete(font_id) != 0) {
                AudioHeap_UnapplySampleCacheForFont(entry, font_id);
            }
        }
    }
}

// Same code as Majora's Mask AudioHeap_UnapplySampleCache.
/* Restores a single sample's sampleAddr and medium bits if it matches entry->allocatedAddr.
 * Matches Majora's Mask AudioHeap_UnapplySampleCache. */
void AudioHeap_UnapplySampleCache(u8* entry, u8* sample) {
    if (sample != 0) {
        if ((s32)((SampleFlagsView*)sample)->sampleAddr == (s32)((SampleCacheEntry*)entry)->allocatedAddr) {
            ((SampleFlagsView*)sample)->sampleAddr = ((SampleCacheEntry*)entry)->sampleAddr;
            ((SampleFlagsView*)sample)->flags = (((((SampleCacheEntry*)entry)->origMedium << 1) << 1) & 0xC) |
                                                (((SampleFlagsView*)sample)->flags & 0xFFF3);
        }
    }
}

// Same code as Majora's Mask AudioHeap_AllocPersistentSampleCacheEntry (one entry).
/* Allocates an entry in the 1-slot persistent sample cache (D_8011F110).
 * Matches Majora's Mask AudioHeap_AllocPersistentSampleCacheEntry. */
u8* AudioHeap_AllocPersistentSampleCacheEntry(u32 size) {
    u8* addr;
    SampleCacheEntry* entry;
    AudioSampleCache* cache;

    cache = (AudioSampleCache*)&D_8011F110;
    addr = (u8*)AudioHeap_Alloc(&cache->pool, size);
    if (addr == NULL) {
        return NULL;
    }
    if (cache->numEntries == 1) { //!bug: pool allocation above is not rolled back when the single entry slot is full.
        return NULL;
    }
    entry = &cache->entries[cache->numEntries];
    entry->inUse = 1;
    entry->allocatedAddr = addr;
    entry->size = size;
    cache->numEntries++;
    return (u8*)entry;
}

// Same code as Majora's Mask AudioHeap_DiscardSampleCacheForFont.
/* Calls AudioHeap_UnapplySampleCacheForFont when entry's bank ID matches either font bank or 0.
 * Matches Majora's Mask AudioHeap_DiscardSampleCacheForFont. */
void AudioHeap_DiscardSampleCacheForFont(u8* entry, s32 sample_bank_id1, s32 sample_bank_id2, s32 font_id) {
    u8 value = entry[2];
    if ((sample_bank_id1 == value) || (sample_bank_id2 == value) || (value == 0)) {
        AudioHeap_UnapplySampleCacheForFont(entry, font_id);
    }
}

// Same code as Majora's Mask AudioHeap_DiscardSampleCaches (src/audio/lib/heap.c).
// Sample cache entries are 0x14 bytes: persistent entries start at +0x3290
// (count at +0x32A4), temporary entries at +0x32B8 (count at +0x32CC).
/* Reverts all persistent and temporary sample-cache entries across every permanently loaded font.
 * Called during AudioHeap_ResetStep stage 2. Matches Majora's Mask AudioHeap_DiscardSampleCaches. */
void AudioHeap_DiscardSampleCaches(void) {
    s32 num_fonts;
    s32 sample_bank_id1;
    s32 sample_bank_id2;
    s32 font_id;
    s32 j;

    num_fonts = gAudioContext.soundFontTable->numEntries;
    for (font_id = 0; font_id < num_fonts; font_id++) {
        sample_bank_id1 = gAudioContext.soundFonts[font_id].sampleBankId1;
        sample_bank_id2 = gAudioContext.soundFonts[font_id].sampleBankId2;
        if ((sample_bank_id1 == 0xFF) && (sample_bank_id2 == 0xFF)) {
            continue;
        }
        if ((AudioHeap_SearchCaches(1, 3, font_id) == 0) || !AudioLoad_IsFontLoadComplete(font_id)) {
            continue;
        }

        for (j = 0; j < gAudioContext.persistentSampleCache.numEntries; j++) {
            AudioHeap_DiscardSampleCacheForFont((u8*)&gAudioContext.persistentSampleCache.entries[j], sample_bank_id1,
                                                sample_bank_id2, font_id);
        }
        for (j = 0; j < gAudioContext.temporarySampleCache.numEntries; j++) {
            AudioHeap_DiscardSampleCacheForFont((u8*)&gAudioContext.temporarySampleCache.entries[j], sample_bank_id1,
                                                sample_bank_id2, font_id);
        }
    }
}

extern s32 sSampleBankCacheApply;
// Sample header word: bits 31-28 hold flags and codec, bits 27-26 the storage medium.

// Address range move applied to samples by AudioHeap_ChangeStorage.

// Same code as Majora's Mask AudioHeap_ChangeStorage (src/audio/lib/heap.c).
// sSampleBankCacheApply selects the direction (set by AudioHeap_UnapplySampleBankCache and
// AudioHeap_ApplySampleBankCache).
/* Relocates a sample's sampleAddr and medium field between ROM and RAM according to
 * sSampleBankCacheApply (0 = revert to original medium, 1 = point into RAM cache). */
void AudioHeap_ChangeStorage(AudioStorageChange* change, AudioSampleHeader* sample) {
    if ((sample != NULL) && ((sample->medium == change->newMedium) || (sSampleBankCacheApply != 1)) &&
        ((sample->medium == 0) || (sSampleBankCacheApply != 0))) {
        u32 start_addr = change->oldAddr;
        u32 end_addr = change->oldAddr + change->size;

        if (((u32)sample->sampleAddr >= start_addr) && ((u32)sample->sampleAddr < end_addr)) {
            sample->sampleAddr += -start_addr + change->newAddr;
            if (sSampleBankCacheApply == 0) {
                sample->medium = change->newMedium;
            } else {
                sample->medium = 0;
            }
        }
    }
}

/* Reverts all loaded fonts referencing sample_bank_id from cached RAM back to original medium.
 * Matches Majora's Mask AudioHeap_DiscardSampleBank. */
void AudioHeap_ApplySampleBankCacheInternal(s32 apply, s32 sample_bank_id);
void AudioHeap_UnapplySampleBankCache(s32 sample_bank_id) {
    sSampleBankCacheApply = 0;
    AudioHeap_ApplySampleBankCacheInternal(0, sample_bank_id);
}

// Same code as Majora's Mask AudioHeap_ApplySampleBankCache.
/* Redirects all loaded fonts referencing sample_bank_id to use its cached RAM copy.
 * Matches Majora's Mask AudioHeap_ApplySampleBankCache. */
void AudioHeap_ApplySampleBankCache(s32 sample_bank_id) {
    sSampleBankCacheApply = 1;
    AudioHeap_ApplySampleBankCacheInternal(1, sample_bank_id);
}

// Audio table: 0x10-byte header, then 0x10-byte entries (ROM address, size, medium).

// Same code as Majora's Mask AudioHeap_ApplySampleBankCacheInternal (src/audio/lib/heap.c).
// The sample bank table pointer is at D_8011BE90 + 0x2BC8. For every loaded font that
// uses the bank, moves its sample addresses between the bank's ROM range and the
// cached copy (direction chosen by apply).
/* Walks every loaded font using sample_bank_id and shifts its sample pointers between ROM and cache.
 * Matches Majora's Mask AudioHeap_ApplySampleBankCacheInternal. */
void AudioHeap_ApplySampleBankCacheInternal(s32 apply, s32 sample_bank_id) {
    AudioTable* sample_bank_table;
    AudioTableEntry* entry;
    s32 num_fonts;
    s32 inst_id;
    s32 drum_id;
    s32 sfx_id;
    AudioStorageChange change;
    s32 sample_bank_id1;
    s32 sample_bank_id2;
    s32 font_id;
    u8* drum;
    u8* inst;
    u8* sound_effect;
    u32* new_addr;
    s32 pad[4]; // FAKE: unused stack slots preserve IDO frame layout.

    sample_bank_table = gAudioContext.sampleBankTable;
    num_fonts = gAudioContext.soundFontTable->numEntries;
    change.oldAddr = AudioHeap_SearchCaches(2, 2, sample_bank_id);
    if (change.oldAddr == 0) {
        return;
    }

    entry = &sample_bank_table->entries[sample_bank_id];
    change.size = entry->size;
    change.newMedium = entry->medium;
    change.newAddr = entry->romAddr;

    new_addr = &change.oldAddr;
    if (apply && (apply == 1)) {
        u32 old_addr;

        old_addr = change.newAddr;

        change.newAddr = *new_addr;
        change.oldAddr = old_addr;
    }

    for (font_id = 0; font_id < num_fonts; font_id++) {
        sample_bank_id1 = gAudioContext.soundFonts[font_id].sampleBankId1;
        sample_bank_id2 = gAudioContext.soundFonts[font_id].sampleBankId2;
        if ((sample_bank_id1 != 0xFF) || (sample_bank_id2 != 0xFF)) {
            if (!AudioLoad_IsFontLoadComplete(font_id) || AudioHeap_SearchCaches(1, 2, font_id) == 0) {
                continue;
            }

            if (sample_bank_id1 == sample_bank_id) { // FAKE: empty branches preserve IDO register coloring.
            } else if (sample_bank_id2 == sample_bank_id) {
            } else {
                continue;
            }

            for (inst_id = 0; inst_id < gAudioContext.soundFonts[font_id].numInstruments; inst_id++) {
                inst = AudioPlayback_GetInstrumentInner(font_id, inst_id);
                if (inst != NULL) {
                    if (inst[1] != 0) {
                        AudioHeap_ChangeStorage(&change, ((InstrumentSampleView*)inst)->lowPitchSample);
                    }
                    if (inst[2] != 0x7F) {
                        AudioHeap_ChangeStorage(&change, ((InstrumentSampleView*)inst)->highPitchSample);
                    }
                    AudioHeap_ChangeStorage(&change, ((InstrumentSampleView*)inst)->normalPitchSample);
                }
            }

            for (drum_id = 0; drum_id < gAudioContext.soundFonts[font_id].numDrums; drum_id++) {
                drum = AudioPlayback_GetDrum(font_id, drum_id);
                if (drum != NULL) {
                    AudioHeap_ChangeStorage(&change, ((DrumSampleView*)drum)->sample);
                }
            }

            for (sfx_id = 0; sfx_id < gAudioContext.soundFonts[font_id].numSfx; sfx_id++) {
                sound_effect = AudioPlayback_GetSoundEffect(font_id, sfx_id);
                if (sound_effect != NULL) {
                    AudioHeap_ChangeStorage(&change, ((SfxSampleView*)sound_effect)->sample);
                }
            }
        }
    }
}

// Same code as Majora's Mask AudioHeap_DiscardSampleBanks (src/audio/lib/heap.c).
// The sample-bank cache is at D_8011BE90 + 0x2FE0 (D_8011EE70): persistent entry
// count at +0 with 12-byte entries (s16 id at +0x1E); the temporary cache at +0xD4
// has entry ids at +0x1E and +0x2A.
/* Unapplies all temporary and persistent cached sample banks during AudioHeap_ResetStep stage 2.
 * Matches Majora's Mask AudioHeap_DiscardSampleBanks. */
void AudioHeap_DiscardSampleBanks(void) {
    AudioCache* cache;
    AudioPersistentCache* persistent;
    AudioTemporaryCache* temporary;
    u32 i;

    cache = &gAudioContext.sampleBankCache;
    temporary = &cache->temporary;

    if (temporary->entries[0].id != -1) {
        AudioHeap_UnapplySampleBankCache(temporary->entries[0].id);
    }

    if (temporary->entries[1].id != -1) {
        AudioHeap_UnapplySampleBankCache(temporary->entries[1].id);
    }

    persistent = &cache->persistent;
    for (i = 0; i < persistent->numEntries; i++) {
        AudioHeap_UnapplySampleBankCache(persistent->entries[i].id);
    }
}

// Close to Majora's Mask AudioHeap_SetReverbData (src/audio/lib/heap.c); GS
// clamps and divides the delay in reverb->delayNumSamples itself and resets the
// buffer positions only when they lie past the new delay. Data types: 0 settings
// record, 1 delay, 2 decay ratio, 3 sub volume, 4 volume, 5 leak right to left,
// 6 leak left to right, 7/8 left/right low-pass filter cutoff, 9 resample
// effect extra samples.
/* Updates a single SynthesisReverb parameter (0=settings, 1=delay, 2=decay, 3=subVol, 4=vol,
 * 5=leakRtl, 6=leakLtr, 7=leftLPF, 8=rightLPF, 9=resampleExtra). Matches MM AudioHeap_SetReverbData. */
void AudioHeap_SetReverbData(s32 reverb_index, u32 data_type, s32 data, s32 is_first_init) {
    s32 pad; // FAKE: unused stack slot where Majora's Mask keeps delayNumSamples; diff score 368 without it.
    SynthesisReverb* reverb = &gAudioContext.synthesisReverbs[reverb_index];

    switch (data_type) {
        case 0:
            AudioHeap_InitReverb(reverb_index, (ReverbSettings*)data, FALSE);
            break;

        case 1:
            if (data < 4) {
                data = 4;
            }

            reverb->delayNumSamples = data * 64;
            if (reverb->delayNumSamples < 256) {
                reverb->delayNumSamples = 256;
            }

            reverb->delayNumSamples /= reverb->downsampleRate;

            if (!is_first_init) {
                if (reverb->delayNumSamplesAfterDownsampling < (data / reverb->downsampleRate)) {
                    break;
                }
                if ((reverb->nextReverbBufPos > reverb->delayNumSamples) ||
                    (reverb->delayNumSamplesUnk > reverb->delayNumSamples)) {
                    reverb->nextReverbBufPos = 0;
                    reverb->delayNumSamplesUnk = 0;
                }
            }

            if ((reverb->downsampleRate != 1) || reverb->resampleEffectOn) {
                reverb->downsamplePitch = 0x8000 / reverb->downsampleRate;
                if (reverb->leftLoadResampleBuf == NULL) {
                    reverb->leftLoadResampleBuf = (s16*)AudioHeap_AllocZeroed(&D_8011EBF0, 32);
                    reverb->rightLoadResampleBuf = (s16*)AudioHeap_AllocZeroed(&D_8011EBF0, 32);
                    reverb->leftSaveResampleBuf = (s16*)AudioHeap_AllocZeroed(&D_8011EBF0, 32);
                    reverb->rightSaveResampleBuf = (s16*)AudioHeap_AllocZeroed(&D_8011EBF0, 32);
                    if (reverb->rightSaveResampleBuf == NULL) {
                        reverb->downsampleRate = 1;
                    }
                }
            }
            break;

        case 2:
            gAudioContext.synthesisReverbs[reverb_index].decayRatio = data;
            break;

        case 3:
            gAudioContext.synthesisReverbs[reverb_index].subVolume = data;
            break;

        case 4:
            gAudioContext.synthesisReverbs[reverb_index].volume = data;
            break;

        case 5:
            gAudioContext.synthesisReverbs[reverb_index].leakRtl = data;
            break;

        case 6:
            gAudioContext.synthesisReverbs[reverb_index].leakLtr = data;
            break;

        case 7:
            if (data != 0) {
                if (is_first_init || (reverb->filterLeftInit == NULL)) {
                    reverb->filterLeftState = (s16*)AudioHeap_AllocDmaMemoryZeroed(&D_8011EBF0, 64);
                    reverb->filterLeftInit = (s16*)AudioHeap_AllocDmaMemory(&D_8011EBF0, 16);
                }

                reverb->filterLeft = reverb->filterLeftInit;
                if (reverb->filterLeft != NULL) {
                    AudioHeap_LoadLowPassFilter(reverb->filterLeft, data);
                }
            } else {
                reverb->filterLeft = NULL;

                if (is_first_init) {
                    reverb->filterLeftInit = NULL;
                }
            }
            break;

        case 8:
            if (data != 0) {
                if (is_first_init || (reverb->filterRightInit == NULL)) {
                    reverb->filterRightState = (s16*)AudioHeap_AllocDmaMemoryZeroed(&D_8011EBF0, 64);
                    reverb->filterRightInit = (s16*)AudioHeap_AllocDmaMemory(&D_8011EBF0, 16);
                }
                reverb->filterRight = reverb->filterRightInit;
                if (reverb->filterRight != NULL) {
                    AudioHeap_LoadLowPassFilter(reverb->filterRight, data);
                }
            } else {
                reverb->filterRight = NULL;
                if (is_first_init) {
                    reverb->filterRightInit = NULL;
                }
            }
            break;

        case 9:
            reverb->resampleEffectExtraSamples = data;
            if (data == 0) {
                reverb->resampleEffectOn = FALSE;
            } else {
                reverb->resampleEffectOn = TRUE;
            }
            break;

        default:
            break;
    }
}

// Same code as Majora's Mask AudioHeap_InitReverb (src/audio/lib/heap.c).
// D_8011EBF0 is the misc allocation pool (D_8011BE90 + 0x2D60).
/* Initializes or reconfigures gAudioContext.synthesisReverbs[reverb_index] from settings,
 * allocating stereo delay buffers and low-pass filters on first init. Matches MM AudioHeap_InitReverb. */
void AudioHeap_InitReverb(s32 reverb_index, ReverbSettings* settings, s32 is_first_init) {
    SynthesisReverb* reverb = &gAudioContext.synthesisReverbs[reverb_index];

    if (is_first_init) {
        reverb->delayNumSamplesAfterDownsampling = settings->delayNumSamples / settings->downsampleRate;
        reverb->leftLoadResampleBuf = NULL;
    } else if (reverb->delayNumSamplesAfterDownsampling < (settings->delayNumSamples / settings->downsampleRate)) {
        return;
    }

    reverb->downsampleRate = settings->downsampleRate;
    reverb->resampleEffectOn = FALSE;
    reverb->resampleEffectExtraSamples = 0;
    reverb->resampleEffectLoadUnk = 0;
    reverb->resampleEffectSaveUnk = 0;
    AudioHeap_SetReverbData(reverb_index, 1, settings->delayNumSamples, is_first_init);
    reverb->decayRatio = settings->decayRatio;
    reverb->volume = settings->volume;
    reverb->subDelay = settings->subDelay * 64;
    reverb->subVolume = settings->subVolume;
    reverb->leakRtl = settings->leakRtl;
    reverb->leakLtr = settings->leakLtr;
    reverb->mixReverbIndex = settings->mixReverbIndex;
    reverb->mixReverbStrength = settings->mixReverbStrength;
    reverb->useReverb = 8; // used as a boolean

    if (is_first_init) {
        reverb->leftReverbBuf = (s16*)AudioHeap_AllocZeroedAttemptExternal(&D_8011EBF0, reverb->delayNumSamples * 2);
        reverb->rightReverbBuf = (s16*)AudioHeap_AllocZeroedAttemptExternal(&D_8011EBF0, reverb->delayNumSamples * 2);
        reverb->resampleFlags = 1;
        reverb->nextReverbBufPos = 0;
        reverb->delayNumSamplesUnk = 0;
        reverb->curFrame = 0;
        reverb->framesToIgnore = 2;
    }

    reverb->tunedSampleSample = &reverb->sample;
    reverb->sample.loop = &reverb->loop;
    reverb->tunedSampleTuning = 1.0f;
    reverb->sample.codec = 4;
    reverb->sample.medium = 0;
    reverb->sample.size = reverb->delayNumSamples * 2;
    reverb->sample.sampleAddr = (u8*)reverb->leftReverbBuf;
    reverb->loop.start = 0;
    reverb->loop.count = 1;
    reverb->loop.loopEnd = reverb->delayNumSamples;

    AudioHeap_SetReverbData(reverb_index, 7, settings->lowPassFilterCutoffLeft, is_first_init);
    AudioHeap_SetReverbData(reverb_index, 8, settings->lowPassFilterCutoffRight, is_first_init);
}
