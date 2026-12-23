#include "229E0.h"
#include "41B60.h"
#include "4C2E0.h"


void Model_AdjustTextureColors(SceneTextureModel *model, S1_arg1_func_80010CA8 adjustment) {
    s32 i;
    s32 j;
    SceneTextureData *texture = model->textures;
    ScenePaletteData *palette = model->palettes;
    for (i = 0; i < model->textureCount; i++, texture++) {
        if (texture != NULL && texture->texture != NULL && texture->mode == 0) {
            if (texture->type == 2) {
                u16 *pixel = texture->texture;
                for (j = 0; j < texture->numTexels; j++, pixel++) {
                    *pixel = Color_AdjustRGB5551(*pixel, adjustment);
                }
            } else if (texture->type == 3) {
                u32 *pixel = texture->texture;
                for (j = 0; j < texture->numTexels; j++, pixel++) {
                    *pixel = Color_AdjustRGBA8(*pixel, adjustment);
                }
            }
        }
    }
    for (i = 0; i < model->paletteCount; i++, palette++) {
        if (palette != NULL && palette->colors != NULL) {
            u16 *pixel = palette->colors;
            for (j = 0; j < palette->count; j++, pixel++) {
                *pixel = Color_AdjustRGB5551(*pixel, adjustment);
            }
        }
    }
}

/* Decodes the PRESJPEG image arg3 into arg1, or into a new block from sub-pool arg0 when arg1 is NULL.
 * On failure the pool is reset to its previous size and NULL is returned. */
void *Jpeg_AllocAndDecodeImage(void *arg0, void *arg1, s32 arg2, CandidateJpegHeader *arg3) {
    void *sp1C;
    s32 sp18;
    s32 result;
    sp18 = 0;
    if (arg1 == NULL) {
        sp18 = ((s32 *)arg0)[1];
        sp1C = MainPool_AllocAligned(arg0, arg3->size + 0x100, 0x10);
    } else {
        sp1C = arg1;
    }
    if (sp1C != NULL) {
            result = Jpeg_DecodeImage((u32)sp1C, arg3->size + 0x100, (u8 *)arg3 + arg3->offset);
        if (arg1 == NULL) {
            if (result == 0) {
                MainPool_ResetStateToOffset(arg0, sp18);
                sp1C = NULL;
            } else {
                MainPool_ResetStateToOffset(arg0, sp18 + result);
            }
        }
    }
    return sp1C;
}

/* Decompresses the PERS-SZP (Yay0) file arg3 into arg1, or into a new block from sub-pool arg0
 * when arg1 is NULL. Returns the destination. */
u8 *Yay0_AllocAndDecompressFragment(void *arg0, u8 *arg1, s32 arg2, u8 *arg3) {
    u8 *var_a1;
    u8 *sp1C;

    if (arg1 == NULL) {
        var_a1 = MainPool_AllocAligned(arg0, ((unk_func_800411F0 *)arg3)->unk_10, 0x10);
    } else {
        var_a1 = arg1;
    }
    if (var_a1 != NULL) {
        sp1C = var_a1;
        Yay0_DecompressAndRelocate(arg3, var_a1);
    }
    return var_a1;
}

/* Copies arg4 bytes from arg2 + arg3 into arg1, or into a new block from sub-pool arg0 when arg1 is NULL.
 * Returns the destination. */
void *Asset_AllocAndCopyFragment(void *arg0, void *arg1, s32 arg2, s32 arg3, u32 arg4) {
    void *var_a0;
    void *sp1C;

    if (arg1 == NULL) {
        var_a0 = MainPool_AllocAligned(arg0, arg4, 0x10);
    } else {
        var_a0 = arg1;
    }
    if (var_a0 != NULL) {
        sp1C = var_a0;
        Util_Memcpy(var_a0, arg2 + arg3, arg4 >> 2);
    }
    return var_a0;
}

s32 Fragment_LoadResourceFromRomRange(s32 pool, s32 destination, s32 start, s32 end, s32 buffer, s32 capacity) {
    u32 size = (end - start + 0xF) & ~0xF;
    s32 result = 0;
    u32 *header;
    if ((u32)capacity >= size) {
        header = (u32 *)buffer;
        Dma_ReadRomChunks((u8 *)buffer, (u8 *)start, (u8 *)end, 0);
        if (header[0] == 0x50455253 && header[1] == 0x2D535A50) {
            result = (s32)Yay0_AllocAndDecompressFragment((void *)pool, (u8 *)destination, buffer, (u8 *)buffer);
        } else if (header[0] == 0x50524553 && header[1] == 0x4A504547) {
            result = (s32)Jpeg_AllocAndDecodeImage((void *)pool, (void *)destination, buffer, (CandidateJpegHeader *)buffer);
        } else {
            result = (s32)Asset_AllocAndCopyFragment((void *)pool, (void *)destination, buffer, 0, size);
        }
    }
    return result;
}

