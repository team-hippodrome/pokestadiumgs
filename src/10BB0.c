#include "global.h"
#include "10BB0.h"
#include "1CDC0.h"


// Reverb buffer sample header, laid out like Majora's Mask Sample
// (include/audio/soundfont.h).

// Reverb settings record passed to func_800137AC, laid out like Majora's Mask
// ReverbSettings (include/audio/reverb.h).

// Reverb state, laid out like Majora's Mask SynthesisReverb
// (include/audio/reverb.h); D_8011BE90 + 0x18 holds an array of these.
// src/CE80.c declares the synthesis-side view of the same records.
//@src/CE80.c



// Bit 4 of a note's ADSR action byte (playback state + 0x30) requests release.

// Pointer to the 0x100-byte note array, stored at D_8011BE90 + 0x3468.

// 0x14-byte sound font entries; the array pointer is at D_8011BE90 + 0x2BD8.

// First byte of a sequence layer: bit 7 = enabled, bit 6 = finished.

extern f32 D_8011EA8C; f32 func_8000FFB0(f32 arg0) { return 256.0f * D_8011EA8C / arg0; }

// Same code as Majora's Mask AudioHeap_InitAdsrDecayTable (src/audio/lib/heap.c).
// Fills the 256-entry f32 ADSR decay table whose pointer is at D_8011BE90 + 0x345C.
void func_8000FFCC(void) {
    s32 i;

    ((f32 *)gAudioContext.adsrDecayTable)[255] = func_8000FFB0(0.25f);
    ((f32 *)gAudioContext.adsrDecayTable)[254] = func_8000FFB0(0.33f);
    ((f32 *)gAudioContext.adsrDecayTable)[253] = func_8000FFB0(0.5f);
    ((f32 *)gAudioContext.adsrDecayTable)[252] = func_8000FFB0(0.66f);
    ((f32 *)gAudioContext.adsrDecayTable)[251] = func_8000FFB0(0.75f);

    for (i = 128; i < 251; i++) {
        ((f32 *)gAudioContext.adsrDecayTable)[i] = func_8000FFB0(251 - i);
    }

    for (i = 16; i < 128; i++) {
        ((f32 *)gAudioContext.adsrDecayTable)[i] = func_8000FFB0(4 * (143 - i));
    }

    for (i = 1; i < 16; i++) {
        ((f32 *)gAudioContext.adsrDecayTable)[i] = func_8000FFB0(60 * (23 - i));
    }

    ((f32 *)gAudioContext.adsrDecayTable)[0] = 0.0f;
}

// Same code as Star Fox 64 AudioHeap_ResetLoadStatus (src/audio/audio_heap.c).
// Load-status arrays: fonts at +0x3364 (100), sample banks at +0x3300 (100),
// sequences at +0x33C8 (140); status 5 is permanent and is kept.
void func_80010110(void) {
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

extern void func_80019D80(u8 *note);
extern void func_8001ADB4(u8 *listItem);
// Same code as Majora's Mask AudioHeap_DiscardFont (src/audio/lib/heap.c).
void func_800101D8(s32 arg0) {
    s32 i;

    for (i = 0; i < gAudioContext.numNotes; i++) {
        u8 *note = gAudioContext.notes + i * 0x100;

        if (note[0x33] == arg0) {
            if ((note[0x34] == 0) && (note[0x30] != 0)) {
                ((unk_func_800101D8 *)note)->unk_44->enabled = 0;
                ((unk_func_800101D8 *)note)->unk_44->finished = 1;
            }

            func_80019D80(note);
            func_8001ADB4(note);
            func_8001CB1C(&D_80121F04, note);
        }
    }
}

// Same code as Majora's Mask AudioHeap_ReleaseNotesForFont (src/audio/lib/heap.c).
void func_800102BC(s32 arg0) {
    s32 i;

    for (i = 0; i < gAudioContext.numNotes; i++) {
        u8 *note = gAudioContext.notes + i * 0x100;
        u8 *playbackState = note + 0x30;

        if (playbackState[3] == arg0) {
            if (playbackState[0] != 0) {
                playbackState[0] = 1;
                ((unk_func_800102BC *)playbackState)->unk_3C = gAudioContext.updatesPerFrameInv;
                ((AdsrActionBits *)(playbackState + 0x30))->release = 1;
            }
        }
    }
}

extern void func_8001CA3C(s32);
// Same code as Majora's Mask AudioHeap_DiscardSequence.
void func_80010334(s32 arg0)
{
  s32 index;
  index = 0;
  if (gAudioContext.numSequencePlayers > 0)
  {
    do
    {
      if ((((AudioEnabledBit *)&gAudioContext.seqPlayerRecords[index])->enabled) && (arg0 == gAudioContext.seqPlayerRecords[index].unk_04))
      {
        func_8001CA3C((s32)gAudioContext.seqPlayers[index]);
      }
      index++;
    }
    while (index < gAudioContext.numSequencePlayers);
  }
}

extern void func_80019580(s32);
#ifdef CC_CHECK
s32 func_800103C8(s32 arg0, s32 arg1) { func_80019580(arg0); arg0 += 0x20000000; return arg0; }
#else
s32 func_800103C8(s32 arg0) { func_80019580(arg0); arg0 += 0x20000000; return arg0; }
#endif

s32 func_80010510();
// Same code as Majora's Mask AudioHeap_AllocZeroedAttemptExternal.
s32 func_800103F0(void *arg0, s32 arg1) {
    s32 var_v1;

    var_v1 = 0;
    if (D_8011EBD0 != 0) {
        var_v1 = func_80010510((void *) ((u8 *) &D_8011EBC0 + 0x10));
    }
    if (var_v1 == 0) {
        var_v1 = func_80010510(arg0, arg1);
    }
    return var_v1;
}
s32 GbApu_Alloc();
// Same code as Majora's Mask AudioHeap_AllocAttemptExternal.
s32 func_80010448(void *arg0, s32 arg1) {
    s32 var_v1;

    var_v1 = 0;
    if (D_8011EBD0 != 0) {
        var_v1 = GbApu_Alloc((void *) ((u8 *) &D_8011EBC0 + 0x10), arg1);
    }
    if (var_v1 == 0) {
        var_v1 = GbApu_Alloc(arg0, arg1);
    }
    return var_v1;
}
s32 GbApu_Alloc();
s32 func_80010510();
// Same code as Majora's Mask AudioHeap_AllocDmaMemory.
s32 func_800104A0(void *arg0, s32 arg1) {
#ifndef CC_CHECK
    s32 func_800103C8();
#endif
    s32 result = GbApu_Alloc(arg0, arg1);
    if (result != 0) {
        result = func_800103C8(result, arg1);
    }
    return result;
}

// Same code as Majora's Mask AudioHeap_AllocDmaMemoryZeroed.
s32 func_800104D8(void *arg0, s32 arg1) {
#ifndef CC_CHECK
    s32 func_800103C8();
#endif
    s32 result = func_80010510(arg0, arg1);
    if (result != 0) {
        result = func_800103C8(result, arg1);
    }
    return result;
}

// Same code as Majora's Mask AudioHeap_AllocZeroed.
s32 func_80010510(u8 *arg0, s32 arg1) {
    s32 temp_v0;
    u8 *var_v1;
    temp_v0 = GbApu_Alloc(arg0, arg1);
    if (temp_v0 != 0) {
        var_v1 = (u8 *)temp_v0;
        if ((u32)temp_v0 < ((unk_func_80010510 *)arg0)->unk_04) {
            do {
                *var_v1 = 0;
                var_v1 += 1;
            } while ((u32)var_v1 < ((unk_func_80010510 *)arg0)->unk_04);
        }
    }
    return temp_v0;
}

// Same code as Majora's Mask AudioHeap_TestAlloc: allocates, then gives the space back.
s32 func_8001056C(T_1056C_A *arg0, s32 arg1) {
    s32 saved;
    s32 result;
    saved = arg0->unk4;
    result = GbApu_Alloc(arg0, arg1);
    if (result != 0) {
        arg0->unk4 = saved;
        arg0->unkC -= 1;
    }
    return result;
}

#define ALIGN16(val) (((val) + 0xFu) & ~0xFu)
typedef struct S1_unk_func_81206FA0 S1_unk_func_81206FA0;
struct S1_unk_func_81206FA0 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
};
// Same code as Majora's Mask AudioHeap_Alloc (16-byte aligned bump allocation).
s32 GbApu_Alloc(S1_unk_func_81206FA0* arg0, s32 arg1) {
  s32 temp_a2;
  u32 temp_v0;

  temp_v0 = ALIGN16(arg1);
  temp_a2 = arg0->unk_04;
  if ((arg0->unk_00 + arg0->unk_08) >= (arg0->unk_04 + temp_v0)) {
      arg0->unk_04 = temp_v0 + temp_a2;
  } else {
      return 0;
  }
  arg0->unk_0C++;
  return temp_a2;
}

