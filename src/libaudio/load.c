#include "global.h"
#include "libaudio/load.h"
#include "libaudio/thread.h"
#include "libaudio/os.h"
#include "libaudio/playback.h"

// Same code as Majora's Mask AudioLoad_Dma's caller in Stadium 2: queues a sample DMA for this audio frame
// (func_80013A8C issues them).
s32 func_80013A40(u32 devAddr, u8 *ramAddr, u32 size, s32 medium) {
    AudioFrameDmaReq *req;

    if (gAudioContext.curAudioFrameDmaCount == 64) {
        return -1;
    }
    req = &D_800D13B8[gAudioContext.curAudioFrameDmaCount++];
    req->devAddr = devAddr;
    req->ramAddr = ramAddr;
    req->size = size;
    req->medium = medium;
    //!bug: no return value on success
}

// Issues the sample DMAs queued this audio frame.
void func_80013A8C(void) {
    static const char buffer_name[8] = {66, 85, 70, 70, 69, 82, 0, 0};
    static const char error_message[36] = {84, 89, 80, 69, 32, 37, 100, 58, 73, 68, 32, 37, 100, 32, 105, 115, 32, 110, 111, 116, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 77, 97, 112, 46, 10, 0};
    AudioFrameDmaReq *req;
    s32 *output;
    u32 i;
    i = 0;
    if (gAudioContext.curAudioFrameDmaCount != 0) {
        do {
            req = &D_800D13B8[i];
            output = (s32 *)D_8011E208 + i * 6;
            AudioLoad_Dma(output, 0, 0, req->devAddr, (s32)req->ramAddr, req->size, D_8011E0F0, req->medium, buffer_name);
            i += 1;
        } while (i < gAudioContext.curAudioFrameDmaCount);
    }
    gAudioContext.curAudioFrameDmaCount = 0;
}

// Same code as Majora's Mask AudioLoad_DecreaseSampleDmaTtls (src/audio/lib/load.c).
// Counts down the time-to-live byte (0xE) of each 0x10-byte sample DMA buffer at
// *(D_8011BE90 + 0x29AC); an expired buffer gets its reuse index (0xD) and joins reuse queue 1
// (0x29BC) or 2 (0x2ABC), whose write positions are the bytes at 0x2BBE and 0x2BBF.
void AudioLoad_DecreaseSampleDmaTtls(void) {
    u32 i;

    for (i = 0; i < gAudioContext.sampleDmaListSize1; i++) {
        u8 *dma = (u8 *)(i * 0x10);

        // FAKE: adding the base second orders the addu as the target does; the one-line
        // pointer sum leaves 2 instructions different.
        dma += (u32)gAudioContext.sampleDmas;

        if (((SampleDma *)dma)->ttl != 0) {
            ((SampleDma *)dma)->ttl--;
            if (((SampleDma *)dma)->ttl == 0) {
                ((SampleDma *)dma)->reuseIndex = gAudioContext.sampleDmaReuseQueue1WrPos;
                gAudioContext.sampleDmaReuseQueue1[gAudioContext.sampleDmaReuseQueue1WrPos] = i;
                gAudioContext.sampleDmaReuseQueue1WrPos++;
            }
        }
    }

    for (i = gAudioContext.sampleDmaListSize1; i < gAudioContext.sampleDmaCount; i++) {
        u8 *dma = (u8 *)(i * 0x10);

        // FAKE: adding the base second orders the addu as the target does; the one-line
        // pointer sum leaves 2 instructions different.
        dma += (u32)gAudioContext.sampleDmas;

        if (((SampleDma *)dma)->ttl != 0) {
            ((SampleDma *)dma)->ttl--;
            if (((SampleDma *)dma)->ttl == 0) {
                ((SampleDma *)dma)->reuseIndex = gAudioContext.sampleDmaReuseQueue2WrPos;
                gAudioContext.sampleDmaReuseQueue2[gAudioContext.sampleDmaReuseQueue2WrPos] = i;
                gAudioContext.sampleDmaReuseQueue2WrPos++;
            }
        }
    }

    gAudioContext.unk_29B8 = 0;
}




// Close to Ocarina of Time AudioLoad_DmaSampleData (src/code/audio_load.c): GS checks only the
// remembered short-lived DMA, marks a fresh DMA with ttl 3 and queues it through func_80013A40.
void *AudioLoad_DmaSampleData(u32 devAddr, u32 size, s32 arg2, u8 *dmaIndexRef, s32 medium) {
    s32 hasDma = FALSE;
    SampleDma *dma;
    s32 bufferPos;
    u32 i;
    u32 dmaDevAddr;
    u32 dmaIndex;

    if (arg2 != 0 || *dmaIndexRef >= gAudioContext.sampleDmaListSize1) {
        for (i = gAudioContext.sampleDmaListSize1; i < gAudioContext.sampleDmaCount; i++) {
            dma = i + gAudioContext.sampleDmas;
            bufferPos = devAddr - dma->devAddr;
            if (0 <= bufferPos && (u32)bufferPos <= dma->size - size) {
                if (dma->ttl == 0 && gAudioContext.sampleDmaReuseQueue2RdPos != gAudioContext.sampleDmaReuseQueue2WrPos) {
                    if (dma->reuseIndex != gAudioContext.sampleDmaReuseQueue2RdPos) {
                        gAudioContext.sampleDmaReuseQueue2[dma->reuseIndex] =
                            gAudioContext.sampleDmaReuseQueue2[gAudioContext.sampleDmaReuseQueue2RdPos];
                        gAudioContext.sampleDmas[gAudioContext.sampleDmaReuseQueue2[gAudioContext.sampleDmaReuseQueue2RdPos]].reuseIndex =
                            dma->reuseIndex;
                    }
                    gAudioContext.sampleDmaReuseQueue2RdPos++;
                }
                dma->ttl = 32;
                *dmaIndexRef = (u8)i;
                return &dma->ramAddr[devAddr - dma->devAddr];
            }
        }
        if (gAudioContext.sampleDmaReuseQueue2RdPos != gAudioContext.sampleDmaReuseQueue2WrPos && arg2 != 0) {
            dmaIndex = gAudioContext.sampleDmaReuseQueue2[gAudioContext.sampleDmaReuseQueue2RdPos];
            gAudioContext.sampleDmaReuseQueue2RdPos++;
            dma = dmaIndex + gAudioContext.sampleDmas;
            hasDma = TRUE;
        }
    } else {
        dma = gAudioContext.sampleDmas + *dmaIndexRef;
        bufferPos = devAddr - dma->devAddr;
        if (0 <= bufferPos && (u32)bufferPos <= dma->size - size) {
            if (dma->ttl == 0) {
                if (dma->reuseIndex != gAudioContext.sampleDmaReuseQueue1RdPos) {
                    gAudioContext.sampleDmaReuseQueue1[dma->reuseIndex] =
                        gAudioContext.sampleDmaReuseQueue1[gAudioContext.sampleDmaReuseQueue1RdPos];
                    gAudioContext.sampleDmas[gAudioContext.sampleDmaReuseQueue1[gAudioContext.sampleDmaReuseQueue1RdPos]].reuseIndex =
                        dma->reuseIndex;
                }
                gAudioContext.sampleDmaReuseQueue1RdPos++;
            }
            dma->ttl = 2;
            return dma->ramAddr + (devAddr - dma->devAddr);
        }
    }

    if (!hasDma) {
        if (gAudioContext.sampleDmaReuseQueue1RdPos == gAudioContext.sampleDmaReuseQueue1WrPos) {
            return NULL;
        }
        dmaIndex = gAudioContext.sampleDmaReuseQueue1[gAudioContext.sampleDmaReuseQueue1RdPos++];
        dma = dmaIndex + gAudioContext.sampleDmas;
        hasDma = TRUE;
    }

    dmaDevAddr = devAddr & ~0xF;
    dma->ttl = 3;
    dma->devAddr = dmaDevAddr;
    dma->sizeUnused = dma->size;
    func_80013A40(dmaDevAddr, dma->ramAddr, dma->size, medium);
    *dmaIndexRef = dmaIndex;
    return (devAddr - dmaDevAddr) + dma->ramAddr;
}


extern void *AudioHeap_Alloc(u8 *, s32);
extern void *AudioHeap_AllocAttemptExternal(void *, s32);
extern s32 AudioHeap_WritebackAndUncache(s32, s32);
// Same code as Ocarina of Time AudioLoad_InitSampleDmaBuffers (src/code/audio_load.c).
void AudioLoad_InitSampleDmaBuffers(s32 numNotes) {
    SampleDma *dma;
    s32 i;
    s32 t2;
    s32 j;

    gAudioContext.sampleDmaBufSize = gAudioContext.sampleDmaBufSize1;
    gAudioContext.sampleDmas =
        AudioHeap_Alloc(D_8011EBF0, 4 * gAudioContext.numNotes * sizeof(SampleDma) * gAudioContext.specUnk4);
    t2 = 3 * gAudioContext.numNotes * gAudioContext.specUnk4;
    for (i = 0; i < t2; i++) {
        dma = &gAudioContext.sampleDmas[gAudioContext.sampleDmaCount];
        dma->ramAddr = AudioHeap_AllocAttemptExternal(D_8011EBF0, gAudioContext.sampleDmaBufSize);
        if (dma->ramAddr == NULL) {
            break;
        } else {
            AudioHeap_WritebackAndUncache((s32)dma->ramAddr, gAudioContext.sampleDmaBufSize);
            dma->size = gAudioContext.sampleDmaBufSize;
            dma->devAddr = 0;
            dma->sizeUnused = 0;
            dma->unused = 0;
            dma->ttl = 0;
            gAudioContext.sampleDmaCount++;
        }
    }

    for (i = 0; (u32)i < gAudioContext.sampleDmaCount; i++) {
        gAudioContext.sampleDmaReuseQueue1[i] = i;
        gAudioContext.sampleDmas[i].reuseIndex = i;
    }

    for (i = gAudioContext.sampleDmaCount; i < 0x100; i++) {
        gAudioContext.sampleDmaReuseQueue1[i] = 0;
    }

    gAudioContext.sampleDmaReuseQueue1RdPos = 0;
    gAudioContext.sampleDmaReuseQueue1WrPos = gAudioContext.sampleDmaCount;
    gAudioContext.sampleDmaListSize1 = gAudioContext.sampleDmaCount;
    gAudioContext.sampleDmaBufSize = gAudioContext.sampleDmaBufSize2;

    for (j = 0; j < gAudioContext.numNotes; j++) {
        dma = &gAudioContext.sampleDmas[gAudioContext.sampleDmaCount];
        dma->ramAddr = AudioHeap_AllocAttemptExternal(D_8011EBF0, gAudioContext.sampleDmaBufSize);
        if (dma->ramAddr == NULL) {
            break;
        } else {
            AudioHeap_WritebackAndUncache((s32)dma->ramAddr, gAudioContext.sampleDmaBufSize);
            dma->size = gAudioContext.sampleDmaBufSize;
            dma->devAddr = 0;
            dma->sizeUnused = 0;
            dma->unused = 0;
            dma->ttl = 0;
            gAudioContext.sampleDmaCount++;
        }
    }

    for (i = gAudioContext.sampleDmaListSize1; (u32)i < gAudioContext.sampleDmaCount; i++) {
        gAudioContext.sampleDmaReuseQueue2[i - gAudioContext.sampleDmaListSize1] = i;
        gAudioContext.sampleDmas[i].reuseIndex = i - gAudioContext.sampleDmaListSize1;
    }

    for (i = gAudioContext.sampleDmaCount; i < 0x100; i++) {
        gAudioContext.sampleDmaReuseQueue2[i] = gAudioContext.sampleDmaListSize1;
    }

    gAudioContext.sampleDmaReuseQueue2RdPos = 0;
    gAudioContext.sampleDmaReuseQueue2WrPos = gAudioContext.sampleDmaCount - gAudioContext.sampleDmaListSize1;
}