/* Relocates fragment arg2 with id arg1 inside sub-pool arg0, then sets the pool's used size to end
 * just past the fragment's sizeInRam. Same body as Fragment_RelocateAndCommit in //@src/4420.c */
void Fragment_RelocateAndCommitResource(S1_MainPoolState* arg0, u32 arg1, S1_Fragment* arg2) {
    Memmap_RelocateFragment(arg1, arg2);
    MainPool_ResetStateToOffset(arg0, ((u32)arg2 + arg2->sizeInRam) - (u32)arg0->listHeadR);
}

/* Loads archive entry `arg3` of archive header `arg2` into sub-pool `arg0`/`arg1` with Fragment_LoadResourceFromRomRange: the ROM range starts at
 * the entry offset (arg3[0]) plus the archive ROM base (arg2[1]) and spans the entry size (arg3[1]).
 * Called by BinArchive_LoadFileToPool when the entry is not resident or cached. */
s32 BinArchive_LoadEntryFromRom(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 arg4, s32 arg5) {
    s32 sum1 = arg3[0] + arg2[1];
    s32 sum2 = sum1 + arg3[1];
    return Fragment_LoadResourceFromRomRange(arg0, arg1, sum1, sum2, arg4, arg5);
}

/* Returns file arg3 of the BinArchive at arg2: its address when the archive is resident in RAM,
 * its cached copy if it has one, or loads it into sub-pool arg0 (or arg1) and caches it.
 * Loaded "FRAGMENT" files are relocated with Fragment_RelocateAndCommitResource. */
s32 BinArchive_LoadFileToPool(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    unk_func_80041430 *base = (unk_func_80041430 *)arg2;
    s32 result = 0;
    unk_func_80041430_entry *entry;
    if ((u32)arg3 < base->unk_0C) {
        if (base->unk_00 & 1) {
            result = (arg2 += base->unk_10[arg3].unk_00);
        } else {
            if (!(base->unk_00 & 4)) {
                if (base->unk_10[arg3].unk_08 != 0) {
                    result = base->unk_10[arg3].unk_08;
                    goto done;
                }
            }
            entry = &base->unk_10[arg3];
            result = BinArchive_LoadEntryFromRom(arg0, arg1, (s32 *)base, (s32 *)entry, arg4, arg5);
            if (result != 0 && arg1 == 0) {
                if (((unk_func_80041430_frag *)result)->unk_08 == 0x46524147 &&
                    ((unk_func_80041430_frag *)result)->unk_0C == 0x4D454E54) {
                    Fragment_RelocateAndCommitResource((S1_MainPoolState *)arg0, base->unk_02, (S1_Fragment *)result);
                }
                entry->unk_08 = result;
            }
        }
    }
done:
    return result;
}

SceneProcessedModel *Fragment_ProcessGeoLayout(pool, entry, adjustment, format, special)
S1_MemoryBlock *pool;
SceneModelEntry entry;
S1_arg1_func_80010CA8 adjustment;
u8 format;
s32 special;
{
    SceneProcessedModel *model;
    s32 i;
    model = entry(0, 0);
    model->entry = entry;
    for (i = 0; i < model->geometryCount; i++) {
        SceneGeometryNode *node;
        node = process_geo_layout(pool, model->geometry[i]);
        if (node->node.unk_00 == 14) {
            node->entry = entry;
            if (adjustment.raw != 0) {
                Model_AdjustTextureColors((SceneTextureModel *)node, adjustment);
            }
        }
        model->geometry[i] = node;
    }
    model->format = format & 0xF;
    if (special != 0) {
        model->format |= 0x80;
    }
    return model;
}

void Fragment_ProcessGeoLayoutList(S1_MemoryBlock* arg0, S1_arg1_func_80019420* arg1) {
    while (arg1->unk_00) {
        if (arg1->unk_00 == 3) {
            arg1->unk_04 = process_geo_layout(arg0, arg1->unk_04);
        }

        arg1++;
    }
}

/* Loader thread request kind 1: loads model file message->id from the model archive into the request's
 * buffer and processes its geo layout. Stores the result in message->data. */
