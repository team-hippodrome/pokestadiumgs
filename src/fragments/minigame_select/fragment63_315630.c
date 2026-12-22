#include "global.h"
#include "fragment63.h"
#include "3A00.h"
#include "3D630.h"
#include "3FBE0.h"
#include "40600.h"
#include "3280.h"
#include "4CC20.h"
#include "fragment64_shared.h"

// The effect's update: counts its frames and runs its own update (record 0x94).
void func_87E11CC0(void) {
    s32 (*temp_v1)();
    void *temp_v0;

    temp_v0 = (*(void **)((u8 *)(D_87F119DC) + (0x38)));
    temp_v1 = (*(s32 (**)())((u8 *)(temp_v0) + (0x94)));
    (*(s32 *)((u8 *)(temp_v0) + (0x8C))) = (s32) ((*(s32 *)((u8 *)(temp_v0) + (0x8C))) + 1);
    if (temp_v1 != NULL) {
        temp_v1();
    }

}

void func_87E11D00(s32 arg0, s32 arg1) {
    S1_unk_D_86002F58_004_000 *context;
    void *temp_v0;
    u8 *model;
    s32 index;

    if (arg0 != 5) {
        return;
    }

    context = D_8009491C;
    temp_v0 = context->unk_000.unk_14;
    model = *(u8 **)((u8 *)temp_v0 + 0x90);

    gDPPipeSync(D_800D0510++);
    gDPSetCombine(D_800D0510++, 0xFCFFD3FF, 0xFFFCFE38);
    gDPSetEnvColor(D_800D0510++, 0, 0, 0, context->materialAlpha);
    index = *(u32 *)((u8 *)temp_v0 + 0x8C) % 7;
    gSPSegment(D_800D0510++, 0xF, Texture_GetData((u8 *)ResourceManager_GetTexture(352, D_87E1AB14[index])));
    gSPDisplayList(D_800D0510++, *(void **)(model + 0x14));
    GeoRender_ApplyMaterialState();
}

extern void func_87E11E48(s32 *, s32, s32);


void func_87E11E18(s32 arg0, s32 arg1) {
    func_87E11E48(&D_80126420, arg0, arg1);
}

// Allocator state layout and interface.
//@src/3A00.c
extern s32 func_87F08E3C(void *, s32);

// Sets up a pool of count effect models (D_87E1AAE0) sharing one quad list; each slot gets a record.
void func_87E11E48(s32 *arg0, s32 arg1, s32 arg2) {
    unk_func_87E11E48_item *items;
    unk_func_87E11E48_record *records;
    u8 *pool;
    s32 i;

    ResourceManager_LoadTextureFile(352);
    pool = MainPool_AllocState(main_pool_get_available(), 0);
    items = (unk_func_87E11E48_item *)MainPool_AllocAligned((MainPoolState *)pool, arg2 * sizeof(unk_func_87E11E48_item), 4);
    records = (unk_func_87E11E48_record *)MainPool_AllocAligned((MainPoolState *)pool, arg2 * sizeof(unk_func_87E11E48_record), 4);
    *(s32 *)((u8 *)arg1 + 0x18) = (s32)process_geo_layout((S1_MemoryBlock *)pool, D_87E1AAE0);
    MainPool_FinalizeAllocation((S1_MemoryBlock *)pool);
    *(s32 *)((u8 *)arg1 + 0x14) = func_87F08E3C((void *)ResourceManager_GetTexture(352, D_87E1AB14[0]), 0x0F000000);
    func_87F0252C(arg0, (void *)arg1, items, arg2);
    for (i = 0; i < arg2; i++) {
        items[i].unk_38 = &records[i];
        records[i].unk_8C = 0;
        records[i].unk_90 = (u8 *)arg1;
        records[i].unk_94 = 0;
        records[i].unk_00 = 0;
    }
}

extern void *func_87F025B8(void *, void *);
// Takes an effect from the pool: its model, its update and its player.
void *func_87E12070(void *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;
    void *temp_a0;
    temp_v0 = func_87F025B8(arg0, func_87E11CC0);
    if (temp_v0 != NULL) {
        temp_a0 = (u8 *)temp_v0 + 0x24;
        ModelRenderer_ClearDisplayObject(temp_a0);
        Model_InitDisplayObject(temp_a0, 0, -1, *(s32 *)((u8 *)arg0 + 0x18));
        *(u8 *)((u8 *)temp_v0 + 0x26) |= 8;
        temp_a0 = *(void **)((u8 *)temp_v0 + 0x38);
        *(s32 *)((u8 *)temp_a0 + 0x94) = arg1;
        *(s32 *)temp_a0 = arg2;
    }

    return temp_v0;
}

extern void func_87F0277C(void);
void func_87E120F8(void) {
    func_87F0277C();
}