// Same code as Majora's Mask AudioLoad_IsFontLoadComplete.
s32 AudioLoad_IsFontLoadComplete(s32 arg0) {
    if (arg0 == 0xFF) {
        return 1;
    }
    if (((u8 *)&D_8011F1F4)[arg0] >= 2) {
        return 1;
    }
    if (((u8 *)&D_8011F1F4)[AudioLoad_GetRealTableIndex(1, arg0)] >= 2) {
        return 1;
    }
    return 0;
}

// Same code as Majora's Mask AudioLoad_IsSeqLoadComplete.
s32 AudioLoad_IsSeqLoadComplete(s32 arg0) { if (arg0 == 0xFF) { return 1; } if (((u8 *)&D_8011F258)[arg0] >= 2) { return 1; } if (((u8 *)&D_8011F258)[AudioLoad_GetRealTableIndex(0, arg0)] >= 2) { return 1; } return 0; }

// Same code as Majora's Mask AudioLoad_IsSampleLoadComplete.
s32 AudioLoad_IsSampleLoadComplete(s32 arg0) { if (arg0 == 0xFF) { return 1; } if (((u8 *)&D_8011F190)[arg0] >= 2) { return 1; } if (((u8 *)&D_8011F190)[AudioLoad_GetRealTableIndex(2, arg0)] >= 2) { return 1; } return 0; }

extern u8 *D_80121EDC[];
// Same code as Majora's Mask AudioLoad_SetFontLoadStatus.
void AudioLoad_SetFontLoadStatus(s32 arg0, s32 arg1) { if (arg0 != 0xFF) { if (gAudioContext.fontLoadStatus[arg0] != 5) gAudioContext.fontLoadStatus[arg0] = arg1; } }

// Same code as Majora's Mask AudioLoad_SetSeqLoadStatus.
void AudioLoad_SetSeqLoadStatus(s32 arg0, s32 arg1) { if (arg0 != 0xFF) { if (gAudioContext.seqLoadStatus[arg0] != 5) gAudioContext.seqLoadStatus[arg0] = arg1; } }

extern void AudioHeap_ApplySampleBankCache(s32);
// Same code as Majora's Mask AudioLoad_SetSampleFontLoadStatusAndApplyCaches.
void AudioLoad_SetSampleFontLoadStatusAndApplyCaches(s32 arg0, s32 arg1)
{
  int new_var2;
  u8 *ptr;
  s32 value;
  u8 *new_var;
  new_var2 = 5;
  new_var = (u8 *)&gAudioContext + arg0;
  if (arg0 != 0xFF)
  {
    ptr = new_var;
    value = ptr[0x3300];
    if (0, value != new_var2)
    {
      ptr[0x3300] = arg1;
      value = arg1 & 0xFF;
    }
    if ((value == new_var2) || (value == 2))
    {
      AudioHeap_ApplySampleBankCache(arg0);
    }
  }
}

// Same code as Majora's Mask AudioLoad_SetSampleFontLoadStatus.
void AudioLoad_SetSampleFontLoadStatus(s32 arg0, s32 arg1) { if (arg0 != 0xFF) { if (gAudioContext.sampleBankLoadStatus[arg0] != 5) gAudioContext.sampleBankLoadStatus[arg0] = arg1; } }

// Same code as Majora's Mask AudioLoad_InitTable.
void AudioLoad_InitTable(void *arg0, s32 arg1, u16 arg2) { s32 i; ((AudioTable *)arg0)->romAddr = arg1; ((AudioTable *)arg0)->unkMediumParam = arg2; for (i = 0; i < ((AudioTable *)arg0)->numEntries; i++) { if (((AudioTable *)arg0)->entries[i].size != 0 && ((AudioTable *)arg0)->entries[i].medium == 2) { ((AudioTable *)arg0)->entries[i].romAddr += arg1; } } }

// Same code as Majora's Mask AudioLoad_SyncLoadSeqFonts: loads the sequence's fonts, the last one is the default.
s32 AudioLoad_SyncLoadSeqFonts(s32 arg0, void *arg1) { s32 index; s32 count; s32 value; s32 result; index = ((u16 *)gAudioContext.sequenceFontTable)[arg0]; count = gAudioContext.sequenceFontTable[index++]; value = 0xFF; if (count > 0) { do { value = gAudioContext.sequenceFontTable[index++]; result = AudioLoad_SyncLoadFont(value); --count; } while (count > 0); } *(s32 *)arg1 = value; return result; }

// Same code as Majora's Mask AudioLoad_SyncLoadSeqParts.
void AudioLoad_SyncLoadSeqParts(s32 arg0, s32 arg1, s32 arg2, OSMesgQueue *arg3) {
    s32 temp[2];
    if (arg1 & 2) {
        AudioLoad_SyncLoadSeqFonts(arg0, &temp[0]);
    }
    if (arg1 & 1) {
        AudioLoad_SyncLoadSeq(arg0);
    }
    if (arg2 != 0) {
        osSendMesg(arg3, (OSMesg)(arg2 << 24), 0);
    }
}

// Same code as Majora's Mask AudioLoad_SyncLoadSample (src/audio/lib/load.c).
extern s32 AudioHeap_AllocSampleCache(u32, s32, s32, s8, s32);
// Same code as Majora's Mask AudioLoad_SyncLoadSample.
s32 AudioLoad_SyncLoadSample(Sample *arg0, s32 arg1) {
    s32 sample_addr;

    if (arg0->isRelocated == 1) {
        if (arg0->medium != 0) {
            sample_addr = AudioHeap_AllocSampleCache(arg0->size, arg1, (s32)arg0->sampleAddr, arg0->medium, 1);
            if (sample_addr == 0) {
                return -1;
            }

            if (arg0->medium == 1) {
                AudioLoad_SyncDmaUnkMedium((s32)arg0->sampleAddr, sample_addr, arg0->size, ((AudioTable *)D_8011EA58)->unkMediumParam);
            } else {
                AudioLoad_SyncDma((u32)arg0->sampleAddr, (u8 *)sample_addr, arg0->size, arg0->medium);
            }
            arg0->medium = 0;
            arg0->sampleAddr = (u8 *)sample_addr;
        }
    }
    //! @bug Missing return on the success path; callers ignore the value.
}

// Same code as Majora's Mask AudioLoad_SyncLoadInstrument (instId 0x7F loads drum drumId).
s32 AudioLoad_SyncLoadInstrument(s32 arg0, s32 arg1, s32 arg2) { s32 *ptr; if (arg1 < 0x7F) { ptr = (s32 *)AudioPlayback_GetInstrumentInner(arg0, arg1); if (ptr == NULL) return -1; if (((u8 *)ptr)[1] != 0) AudioLoad_SyncLoadSample((Sample *)ptr[2], arg0); AudioLoad_SyncLoadSample((Sample *)ptr[4], arg0); if (((u8 *)ptr)[2] != 0x7F) AudioLoad_SyncLoadSample((Sample *)ptr[6], arg0); } else if (arg1 == 0x7F) { ptr = (s32 *)AudioPlayback_GetDrum(arg0, arg2); if (ptr == NULL) return -1; AudioLoad_SyncLoadSample((Sample *)ptr[1], arg0); return 0; } }

// Same code as Majora's Mask AudioLoad_AsyncLoad.
void AudioLoad_AsyncLoad(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (AudioLoad_AsyncLoadInner(arg0, arg1, arg2, arg3, arg4) == 0) {
        osSendMesg((OSMesgQueue *)arg4, (OSMesg)-1, 0);
    }
}

// Same code as Majora's Mask AudioLoad_AsyncLoadSeq.
void AudioLoad_AsyncLoadSeq(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    AudioLoad_AsyncLoad(0, arg0, 0, arg2, arg3);
}

// Same code as Majora's Mask AudioLoad_AsyncLoadSampleBank.
void AudioLoad_AsyncLoadSampleBank(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    AudioLoad_AsyncLoad(2, arg0, 0, arg2, arg3);
}

// Same code as Majora's Mask AudioLoad_AsyncLoadFont.
void AudioLoad_AsyncLoadFont(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    AudioLoad_AsyncLoad(1, arg0, 0, arg2, arg3);
}

s32 AudioLoad_GetFontsForSequence(arg0, arg1) s32 arg0; s32 *arg1; { s32 offset; offset = ((u16 *)gAudioContext.sequenceFontTable)[arg0]; *arg1 = ((u8 *)offset)[(s32)gAudioContext.sequenceFontTable]; offset++; if (*arg1 == 0) { return 0; } return (s32)gAudioContext.sequenceFontTable + offset; }

extern s32 AudioHeap_SearchPermanentCache();
// Same code as Majora's Mask AudioLoad_DiscardSeqFonts.
void AudioLoad_DiscardSeqFonts(s32 arg0) { s32 index; s32 count; s32 value; s32 result; index = ((u16 *)gAudioContext.sequenceFontTable)[arg0]; count = gAudioContext.sequenceFontTable[index++]; if (count > 0) { do { --count; value = gAudioContext.sequenceFontTable[index++]; result = AudioLoad_GetRealTableIndex(1, value); if (AudioHeap_SearchPermanentCache(1, result) == 0) { AudioLoad_DiscardFont(result); AudioLoad_SetFontLoadStatus(result, 0); } } while (count > 0); } }

// Same code as Majora's Mask AudioLoad_DiscardFont (src/audio/lib/load.c).
// The font cache starts at D_8011BE90 + 0x2ED0 (D_8011ED60): a persistent entry count followed by
// 0xC-byte entries with the font ID at 0x1E from the cache start, then two temporary entries whose
// IDs are at 0xF2 (D_8011EE52) and 0xFE (D_8011EE5E). Taking the cache address in a local, as Majora's
// Mask does, gives the per-access %hi/%lo loads; the relocations then name D_8011BE90 plus an offset.
extern void AudioHeap_DiscardFont(s32);
// Same code as Majora's Mask AudioLoad_DiscardFont.
void AudioLoad_DiscardFont(s32 arg0) {
    u32 i;
    unk_func_80014900 *pool = &gAudioContext.unk_2ED0;
    unk_func_80014900 *persistent;

    if (arg0 == pool->unk_E8[0].unk_0A) {
        pool->unk_E8[0].unk_0A = -1;
    } else if (arg0 == pool->unk_E8[1].unk_0A) {
        pool->unk_E8[1].unk_0A = -1;
    }

    persistent = pool;
    for (i = 0; i < persistent->unk_00; i++) {
        if (arg0 == persistent->unk_14[i].unk_0A) {
            persistent->unk_14[i].unk_0A = -1;
        }
    }

    AudioHeap_DiscardFont(arg0);
}

s32 AudioLoad_GetLoadTable(s32 arg0);
s32 AudioLoad_GetLoadTable(s32 arg0);
void func_800149A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    AudioTableEntry *temp_v1;

    temp_v1 = &((AudioTable *)AudioLoad_GetLoadTable(arg0))->entries[arg1];
    if (temp_v1->medium == 5) {
        switch (arg2) {                             /* irregular */
        case 0:
            temp_v1->romAddr = arg3;
            return;
        case 1:
            temp_v1->size = arg3;
            break;
        }
    }
}