void SceneLoader_LoadModel(SceneWorkerMessageLoad *message) {
    s32 fragment;
    s32 buffer;
    S1_MemoryBlock *pool;
    s32 used;

    buffer = message->buffer;
    pool = (S1_MemoryBlock *)MainPool_InitState(message->destination, message->size);
    fragment = BinArchive_LoadFileToPool((s32)pool, 0, ((unk_D_80126530 *)&D_80126530)->unk_9E8, message->id,
                             ((unk_D_80126530 *)&D_80126530)->unk_9FC, 0xF000);
    if (fragment != 0) {
        message->data = Fragment_ProcessGeoLayout(pool, fragment, message->adjustment, buffer, message->variant);
    } else {
        message->data = NULL;
    }
    used = pool->size;
    message->size = (used + 1039) & ~0x3FF;
    MainPool_FinalizeAllocation(pool);
}

void PokeIcon_LoadResourceList(SceneWorkerMessageLoad *message) {
    s32 fragment;
    S1_MemoryBlock *pool;
    s32 count = 0;
    S1_arg1_func_80019420 **output = message->data;
    s16 *ids;
    pool = (S1_MemoryBlock *)MainPool_InitState(message->destination, message->size);
    ids = (s16 *)message->source;
    while (*ids != -1) {
        fragment = BinArchive_LoadFileToPool((s32)pool, 0, ((unk_D_80126530 *)&D_80126530)->unk_9F4, *ids,
                                 ((unk_D_80126530 *)&D_80126530)->unk_9FC, 0xF000);
        if (fragment == 0) {
            break;
        }
        output[count] = (S1_arg1_func_80019420 *)(fragment + 0x20);
        Fragment_ProcessGeoLayoutList(pool, (S1_arg1_func_80019420 *)(fragment + 0x20));
        ids++;
        count++;
    }
    output[count] = NULL;
    message->size = pool->size + 0x10;
}

/* mkdraft:SceneLoader_LoadAnimation begin */

// Fragment structure reached through the offset in fragment[0]; its words at
// +0xC..+0x18 are fragment-relative offsets that are converted to addresses
// after BinArchive_LoadFileToPool returns the fragment.

/* Loader thread request kind 4: DMAs animation record message->id from the animation archive, then loads
 * and decompresses its curves into the request's animation buffer. */
void SceneLoader_LoadAnimation(void *arg0)
{
    unk_func_80041430 *base;
    unk_func_80041430_entry *table;
    u8 *temp;
    S1_MemoryBlock *pool;
    u8 *record;
    unk_func_8004186C *result;
    unk_func_80041430 *aligned;
    unk_func_80041430 *node;
    s32 *fragment;
    s32 count;
    s32 size;
    s32 used;
    // SceneLoader_ThreadMain receives an OSMesg and passes it through this void*
    // parameter; name the SceneWorkerMessageLoad layout for the field accesses.
    SceneWorkerMessageLoad *message = (SceneWorkerMessageLoad *)arg0;

    base = (unk_func_80041430 *)D_80126F1C;
    table = &base->unk_10[message->id];
    pool = (S1_MemoryBlock *)MainPool_InitState(message->destination, message->size);
    result = NULL;
    temp = Util_Malloc(47);
    if (temp != NULL) {
        record = (u8 *)(base->unk_04 + table->unk_00);
        aligned = (unk_func_80041430 *)(((u32)temp + 0xF) & ~0xF);
        Dma_ReadRomChunks((u8 *)aligned, record, record + 0x20, 0);
        count = aligned->unk_0C;
        Util_Free(temp);
        size = count << 4;
        node = (unk_func_80041430 *)MainPool_AllocAligned(pool, size + 0x10, 0x10);
        if (node != NULL) {
            Dma_ReadRomChunks((u8 *)node, record, record + size + 0x10, 0);
            node->unk_04 = (u32)record;
            node->unk_00 |= 2;
            node->unk_00 |= 4;
            fragment = (s32 *)BinArchive_LoadFileToPool((s32)pool, 0, (s32)node, message->buffer,
                                            D_80126F2C, 0xF000);
            if (fragment != NULL) {
                result = (unk_func_8004186C *)((u8 *)fragment + fragment[0]);
                result->unk_0C = (s32)fragment + result->unk_0C;
                result->unk_10 = (s32)fragment + result->unk_10;
                result->unk_14 = (s32)fragment + result->unk_14;
                result->unk_18 = (s32)fragment + result->unk_18;
            }
        }
    }
    if (result != 0) {
        message->data = result;
    } else {
        message->data = NULL;
    }
    used = pool->size;
    message->size = (used + 1055) & ~0x3FF;
    MainPool_FinalizeAllocation(pool);
}
/* mkdraft:SceneLoader_LoadAnimation end */