// Same code as Majora's Mask AudioHeap_InitPool.
void GbApu_InitAllocator(u8 *arg0, s32 arg1, s32 arg2) {
    s32 aligned = (arg1 + 0xF) & ~0xF;
    ((AudioAllocPoolT *)arg0)->startAddr = (u8 *)aligned;
    ((AudioAllocPoolT *)arg0)->curAddr = (u8 *)aligned;
    ((AudioAllocPoolT *)arg0)->size = arg2 - (arg1 & 0xF);
    ((AudioAllocPoolT *)arg0)->numEntries = 0;
}

// Same code as Majora's Mask AudioHeap_InitPersistentCache.
void func_80010638(u8 *arg0) { ((AudioPersistentCacheT *)arg0)->pool.numEntries = 0; ((AudioPersistentCacheT *)arg0)->numEntries = 0; ((AudioPersistentCacheT *)arg0)->pool.curAddr = ((AudioPersistentCacheT *)arg0)->pool.startAddr; }

// Same code as Majora's Mask AudioHeap_InitTemporaryCache.
void func_8001064C(void *arg0)
{
  AudioTemporaryCacheT *p = (AudioTemporaryCacheT *)arg0;
  u8 *value = p->pool.startAddr;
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
void func_8001067C(u8 *arg0) { ((AudioAllocPoolT *)arg0)->numEntries = 0; ((AudioAllocPoolT *)arg0)->curAddr = ((AudioAllocPoolT *)arg0)->startAddr; }

extern void func_80012EAC(s32 arg0);
// Same code as Majora's Mask AudioHeap_PopPersistentCache.
void func_8001068C(s32 arg0)
{
    AudioPersistentCacheT *state;
    u32 count;
    AudioAllocPoolT *first;
    u8 *value;
    u8 *flags;

    switch (arg0) {
    case 0:
        state = (AudioPersistentCacheT *)&D_8011EC50;
        flags = &D_8011F258;
        break;
    case 1:
        state = (AudioPersistentCacheT *)&D_8011ED60;
        flags = &D_8011F1F4;
        break;
    case 2:
        state = (AudioPersistentCacheT *)&D_8011EE70;
        flags = &D_8011F190;
        break;
    }
    count = state->numEntries;
    first = &state->pool;
    if (count != 0) {
        value = state->entries[count - 1].addr;
        first->numEntries--;
        first->curAddr = value;
        if (arg0 == 2) {
            func_80012EAC(state->entries[state->numEntries - 1].id);
        }
        if (arg0 == 1) {
            func_800101D8(state->entries[state->numEntries - 1].id);
        }
        flags[state->entries[state->numEntries - 1].id] = 0;
        state->numEntries--;
    }
}

extern u8 D_8011EBE0;

// Same code as Majora's Mask AudioHeap_InitMainPool.
void func_800107CC(s32 arg0) {
    GbApu_InitAllocator(&D_8011EBE0, D_8011F2F0, arg0);
    GbApu_InitAllocator(&D_8011EBC0, (s32)gAudioContext.unk_3460 + arg0, gAudioContext.unk_3464 - arg0);
    D_8011EBD0 = 0;
}

extern S1_unk_func_81206FA0 D_8011EC20;
u8 *func_80012630();
u8 *func_80012BC4(u32);
// Same code as Majora's Mask AudioHeap_InitSessionPool.
void func_8001082C(void *arg0) {
    gAudioContext.unk_2D34 = gAudioContext.unk_2D30;
    GbApu_InitAllocator(&D_8011EBF0, GbApu_Alloc(&D_8011EBC0, ((AudioSessionPoolSplit *)arg0)->wantSeq), ((AudioSessionPoolSplit *)arg0)->wantSeq);
    GbApu_InitAllocator((u8 *)&D_8011EC20, GbApu_Alloc(&D_8011EBC0, ((AudioSessionPoolSplit *)arg0)->wantCustom), ((AudioSessionPoolSplit *)arg0)->wantCustom);
}

// Same code as Majora's Mask AudioHeap_InitCachePool.
void func_800108B0(void *arg0) {
    gAudioContext.unk_2D94 = gAudioContext.unk_2D90;
    GbApu_InitAllocator(&D_8011EC30, GbApu_Alloc(&D_8011EC20, ((AudioCachePoolSplit *)arg0)->persistentCommonPoolSize), ((AudioCachePoolSplit *)arg0)->persistentCommonPoolSize);
    GbApu_InitAllocator(&D_8011EC40, GbApu_Alloc(&D_8011EC20, ((AudioCachePoolSplit *)arg0)->temporaryCommonPoolSize), ((AudioCachePoolSplit *)arg0)->temporaryCommonPoolSize);
}

// Same code as Majora's Mask AudioHeap_InitPersistentPoolsAndCaches.
void func_80010934(void *arg0) {
    gAudioContext.unk_2DA4 = gAudioContext.unk_2DA0;
    GbApu_InitAllocator(&D_8011EC54, GbApu_Alloc(&D_8011EC30, ((AudioCommonPoolSplit *)arg0)->seqCacheSize), ((AudioCommonPoolSplit *)arg0)->seqCacheSize);
    GbApu_InitAllocator(&D_8011ED64, GbApu_Alloc(&D_8011EC30, ((AudioCommonPoolSplit *)arg0)->fontCacheSize), ((AudioCommonPoolSplit *)arg0)->fontCacheSize);
    GbApu_InitAllocator(&D_8011EE74, GbApu_Alloc(&D_8011EC30, ((AudioCommonPoolSplit *)arg0)->sampleBankCacheSize), ((AudioCommonPoolSplit *)arg0)->sampleBankCacheSize);
    func_80010638(&D_8011EC50);
    func_80010638(&D_8011ED60);
    func_80010638(&D_8011EE70);
}

// Same code as Majora's Mask AudioHeap_InitTemporaryPoolsAndCaches.
void func_800109F8(void *arg0) {
    gAudioContext.unk_2DB4 = gAudioContext.unk_2DB0;
    GbApu_InitAllocator(&D_8011ED28, GbApu_Alloc(&D_8011EC40, ((AudioCommonPoolSplit *)arg0)->seqCacheSize), ((AudioCommonPoolSplit *)arg0)->seqCacheSize);
    GbApu_InitAllocator(&D_8011EE38, GbApu_Alloc(&D_8011EC40, ((AudioCommonPoolSplit *)arg0)->fontCacheSize), ((AudioCommonPoolSplit *)arg0)->fontCacheSize);
    GbApu_InitAllocator(&D_8011EF48, GbApu_Alloc(&D_8011EC40, ((AudioCommonPoolSplit *)arg0)->sampleBankCacheSize), ((AudioCommonPoolSplit *)arg0)->sampleBankCacheSize);
    func_8001064C(&D_8011ED24);
    func_8001064C(&D_8011EE34);
    func_8001064C(&D_8011EF44);
}

// Allocation pool header used by GbApu_Alloc and GbApu_InitAllocator.


// Caches at D_8011EC50 (sequences), D_8011ED60 (fonts) and D_8011EE70 (sample banks).


// Bit 31 of a word: the enabled flag of a sequence player (+0x346C) or of a
// note's sample state (note + 0xD0).

extern u8 *D_8011F2F8;
extern void func_800142F8(s32 fontId, s32 status);

// Same code as Majora's Mask AudioHeap_AllocCached (src/audio/lib/heap.c).
// tableType: 0 = sequence, 1 = font, 2 = sample bank. cache: 0 = temporary,
// 1 = persistent, 2 = either. Load status values: 0 = not loaded, 1 = in progress,
// 2 = complete, 3 = discardable, 4 = maybe discardable.
// D_8011EAB8 is the note count (D_8011BE90 + 0x2C28), D_8011F2F8 the note array
// (D_8011BE90 + 0x3468), and D_8011EA80 the sequence player count.
void *func_80010ABC(s32 tableType, s32 size, s32 cache, s32 id) {
    AudioCacheT *loadedCache;
    AudioTemporaryCacheT *temporaryCache;
    AudioAllocPoolT *temporaryPool;
    void *persistentAddr;
    void *temporaryAddr;
    u8 loadStatusEntry0;
    u8 loadStatusEntry1;
    s32 i;
    u8 *loadStatus;
    s32 side;

    switch (tableType) {
        case 0:
            loadedCache = (AudioCacheT *)&D_8011EC50;
            loadStatus = &D_8011F258;
            break;

        case 1:
            loadedCache = (AudioCacheT *)&D_8011ED60;
            loadStatus = &D_8011F1F4;
            break;

        case 2:
            loadedCache = (AudioCacheT *)&D_8011EE70;
            loadStatus = &D_8011F190;
            break;
    }

    if (cache == 0) {
        temporaryCache = &loadedCache->temporary;
        temporaryPool = &temporaryCache->pool;

        if ((s32)temporaryPool->size < (s32)size) {
            return NULL;
        }

        loadStatusEntry0 = (temporaryCache->entries[0].id == -1) ? 0 : loadStatus[temporaryCache->entries[0].id];
        loadStatusEntry1 = (temporaryCache->entries[1].id == -1) ? 0 : loadStatus[temporaryCache->entries[1].id];

        if (tableType == 1) {
            if (loadStatusEntry0 == 4) {
                for (i = 0; i < D_8011EAB8; i++) {
                    if ((D_8011F2F8[i * 0x100 + 0x33] == temporaryCache->entries[0].id) &&
                        ((AudioEnabledBit *)(D_8011F2F8 + i * 0x100 + 0xD0))->enabled) {
                        break;
                    }
                }

                if (i == D_8011EAB8) {
                    func_800142F8(temporaryCache->entries[0].id, 3);
                    loadStatusEntry0 = 3;
                }
            }

            if (loadStatusEntry1 == 4) {
                for (i = 0; i < D_8011EAB8; i++) {
                    if ((D_8011F2F8[i * 0x100 + 0x33] == temporaryCache->entries[1].id) &&
                        ((AudioEnabledBit *)(D_8011F2F8 + i * 0x100 + 0xD0))->enabled) {
                        break;
                    }
                }

                if (i == D_8011EAB8) {
                    func_800142F8(temporaryCache->entries[1].id, 3);
                    loadStatusEntry1 = 3;
                }
            }
        }

        if (loadStatusEntry0 == 0) {
            temporaryCache->nextSide = 0;
        } else if (loadStatusEntry1 == 0) {
            temporaryCache->nextSide = 1;
        } else if ((loadStatusEntry0 == 3) && (loadStatusEntry1 == 3)) {
            // Use the opposite side from last time.
        } else if (loadStatusEntry0 == 3) {
            temporaryCache->nextSide = 0;
        } else if (loadStatusEntry1 == 3) {
            temporaryCache->nextSide = 1;
        } else {
            // Check if there is a side which isn't in active use, if so, evict that one.
            if (tableType == 0) {
                if (loadStatusEntry0 == 2) {
                    for (i = 0; i < D_8011EA80; i++) {
                        if (((AudioEnabledBit *)&gAudioContext.seqPlayerRecords[i])->enabled &&
                            gAudioContext.seqPlayerRecords[i].unk_04 == temporaryCache->entries[0].id) {
                            break;
                        }
                    }

                    if (i == D_8011EA80) {
                        temporaryCache->nextSide = 0;
                        goto done;
                    }
                }

                if (loadStatusEntry1 == 2) {
                    for (i = 0; i < D_8011EA80; i++) {
                        if (((AudioEnabledBit *)&gAudioContext.seqPlayerRecords[i])->enabled &&
                            gAudioContext.seqPlayerRecords[i].unk_04 == temporaryCache->entries[1].id) {
                            break;
                        }
                    }

                    if (i == D_8011EA80) {
                        temporaryCache->nextSide = 1;
                        goto done;
                    }
                }
            } else if (tableType == 1) {
                if (loadStatusEntry0 == 2) {
                    for (i = 0; i < D_8011EAB8; i++) {
                        if ((D_8011F2F8[i * 0x100 + 0x33] == temporaryCache->entries[0].id) &&
                            ((AudioEnabledBit *)(D_8011F2F8 + i * 0x100 + 0xD0))->enabled) {
                            break;
                        }
                    }
                    if (i == D_8011EAB8) {
                        temporaryCache->nextSide = 0;
                        goto done;
                    }
                }

                if (loadStatusEntry1 == 2) {
                    for (i = 0; i < D_8011EAB8; i++) {
                        if ((D_8011F2F8[i * 0x100 + 0x33] == temporaryCache->entries[1].id) &&
                            ((AudioEnabledBit *)(D_8011F2F8 + i * 0x100 + 0xD0))->enabled) {
                            break;
                        }
                    }
                    if (i == D_8011EAB8) {
                        temporaryCache->nextSide = 1;
                        goto done;
                    }
                }
            }

            // No such luck. Evict the side that wasn't chosen last time, except
            // if it is being loaded into.
            if (temporaryCache->nextSide == 0) {
                if (loadStatusEntry0 == 1) {
                    if (loadStatusEntry1 == 1) {
                        goto fail;
                    }
                    temporaryCache->nextSide = 1;
                }
            } else {
                if (loadStatusEntry1 == 1) {
                    if (loadStatusEntry0 == 1) {
                        goto fail;
                    }
                    temporaryCache->nextSide = 0;
                }
            }

            if (0) {
            fail:
                // Both sides are being loaded into.
                return NULL;
            }
        }
    done:

        side = temporaryCache->nextSide;

        if (temporaryCache->entries[side].id != -1) {
            if (tableType == 2) {
                func_80012EAC(temporaryCache->entries[side].id);
            }

            loadStatus[temporaryCache->entries[side].id] = 0;

            if (tableType == 1) {
                func_800101D8(temporaryCache->entries[side].id);
            }
        }

        switch (side) {
            case 0:
                temporaryCache->entries[0].addr = temporaryPool->startAddr;
                temporaryCache->entries[0].id = id;
                temporaryCache->entries[0].size = size;
                temporaryPool->curAddr = temporaryPool->startAddr + size;

                if ((temporaryCache->entries[1].id != -1) &&
                    (temporaryCache->entries[1].addr < temporaryPool->curAddr)) {
                    if (tableType == 2) {
                        func_80012EAC(temporaryCache->entries[1].id);
                    }

                    loadStatus[temporaryCache->entries[1].id] = 0;

                    switch (tableType) {
                        case 0:
                            func_80010334((s32)temporaryCache->entries[1].id);
                            break;

                        case 1:
                            func_800101D8((s32)temporaryCache->entries[1].id);
                            break;
                    }

                    temporaryCache->entries[1].id = -1;
                    temporaryCache->entries[1].addr = temporaryPool->startAddr + temporaryPool->size;
                }

                temporaryAddr = temporaryCache->entries[0].addr;
                break;

            case 1:
                temporaryCache->entries[1].addr =
                    (u8 *)((u32)(temporaryPool->startAddr + temporaryPool->size - size) & ~0xF);
                temporaryCache->entries[1].id = id;
                temporaryCache->entries[1].size = size;
                if ((temporaryCache->entries[0].id != -1) &&
                    (temporaryCache->entries[1].addr < temporaryPool->curAddr)) {
                    if (tableType == 2) {
                        func_80012EAC(temporaryCache->entries[0].id);
                    }

                    loadStatus[temporaryCache->entries[0].id] = 0;

                    switch (tableType) {
                        case 0:
                            func_80010334(temporaryCache->entries[0].id);
                            break;

                        case 1:
                            func_800101D8(temporaryCache->entries[0].id);
                            break;
                    }

                    temporaryCache->entries[0].id = -1;
                    temporaryPool->curAddr = temporaryPool->startAddr;
                }

                temporaryAddr = temporaryCache->entries[1].addr;
                break;

            default:
                return NULL;
        }

        temporaryCache->nextSide ^= 1;
        return temporaryAddr;
    }

    persistentAddr = (void *)GbApu_Alloc((S1_unk_func_81206FA0 *)&loadedCache->persistent.pool, size);
    loadedCache->persistent.entries[loadedCache->persistent.numEntries].addr = persistentAddr;

    if (persistentAddr == NULL) {
        switch (cache) {
            case 2:
                return func_80010ABC(tableType, size, 0, id);

            case 0:
            case 1:
                return NULL;
        }
    }

    loadedCache->persistent.entries[loadedCache->persistent.numEntries].id = id;
    loadedCache->persistent.entries[loadedCache->persistent.numEntries].size = size;

    return loadedCache->persistent.entries[loadedCache->persistent.numEntries++].addr;
}

s32 func_800112A8();
s32 func_8001244C();
void func_8001291C();
// Same code as Majora's Mask AudioHeap_SearchCaches (cache 3: the permanent cache only).
s32 func_80011250(s32 arg0, s32 arg1, s32 arg2) {
    s32 result = func_8001244C(arg0, arg2);
    if (result != 0) {
        return result;
    }
    if (arg1 == 3) {
        return 0;
    }
    return func_800112A8(arg0, arg1, arg2);
}

// Same code as Majora's Mask AudioHeap_SearchRegularCaches.
s32 func_800112A8(s32 arg0, s32 arg1, s32 arg2)
{
    AudioTemporaryCacheT *temp;
    AudioCacheT *base;
    u32 i;
    AudioPersistentCacheT *persistent;

    switch (arg0) {
    case 0: base = (AudioCacheT *)&D_8011EC50; break;
    case 1: base = (AudioCacheT *)&D_8011ED60; break;
    case 2: base = (AudioCacheT *)&D_8011EE70; break;
    }
    temp = &base->temporary;
    if (arg1 == 0) {
        if (arg2 == temp->entries[0].id) {
            temp->nextSide = 1;
            return (s32)temp->entries[0].addr;
        }
        if (arg2 == temp->entries[1].id) {
            temp->nextSide = 0;
            return (s32)temp->entries[1].addr;
        }
        return 0;
    }
    persistent = &base->persistent;
    for (i = 0; i < persistent->numEntries; i++) {
        if (arg2 == persistent->entries[i].id) {
            return (s32)persistent->entries[i].addr;
        }
    }
    if (arg1 == 2) {
        return func_80011250(arg0, 0, arg2);
    }
    return 0;
}

// Same code as Star Fox 64 func_8000CAF4 (src/audio/audio_heap.c).
// Unused here as well. The loop stores into out instead of tmp, so later
// iterations read uninitialized tmp entries.
void func_800113B4(f32 p, f32 q, u16 *out) {
    s32 i;
    f32 tmp[16];

    tmp[0] = (f32) (q * 262159.0f);
    tmp[8] = (f32) (p * 262159.0f);
    tmp[1] = (f32) ((q * p) * 262159.0f);
    tmp[9] = (f32) (((p * p) + q) * 262159.0f);

    for (i = 2; i < 8; i++) {
        out[i] = q * tmp[i - 2] + p * tmp[i - 1];
        out[8 + i] = q * tmp[6 + i] + p * tmp[7 + i];
    }

    for (i = 0; i < 16; i++) {
        out[i] = tmp[i];
    }
}

// Same code as Majora's Mask AudioHeap_ClearFilter.
void func_80011788(void *arg0) { s32 var_v0 = 0; unk_func_80011788 *var_v1 = (unk_func_80011788 *)arg0; do { var_v0 += 4; var_v1->unk_02 = 0; var_v1->unk_04 = 0; var_v1->unk_06 = 0; var_v1++; (var_v1 - 1)->unk_00 = 0; } while (var_v0 != 8); }

void func_800117B8(s16 *arg0, s32 arg1) { s32 i; for (i = 0; i < 8; i += 4) { arg0[i] = ((s16 *)D_8008D660)[arg1 * 8 + i]; arg0[i + 1] = ((s16 *)D_8008D660)[arg1 * 8 + i + 1]; arg0[i + 2] = ((s16 *)D_8008D660)[arg1 * 8 + i + 2]; arg0[i + 3] = ((s16 *)D_8008D660)[arg1 * 8 + i + 3]; } }

// Same code as Majora's Mask AudioHeap_LoadHighPassFilter (D_8008D760, big-endian like D_8008D660).
void func_8001180C(s16 *arg0, s32 arg1) { s32 i; s32 offset; offset = (arg1 - 1) * 8; i = 0; if (8 > 0) { do { arg0[i] = ((s16 *)D_8008D760)[offset + i]; arg0[i + 1] = ((s16 *)D_8008D760)[offset + i + 1]; arg0[i + 2] = ((s16 *)D_8008D760)[offset + i + 2]; arg0[i + 3] = ((s16 *)D_8008D760)[offset + i + 3]; i += 4; } while (i < 8); } }

// Same code as Majora's Mask AudioHeap_LoadFilter (src/audio/lib/heap.c).
// D_8008D850 holds band-stop and D_8008DEE0 band-pass filter coefficients.
void func_80011864(s16 *filter, s32 lowPassCutoff, s32 highPassCutoff) {
    s32 i;
    s32 j;
    s32 k;
    s32 cutOff;

    // The filter is left unset when both cutoffs are equal and nonzero.
    if ((lowPassCutoff == 0) && (highPassCutoff == 0)) {
        // Identity filter.
        func_800117B8(filter, 0);
    } else if (highPassCutoff == 0) {
        func_800117B8(filter, lowPassCutoff);
    } else if (lowPassCutoff == 0) {
        func_8001180C(filter, highPassCutoff);
    } else {
        k = 0;
        j = 14;

        cutOff = lowPassCutoff;
        if (lowPassCutoff < highPassCutoff) {

            for (i = 1; i < cutOff; i++) {
                k += j;
                j--;
            }

            k += highPassCutoff - lowPassCutoff - 1;
            for (i = 0; i < 8; i++) {
                // Reads coefficients at k + i rather than 8 * k + i.
                filter[i] = D_8008D850[k + i];
            }
        } else if (highPassCutoff < lowPassCutoff) {

            cutOff = highPassCutoff;
            for (i = 1; i < cutOff; i++) {
                k += j;
                j--;
            }

            k += lowPassCutoff - highPassCutoff - 1;
            for (i = 0; i < 8; i++) {
                // Reads coefficients at k + i rather than 8 * k + i.
                filter[i] = D_8008DEE0[k + i];
            }
        }
    }
}

// Same code as Majora's Mask AudioHeap_UpdateReverb (empty).
void func_80011A40(u8 *arg0) {}

// Same code as Majora's Mask AudioHeap_UpdateReverbs.
void func_80011A48(void) {
    s32 mode;
    s32 i;
    s32 j;
    if (gAudioContext.specUnk4 == 2) mode = 2; else mode = 1;
    i = 0;
    while (i < gAudioContext.numSynthesisReverbs) {
        j = 0;
        while (j < mode) {
            func_80011A40((u8 *)&gAudioContext.synthesisReverbs[i]);
            j++;
        }
        i++;
    }
}

// Same code as Majora's Mask AudioHeap_ClearAiBuffers (0x540 samples per buffer).
void func_80011B0C(void)
{
    s32 index;
    s32 i;

    index = gAudioContext.unk_2C3C;
    i = 0;
    gAudioContext.unk_2D04[index] = gAudioContext.minAiBufferLength;
    do {
        gAudioContext.unk_2CF8[index][i] = 0;
        i++;
    } while (i != 0x540);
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
s32 func_80011B78(void) {
    s32 i;
    s32 j;
    s32 count;

    if (gAudioContext.specUnk4 == 2) {
        count = 2;
    } else {
        count = 1;
    }

    switch (gAudioContext.unk_3454) {
        case 5:
            for (i = 0; i < gAudioContext.numSequencePlayers; i++) {
                func_8001CA14(gAudioContext.seqPlayers[i]);
            }
            gAudioContext.unk_3458 = 2 / count;
            gAudioContext.unk_3454--;
            break;

        case 4:
            if (gAudioContext.unk_3458 != 0) {
                gAudioContext.unk_3458--;
                func_80011A48();
            } else {
                for (i = 0; i < gAudioContext.numNotes; i++) {
                    if (((unk_func_800101D8 *)gAudioContext.notes)[i].unk_D0.enabled &&
                        ((unk_func_800101D8 *)gAudioContext.notes)[i].unk_60.status != 0) {
                        ((unk_func_800101D8 *)gAudioContext.notes)[i].unk_6C = gAudioContext.updatesPerFrameInv;
                        ((unk_func_800101D8 *)gAudioContext.notes)[i].unk_60.release = TRUE;
                    }
                }
                gAudioContext.unk_3458 = 8 / count;
                gAudioContext.unk_3454--;
            }
            break;

        case 3:
            if (gAudioContext.unk_3458 != 0) {
                gAudioContext.unk_3458--;
                func_80011A48();
            } else {
                gAudioContext.unk_3458 = 2 / count;
                gAudioContext.unk_3454--;
            }
            break;

        case 2:
            func_80011B0C();
            if (gAudioContext.unk_3458 != 0) {
                gAudioContext.unk_3458--;
            } else {
                gAudioContext.unk_3454--;
                func_80012CA0();
                func_80013174();
            }
            break;

        case 1:
            func_80011E7C();
            gAudioContext.unk_3454 = 0;
            for (i = 0; i < 3; i++) {
                gAudioContext.unk_2D04[i] = gAudioContext.maxAiBufferLength;
                for (j = 0; j < 0x540; j++) {
                    gAudioContext.unk_2CF8[i][j] = 0;
                }
            }
            break;
    }

    if (gAudioContext.unk_3454 < 3) {
        return FALSE;
    }

    return TRUE;
}



extern AudioSpec D_80094658[];

void AudioVoicePool_Init(void);
void ResourcePool_InitLists(void);
void func_8001FA80(void);
void AudioSequence_AllocateChannels(s32 player_index);
void func_8001F7F0(void *seqPlayer);
void func_8000C614(u32 arg0);
void func_80013EF8(s32 numNotes);
void func_80015E58(void);
void func_80017A90(void);
void GbApu_ResetSlotFlags(void);
void func_80017874(void);

// Same code as Majora's Mask AudioHeap_ResetLoad (src/audio/lib/heap.c).
void func_80011E7C(void) {
    s32 i;
    s32 j;
    AudioSpec *spec;
    s32 persistentSize;
    s32 temporarySize;
    s32 totalSize;
    s32 sessionPoolSize;
    OSIntMask intMask;

    spec = &D_80094658[gAudioContext.specId];
    gAudioContext.sampleDmaCount = 0;

    gAudioContext.samplingFrequency = spec->samplingFrequency;
    gAudioContext.aiFrequency = osAiSetFrequency(gAudioContext.samplingFrequency);

    gAudioContext.samplesPerFrameTarget = ((gAudioContext.samplingFrequency / gAudioContext.refreshRate) + 0xF) & 0xFFF0;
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

    gAudioContext.unk_2D2C = 8;
    gAudioContext.unk_0002 = spec->unk_14;

    gAudioContext.maxTempoMultiplicative = (u16)(gAudioContext.updatesPerFrame * 2880000.0f / D_800A42A2 / gAudioContext.unk_2CF0);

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

    gAudioContext.maxAudioCmds = gAudioContext.numNotes * 20 * gAudioContext.updatesPerFrame + spec->numReverbs * 30 + 0x190;

    persistentSize = spec->persistentSeqCacheSize + spec->persistentFontCacheSize + spec->persistentSampleBankCacheSize + 0x10;
    temporarySize = spec->temporarySeqCacheSize + spec->temporaryFontCacheSize + spec->temporarySampleBankCacheSize + 0x10;
    totalSize = persistentSize + temporarySize;
    sessionPoolSize = gAudioContext.audioSessionPoolSize - totalSize - 0x100;

    if (gAudioContext.externalPoolStartAddr != 0) {
        gAudioContext.externalPoolCurAddr = gAudioContext.externalPoolStartAddr;
    }

    gAudioContext.sessionPoolSplit.wantSeq = sessionPoolSize;
    gAudioContext.sessionPoolSplit.wantCustom = totalSize;
    func_8001082C(&gAudioContext.sessionPoolSplit);

    gAudioContext.cachePoolSplit.persistentCommonPoolSize = persistentSize;
    gAudioContext.cachePoolSplit.temporaryCommonPoolSize = temporarySize;
    func_800108B0(&gAudioContext.cachePoolSplit);

    gAudioContext.persistentCommonPoolSplit.seqCacheSize = spec->persistentSeqCacheSize;
    gAudioContext.persistentCommonPoolSplit.fontCacheSize = spec->persistentFontCacheSize;
    gAudioContext.persistentCommonPoolSplit.sampleBankCacheSize = spec->persistentSampleBankCacheSize;
    func_80010934(&gAudioContext.persistentCommonPoolSplit);

    gAudioContext.temporaryCommonPoolSplit.seqCacheSize = spec->temporarySeqCacheSize;
    gAudioContext.temporaryCommonPoolSplit.fontCacheSize = spec->temporaryFontCacheSize;
    gAudioContext.temporaryCommonPoolSplit.sampleBankCacheSize = spec->temporarySampleBankCacheSize;
    func_800109F8(&gAudioContext.temporaryCommonPoolSplit);

    func_80010110();

    gAudioContext.notes = func_80010510(&D_8011EBF0, gAudioContext.numNotes * 0x100);
    AudioVoicePool_Init();
    ResourcePool_InitLists();
    gAudioContext.unk_0014 = (void *)func_80010510(&D_8011EBF0, gAudioContext.updatesPerFrame * gAudioContext.numNotes * 0x20);

    for (i = 0; i < 2; i++) {
        gAudioContext.abiCmdBufs[i] = func_800104D8(&D_8011EBF0, gAudioContext.maxAudioCmds * 8);
    }

    gAudioContext.adsrDecayTable = GbApu_Alloc((S1_unk_func_81206FA0 *)&D_8011EBF0, 0x400);
    func_8000FFCC();

    for (j = 0; j < 3; j++) {
        gAudioContext.synthesisReverbs[j].useReverb = 0;
    }

    gAudioContext.numSynthesisReverbs = spec->numReverbs;
    for (j = 0; j < gAudioContext.numSynthesisReverbs; j++) {
        func_800137AC(j, &spec->reverbSettings[j], 1);
    }

    func_8001FA80();

    for (i = 0; i < gAudioContext.numSequencePlayers; i++) {
        AudioSequence_AllocateChannels(i);
        func_8001F7F0(gAudioContext.seqPlayers[i]);
    }

    func_80012598(spec->persistentSampleCacheSize, spec->temporarySampleCacheSize);
    func_8000C614(spec->unk_07 & 7);
    func_80013EF8(gAudioContext.numNotes);
    gAudioContext.preloadSampleStackTop = 0;
    func_80015E58();
    func_80017A90();
    GbApu_ResetSlotFlags();
    gAudioContext.unk_0004 = 0x1000;
    func_80017874();

    intMask = osSetIntMask(OS_IM_NONE);
    osWritebackDCacheAll();
    osSetIntMask(intMask);
}


// Same code as Majora's Mask AudioHeap_SearchPermanentCache.
s32 func_8001244C(s32 arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < D_8011EF8C; i++) {
        if (arg0 == gAudioContext.unk_3100[i].tableType && arg1 == gAudioContext.unk_3100[i].id) {
            return (s32)gAudioContext.unk_3100[i].addr;
        }
    }
    return 0;
}

extern S1_unk_func_81206FA0 D_8011EF80;
// Same code as Majora's Mask AudioHeap_AllocPermanent.
s32 func_800124A4(s32 arg0, s32 arg1, s32 arg2)
{
  s32 locals[2];
  s32 result;
  locals[0] = D_8011EF8C;
  result = GbApu_Alloc(&D_8011EF80, arg2);
  gAudioContext.unk_3100[locals[0]].addr = (u8 *)result;
  if (result == 0)
  {
    return 0;
    return result;
  }
  gAudioContext.unk_3100[locals[0]].tableType = arg0;
  gAudioContext.unk_3100[locals[0]].id = arg1;
  gAudioContext.unk_3100[locals[0]].size = arg2;
}

// Same code as Majora's Mask AudioHeap_AllocSampleCache.
s32 func_80012528(s32 arg0, s32 arg1, s32 arg2, s8 arg3, s32 arg4) {
    SampleCacheEntry *result;
    if (arg4 == 0) {
        result = (SampleCacheEntry *)func_80012630(arg0);
    } else {
        result = (SampleCacheEntry *)func_80012BC4(arg0);
    }
    if (result != NULL) {
        result->sampleBankId = arg1;
        result->sampleAddr = (void *)arg2;
        result->origMedium = arg3;
        return (s32)result->allocatedAddr;
    }
    return 0;
}

// Same code as Majora's Mask AudioHeap_InitSampleCaches (src/audio/lib/heap.c).
// Persistent sample cache: pool D_8011F110 (size at +0x3288), entry count at +0x32A4.
// Temporary sample cache: pool D_8011F138 (size at +0x32B0), entry count at +0x32CC.
void func_80012598(s32 persistentSize, s32 temporarySize) {
    s32 addr;

    addr = func_80010448(&D_8011EBF0, persistentSize);
    if (addr == 0) {
        gAudioContext.persistentSampleCache.pool.size = 0;
    } else {
        GbApu_InitAllocator(&D_8011F110, addr, persistentSize);
    }

    addr = func_80010448(&D_8011EBF0, temporarySize);
    if (addr == 0) {
        gAudioContext.temporarySampleCache.pool.size = 0;
    } else {
        GbApu_InitAllocator(&D_8011F138, addr, temporarySize);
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
u8 *func_80012630(u32 size) {
    s32 pad2[2]; // FAKE: pad2, pad3 and pad1 are unused stack slots, also in the Majora's Mask twin; diff score 358 without them.
    void *addr;
    s32 pad3[2];
    u8 *alloc_after;
    u8 *alloc_before;
    s32 pad1;
    s32 index;
    s32 i;
    SampleCacheEntry *entry;
    AudioPreloadReq *preload;
    AudioSampleCache *cache;
    u8 *start_addr;
    u8 *end_addr;

    cache = &gAudioContext.temporarySampleCache;
    alloc_before = cache->pool.curAddr;
    addr = (void *)GbApu_Alloc((S1_unk_func_81206FA0 *)&cache->pool, size);
    if (addr == NULL) {
        // Reset the heap and try again. Pointers into the heap are still held,
        // so overlapping allocations are discarded below.
        u8 *old_addr = cache->pool.curAddr;

        cache->pool.curAddr = cache->pool.startAddr;
        addr = (void *)GbApu_Alloc((S1_unk_func_81206FA0 *)&cache->pool, size);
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
            end_addr = preload->ramAddr + ((AudioSampleSize *)preload->sample)->size - 1;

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
        func_80012A90((u8 *)&cache->entries[i]);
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

    return (u8 *)entry;
}

extern u8 *func_8001A308(s32 fontId, s32 instId);
extern u8 *func_8001A3DC(s32 fontId, s32 drumId);
extern u8 *func_8001A4C0(s32 fontId, s32 sfxId);
// Same code as Majora's Mask AudioHeap_UnapplySampleCacheForFont (src/audio/lib/heap.c).
// Instruments: range low/high at +1/+2, sample pointers at +8 (low), +0x10 (normal),
// +0x18 (high). Drums keep their sample at +4, sound effects at +0.
void func_8001291C(u8 *entry, s32 fontId) {
    u8 *drum;
    u8 *inst;
    u8 *soundEffect;
    s32 instId;
    s32 drumId;
    s32 sfxId;

    for (instId = 0; instId < gAudioContext.soundFonts[fontId].numInstruments; instId++) {
        inst = func_8001A308(fontId, instId);
        if (inst != NULL) {
            if (inst[1] != 0) {
                func_80012B80(entry, ((unk_func_8001291C_inst *)inst)->unk_08);
            }
            if (inst[2] != 0x7F) {
                func_80012B80(entry, ((unk_func_8001291C_inst *)inst)->unk_18);
            }
            func_80012B80(entry, ((unk_func_8001291C_inst *)inst)->unk_10);
        }
    }

    for (drumId = 0; drumId < gAudioContext.soundFonts[fontId].numDrums; drumId++) {
        drum = func_8001A3DC(fontId, drumId);
        if (drum != NULL) {
            func_80012B80(entry, ((unk_func_8001291C_drum *)drum)->unk_04);
        }
    }

    for (sfxId = 0; sfxId < gAudioContext.soundFonts[fontId].numSfx; sfxId++) {
        soundEffect = func_8001A4C0(fontId, sfxId);
        if (soundEffect != NULL) {
            func_80012B80(entry, ((unk_func_8001291C_sfx *)soundEffect)->unk_00);
        }
    }
}

extern s32 func_80014190(s32 fontId);
// Same code as Majora's Mask AudioHeap_DiscardSampleCacheEntry (src/audio/lib/heap.c).
// entry + 2 holds the sample bank id; the font table pointer is at D_8011BE90 + 0x2BC4.
void func_80012A90(u8 *entry) {
    s32 numFonts;
    s32 sampleBankId1;
    s32 sampleBankId2;
    s32 fontId;

    numFonts = gAudioContext.soundFontTable->numEntries;
    for (fontId = 0; fontId < numFonts; fontId++) {
        sampleBankId1 = gAudioContext.soundFonts[fontId].sampleBankId1;
        sampleBankId2 = gAudioContext.soundFonts[fontId].sampleBankId2;
        if (((sampleBankId1 != 0xFF) && (entry[2] == sampleBankId1)) ||
            ((sampleBankId2 != 0xFF) && (entry[2] == sampleBankId2)) || (entry[2] == 0) ||
            (entry[2] == 0xFE)) {
            if (func_80011250(1, 2, fontId) == 0) {
                continue;
            }
            if (func_80014190(fontId) != 0) {
                func_8001291C(entry, fontId);
            }
        }
    }
}

// Same code as Majora's Mask AudioHeap_UnapplySampleCache.
void func_80012B80(u8 *arg0, u8 *arg1) {
    if (arg1 != 0) {
        if ((s32)((unk_func_80012B80 *)arg1)->unk_04 == (s32)((SampleCacheEntry *)arg0)->allocatedAddr) {
            ((unk_func_80012B80 *)arg1)->unk_04 = ((SampleCacheEntry *)arg0)->sampleAddr;
            ((unk_func_80012B80 *)arg1)->unk_00 = (((((SampleCacheEntry *)arg0)->origMedium << 1) << 1) & 0xC) | (((unk_func_80012B80 *)arg1)->unk_00 & 0xFFF3);
        }
    }
}

// Same code as Majora's Mask AudioHeap_AllocPersistentSampleCacheEntry (one entry).
u8 *func_80012BC4(u32 size) {
    u8 *addr;
    SampleCacheEntry *entry;
    AudioSampleCache *cache;

    cache = (AudioSampleCache *)&D_8011F110;
    addr = (u8 *)GbApu_Alloc((S1_unk_func_81206FA0 *)&cache->pool, size);
    if (addr == NULL) {
        return NULL;
    }
    if (cache->numEntries == 1) {
        return NULL;
    }
    entry = &cache->entries[cache->numEntries];
    entry->inUse = 1;
    entry->allocatedAddr = addr;
    entry->size = size;
    cache->numEntries++;
    return (u8 *)entry;
}

// Same code as Majora's Mask AudioHeap_DiscardSampleCacheForFont.
void func_80012C64(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 value = arg0[2];
    if ((arg1 == value) || (arg2 == value) || (value == 0)) {
        func_8001291C(arg0, arg3);
    }
}

// Same code as Majora's Mask AudioHeap_DiscardSampleCaches (src/audio/lib/heap.c).
// Sample cache entries are 0x14 bytes: persistent entries start at +0x3290
// (count at +0x32A4), temporary entries at +0x32B8 (count at +0x32CC).
void func_80012CA0(void) {
    s32 numFonts;
    s32 sampleBankId1;
    s32 sampleBankId2;
    s32 fontId;
    s32 j;

    numFonts = gAudioContext.soundFontTable->numEntries;
    for (fontId = 0; fontId < numFonts; fontId++) {
        sampleBankId1 = gAudioContext.soundFonts[fontId].sampleBankId1;
        sampleBankId2 = gAudioContext.soundFonts[fontId].sampleBankId2;
        if ((sampleBankId1 == 0xFF) && (sampleBankId2 == 0xFF)) {
            continue;
        }
        if ((func_80011250(1, 3, fontId) == 0) || !func_80014190(fontId)) {
            continue;
        }

        for (j = 0; j < gAudioContext.persistentSampleCache.numEntries; j++) {
            func_80012C64((u8 *)&gAudioContext.persistentSampleCache.entries[j], sampleBankId1, sampleBankId2, fontId);
        }
        for (j = 0; j < gAudioContext.temporarySampleCache.numEntries; j++) {
            func_80012C64((u8 *)&gAudioContext.temporarySampleCache.entries[j], sampleBankId1, sampleBankId2, fontId);
        }
    }
}

extern s32 D_800D12F0;
// Sample header word: bits 31-28 hold flags and codec, bits 27-26 the storage medium.

// Address range move applied to samples by func_80012DF0.

// Same code as Majora's Mask AudioHeap_ChangeStorage (src/audio/lib/heap.c).
// D_800D12F0 selects the direction (set by func_80012EAC and func_80012ED8).
void func_80012DF0(AudioStorageChange *change, AudioSampleHeader *sample) {
    if ((sample != NULL) && ((sample->medium == change->newMedium) || (D_800D12F0 != 1)) &&
        ((sample->medium == 0) || (D_800D12F0 != 0))) {
        u32 startAddr = change->oldAddr;
        u32 endAddr = change->oldAddr + change->size;

        if (((u32)sample->sampleAddr >= startAddr) && ((u32)sample->sampleAddr < endAddr)) {
            sample->sampleAddr += -startAddr + change->newAddr;
            if (D_800D12F0 == 0) {
                sample->medium = change->newMedium;
            } else {
                sample->medium = 0;
            }
        }
    }
}

void func_80012F08(s32 apply, s32 sampleBankId);void func_80012EAC(s32 arg0){D_800D12F0=0;func_80012F08(0,arg0);}

// Same code as Majora's Mask AudioHeap_ApplySampleBankCache.
void func_80012ED8(s32 arg0){D_800D12F0=1;func_80012F08(1,arg0);}

// Audio table: 0x10-byte header, then 0x10-byte entries (ROM address, size, medium).

// Same code as Majora's Mask AudioHeap_ApplySampleBankCacheInternal (src/audio/lib/heap.c).
// The sample bank table pointer is at D_8011BE90 + 0x2BC8. For every loaded font that
// uses the bank, moves its sample addresses between the bank's ROM range and the
// cached copy (direction chosen by apply).
void func_80012F08(s32 apply, s32 sampleBankId) {
    AudioTableT *sampleBankTable;
    AudioTableEntryT *entry;
    s32 numFonts;
    s32 instId;
    s32 drumId;
    s32 sfxId;
    AudioStorageChange change;
    s32 sampleBankId1;
    s32 sampleBankId2;
    s32 fontId;
    u8 *drum;
    u8 *inst;
    u8 *soundEffect;
    u32 *newAddr;
    s32 pad[4];

    sampleBankTable = gAudioContext.sampleBankTable;
    numFonts = gAudioContext.soundFontTable->numEntries;
    change.oldAddr = func_80011250(2, 2, sampleBankId);
    if (change.oldAddr == 0) {
        return;
    }

    entry = &sampleBankTable->entries[sampleBankId];
    change.size = entry->size;
    change.newMedium = entry->medium;
    change.newAddr = entry->romAddr;

    newAddr = &change.oldAddr;
    if (apply && (apply == 1)) {
        u32 oldAddr;

        oldAddr = change.newAddr;

        change.newAddr = *newAddr;
        change.oldAddr = oldAddr;
    }

    for (fontId = 0; fontId < numFonts; fontId++) {
        sampleBankId1 = gAudioContext.soundFonts[fontId].sampleBankId1;
        sampleBankId2 = gAudioContext.soundFonts[fontId].sampleBankId2;
        if ((sampleBankId1 != 0xFF) || (sampleBankId2 != 0xFF)) {
            if (!func_80014190(fontId) || func_80011250(1, 2, fontId) == 0) {
                continue;
            }

            if (sampleBankId1 == sampleBankId) {
            } else if (sampleBankId2 == sampleBankId) {
            } else {
                continue;
            }

            for (instId = 0; instId < gAudioContext.soundFonts[fontId].numInstruments; instId++) {
                inst = func_8001A308(fontId, instId);
                if (inst != NULL) {
                    if (inst[1] != 0) {
                        func_80012DF0(&change, ((unk_func_8001291C_inst *)inst)->unk_08);
                    }
                    if (inst[2] != 0x7F) {
                        func_80012DF0(&change, ((unk_func_8001291C_inst *)inst)->unk_18);
                    }
                    func_80012DF0(&change, ((unk_func_8001291C_inst *)inst)->unk_10);
                }
            }

            for (drumId = 0; drumId < gAudioContext.soundFonts[fontId].numDrums; drumId++) {
                drum = func_8001A3DC(fontId, drumId);
                if (drum != NULL) {
                    func_80012DF0(&change, ((unk_func_8001291C_drum *)drum)->unk_04);
                }
            }

            for (sfxId = 0; sfxId < gAudioContext.soundFonts[fontId].numSfx; sfxId++) {
                soundEffect = func_8001A4C0(fontId, sfxId);
                if (soundEffect != NULL) {
                    func_80012DF0(&change, ((unk_func_8001291C_sfx *)soundEffect)->unk_00);
                }
            }
        }
    }
}

// Same code as Majora's Mask AudioHeap_DiscardSampleBanks (src/audio/lib/heap.c).
// The sample-bank cache is at D_8011BE90 + 0x2FE0 (D_8011EE70): persistent entry
// count at +0 with 12-byte entries (s16 id at +0x1E); the temporary cache at +0xD4
// has entry ids at +0x1E and +0x2A.
void func_80013174(void) {
    AudioCacheT *cache;
    AudioPersistentCacheT *persistent;
    AudioTemporaryCacheT *temporary;
    u32 i;

    cache = &gAudioContext.cache;
    temporary = &cache->temporary;

    if (temporary->entries[0].id != -1) {
        func_80012EAC(temporary->entries[0].id);
    }

    if (temporary->entries[1].id != -1) {
        func_80012EAC(temporary->entries[1].id);
    }

    persistent = &cache->persistent;
    for (i = 0; i < persistent->numEntries; i++) {
        func_80012EAC(persistent->entries[i].id);
    }
}

// Close to Majora's Mask AudioHeap_SetReverbData (src/audio/lib/heap.c); GS
// clamps and divides the delay in reverb->delayNumSamples itself and resets the
// buffer positions only when they lie past the new delay. Data types: 0 settings
// record, 1 delay, 2 decay ratio, 3 sub volume, 4 volume, 5 leak right to left,
// 6 leak left to right, 7/8 left/right low-pass filter cutoff, 9 resample
// effect extra samples.
void func_80013210(s32 reverb_index, u32 data_type, s32 data, s32 is_first_init) {
    s32 pad; // FAKE: unused stack slot where Majora's Mask keeps delayNumSamples; diff score 368 without it.
    SynthesisReverb *reverb = &gAudioContext.synthesisReverbs[reverb_index];

    switch (data_type) {
        case 0:
            func_800137AC(reverb_index, (ReverbSettings *)data, FALSE);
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
                    reverb->leftLoadResampleBuf = (s16 *)func_80010510(&D_8011EBF0, 32);
                    reverb->rightLoadResampleBuf = (s16 *)func_80010510(&D_8011EBF0, 32);
                    reverb->leftSaveResampleBuf = (s16 *)func_80010510(&D_8011EBF0, 32);
                    reverb->rightSaveResampleBuf = (s16 *)func_80010510(&D_8011EBF0, 32);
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
                    reverb->filterLeftState = (s16 *)func_800104D8(&D_8011EBF0, 64);
                    reverb->filterLeftInit = (s16 *)func_800104A0(&D_8011EBF0, 16);
                }

                reverb->filterLeft = reverb->filterLeftInit;
                if (reverb->filterLeft != NULL) {
                    func_800117B8(reverb->filterLeft, data);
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
                    reverb->filterRightState = (s16 *)func_800104D8(&D_8011EBF0, 64);
                    reverb->filterRightInit = (s16 *)func_800104A0(&D_8011EBF0, 16);
                }
                reverb->filterRight = reverb->filterRightInit;
                if (reverb->filterRight != NULL) {
                    func_800117B8(reverb->filterRight, data);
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
void func_800137AC(s32 reverb_index, ReverbSettings *settings, s32 is_first_init) {
    SynthesisReverb *reverb = &gAudioContext.synthesisReverbs[reverb_index];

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
    func_80013210(reverb_index, 1, settings->delayNumSamples, is_first_init);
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
        reverb->leftReverbBuf = (s16 *)func_800103F0(&D_8011EBF0, reverb->delayNumSamples * 2);
        reverb->rightReverbBuf = (s16 *)func_800103F0(&D_8011EBF0, reverb->delayNumSamples * 2);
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
    reverb->sample.sampleAddr = (u8 *)reverb->leftReverbBuf;
    reverb->loop.start = 0;
    reverb->loop.count = 1;
    reverb->loop.loopEnd = reverb->delayNumSamples;

    func_80013210(reverb_index, 7, settings->lowPassFilterCutoffLeft, is_first_init);
    func_80013210(reverb_index, 8, settings->lowPassFilterCutoffRight, is_first_init);
}