// Same code as Majora's Mask AudioLoad_SyncInitSeqPlayer.
s32 AudioLoad_SyncInitSeqPlayer(s32 arg0, s32 arg1, s32 arg2) {
    if (gAudioContext.resetTimer != 0) {
        return 0;
    }
    gAudioContext.seqPlayers[arg0]->unk_DC = 0;
    return AudioLoad_SyncInitSeqPlayerInternal(arg0, arg1, arg2);
}

// Same code as Majora's Mask AudioLoad_SyncInitSeqPlayerSkipTicks.
s32 AudioLoad_SyncInitSeqPlayerSkipTicks(s32 arg0, s32 arg1, s32 arg2) {
    if (gAudioContext.resetTimer != 0) {
        return 0;
    }
    gAudioContext.seqPlayers[arg0]->unk_DC = arg2;
    return AudioLoad_SyncInitSeqPlayerInternal(arg0, arg1, 0);
}

extern void AudioScript_SequencePlayerDisable(void *);
extern void AudioScript_ResetSequencePlayer(void *);
/* Bitfield view of the slot byte at offset 0: bit 7 is set and bit 6 cleared
   when the slot becomes active (the 0x80/0xBF masks in this function). */
// Same code as Majora's Mask AudioLoad_SyncInitSeqPlayerInternal.
s32 AudioLoad_SyncInitSeqPlayerInternal(s32 arg0, s32 arg1, s32 arg2) {
    SequencePlayerHead *obj;
    s32 index;
    s32 count;
    s32 value;
    s32 result;

    obj = gAudioContext.seqPlayers[arg0];
    AudioScript_SequencePlayerDisable(obj);
    value = 0xFF;
    index = ((u16 *)gAudioContext.sequenceFontTable)[arg1];
    count = gAudioContext.sequenceFontTable[index++];
    if (count > 0) {
        do {
            value = gAudioContext.sequenceFontTable[index++];
            AudioLoad_SyncLoadFont(value);
            --count;
        } while (count > 0);
    }
    result = AudioLoad_SyncLoadSeq(arg1);
    if (result == 0) {
        return 0;
    }
    AudioScript_ResetSequencePlayer(obj);
    obj->unk_04 = arg1;
    if (value != 0xFF) {
        obj->unk_05 = AudioLoad_GetRealTableIndex(1, value);
    } else {
        obj->unk_05 = 0xFF;
    }
    obj->unk_18 = result;
    obj->unk_78 = result;
    ((unk_func_80014AA8 *)obj)->unk_7 = 1;
    obj->unk_90 = 0;
    obj->unk_10 = 0;
    ((unk_func_80014AA8 *)obj)->unk_6 = 0;
    obj->unk_07 = arg0;
}
// Same code as Majora's Mask AudioLoad_SyncLoadSeq.
s32 AudioLoad_SyncLoadSeq(s32 arg0) {
    struct { s32 pad; s32 value[2]; } sp20;
    s32 index;
    index = AudioLoad_GetRealTableIndex(0, arg0);
    if (((u8 *)&D_8011F258)[index] == 1) {
        return 0;
    }
    return AudioLoad_SyncLoad(0, arg0, &sp20.value[0]);
}

s32 AudioLoad_TrySyncLoadSampleBank(s32 arg0, s32 arg1, s32 arg2);

// Same code as Majora's Mask AudioLoad_GetSampleBank.
s32 AudioLoad_GetSampleBank(s32 arg0, s32 arg1) {
    return AudioLoad_TrySyncLoadSampleBank(arg0, arg1, 1);
}

/* mkdraft:AudioLoad_TrySyncLoadSampleBank begin */

// Same code as Majora's Mask AudioLoad_TrySyncLoadSampleBank: the bank's RAM address (outMedium RAM) or its ROM
// address (outMedium the table's medium).
s32 AudioLoad_TrySyncLoadSampleBank(s32 arg0, s32 arg1, s32 arg2) {
    s32 result;
    AudioTable *base;
    s32 index;
    s8 mode;

    index = AudioLoad_GetRealTableIndex(2, arg0);
    base = (AudioTable *)AudioLoad_GetLoadTable(2);
    result = AudioLoad_SearchCaches(2, index);
    if (result != 0) {
        if (((u8 *)&D_8011F190)[index] != 1) {
            AudioLoad_SetSampleFontLoadStatus(index, 2);
        }
        *(s32 *)arg1 = 0;
        return result;
    }
    mode = base->entries[arg0].cachePolicy;
    if (mode == 4 || arg2 == 1) {
        *(s32 *)arg1 = base->entries[arg0].medium;
        return base->entries[index].romAddr;
    }
    result = AudioLoad_SyncLoad(2, arg0, &arg2);
    if (result != 0) {
        *(s32 *)arg1 = 0;
        return result;
    }
    *(s32 *)arg1 = base->entries[arg0].medium;
    return base->entries[index].romAddr;
}
/* mkdraft:AudioLoad_TrySyncLoadSampleBank end */

// Same code as Majora's Mask AudioLoad_SyncLoadFont (src/audio/lib/load.c).
s32 AudioLoad_SyncLoadFont(s32 arg0) {
    s32 fontData;
    s32 sampleBankId1;
    s32 sampleBankId2;
    s32 didAllocate;
    SampleBankRelocInfo sampleBankReloc;
    s32 realFontId = AudioLoad_GetRealTableIndex(1, arg0);

    if (gAudioContext.fontLoadStatus[realFontId] == 1) {
        return 0;
    }

    sampleBankId1 = gAudioContext.soundFonts[realFontId].sampleBankId1;
    sampleBankId2 = gAudioContext.soundFonts[realFontId].sampleBankId2;

    sampleBankReloc.sampleBankId1 = sampleBankId1;
    sampleBankReloc.sampleBankId2 = sampleBankId2;
    if (sampleBankReloc.sampleBankId1 != 0xFF) {
        sampleBankReloc.baseAddr1 = AudioLoad_TrySyncLoadSampleBank(sampleBankReloc.sampleBankId1, (s32)&sampleBankReloc.medium1, 0);
    } else {
        sampleBankReloc.baseAddr1 = 0;
    }

    if (sampleBankId2 != 0xFF) {
        sampleBankReloc.baseAddr2 = AudioLoad_TrySyncLoadSampleBank(sampleBankId2, (s32)&sampleBankReloc.medium2, 0);
    } else {
        sampleBankReloc.baseAddr2 = 0;
    }

    fontData = AudioLoad_SyncLoad(1, arg0, &didAllocate);
    if (fontData == 0) {
        return 0;
    }
    if (didAllocate == 1) {
        AudioLoad_RelocateFontAndPreloadSamples(realFontId, fontData, &sampleBankReloc, 0);
    }

    return fontData;
}

// Same code as Majora's Mask AudioLoad_SyncLoad (src/audio/lib/load.c).
extern s32 AudioHeap_AllocPermanent(s32, s32, s32);
extern s32 AudioHeap_AllocCached(s32, s32, s32, s32);
extern void _bcopy(const void *, void *, s32);
// Same code as Majora's Mask AudioLoad_SyncLoad.
s32 AudioLoad_SyncLoad(s32 arg0, s32 arg1, void *arg2) {
    u32 size;
    AudioTable *table;
    s32 medium2;
    u32 medium;
    s32 load_status;
    u32 rom_addr;
    s32 cache_policy;
    s32 ram_addr;
    u32 real_id;
    s32 medium_unk = 1;

    real_id = AudioLoad_GetRealTableIndex(arg0, arg1);
    ram_addr = AudioLoad_SearchCaches(arg0, real_id);
    if (ram_addr != 0) {
        *(s32 *)arg2 = FALSE;
        load_status = 2;
    } else {
        table = (AudioTable *)AudioLoad_GetLoadTable(arg0);
        size = table->entries[real_id].size;
        size = (size + 0xF) & ~0xF;
        medium = table->entries[arg1].medium;
        cache_policy = table->entries[arg1].cachePolicy;
        rom_addr = table->entries[real_id].romAddr;
        switch (cache_policy) {
            case 0:
                ram_addr = AudioHeap_AllocPermanent(arg0, real_id, size);
                if (ram_addr == 0) {
                    return ram_addr;
                }
                break;

            case 1:
                ram_addr = AudioHeap_AllocCached(arg0, size, 1, real_id);
                if (ram_addr == 0) {
                    return ram_addr;
                }
                break;

            case 2:
                ram_addr = AudioHeap_AllocCached(arg0, size, 0, real_id);
                if (ram_addr == 0) {
                    return ram_addr;
                }
                break;

            case 3:
            case 4:
                ram_addr = AudioHeap_AllocCached(arg0, size, 2, real_id);
                if (ram_addr == 0) {
                    return ram_addr;
                }
                break;
        }

        *(s32 *)arg2 = TRUE;

        medium2 = medium;
        if (medium == 5) {
            if (rom_addr == 0) {
                return 0;
            }

            if (arg0 == 1) {
                SoundFont *sound_font = &D_8011EA68[real_id];

                sound_font->numInstruments = ((u16 *)rom_addr)[0];
                sound_font->numDrums = ((u16 *)rom_addr)[1];
                sound_font->numSfx = ((u16 *)rom_addr)[2];
                rom_addr += 0x10;
                size -= 0x10;
            }

            _bcopy((void *)rom_addr, (void *)ram_addr, size);
        } else if (medium2 == medium_unk) {
            AudioLoad_SyncDmaUnkMedium(rom_addr, ram_addr, size, (s16)table->unkMediumParam);
        } else {
            AudioLoad_SyncDma(rom_addr, (u8 *)ram_addr, size, medium);
        }

        load_status = (cache_policy == 0) ? 5 : 2;
    }

    switch (arg0) {
        case 0:
            AudioLoad_SetSeqLoadStatus(real_id, load_status);
            break;

        case 1:
            AudioLoad_SetFontLoadStatus(real_id, load_status);
            break;

        case 2:
            AudioLoad_SetSampleFontLoadStatusAndApplyCaches(real_id, load_status);
            break;

        default:
            break;
    }

    return ram_addr;
}

s32 AudioLoad_GetLoadTable(s32);
// Same code as Majora's Mask AudioLoad_GetRealTableIndex (an entry of size 0 points at another).
s32 AudioLoad_GetRealTableIndex(s32 arg0, s32 arg1) {
    AudioTable *table;
    table = (AudioTable *)AudioLoad_GetLoadTable(arg0);
    if (table->entries[arg1].size == 0) {
        arg1 = table->entries[arg1].romAddr;
    }
    return arg1;
}

s32 AudioHeap_SearchCaches(s32, s32, s32);
s32 AudioHeap_SearchPermanentCache();
// Same code as Majora's Mask AudioLoad_SearchCaches.
s32 AudioLoad_SearchCaches(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0_2 = AudioHeap_SearchPermanentCache();
    if (temp_v0_2 != 0) {
        return temp_v0_2;
    }
    temp_v0 = AudioHeap_SearchCaches(arg0, 2, arg1);
    if (temp_v0 != 0) {
        return temp_v0;
    }
    return 0;
}