/* Loader thread request kind 8: loads file `id` of the image archive (D_80126F28) through its 0xF000-byte
 * buffer into the request's destination; sets data, or NULL.
 * Unreachable in US: kind-8 image requests are only queued by SceneLoader_RequestImageLoad, which has no static callers. */
void SceneLoader_LoadImage(void *arg0) {
    s32 temp_v0;

    temp_v0 = BinArchive_LoadFileToPool(0, (s32)((SceneWorkerMessageLoad *)arg0)->destination,
                            ((unk_D_80126530 *)&D_80126530)->unk_9F8,
                            ((SceneWorkerMessageLoad *)arg0)->id,
                            ((unk_D_80126530 *)&D_80126530)->unk_9FC, 0xF000);
    if (temp_v0 != 0) {
        ((SceneWorkerMessageLoad *)arg0)->data = (void *)temp_v0;
        return;
    }
    ((SceneWorkerMessageLoad *)arg0)->data = NULL;
}

/* Asset loader thread: receives load requests on D_80126F00, runs the handler for the request kind
 * (1 model, 2 resource list, 4 animation, 8 image) and replies on the request's queue. */
void SceneLoader_ThreadMain(void *arg0) {
    OSMesg msg;
    OSMesgQueue *queue;
    queue = &D_80126F00;
    __osSetFpcCsr(0x1000C01);
    for (;;) {
        osRecvMesg(queue, &msg, 1);
        switch (((SceneWorkerMessageLoad *)msg)->kind) {
        case 1: SceneLoader_LoadModel(msg); break;
        case 2: PokeIcon_LoadResourceList(msg); break;
        case 4: SceneLoader_LoadAnimation(msg); break;
        case 8: SceneLoader_LoadImage(msg); break;
        }
        if (((SceneWorkerMessageLoad *)msg)->reply != NULL) {
            osSendMesg(((SceneWorkerMessageLoad *)msg)->reply, msg, 1);
        }
    }
}

/* Creates the asset loader request queue and starts SceneLoader_ThreadMain at priority 10. */
void SceneLoader_StartThread(void) {
    osCreateMesgQueue(&D_80126F00, &D_80126EE0, 8);
    osCreateThread(&D_80126530, 7, SceneLoader_ThreadMain, NULL, &D_80126EE0, 0xA);
    osStartThread(&D_80126530);
}

void PokeIcon_InitLoadContext(SceneLoadContext *context, s32 flags, s32 modelBufferSize) {
    context->flags = flags;
    context->pending = 0;
    context->variant = 0;
    context->bufferCount = 0;
    context->loadedModel = NULL;
    context->modelBuffers[0] = NULL;
    context->modelBuffers[1] = NULL;
    context->backgroundBuffer = NULL;
    context->animationBuffers[0] = NULL;
    context->animationBuffers[1] = NULL;
    context->modelBufferSize = modelBufferSize;
    context->animationBufferSizes[0] = 0;
    context->animationBufferSizes[1] = 0;
    context->colorAdjust.raw = 0;
    context->unk_4C = 0;
    osCreateMesgQueue(&context->queues[0].queue, context->queues[0].messages, 2);
    osCreateMesgQueue(&context->queues[1].queue, context->queues[1].messages, 2);
    osCreateMesgQueue(&context->queues[2].queue, context->queues[2].messages, 2);
    osCreateMesgQueue(&context->queues[3].queue, context->queues[3].messages, 2);
}

SceneLoadContext *PokeIcon_AllocLoadContext(u32 flags) {
    SceneLoadContext *context = (SceneLoadContext *)main_pool_alloc(sizeof(SceneLoadContext), 1);
    s32 doubleBuffered;
    if (context != NULL) {
        PokeIcon_InitLoadContext(context, flags, 0x26000);
        if (flags & 1) {
            context->modelBuffers[0] = (void *)main_pool_alloc(0x26000, 1);
            if (flags & 4) {
                context->modelBuffers[1] = (void *)main_pool_alloc(0x26000, 1);
            }
        }
        if (flags & 2) {
            context->backgroundBuffer = (void *)main_pool_alloc(0x18000, 1);
        }
        if (flags & 0x10) {
            doubleBuffered = flags & 4;
            context->imageBuffers[0] = (void *)main_pool_alloc(0x25C00, 1);
            if (doubleBuffered) {
                context->imageBuffers[1] = (void *)main_pool_alloc(0x25C00, 1);
            }
        }
    }
    return context;
}

SceneLoadContext *PokeIcon_AllocSpecialModelContext(u16 modelId) {
    SceneLoadContext *context = NULL;
    s32 capacity = 0;
    switch (modelId) {
    case 0xFC:
        capacity = 0xF000;
        break;
    case 0x118:
        capacity = 0x4C00;
        break;
    }
    if (capacity != 0) {
        context = (SceneLoadContext *)main_pool_alloc(sizeof(SceneLoadContext), 1);
    }
    if (context != NULL) {
        PokeIcon_InitLoadContext(context, 1, capacity);
        context->bufferCount = 1;
        context->modelBuffers[0] = (void *)main_pool_alloc(capacity, 1);
    }
    return context;
}

void PokeIcon_InitResourceArchives(void) {
    ((unk_D_80126530 *)&D_80126530)->unk_9E8 = BinArchive_Open(RomTable_GetArchiveAddress(6), 0, 1, 1);
    ((unk_D_80126530 *)&D_80126530)->unk_9F4 = BinArchive_Open(RomTable_GetArchiveAddress(5), 0, 1, 1);
    ((unk_D_80126530 *)&D_80126530)->unk_9EC = BinArchive_Open(RomTable_GetArchiveAddress(7), 0, 1, 1);
    ((unk_D_80126530 *)&D_80126530)->unk_9F0 = BinArchive_Open(RomTable_GetArchiveAddress(14), 0, 1, 1);
    ((unk_D_80126530 *)&D_80126530)->unk_9F8 = 0;
    ((unk_D_80126530 *)&D_80126530)->unk_9FC = main_pool_alloc(0xF000, 1);
    Fragment_Load(((((u32)D_81000000 & 0x0FF00000) >> 20) - 0x10), fragment26_ROM_START, fragment27_ROM_START);
}

/* Opens ROM archive 8 as the loader's image archive (used by request kind 8) and allocates its
 * 0xF000-byte file buffer.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
void SceneLoader_OpenImageArchive(void) {
    D_80126F28 = BinArchive_Open(RomTable_GetArchiveAddress(8), 0, 1, 1);
    D_80126F2C = main_pool_alloc(0xF000, 1);
}

/* Returns 1 if pointer `arg0` points at an entry of the -1-terminated species list D_8009F428
 * (Charmander line, Magmar, Moltres, Koffing, Weezing, Ponyta, Rapidash, Articuno, Vaporeon, Gastly).
 * Compares addresses, not species values. Called by SceneLoader_RequestModelLoad.
 * pj64 (Dec 20 hunt on a382167): hit in Gym Leader Castle, Gold/Crystal trade evolution, and Debug Creating Icon. */
s32 SceneLoader_IsEffectSpecies(s16 *arg0) {
    s16 *ptr = D_8009F428;
    s32 result = 0;
    while (*ptr != -1) {
        if (ptr == arg0) {
            result = 1;
        }
        ptr++;
    }
    return result;
}

/*
 * Calls SceneLoader_RequestModelLoad with arg3 = 0 to queue a resource load for id arg1 in the SceneLoadContext arg0.
 * Called by func_800429D8 (same file), and by fragments: demo_scenes (func_82900C40, func_8290A358),
 * move_relearner_scene (func_833019CC, func_83301C60), prize_pokemon_award (func_83400B98),
 * battle_engine (BattleScene_Init), golbat_game (func_86107A20), minigame_select (func_87E05CE4, func_87E14480),
 * and debug_ogawanoyu (func_8FA00724).
 */
void func_80041FA0(SceneLoadContext *arg0, u16 arg1, Func80041FA0State arg2) {
    SceneLoader_RequestModelLoad(arg0, arg1, arg2, 0);
}

/* mkdraft:SceneLoader_RequestModelLoad begin */

/* Queues a kind 1 request to the loader thread to load 3D model arg1 into the context's free model
 * buffer. When arg3 (shiny) is set, the model gets the color variant from SpeciesTable_GetShinyModelVariant;
 * callers pass Pokemon_IsShinyDvs. Used by the battle engine, model previews and icons. Returns 1 if sent. */