// Same code as Majora's Mask AudioLoad_GetLoadTable.
s32 AudioLoad_GetLoadTable(s32 arg0) {
    s32 result = 0;
    switch (arg0) {
    case 0: result = D_8011EA50; break;
    case 1: result = D_8011EA54; break;
    case 2: result = D_8011EA58; break;
    default: break;
    }
    return result;
}

// Same code as Majora's Mask AudioLoad_RelocateFont (src/audio/lib/load.c).
// Drums keep isRelocated at 0x2, their tuned sample at 0x4 and envelope at 0xC; instruments keep
// isRelocated, normalRangeLo and normalRangeHi at 0x0-0x2, envelope at 0x4 and tuned samples at
// 0x8, 0x10 and 0x18; sound effects are 8-byte tuned samples.
void AudioLoad_RelocateSample(Sample **, u32, SampleBankRelocInfo *);
void AudioLoad_RelocateFont(s32 arg0, u32 *arg1, SampleBankRelocInfo *arg2) {
    void *sound_offset;
    u32 sound_list_offset;
    u8 *inst;
    u8 *drum;
    u8 *sound_effect;
    s32 i;
    s32 num_drums = D_8011EA68[arg0].numDrums;
    s32 num_instruments = D_8011EA68[arg0].numInstruments;
    s32 num_sfx = D_8011EA68[arg0].numSfx;
    u32 *font_data = arg1;

#define RELOC_TO_RAM(x) (void *)((u32)(x) + (u32)(arg1))

    sound_list_offset = font_data[0];

    if ((sound_list_offset != 0) && (num_drums != 0)) {
        font_data[0] = (u32)RELOC_TO_RAM(sound_list_offset);

        for (i = 0; i < num_drums; i++) {
            sound_offset = ((u8 **)font_data[0])[i];

            if (sound_offset == NULL) {
                continue;
            }
            sound_offset = RELOC_TO_RAM(sound_offset);
            ((u8 **)font_data[0])[i] = drum = sound_offset;

            if (drum[2]) {
                continue;
            }

            AudioLoad_RelocateSample((Sample **)&((Drum *)drum)->tunedSample, (u32)arg1, arg2);

            sound_offset = ((Drum *)drum)->envelope;
            ((Drum *)drum)->envelope = RELOC_TO_RAM(sound_offset);

            ((Drum *)drum)->isRelocated = TRUE;
        }
    }

    sound_list_offset = font_data[1];

    if ((sound_list_offset != 0) && (num_sfx != 0)) {
        font_data[1] = (u32)RELOC_TO_RAM(sound_list_offset);

        for (i = 0; i < num_sfx; i++) {
            sound_offset = (u8 *)font_data[1] + i * 8;
            sound_effect = (u8 *)sound_offset;

            if ((sound_effect == NULL) || (*(Sample **)sound_effect == NULL)) {
                continue;
            }

            AudioLoad_RelocateSample((Sample **)sound_effect, (u32)arg1, arg2);
        }
    }

    if (num_instruments > 126) {
        num_instruments = 126;
    }

    for (i = 2; i <= 2 + num_instruments - 1; i++) {
        if (font_data[i] != 0) {
            font_data[i] = (u32)RELOC_TO_RAM(font_data[i]);
            inst = (u8 *)font_data[i];

            if (!((Instrument *)inst)->isRelocated) {
                if (((Instrument *)inst)->normalRangeLo != 0) {
                    AudioLoad_RelocateSample((Sample **)&((Instrument *)inst)->lowPitchTunedSample, (u32)arg1, arg2);
                }

                AudioLoad_RelocateSample((Sample **)&((Instrument *)inst)->normalPitchTunedSample, (u32)arg1, arg2);

                if (((Instrument *)inst)->normalRangeHi != 0x7F) {
                    AudioLoad_RelocateSample((Sample **)&((Instrument *)inst)->highPitchTunedSample, (u32)arg1, arg2);
                }

                sound_offset = ((Instrument *)inst)->envelope;
                ((Instrument *)inst)->envelope = RELOC_TO_RAM(sound_offset);

                ((Instrument *)inst)->isRelocated = TRUE;
            }
        }
    }

#undef RELOC_TO_RAM

    D_8011EA68[arg0].drums = (void **)font_data[0];
    D_8011EA68[arg0].soundEffects = (void *)font_data[1];
    D_8011EA68[arg0].instruments = (void **)(&font_data[2]);
}

// Same code as Majora's Mask AudioLoad_SyncDma (src/audio/lib/load.c).
void AudioLoad_SyncDma(u32 arg0, u8 *arg1, u32 arg2, s32 arg3) {
    OSMesgQueue *msgQueue = &D_8011E808;
    OSIoMesg *ioMesg = &D_8011E824;

    arg2 = (arg2 + 0xF) & ~0xF;

    Audio_InvalDCache(arg1, arg2);

    while (TRUE) {
        if (arg2 < 0x400) {
            break;
        }
        AudioLoad_Dma(ioMesg, OS_MESG_PRI_HIGH, OS_READ, arg0, (s32)arg1, 0x400, msgQueue, arg3, "FastCopy");
        osRecvMesg(msgQueue, NULL, OS_MESG_BLOCK);
        arg2 -= 0x400;
        arg0 += 0x400;
        arg1 += 0x400;
    }

    if (arg2 != 0) {
        AudioLoad_Dma(ioMesg, OS_MESG_PRI_HIGH, OS_READ, arg0, (s32)arg1, arg2, msgQueue, arg3, "FastCopy");
        osRecvMesg(msgQueue, NULL, OS_MESG_BLOCK);
    }
}

// Same code as Majora's Mask AudioLoad_SyncDmaUnkMedium (empty in Stadium 2).
void AudioLoad_SyncDmaUnkMedium(s32 a0, s32 a1, s32 a2, s32 a3) {}

// Same code as Majora's Mask AudioLoad_Dma (src/audio/lib/load.c). D_8008FA70 is the DMA
// handler function pointer that AudioLoad_SetDmaHandler sets.
extern s32 D_8008FA70;
s32 AudioLoad_Dma(void *arg0, s32 priority, s32 direction, s32 devAddr, s32 ramAddr, s32 size,
                  void *reqQueue, s32 medium, void *dmaFuncType) {
    OSIoMesg *mesg = arg0;
    OSPiHandle *handle;

    if (gAudioContext.resetTimer > 16) {
        return -1;
    }

    switch (medium) {
        case 2: // cartridge
            handle = gAudioContext.unk_2128;
            break;

        case 3: // disk drive
            handle = gAudioContext.unk_212C;
            break;

        default:
            return 0;
    }

    if (((u32)size % 0x10) != 0) {
        size = (size + 0xF) & ~0xF;
    }

    mesg->hdr.pri = priority;
    mesg->hdr.retQueue = reqQueue;
    mesg->dramAddr = (void *)ramAddr;
    mesg->devAddr = devAddr;
    mesg->size = size;
    handle->transferInfo.cmdType = 2;
    ((s32 (*)(OSPiHandle *, OSIoMesg *, s32))D_8008FA70)(handle, mesg, direction);
    return 0;
}

// Same code as Majora's Mask AudioLoad_Unused1 (src/audio/lib/load.c).
void AudioLoad_Unused1(void) {
}

// Same code as Majora's Mask AudioLoad_SyncLoadSimple.
void AudioLoad_SyncLoadSimple(s32 arg0, s32 arg1) { s32 value; AudioLoad_SyncLoad(arg0, arg1, &value); }

// Same code as Majora's Mask AudioLoad_AsyncLoadInner (src/audio/lib/load.c).
// Load status bytes are indexed by real table index: sequences at D_8011F258, fonts at
// D_8011F1F4 and sample banks at D_8011F190. The completion message packs the caller's
// value, table type, real index and load status into bytes 3 to 0.
s32 AudioLoad_AsyncLoadInner(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 size;
    AudioTable *table;
    s32 ram_addr;
    s32 medium;
    s8 cache_policy;
    u32 rom_addr;
    s32 load_status;
    SoundFont *sound_font;
    u32 real_id = AudioLoad_GetRealTableIndex(arg0, arg1);
    s32 pad;

    switch (arg0) {
        case 0:
            if ((&D_8011F258)[real_id] == 1) {
                return 0;
            }
            break;

        case 1:
            if ((&D_8011F1F4)[real_id] == 1) {
                return 0;
            }
            break;

        case 2:
            if ((&D_8011F190)[real_id] == 1) {
                return 0;
            }
            break;
    }

    ram_addr = AudioLoad_SearchCaches(arg0, real_id);
    if (ram_addr != 0) {
        load_status = 2;
        osSendMesg((OSMesgQueue *)arg4, (OSMesg)(arg3 << 24), OS_MESG_NOBLOCK);
    } else {
        table = (AudioTable *)AudioLoad_GetLoadTable(arg0);
        size = table->entries[real_id].size;
        size = (size + 0xF) & ~0xF;
        medium = table->entries[arg1].medium;
        cache_policy = table->entries[arg1].cachePolicy;
        rom_addr = table->entries[real_id].romAddr;
        load_status = 2;

        switch (cache_policy) {
            case 0:
                ram_addr = AudioHeap_AllocPermanent(arg0, real_id, size);
                if (ram_addr == 0) {
                    return ram_addr;
                }
                load_status = 5;
                break;

            case 1:
                ram_addr = AudioHeap_AllocCached(arg0, size, 1, real_id);
                if (ram_addr == 0) {
                    return ram_addr;
                }
                break;

            case 2:
                ram_addr = AudioHeap_AllocCached(arg0, size, 0, real_id);
                if (ram_addr == 0) {
                    return ram_addr;
                }
                break;

            case 3:
            case 4:
                ram_addr = AudioHeap_AllocCached(arg0, size, 2, real_id);
                if (ram_addr == 0) {
                    return ram_addr;
                }
                break;
        }

        if (medium == 5) {
            if (rom_addr == 0) {
                return 0;
            }

            if (arg0 == 1) {
                sound_font = &D_8011EA68[real_id];

                sound_font->numInstruments = ((u16 *)rom_addr)[0];
                sound_font->numDrums = ((u16 *)rom_addr)[1];
                sound_font->numSfx = ((u16 *)rom_addr)[2];
                rom_addr += 0x10;
                size += -0x10;
            }
        }

        if (medium == 1) {
            AudioLoad_StartAsyncLoadUnkMedium((s16)table->unkMediumParam, rom_addr, ram_addr, size, medium, arg2, arg4,
                          (arg3 << 24) | (arg0 << 16) | (real_id << 8) | load_status);
        } else {
            AudioLoad_StartAsyncLoad(rom_addr, ram_addr, size, medium, arg2, arg4,
                          (arg3 << 24) | (arg0 << 16) | (real_id << 8) | load_status);
        }

        load_status = 1;
    }

    switch (arg0) {
        case 0:
            AudioLoad_SetSeqLoadStatus(real_id, load_status);
            break;

        case 1:
            AudioLoad_SetFontLoadStatus(real_id, load_status);
            break;

        case 2:
            AudioLoad_SetSampleFontLoadStatusAndApplyCaches(real_id, load_status);
            break;

        default:
            break;
    }

    return ram_addr;
}

// Same code as Majora's Mask AudioLoad_ProcessLoads.
void AudioLoad_ProcessLoads(s32 arg0) { AudioLoad_ProcessSlowLoads(arg0); AudioLoad_ProcessSamplePreloads(arg0); AudioLoad_ProcessAsyncLoads(arg0); }