s32 SceneLoader_RequestModelLoad(SceneLoadContext *arg0, u16 arg1, Func80041FA0State arg2, s32 arg3) {
    s32 result = 0;
    SceneLoadResult *msg;
    s32 slot;

    if (arg0->bufferCount != 0 && arg1 != 0xFC && ((s32)arg1) != 0x118) {
        return 0;
    }
    if ((arg0->flags & 1) && !(arg0->pending & 1)) {
        msg = Util_Malloc(0x20);
        if (msg != NULL) {
            slot = arg0->variant;
            if (arg0->flags & 4) {
                slot ^= 1;
            }
            msg->kind = 1;
            msg->id = ((s32)arg1);
            msg->buffer = slot;
            if (arg3 != 0) {
                msg->variant = SpeciesTable_GetShinyModelVariant(((s32)arg1));
            } else {
                msg->variant = 0;
            }
            msg->reply = &arg0->queues[0].queue;
            msg->data = NULL;
            msg->source = 0;
            msg->destination = arg0->modelBuffers[slot];
            msg->size = arg0->modelBufferSize;
            switch (msg->variant) {
            case 1:
                msg->adjustment.raw = 0;
                break;
            case 2:
                *(Result_8004B9E0 *)&msg->adjustment = SpeciesTable_GetShinyColorAdjustment(((s32)arg1));
                break;
            default:
                *(Func80041FA0State *)&msg->adjustment = arg2;
                break;
            }
            if (arg0->loadedModel != NULL &&
                *(u16 *)arg0->loadedModel == ((s32)arg1) &&
                arg0->colorAdjust.raw == msg->adjustment.raw &&
                arg0->unk_4C == msg->variant &&
                SceneLoader_IsEffectSpecies((s16 *)(u32)((s32)arg1)) == 0) {
                osSendMesg(msg->reply, (OSMesg)msg, 1);
            } else {
                arg0->animationBuffers[slot] = NULL;
                arg0->animationBufferSizes[slot] = 0;
                osSendMesg(&D_80126F00, (OSMesg)msg, 1);
            }
            arg0->pending |= 1;
            result = 1;
        }
    }
    return result;
}
/* mkdraft:SceneLoader_RequestModelLoad end */

/* Queues a kind 2 request to load the -1-terminated resource id list arg1 from ROM archive 5 (move effect
 * resources) into the context's resource buffer, writing the loaded entries to arg2. Returns 1 if sent. */
s32 SceneLoader_RequestResourceListLoad(SceneLoadContext *arg0, s32 arg1, s32 arg2) {
    s32 result = 0;
    u8 *msg;
    if ((arg0->flags & 2) != 0) {
        if ((arg0->pending & 2) == 0) {
            msg = Util_Malloc(0x20);
            if (msg != NULL) {
                *(s16 *)(msg + 0) = 2;
                *(s16 *)(msg + 2) = 0;
                *(s16 *)(msg + 4) = 0;
                msg[6] = 0;
                *(void **)(msg + 8) = &arg0->queues[1];
                *(s32 *)(msg + 0xC) = arg2;
                *(s32 *)(msg + 0x10) = arg1;
                *(void **)(msg + 0x14) = arg0->backgroundBuffer;
                *(s32 *)(msg + 0x18) = 0x18000;
                osSendMesg(&D_80126F00, (OSMesg)msg, 1);
                arg0->pending |= 2;
                result = 1;
            }
        }
    }
    return result;
}

/* Queues a kind 4 request to load animation arg2 into the context's animation buffer arg1 (0 or 1).
 * Returns 1 if the request was sent. */
s32 SceneLoader_RequestAnimationLoad(SceneLoadContext *arg0, s32 arg1, u16 arg2, u16 arg3) {
    s32 result = 0;
    u8 *msg;
    if ((arg0->flags & 1) && !(arg0->pending & 4) && arg1 < 2 && arg0->animationBuffers[arg1]) {
        msg = Util_Malloc(0x20);
        if (msg != NULL) {
            *(u16 *)(msg + 0) = 4;
            *(u16 *)(msg + 2) = arg2;
            *(u16 *)(msg + 4) = arg3;
            msg[6] = 0;
            *(void **)(msg + 8) = &arg0->queues[2];
            *(s32 *)(msg + 0xC) = 0;
            *(s32 *)(msg + 0x10) = 0;
            *(void **)(msg + 0x14) = arg0->animationBuffers[arg1];
            *(s32 *)(msg + 0x18) = arg0->animationBufferSizes[arg1];
            osSendMesg(&D_80126F00, msg, 1);
            arg0->pending |= 4;
            result = 1;
        }
    }
    return result;
}

/* Queues a kind 8 request to load image arg1 from the image archive into the context's free 0x25C00-byte
 * image buffer. Returns 1 if the request was sent.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
s32 SceneLoader_RequestImageLoad(SceneLoadContext *arg0, s32 arg1) {
    s32 result = 0;
    u8 *msg;
    s32 index;
    u32 base;
    if ((arg0->flags & 0x10) && !(arg0->pending & 8)) {
        msg = Util_Malloc(0x20);
        if (msg != NULL) {
            index = arg0->variant;
            if (arg0->flags & 4) { index ^= 1; }
            *(u16 *)(msg + 0) = 8;
            *(u16 *)(msg + 2) = arg1;
            *(u16 *)(msg + 4) = index;
            msg[6] = 0;
            base = (u32)&arg0->queues[3];
            *(void **)(msg + 8) = (void *)base;
            *(s32 *)(msg + 0xC) = 0;
            *(s32 *)(msg + 0x10) = 0;
            *(void **)(msg + 0x14) = arg0->imageBuffers[index];
            *(s32 *)(msg + 0x18) = 0x25C00;
            osSendMesg(&D_80126F00, msg, 1);
            arg0->pending |= 8;
            result = 1;
        }
    }
    return result;
}

u32 Model_FindLowestTextureAddress(SceneTextureModel *model) {
    u32 result = 0;
    s32 count;
    u32 minimum;
    s32 i;
    SceneTextureData *entry;
    if (model->node.unk_00 == 14) {
        count = model->textureCount;
        minimum = 0xFFFFFFFF;
        for (i = 0; i < count; i++) {
            entry = &model->textures[i];
            if (entry->texture != NULL) {
                if ((u32)entry->texture < minimum) {
                    minimum = (u32)entry->texture;
                }
            }
        }
        if (minimum != 0xFFFFFFFF) {
            result = minimum;
        }
    }
    return result;
}

s32 PokeIcon_ApplyResourceLoadResult(SceneLoadContext *context, SceneLoadResult *message) {
    s32 result = 0;
    switch (message->kind) {
    case 1:
        context->pending &= ~1;
        if (message->data != NULL) {
            s32 buffer;
            buffer = message->buffer;
            if (context->flags & 4) {
                context->variant ^= 1;
            }
            context->loadedModel = message->data;
            context->modelSize = message->size;
            context->colorAdjust = message->adjustment;
            context->unk_4C = message->variant;
            if (message->variant == 1) {
                u32 address;
                address = Model_FindLowestTextureAddress(((SceneProcessedModel *)context->loadedModel)->geometry[0]);
                if (address != 0) {
                    BinArchive_LoadFileToPool(0, address, ((unk_D_80126530 *)&D_80126530)->unk_9F0, message->id,
                                  ((unk_D_80126530 *)&D_80126530)->unk_9FC, 0xF000);
                }
            }
            context->animationBuffers[buffer] = (u8 *)context->modelBuffers[buffer] + context->modelSize;
            if ((u32)context->animationBuffers[buffer] < (u32)context->modelBuffers[buffer] + context->modelBufferSize) {
                context->animationBufferSizes[buffer] = context->modelBufferSize - context->modelSize;
                result = 1;
                break;
            } else {
                context->animationBuffers[buffer] = NULL;
                context->animationBufferSizes[buffer] = 0;
            }
        }
        result = 1;
        break;
    case 2:
        context->pending &= ~2;
        context->loadedBackground = message->data;
        context->backgroundSize = message->size;
        result = 1;
        break;
    case 4:
        context->pending &= ~4;
        if (message->data != NULL) {
            context->loadedCurve = message->data;
            context->curveSize = message->size;
        }
        result = 1;
        break;
    case 8:
        context->pending &= ~8;
        if (message->data != NULL) {
            if (context->flags & 4) {
                context->variant ^= 1;
            }
            context->unknown44 = (u32)message->data;
        }
        result = 1;
        break;
    }
    Util_Free(message);
    return result;
}

/* Applies a finished model load (kind 1) to the context if one has arrived. Returns its result, or 0. */
s32 SceneLoader_PollModelLoad(SceneLoadContext *arg0) {
    void *sp1C;
    s32 sp18 = 0;

    if (osRecvMesg(&arg0->queues[0].queue, &sp1C, 0) != -1) {
        sp18 = PokeIcon_ApplyResourceLoadResult(arg0, sp1C);
    }
    return sp18;
}

/* Applies a finished resource list load (kind 2) to the context if one has arrived. Returns its result,
 * or 0. */
s32 SceneLoader_PollResourceListLoad(SceneLoadContext *arg0) {
    void *sp1C;
    s32 sp18 = 0;

    if (osRecvMesg(&arg0->queues[1].queue, &sp1C, 0) != -1) {
        sp18 = PokeIcon_ApplyResourceLoadResult(arg0, sp1C);
    }
    return sp18;
}