extern s32 D_8008FA70; void AudioLoad_SetDmaHandler(s32 value) { D_8008FA70 = value; }

extern s32 D_8008FA74; void AudioLoad_SetUnusedHandler(s32 value) { D_8008FA74 = value; }

// Ocarina of Time AudioLoad_InitSoundFontMeta.
void AudioLoad_InitSoundFont(s32 fontId) {
    SoundFont *font = &gAudioContext.soundFonts[fontId];
    AudioTableEntry *entry = &gAudioContext.soundFontTable->entries[fontId];

    font->sampleBankId1 = (entry->shortData1 >> 8) & 0xFF;
    font->sampleBankId2 = (entry->shortData1) & 0xFF;
    font->numInstruments = (entry->shortData2 >> 8) & 0xFF;
    font->numDrums = entry->shortData2 & 0xFF;
    font->numSfx = entry->shortData3;
}

// Close to Majora's Mask AudioLoad_Init (src/audio/lib/load.c); GS creates the
// external-load (D_8011DFC0) and preload-sample (D_8011E058) queues with 32 messages
// instead of 16. The custom update function pointer (D_80122A20) is the one AudioThread_UpdateImpl calls.
extern void *D_80122A28;
extern void *D_80122A2C;
extern s32 osTvType;
// Heap sizes read by AudioLoad_Init; Majora's Mask calls this gAudioHeapInitSizes.
extern AudioHeapInitSizes D_800A42A4;
extern u8 D_8011EBE0[];
extern u8 D_8011EF80[];
extern s32 D_8008FA78;
extern void AudioHeap_InitMainPool(s32);
extern void *AudioHeap_AllocZeroed(u8 *, s32);
extern s32 AudioHeap_ResetStep(void);
extern void *AudioHeap_Alloc(u8 *, s32);
extern void AudioHeap_InitPool(s32 *, s32, s32);
// Close to Majora's Mask AudioLoad_Init; Stadium 2 creates the external-load and preload-sample queues with 32
// messages instead of 16. D_80122A20 is the custom update function AudioThread_UpdateImpl calls.
void AudioLoad_Init(void *heap, s32 heapSize) {
    s32 pad1[9];
    s32 numFonts;
    s32 pad2[2];
    u8 *audioCtxPtr;
    void *addr;
    s32 i;
    s32 j;

    D_80122A20 = NULL;
    D_80122A28 = NULL;
    D_80122A2C = NULL;

    for (i = 0; i < 4; i++) {
        gAudioContext.unk_2D18[i] = NULL;
    }

    gAudioContext.resetTimer = 0;
    gAudioContext.unk_2D28 = FALSE;

    audioCtxPtr = (u8 *)&gAudioContext;
    for (j = 0x6B90; j >= 0; j--) {
        *audioCtxPtr++ = 0;
    }

#ifdef VERSION_EU
    switch (OS_TV_PAL) { // FAKE
#else
    switch (osTvType) {
#endif
        case OS_TV_PAL:
            gAudioContext.unk_2CF0 = 20.03042f;
            gAudioContext.refreshRate = 50;
            break;

        case OS_TV_MPAL:
            gAudioContext.unk_2CF0 = 16.546f;
            gAudioContext.refreshRate = 60;
            break;

        case OS_TV_NTSC:
        default:
            gAudioContext.unk_2CF0 = 16.713f;
            gAudioContext.refreshRate = 60;
            break;
    }

    AudioThread_InitMesgQueues();

    for (i = 0; i < 3; i++) {
        gAudioContext.numSamplesPerFrame[i] = 160;
    }

    gAudioContext.totalTaskCount = 0;
    gAudioContext.unk_2C38 = 0;
    gAudioContext.curAiBufferIndex = 0;
    gAudioContext.unk_2C2E = 0;
    gAudioContext.unk_2C4C = NULL;
    gAudioContext.unk_2C50[0].unk_34 = 0;
    gAudioContext.unk_2C50[1].unk_34 = 0;

    osCreateMesgQueue(&D_8011E808, &D_8011E820, 1);
    osCreateMesgQueue((OSMesgQueue *)D_8011E0F0, D_8011E108, 64);
    osCreateMesgQueue(&D_8011DFC0, D_8011DFD8, 32);
    osCreateMesgQueue(&D_8011E058, D_8011E070, 32);
    gAudioContext.curAudioFrameDmaCount = 0;
    gAudioContext.sampleDmaCount = 0;
    gAudioContext.unk_2128 = osCartRomInit();

    if (heap == NULL) {
        gAudioContext.audioHeap = D_800D2D80;
        gAudioContext.audioHeapSize = D_800A42A4.heapSize;
    } else {
        void **hp = &heap;

        gAudioContext.audioHeap = *hp;
        gAudioContext.audioHeapSize = heapSize;
    }

    for (i = 0; i < (gAudioContext.audioHeapSize / (s32)sizeof(u64)); i++) {
        ((u64 *)gAudioContext.audioHeap)[i] = 0;
    }

    AudioHeap_InitMainPool(D_800A42A4.initPoolSize);

    for (i = 0; i < 3; i++) {
        gAudioContext.aiBuffers[i] = AudioHeap_AllocZeroed(D_8011EBE0, 1344 * sizeof(s16));
    }

    gAudioContext.sequenceTable = (AudioTable *)D_80086420;
    gAudioContext.soundFontTable = (AudioTable *)D_80085D60;
    gAudioContext.sampleBankTable = (AudioTable *)D_80086330;
    gAudioContext.sequenceFontTable = D_80086CC0;

    gAudioContext.numSequences = gAudioContext.sequenceTable->numEntries;

    gAudioContext.specId = 0;
    gAudioContext.resetStatus = 1;
    AudioHeap_ResetStep();

    AudioLoad_InitTable(gAudioContext.sequenceTable, (s32)D_14D6660, 0);
    AudioLoad_InitTable(gAudioContext.soundFontTable, (s32)D_4AD450, 0);
    AudioLoad_InitTable(gAudioContext.sampleBankTable, (s32)D_50F7E0, 0);

    numFonts = gAudioContext.soundFontTable->numEntries;
    gAudioContext.soundFonts = AudioHeap_Alloc(D_8011EBE0, numFonts * sizeof(SoundFont));

    for (i = 0; i < numFonts; i++) {
        AudioLoad_InitSoundFont(i);
    }

    if (addr = AudioHeap_Alloc(D_8011EBE0, D_800A42A4.permanentPoolSize), addr == NULL) {
        D_800A42A4.permanentPoolSize = 0;
    }

    AudioHeap_InitPool((s32 *)D_8011EF80, (s32)addr, D_800A42A4.permanentPoolSize);
    D_8008FA78 = TRUE;
    osSendMesg(gAudioContext.unk_6328, (OSMesg)gAudioContext.totalTaskCount, OS_MESG_NOBLOCK);
}

// Same code as Majora's Mask AudioLoad_InitSlowLoads.
void AudioLoad_InitSlowLoads(void) { gAudioContext.slowLoads[0].status = 0; gAudioContext.slowLoads[1].status = 0; }

extern s32 AudioHeap_AllocSampleCache(u32, s32, s32, s8, s32);
// Same code as Majora's Mask AudioLoad_SlowLoadSample.
s32 AudioLoad_SlowLoadSample(s32 arg0, s32 arg1, u8 *arg2) {
    F15E6CEntry *entry;
    F15E6CSlot *slot;
    entry = (F15E6CEntry *)AudioLoad_GetFontSample(arg0, arg1);
    if (entry == 0) {
        *arg2 = 0;
        return -1;
    }
    if (((entry->flags << 4) >> 30) == 0) {
        *arg2 = 2;
        return 0;
    }
    slot = (F15E6CSlot *)&gAudioContext.slowLoads[gAudioContext.slowLoadPos];
    if (slot->state == 3) {
        slot->state = 0;
    }
    slot->data = *entry;
    slot->status = arg2;
    slot->buffer = AudioHeap_AllocSampleCache(entry->flags & 0xFFFFFF, arg0, entry->address, (s8)((entry->flags << 4) >> 30), 0);
    if (slot->buffer == 0) {
        if (((entry->flags << 4) >> 30) == 1 || ((entry->flags << 1) >> 29) == 2) {
            *arg2 = 0;
            return -1;
        }
        *arg2 = 3;
        return -1;
    }
    slot->state = 1;
    slot->size = ((entry->flags & 0xFFFFFF) + 0xF) & ~0xF;
    slot->current = slot->buffer;
    slot->source = entry->address;
    slot->type = (entry->flags << 4) >> 30;
    slot->id = arg0;
    slot->index = arg1;
    if (slot->type == 1) {
        slot->field4 = gAudioContext.sampleBankTable->unkMediumParam;
    }
    gAudioContext.slowLoadPos ^= 1;
    return 0;
}

// Same code as Majora's Mask AudioLoad_GetFontSample (instruments below 0x80, drums below 0x100, then effects).
s32 AudioLoad_GetFontSample(s32 arg0, s32 arg1) { s32 *ptr; s32 value; if (arg1 < 0x80) { ptr = AudioPlayback_GetInstrumentInner(arg0, arg1); if (ptr == NULL) return 0; value = ptr[4]; goto done; } if (arg1 < 0x100) { ptr = AudioPlayback_GetDrum(arg0, arg1 - 0x80); if (ptr == NULL) return 0; value = ptr[1]; goto done; } ptr = AudioPlayback_GetSoundEffect(arg0, arg1 - 0x100); if (ptr == NULL) return 0; value = ptr[0]; done: return value; }
void func_8001603C_padding(void) {}

/* mkdraft:AudioLoad_FinishSlowLoad begin */

// Same code as Majora's Mask AudioLoad_FinishSlowLoad.
void AudioLoad_FinishSlowLoad(u8 *arg0) {
    Sample *result;

    if (((AudioSlowLoad *)arg0)->sampleAddr == NULL) {
        return;
    }
    result = (Sample *)AudioLoad_GetFontSample(((AudioSlowLoad *)arg0)->seqOrFontId, ((AudioSlowLoad *)arg0)->instId);
    if (result != NULL) {
        *(unk_func_800160D4 *)&((AudioSlowLoad *)arg0)->sampleBits = *(unk_func_800160D4 *)result;
        result->sampleAddr = ((AudioSlowLoad *)arg0)->ramAddr;
        ((u8 *)result)[0] &= ~0xC;
    }
}
/* mkdraft:AudioLoad_FinishSlowLoad end */

// Same code as Majora's Mask AudioLoad_ProcessSlowLoads (src/audio/lib/load.c).
// Each of the two 0x64-byte slow-load slots at D_8011BE90 + 0x2060 holds a status word at 0x14.
void AudioLoad_DmaSlowCopy(u8 *, s32);
void AudioLoad_DmaSlowCopyUnkMedium(s32, s32, s32, s32);
// Same code as Majora's Mask AudioLoad_ProcessSlowLoads.
void AudioLoad_ProcessSlowLoads(s32 arg0) {
    AudioSlowLoad *slow_load;
    s32 i;

    for (i = 0; i < 2; i++) {
        slow_load = &gAudioContext.slowLoads[i];
        switch (slow_load->status) {
            case 2:
                if (slow_load->medium != 1) {
                    osRecvMesg(&slow_load->unk_30, NULL, OS_MESG_BLOCK);
                }

                if (arg0 != 0) {
                    slow_load->status = 3;
                    continue;
                }
                // fallthrough
            case 1:
                slow_load->status = 2;
                if (slow_load->bytesRemaining == 0) {
                    AudioLoad_FinishSlowLoad((u8 *)slow_load);
                    slow_load->status = 3;
                    *slow_load->isDone = 1;
                } else if (slow_load->bytesRemaining < 0x400) {
                    if (slow_load->medium == 1) {
                        s32 size = slow_load->bytesRemaining;

                        AudioLoad_DmaSlowCopyUnkMedium(slow_load->curDevAddr, (s32)slow_load->curRamAddr, size,
                                      slow_load->unkMediumParam);
                    } else {
                        AudioLoad_DmaSlowCopy((u8 *)slow_load, slow_load->bytesRemaining);
                    }
                    slow_load->bytesRemaining = 0;
                } else {
                    if (slow_load->medium == 1) {
                        AudioLoad_DmaSlowCopyUnkMedium(slow_load->curDevAddr, (s32)slow_load->curRamAddr, 0x400,
                                      slow_load->unkMediumParam);
                    } else {
                        AudioLoad_DmaSlowCopy((u8 *)slow_load, 0x400);
                    }
                    slow_load->bytesRemaining -= 0x400;
                    slow_load->curRamAddr += 0x400;
                    slow_load->curDevAddr += 0x400;
                }
                break;
        }
    }
}

const char D_800A1DC4[9] = "SLOWCOPY";
// Same code as Majora's Mask AudioLoad_DmaSlowCopy.
void AudioLoad_DmaSlowCopy(u8 *arg0, s32 arg1) {
    void *queue[1];
    Audio_InvalDCache(((AudioSlowLoad *)arg0)->curRamAddr, arg1);
    queue[0] = &((AudioSlowLoad *)arg0)->unk_30;
    osCreateMesgQueue(queue[0], &((AudioSlowLoad *)arg0)->unk_48, 1);
    AudioLoad_Dma(&((AudioSlowLoad *)arg0)->unk_4C, 0, 0, ((AudioSlowLoad *)arg0)->curDevAddr, (s32)((AudioSlowLoad *)arg0)->curRamAddr, arg1, queue[0], ((AudioSlowLoad *)arg0)->medium, (void *)D_800A1DC4);
}
// Same code as Majora's Mask AudioLoad_DmaSlowCopyUnkMedium (empty).
void AudioLoad_DmaSlowCopyUnkMedium(s32 a0, s32 a1, s32 a2, s32 a3) {}


// Same code as Ocarina of Time AudioLoad_SlowLoadSeq (src/code/audio_load.c).
s32 AudioLoad_SlowLoadSeq(s32 seqId, u8 *ramAddr, s8 *isDone) {
    AudioSlowLoad *slowLoad;
    AudioTable *seqTable;
    u32 size;

    seqId = AudioLoad_GetRealTableIndex(0, seqId);
    seqTable = (AudioTable *)AudioLoad_GetLoadTable(0);
    slowLoad = &gAudioContext.slowLoads[gAudioContext.slowLoadPos];
    if (slowLoad->status == 3) {
        slowLoad->status = 0;
    }

    slowLoad->sampleAddr = NULL;
    slowLoad->isDone = isDone;
    size = seqTable->entries[seqId].size;
    size = (size + 0xF) & ~0xF;
    slowLoad->curRamAddr = ramAddr;
    slowLoad->status = 1;
    slowLoad->bytesRemaining = size;
    slowLoad->ramAddr = ramAddr;
    slowLoad->curDevAddr = seqTable->entries[seqId].romAddr;
    slowLoad->medium = seqTable->entries[seqId].medium;
    slowLoad->seqOrFontId = seqId;

    if (slowLoad->medium == 1) {
        slowLoad->unkMediumParam = seqTable->unkMediumParam;
    }

    gAudioContext.slowLoadPos ^= 1;
    return 0;
}

/* mkdraft:AudioLoad_InitAsyncLoads begin */

// Same code as Majora's Mask AudioLoad_InitAsyncLoads.
void AudioLoad_InitAsyncLoads(void) {
    s32 i;
    for (i = 0; i < 32; i++) {
        gAudioContext.asyncLoads[i].active = 0;
    }
}
/* mkdraft:AudioLoad_InitAsyncLoads end */

// Same code as Majora's Mask AudioLoad_StartAsyncLoadUnkMedium.
void *AudioLoad_StartAsyncLoadUnkMedium(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    void *temp_v0;
    BackgroundCopyRequest *sp2C;
    temp_v0 = AudioLoad_StartAsyncLoad(arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    if (temp_v0 == NULL) {
        return NULL;
    }
    sp2C = (BackgroundCopyRequest *)temp_v0;
    osSendMesg(&D_8011DE50, temp_v0, 0);
    sp2C->unknown_18 = arg0;
    return sp2C;
}

// Same code as Majora's Mask AudioLoad_StartAsyncLoad.
void *AudioLoad_StartAsyncLoad(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
BackgroundCopyRequest *slot; u8 *p=(u8 *)&gAudioContext,*limit; do { limit=D_8011C990; if (((AudioContext *)p)->asyncLoads[0].active==0) { slot=&((AudioContext *)p)->asyncLoads[0]; break; } p+=0x58; } while(p!=limit); if(p==D_8011C990) return NULL;
slot->active = 1;
slot->source = arg0;
slot->destination_base = arg1;
slot->destination = arg1;
slot->remaining = arg2;
if (arg4 == 0) slot->chunk_size = 0x1000;
else if (arg4 == 1) slot->chunk_size = arg2;
else { s32 n = (((s32)arg2 / arg4) + 0xFF) & ~0xFF; slot->chunk_size = n; if ((u32)n < 0x100) slot->chunk_size = 0x100; }
slot->completion_queue = (OSMesgQueue *)arg5;
slot->delay = 3;
slot->copy_type = arg3;
slot->completion_message = arg6;
osCreateMesgQueue(&slot->queue, &slot->message, 1);
return slot;

}


// Ocarina of Time AudioLoad_ProcessAsyncLoads.
void AudioLoad_ProcessAsyncLoads(s32 resetStatus) {
    BackgroundCopyRequest *asyncLoad;
    s32 i;

    if (gAudioContext.resetTimer == 1) {
        return;
    }

    if (gAudioContext.curUnkMediumLoad == NULL) {
        if (resetStatus != 0) {
            // Clear and ignore queue if resetting.
            do {
            } while (osRecvMesg(&gAudioContext.asyncLoadUnkMediumQueue, (OSMesg *)&asyncLoad, OS_MESG_NOBLOCK) != -1);
        } else if (osRecvMesg(&gAudioContext.asyncLoadUnkMediumQueue, (OSMesg *)&asyncLoad, OS_MESG_NOBLOCK) == -1) {
            gAudioContext.curUnkMediumLoad = NULL;
        } else {
            gAudioContext.curUnkMediumLoad = asyncLoad;
        }
    }

    if (gAudioContext.curUnkMediumLoad != NULL) {
        AudioLoad_ProcessAsyncLoadUnkMedium(gAudioContext.curUnkMediumLoad, resetStatus);
    }

    for (i = 0; i < 32; i++) {
        if (gAudioContext.asyncLoads[i].active == 1) {
            asyncLoad = &gAudioContext.asyncLoads[i];
            if (asyncLoad->copy_type != 1) {
                AudioLoad_ProcessAsyncLoad(asyncLoad, resetStatus);
            }
        }
    }
}

// Same code as Majora's Mask AudioLoad_ProcessAsyncLoadUnkMedium (empty).
void AudioLoad_ProcessAsyncLoadUnkMedium(BackgroundCopyRequest *asyncLoad, s32 resetStatus) {}

// Same code as Majora's Mask AudioLoad_FinishAsyncLoad (src/audio/lib/load.c).
// arg0 is a background copy request (see BackgroundCopyRequest below): status byte at 0x0, RAM
// address at 0x4, completion message at 0x1C and completion queue at 0x20. The message packs the
// table type, real table index and load status into bytes 2 to 0.
void AudioLoad_FinishAsyncLoad(u8 *async_load) {
    u32 ret_msg = ((BackgroundCopyRequest *)async_load)->completion_message;
    u32 font_id;
    s32 pad;
    OSMesg done_msg;
    u32 sample_bank_id1;
    u32 sample_bank_id2;
    SampleBankRelocInfo sample_bank_reloc;

    if (1) {} // karodo: also in the Majora's Mask twin; removing it leaves 30 instructions different
    switch ((ret_msg >> 16) & 0xFF) {
        case 0:
            AudioLoad_SetSeqLoadStatus((ret_msg >> 8) & 0xFF, ret_msg & 0xFF);
            break;

        case 2:
            AudioLoad_SetSampleFontLoadStatusAndApplyCaches((ret_msg >> 8) & 0xFF, ret_msg & 0xFF);
            break;

        case 1:
            font_id = (ret_msg >> 8) & 0xFF;
            sample_bank_id1 = D_8011EA68[font_id].sampleBankId1;
            sample_bank_id2 = D_8011EA68[font_id].sampleBankId2;
            sample_bank_reloc.sampleBankId1 = sample_bank_id1;
            sample_bank_reloc.sampleBankId2 = sample_bank_id2;
            sample_bank_reloc.baseAddr1 =
                (sample_bank_id1 != 0xFF) ? AudioLoad_GetSampleBank(sample_bank_id1, (s32)&sample_bank_reloc.medium1) : 0;
            sample_bank_reloc.baseAddr2 =
                (sample_bank_id2 != 0xFF) ? AudioLoad_GetSampleBank(sample_bank_id2, (s32)&sample_bank_reloc.medium2) : 0;
            AudioLoad_SetFontLoadStatus(font_id, ret_msg & 0xFF);
            AudioLoad_RelocateFontAndPreloadSamples(font_id, ((BackgroundCopyRequest *)async_load)->destination_base, &sample_bank_reloc, 1);
            break;

        default:
            break;
    }

    done_msg = (OSMesg)((BackgroundCopyRequest *)async_load)->completion_message;
    if (1) {} // karodo: also in the Majora's Mask twin; removing it leaves 10 instructions different
    ((BackgroundCopyRequest *)async_load)->active = 0;
    osSendMesg(((BackgroundCopyRequest *)async_load)->completion_queue, done_msg, OS_MESG_NOBLOCK);
}

// Advances one queued copy after its startup delay and completion message.
void AudioLoad_ProcessAsyncLoad(BackgroundCopyRequest *job, s32 stop_after_receive) {
    BackgroundCopyHeader *header;
    u32 remaining;
    header = (BackgroundCopyHeader *)D_8011EA58;
    if (job->delay >= 2) {
        job->delay--;
        return;
    }
    if (job->delay == 1) {
        job->delay = 0;
    } else {
        if (stop_after_receive != 0) {
            osRecvMesg(&job->queue, NULL, OS_MESG_BLOCK);
            job->active = 0;
            return;
        }
        if (osRecvMesg(&job->queue, NULL, OS_MESG_NOBLOCK) == -1) {
            return;
        }
    }
    remaining = job->remaining;
    if (remaining == 0) {
        AudioLoad_FinishAsyncLoad(job);
        return;
    }
    if (remaining < job->chunk_size) {
        if (job->copy_type == 1) {
            AudioLoad_AsyncDmaUnkMedium(job->source, job->destination, remaining, header->unknown_02);
        } else if (job->copy_type == 5) {
            AudioLoad_AsyncDmaRamUnloaded(job, remaining);
        } else {
            AudioLoad_AsyncDma((u8 *)job, remaining);
        }
        job->remaining = 0;
    } else {
        if (job->copy_type == 1) {
            AudioLoad_AsyncDmaUnkMedium(job->source, job->destination, job->chunk_size, header->unknown_02);
        } else if (job->copy_type == 5) {
            AudioLoad_AsyncDmaRamUnloaded(job, job->chunk_size);
        } else {
            AudioLoad_AsyncDma((u8 *)job, job->chunk_size);
        }
        job->remaining -= job->chunk_size;
        job->source += job->chunk_size;
        job->destination += job->chunk_size;
    }
}

const char D_800A1DD0[8] = "BGCOPY";
// Same code as Majora's Mask AudioLoad_AsyncDma.
void AudioLoad_AsyncDma(u8 *arg0, s32 arg1) {
    void *queue[1];
    arg1 += 0xF;
    arg1 &= ~0xF;
    Audio_InvalDCache((void *)((BackgroundCopyRequest *)arg0)->destination, arg1);
    queue[0] = &((BackgroundCopyRequest *)arg0)->queue;
    osCreateMesgQueue(queue[0], &((BackgroundCopyRequest *)arg0)->message, 1);
    AudioLoad_Dma(&((BackgroundCopyRequest *)arg0)->request, 0, 0, ((BackgroundCopyRequest *)arg0)->source, ((BackgroundCopyRequest *)arg0)->destination, arg1, queue[0], ((BackgroundCopyRequest *)arg0)->copy_type, (void *)D_800A1DD0);
}

void AudioLoad_AsyncDmaRamUnloaded(BackgroundCopyRequest *arg0, s32 arg1) {
    OSMesgQueue *queue[1]; // FAKE: a one-element array for the stack slot; as a plain local diff score 8

    arg1 += 0xF;
    arg1 &= ~0xF;
    Audio_InvalDCache(arg0->destination, arg1);
    queue[0] = &arg0->queue;
    osCreateMesgQueue(queue[0], &arg0->message, 1);
    _bcopy((void *)arg0->source, (void *)arg0->destination, arg1);
    osSendMesg(queue[0], NULL, 0);
}

// Same code as Majora's Mask AudioLoad_AsyncDmaUnkMedium (empty).
void AudioLoad_AsyncDmaUnkMedium(s32 a0, s32 a1, s32 a2, s32 a3) {}

// Same code as Majora's Mask AudioLoad_RelocateSample (src/audio/lib/load.c).
// arg0 points at a tuned sample whose first word is its Sample pointer.
void AudioLoad_RelocateSample(Sample **arg0, u32 arg1, SampleBankRelocInfo *arg2) {
    Sample *sample;
    void *reloc;

    if ((u32)*arg0 <= 0x80000000) {
        sample = *arg0 = reloc = (void *)((u32)*arg0 + arg1);

        if ((sample->size != 0) && (sample->isRelocated != 1)) {
            sample->loop = reloc = (void *)((u32)sample->loop + arg1);
            sample->book = reloc = (void *)((u32)sample->book + arg1);

            switch (sample->medium) {
                case 0:
                    sample->sampleAddr = reloc = (void *)((u32)sample->sampleAddr + arg2->baseAddr1);
                    sample->medium = arg2->medium1;
                    break;

                case 1:
                    sample->sampleAddr = reloc = (void *)((u32)sample->sampleAddr + arg2->baseAddr2);
                    sample->medium = arg2->medium2;
                    break;

                case 2:
                case 3:
                    break;
            }

            sample->isRelocated = 1;

            if (sample->unk_bit26 && (sample->medium != 0)) {
                gAudioContext.usedSamples[gAudioContext.numUsedSamples] = sample;
                gAudioContext.numUsedSamples++;
            }
        }
    }
}

// Same code as Ocarina of Time / Majora's Mask AudioLoad_RelocateFontAndPreloadSamples, including
// its two empty ifs on size and on the disk drive medium (3).
void AudioLoad_RelocateFontAndPreloadSamples(s32 fontId, s32 fontData, SampleBankRelocInfo *sampleBankReloc, s32 isAsync) {
    AudioPreloadReq *preload;
    AudioPreloadReq *topPreload;
    Sample *sample;
    s32 size;
    s32 nChunks;
    u8 *sampleRamAddr;
    s32 preloadInProgress;
    s32 i;

    preloadInProgress = FALSE;
    if (gAudioContext.preloadSampleStackTop != 0) {
        preloadInProgress = TRUE;
    } else {
        D_800D1300 = 0;
    }

    gAudioContext.numUsedSamples = 0;
    AudioLoad_RelocateFont(fontId, (u32 *)fontData, sampleBankReloc);

    size = 0;
    for (i = 0; i < gAudioContext.numUsedSamples; i++) {
        size += (gAudioContext.usedSamples[i]->size + 0xF) & ~0xF;
    }
    if (size && size) {} // FAKE, as in OoT

    for (i = 0; i < gAudioContext.numUsedSamples; i++) {
        if (gAudioContext.preloadSampleStackTop == 120) {
            break;
        }

        sample = gAudioContext.usedSamples[i];
        sampleRamAddr = NULL;
        switch (isAsync) {
            case FALSE:
                if (sample->medium == sampleBankReloc->medium1) {
                    sampleRamAddr = (u8 *)AudioHeap_AllocSampleCache(sample->size, sampleBankReloc->sampleBankId1,
                                                        (s32)sample->sampleAddr, sample->medium, 1);
                } else if (sample->medium == sampleBankReloc->medium2) {
                    sampleRamAddr = (u8 *)AudioHeap_AllocSampleCache(sample->size, sampleBankReloc->sampleBankId2,
                                                        (s32)sample->sampleAddr, sample->medium, 1);
                } else if (sample->medium == 3) {
                    sampleRamAddr = (u8 *)AudioHeap_AllocSampleCache(sample->size, 0xFE, (s32)sample->sampleAddr,
                                                        sample->medium, 1);
                }
                break;

            case TRUE:
                if (sample->medium == sampleBankReloc->medium1) {
                    sampleRamAddr = (u8 *)AudioHeap_AllocSampleCache(sample->size, sampleBankReloc->sampleBankId1,
                                                        (s32)sample->sampleAddr, sample->medium, 0);
                } else if (sample->medium == sampleBankReloc->medium2) {
                    sampleRamAddr = (u8 *)AudioHeap_AllocSampleCache(sample->size, sampleBankReloc->sampleBankId2,
                                                        (s32)sample->sampleAddr, sample->medium, 0);
                } else if (sample->medium == 3) {
                    sampleRamAddr = (u8 *)AudioHeap_AllocSampleCache(sample->size, 0xFE, (s32)sample->sampleAddr,
                                                        sample->medium, 0);
                }
                break;
        }
        if (sampleRamAddr == NULL) {
            continue;
        }

        switch (isAsync) {
            case FALSE:
                if (sample->medium == 1) {
                    AudioLoad_SyncDmaUnkMedium((s32)sample->sampleAddr, (s32)sampleRamAddr, sample->size,
                                  gAudioContext.sampleBankTable->unkMediumParam);
                    sample->sampleAddr = sampleRamAddr;
                    sample->medium = 0;
                } else {
                    AudioLoad_SyncDma((u32)sample->sampleAddr, sampleRamAddr, sample->size, sample->medium);
                    sample->sampleAddr = sampleRamAddr;
                    sample->medium = 0;
                }
                if (sample->medium == 3) {} // FAKE, as in OoT
                break;

            case TRUE:
                preload = &gAudioContext.preloadSampleStack[gAudioContext.preloadSampleStackTop];
                preload->sample = sample;
                preload->ramAddr = sampleRamAddr;
                preload->encodedInfo = (gAudioContext.preloadSampleStackTop << 24) | 0xFFFFFF;
                preload->isFree = FALSE;
                preload->endAndMediumKey = (u32)sample->sampleAddr + sample->size + sample->medium;
                gAudioContext.preloadSampleStackTop++;
                break;
        }
    }
    gAudioContext.numUsedSamples = 0;

    if (gAudioContext.preloadSampleStackTop != 0 && !preloadInProgress) {
        topPreload = &gAudioContext.preloadSampleStack[gAudioContext.preloadSampleStackTop - 1];
        sample = topPreload->sample;
        nChunks = (sample->size >> 12) + 1;
        AudioLoad_StartAsyncLoad((s32)sample->sampleAddr, (s32)topPreload->ramAddr, sample->size, sample->medium, nChunks,
                      (s32)&D_8011E058, topPreload->encodedInfo);
    }
}


// Same code as Ocarina of Time AudioLoad_ProcessSamplePreloads (src/code/audio_load.c), with the
// sample address and size cached in locals; GS's RAM medium is 0.
s32 AudioLoad_ProcessSamplePreloads(s32 resetStatus) {
    Sample *sample;
    AudioPreloadReq *preload;
    u32 preloadIndex;
    u32 key;
    u32 nChunks;
    s32 pad;
    u32 size;
    u8 *sampleAddr;

    if (gAudioContext.preloadSampleStackTop > 0) {
        if (resetStatus != 0) {
            osRecvMesg(&gAudioContext.preloadSampleQueue, (OSMesg *)&preloadIndex,
                       OS_MESG_NOBLOCK);
            gAudioContext.preloadSampleStackTop = 0;
            return 0;
        }
        if (osRecvMesg(&gAudioContext.preloadSampleQueue, (OSMesg *)&preloadIndex,
                       OS_MESG_NOBLOCK) == -1) {
            return 0;
        }

        preloadIndex >>= 24;
        preload = &gAudioContext.preloadSampleStack[preloadIndex];

        if (preload->isFree == FALSE) {
            sample = preload->sample;
            key = (u32)sample->sampleAddr + sample->size + sample->medium;
            if (key == preload->endAndMediumKey) {
                sample->sampleAddr = preload->ramAddr;
                sample->medium = 0;
            }
            preload->isFree = TRUE;
        }

        for (;;) {
            if (gAudioContext.preloadSampleStackTop <= 0) {
                break;
            }
            preload = &gAudioContext.preloadSampleStack[gAudioContext.preloadSampleStackTop - 1];
            if (preload->isFree == TRUE) {
                gAudioContext.preloadSampleStackTop--;
                continue;
            }

            sample = preload->sample;
            sampleAddr = sample->sampleAddr;
            size = sample->size;
            nChunks = (size >> 12) + 1;
            key = (u32)sampleAddr + size + sample->medium;
            if (key != preload->endAndMediumKey) {
                preload->isFree = TRUE;
                gAudioContext.preloadSampleStackTop--;
            } else {
                size = sample->size;
                AudioLoad_StartAsyncLoad((s32)sampleAddr, (s32)preload->ramAddr, size, sample->medium, nChunks,
                              (s32)&gAudioContext.preloadSampleQueue, preload->encodedInfo);
                break;
            }
        }
    }
    return 1;
}

// Same code as Majora's Mask AudioLoad_AddToSampleSet.
s32 AudioLoad_AddToSampleSet(void *arg0, s32 arg1, void **arg2) {
    s32 i = 0;
    while (i < arg1) {
        if ((s32)((Sample *)arg0)->sampleAddr == (s32)((Sample *)arg2[i])->sampleAddr) {
            break;
        }
        i++;
    }
    if (i == arg1) {
        arg2[arg1] = arg0;
        arg1++;
    }
    return arg1;
}

// Same code as Majora's Mask AudioLoad_GetSamplesForFont (src/audio/lib/load.c).
s32 AudioLoad_GetSamplesForFont(s32 arg0, void **arg1) {
    s32 i;
    s32 num_samples = 0;
    s32 num_drums = D_8011EA68[arg0].numDrums;
    s32 num_instruments = D_8011EA68[arg0].numInstruments;

    for (i = 0; i < num_drums; i++) {
        Drum *drum = (Drum *)AudioPlayback_GetDrum(arg0, i);

        if (drum == NULL) {
            continue;
        }

        num_samples = AudioLoad_AddToSampleSet(drum->tunedSample.sample, num_samples, arg1);
    }

    for (i = 0; i < num_instruments; i++) {
        Instrument *instrument = (Instrument *)AudioPlayback_GetInstrumentInner(arg0, i);

        if (instrument == NULL) {
            continue;
        }

        if (instrument->normalRangeLo != 0) {
            num_samples = AudioLoad_AddToSampleSet(instrument->lowPitchTunedSample.sample, num_samples, arg1);
        }

        if (instrument->normalRangeHi != 0x7F) {
            num_samples = AudioLoad_AddToSampleSet(instrument->highPitchTunedSample.sample, num_samples, arg1);
        }

        num_samples = AudioLoad_AddToSampleSet(instrument->normalPitchTunedSample.sample, num_samples, arg1);
    }

    return num_samples;
}

// Same code as Majora's Mask AudioLoad_AddUsedSample: samples flagged for preloading that are not in RAM.
void AudioLoad_AddUsedSample(void *arg0) {
    void *entry;
    u32 value;
    s32 count;
    entry = *((void **) arg0);
    value = *((u32 *) entry);
    count = 0xFFFFFF;
    if ((value & count) == 0) {
        return;
    }
    if (((s32) ((value << 5) << 1)) >= 0) {
        return;
    }
    if (((value << 4) >> 30) == 0) {
        return;
    }
    gAudioContext.usedSamples[gAudioContext.numUsedSamples] = (Sample *)entry;
    gAudioContext.numUsedSamples = gAudioContext.numUsedSamples + 1;
}

// Instrument records returned by AudioPlayback_GetInstrumentInner/AudioPlayback_GetDrum/AudioPlayback_GetSoundEffect; names follow Majora's Mask.


// Majora's Mask AudioLoad_PreloadSamplesForFont.
void AudioLoad_PreloadSamplesForFont(s32 fontId, s32 async, SampleBankRelocInfo *sampleBankReloc) {
    s32 numDrums;
    s32 numInstruments;
    s32 numSfx;
    Drum *drum;
    Instrument *instrument;
    SoundEffect *soundEffect;
    AudioPreloadReq *preload;
    AudioPreloadReq *topPreload;
    u8 *addr; //!bug: never initialized, so a sample on neither medium reuses the previous address
    s32 size;
    s32 i;
    Sample *sample;
    s32 preloadInProgress;
    s32 nChunks;

    preloadInProgress = FALSE;
    if (gAudioContext.preloadSampleStackTop != 0) {
        preloadInProgress = TRUE;
    }

    gAudioContext.numUsedSamples = 0;
    numDrums = gAudioContext.soundFonts[fontId].numDrums;
    numInstruments = gAudioContext.soundFonts[fontId].numInstruments;
    numSfx = gAudioContext.soundFonts[fontId].numSfx;

    for (i = 0; i < numInstruments; i++) {
        instrument = (Instrument *)AudioPlayback_GetInstrumentInner(fontId, i);
        if (instrument != NULL) {
            if (instrument->normalRangeLo != 0) {
                AudioLoad_AddUsedSample(&instrument->lowPitchTunedSample);
            }
            if (instrument->normalRangeHi != 0x7F) {
                AudioLoad_AddUsedSample(&instrument->highPitchTunedSample);
            }
            AudioLoad_AddUsedSample(&instrument->normalPitchTunedSample);
        }
    }

    for (i = 0; i < numDrums; i++) {
        drum = (Drum *)AudioPlayback_GetDrum(fontId, i);
        if (drum != NULL) {
            AudioLoad_AddUsedSample(&drum->tunedSample);
        }
    }

    for (i = 0; i < numSfx; i++) {
        soundEffect = (SoundEffect *)AudioPlayback_GetSoundEffect(fontId, i);
        if (soundEffect != NULL) {
            AudioLoad_AddUsedSample(&soundEffect->tunedSample);
        }
    }

    if (gAudioContext.numUsedSamples == 0) {
        return;
    }

    size = 0;
    for (i = 0; i < gAudioContext.numUsedSamples; i++) {
        size += (gAudioContext.usedSamples[i]->size + 0xF) & ~0xF;
    }
    if (size) {}

    for (i = 0; i < gAudioContext.numUsedSamples; i++) {
        if (gAudioContext.preloadSampleStackTop == 120) {
            break;
        }

        sample = gAudioContext.usedSamples[i];
        if (sample->medium == 0) {
            continue;
        }

        switch (async) {
            case FALSE:
                if (sample->medium == sampleBankReloc->medium1) {
                    addr = (u8 *)AudioHeap_AllocSampleCache(sample->size, sampleBankReloc->sampleBankId1, (s32)sample->sampleAddr,
                                               sample->medium, 1);
                } else if (sample->medium == sampleBankReloc->medium2) {
                    addr = (u8 *)AudioHeap_AllocSampleCache(sample->size, sampleBankReloc->sampleBankId2, (s32)sample->sampleAddr,
                                               sample->medium, 1);
                }
                break;

            case TRUE:
                if (sample->medium == sampleBankReloc->medium1) {
                    addr = (u8 *)AudioHeap_AllocSampleCache(sample->size, sampleBankReloc->sampleBankId1, (s32)sample->sampleAddr,
                                               sample->medium, 0);
                } else if (sample->medium == sampleBankReloc->medium2) {
                    addr = (u8 *)AudioHeap_AllocSampleCache(sample->size, sampleBankReloc->sampleBankId2, (s32)sample->sampleAddr,
                                               sample->medium, 0);
                }
                break;
        }
        if (addr == NULL) {
            continue;
        }

        switch (async) {
            case FALSE:
                if (sample->medium == 1) {
                    AudioLoad_SyncDmaUnkMedium((s32)sample->sampleAddr, (s32)addr, sample->size,
                                  gAudioContext.sampleBankTable->unkMediumParam);
                    sample->sampleAddr = addr;
                    sample->medium = 0;
                } else {
                    AudioLoad_SyncDma((u32)sample->sampleAddr, addr, sample->size, sample->medium);
                    sample->sampleAddr = addr;
                    sample->medium = 0;
                }
                break;

            case TRUE:
                preload = &gAudioContext.preloadSampleStack[gAudioContext.preloadSampleStackTop];
                preload->sample = sample;
                preload->ramAddr = addr;
                preload->encodedInfo = (gAudioContext.preloadSampleStackTop << 24) | 0xFFFFFF;
                preload->isFree = FALSE;
                preload->endAndMediumKey = (u32)sample->sampleAddr + sample->size + sample->medium;
                gAudioContext.preloadSampleStackTop++;
                break;
        }
    }
    gAudioContext.numUsedSamples = 0;

    if (gAudioContext.preloadSampleStackTop != 0 && !preloadInProgress) {
        topPreload = &gAudioContext.preloadSampleStack[gAudioContext.preloadSampleStackTop - 1];
        sample = topPreload->sample;
        nChunks = (sample->size >> 12) + 1;
        AudioLoad_StartAsyncLoad((s32)sample->sampleAddr, (s32)topPreload->ramAddr, sample->size, sample->medium, nChunks,
                      (s32)&gAudioContext.preloadSampleQueue, topPreload->encodedInfo);
    }
}

// Same code as Majora's Mask AudioLoad_LoadPermanentSamples (src/audio/lib/load.c).
void AudioLoad_LoadPermanentSamples(void) {
    s32 pad;
    u32 font_id;
    AudioTable *sample_bank_table;
    s32 pad2;
    s32 i;

    sample_bank_table = (AudioTable *)AudioLoad_GetLoadTable(2);
    for (i = 0; i < gAudioContext.numPermanentEntries; i++) {
        SampleBankRelocInfo sample_bank_reloc;

        if (gAudioContext.permanentEntries[i].tableType == 1) {
            font_id = AudioLoad_GetRealTableIndex(1, gAudioContext.permanentEntries[i].id);
            sample_bank_reloc.sampleBankId1 = gAudioContext.soundFonts[font_id].sampleBankId1;
            sample_bank_reloc.sampleBankId2 = gAudioContext.soundFonts[font_id].sampleBankId2;

            if (sample_bank_reloc.sampleBankId1 != 0xFF) {
                sample_bank_reloc.sampleBankId1 = AudioLoad_GetRealTableIndex(2, sample_bank_reloc.sampleBankId1);
                sample_bank_reloc.medium1 = sample_bank_table->entries[sample_bank_reloc.sampleBankId1].medium;
            }

            if (sample_bank_reloc.sampleBankId2 != 0xFF) {
                sample_bank_reloc.sampleBankId2 = AudioLoad_GetRealTableIndex(2, sample_bank_reloc.sampleBankId2);
                sample_bank_reloc.medium2 = sample_bank_table->entries[sample_bank_reloc.sampleBankId2].medium;
            }
            AudioLoad_PreloadSamplesForFont(font_id, 0, &sample_bank_reloc);
        }
    }
}

// Same code as Majora's Mask AudioLoad_Unused3.
void AudioLoad_Unused3(void) {}
void func_800179B4_padding(void) {}
void func_800179B4_padding2(void) {}

// File data before AudioLoad_ScriptLoad's static, in retail order (rom.yaml .data window 0x90670).
s32 D_8008FA70 = (s32)osEPiStartDma;
s32 D_8008FA74 = 0;
s32 D_8008FA78 = 0;

// Same code as Majora's Mask AudioLoad_ScriptLoad (src/audio/lib/load.c).
// sLoadIndex is the slot index into D_800D1378 and the message value.
extern OSMesgQueue D_800D1320;
// Same code as Majora's Mask AudioLoad_ScriptLoad.
void AudioLoad_ScriptLoad(s32 arg0, s32 arg1, s8 *arg2) {
    static u32 sLoadIndex = 0;

    ((s8 **)&D_800D1378)[sLoadIndex] = arg2;
    AudioLoad_AsyncLoad(arg0, arg1, 0, sLoadIndex, &D_800D1320);
    sLoadIndex++;
    if (sLoadIndex == 16) {
        sLoadIndex = 0;
    }
}

extern OSMesgQueue D_800D1320;
extern s32 osRecvMesg(OSMesgQueue *, OSMesg *, s32);
// Same code as Majora's Mask AudioLoad_ProcessScriptLoads.
void AudioLoad_ProcessScriptLoads(void) {
    struct { s32 pad; void *value[2]; } sp20;
    s8 *temp_v0;
    if (osRecvMesg(&D_800D1320, (OSMesg *)sp20.value, 0) != -1) {
        temp_v0 = ((s8 **)&D_800D1378)[(u32)sp20.value[0] >> 0x18];
        if (temp_v0 != NULL) {
            *temp_v0 = 0;
        }
    }
}

extern OSMesgQueue D_800D1320; extern OSMesg D_800D1338[]; void AudioLoad_InitScriptLoads(void){osCreateMesgQueue(&D_800D1320,D_800D1338,0x10);}