/* Non-blocking check of the context's animation queue (queues[2]); applies the result with
 * PokeIcon_ApplyResourceLoadResult and returns it, or 0 when nothing has arrived.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
s32 SceneLoader_PollAnimationLoad(SceneLoadContext *arg0) {
    void *sp1C;
    s32 sp18 = 0;

    if (osRecvMesg(&arg0->queues[2].queue, &sp1C, 0) != -1) {
        sp18 = PokeIcon_ApplyResourceLoadResult(arg0, sp1C);
    }
    return sp18;
}

/* Non-blocking check of the context's image queue (queues[3]); applies the result with
 * PokeIcon_ApplyResourceLoadResult and returns it, or 0 when nothing has arrived.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
s32 SceneLoader_PollImageLoad(SceneLoadContext *arg0) {
    void *sp1C;
    s32 sp18 = 0;

    if (osRecvMesg(&arg0->queues[3].queue, &sp1C, 0) != -1) {
        sp18 = PokeIcon_ApplyResourceLoadResult(arg0, sp1C);
    }
    return sp18;
}

/* Blocks until the pending model load (kind 1) finishes and applies it to the context. */
void SceneLoader_WaitModelLoad(SceneLoadContext *arg0) {
    void *sp1C;

    osRecvMesg(&arg0->queues[0].queue, &sp1C, 1);
    PokeIcon_ApplyResourceLoadResult(arg0, sp1C);
}

void PokeIcon_WaitBackgroundLoad(SceneLoadContext *arg0) {
    void *sp1C;

    osRecvMesg(&arg0->queues[1].queue, &sp1C, 1);
    PokeIcon_ApplyResourceLoadResult(arg0, sp1C);
}

/* Blocks until the pending animation load finishes and applies it to the context. */
void SceneLoader_WaitAnimationLoad(SceneLoadContext *arg0) {
    void *sp1C;

    osRecvMesg(&arg0->queues[2].queue, &sp1C, 1);
    PokeIcon_ApplyResourceLoadResult(arg0, sp1C);
}

/* Blocks on the context's image queue (queues[3]) and applies the result with
 * PokeIcon_ApplyResourceLoadResult.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
void SceneLoader_WaitImageLoad(SceneLoadContext *arg0) {
    void *sp1C;

    osRecvMesg(&arg0->queues[3].queue, &sp1C, 1);
    PokeIcon_ApplyResourceLoadResult(arg0, sp1C);
}

extern s32 SceneLoader_GetModelBufferIndex(u8 *arg0);
/*
 * Queues resource arg1 for SceneLoadContext arg0 through func_80041FA0, calls SceneLoader_WaitModelLoad on the
 * context, and returns the bank pointer computed afterwards.
 * No caller found in code or data statically.
 */
u8 *func_800429D8(SceneLoadContext *arg0, s32 arg1) {
    u8 *bank;
    Func80041FA0State state;
    SceneLoadContext *resource;
    s32 format;
    u16 id;

    resource = arg0;
    id = arg1;
    state.word = 0;
    if (!arg0) {} // FAKE
    func_80041FA0(resource, id, state);
    SceneLoader_WaitModelLoad(resource);
    bank = (u8 *)resource->loadedModel;
    if (bank != NULL && bank[4] > 0) {
        format = SceneLoader_GetModelBufferIndex(bank);
        if (format >= 0) {
            SceneLoader_RequestAnimationLoad(resource, format, id, 0);
            SceneLoader_WaitAnimationLoad(resource);
        }
    }
    return (u8 *)bank;
}

/*
 * Stub that ignores arg0 and returns 0. No caller found in code or data statically.
 */
s32 func_80042A64(s32 arg0) { return 0; }

S1_arg1_func_80019420 *BattleAnim_LoadResourceTable(s32 arg0) {
    s32 sp24;
    S1_arg1_func_80019420 *sp20;
    S1_MemoryBlock *sp1C;
    sp20 = NULL;
    sp24 = (s32)BinArchive_GetFile(D_80126F24, arg0);
    if (sp24 != 0) {
        sp1C = MainPool_AllocState(main_pool_get_available(), 0);
        sp20 = (S1_arg1_func_80019420 *)(sp24 + 0x20);
        Fragment_ProcessGeoLayoutList(sp1C, sp20);
        MainPool_FinalizeAllocation(sp1C);
    }
    return sp20;
}

/* Returns the low nibble of byte 2 of loaded model `arg0` (-1 for NULL): the model buffer it was loaded
 * into. Callers pass it as the animation buffer index (0 or 1) to SceneLoader_RequestAnimationLoad. */
s32 SceneLoader_GetModelBufferIndex(u8 *arg0) { s32 result = -1; if (arg0 != NULL) result = arg0[2] & 0xF; return result; }

