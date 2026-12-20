#include "global.h"
#include "fragment52.h"
#include "38A00.h"
#include "3D630.h"
#include "3FBE0.h"
#include "40600.h"
#include "3280.h"
#include "3A00.h"
#include "4CC20.h"


extern u8 D_86409800[], D_86409C70[];
extern Gfx* func_87F08E3C(void*, s32);
extern void func_87F0252C(void*, F52Group*, F52Item*, s32);
extern void func_87F026E8(F52Group*, F52Item*);
void func_86407AA0(void) {
    void* pool;
    pool = MainPool_AllocState(main_pool_get_available(), 0);
    ((F52State *)D_86416C00)->graph = process_geo_layout(pool, D_86409800);
    MainPool_FinalizeAllocation(pool);
    ResourceManager_LoadTextureFile(0x157);
    ResourceManager_LoadTextureFile(0x133);
    ((F52State *)D_86416C00)->displayList = func_87F08E3C(ResourceManager_GetTexture(0x133, 0), 0x0F000000);
    func_87F0252C(D_86409C70, &((F52State *)D_86416C00)->group, ((F52State *)D_86416C00)->items, 4);
}

void func_86407B54(void) {
    s32 i;
    F52Item* item;
    item = ((F52State *)D_86416C00)->items;
    i = 0;
    while (i < ((F52State *)D_86416C00)->group.count) {
        func_87F026E8(&((F52State *)D_86416C00)->group, item);
        item++;
        i++;
    }
}

void func_86407BF0(s32 kind, s32 unused) {
    if (kind == 5) {
        gDPPipeSync(D_800D0510++);
        gDPSetEnvColor(D_800D0510++, 0, 0, 0, 0x80);
        gDPSetCombineLERP(D_800D0510++, 0, 0, 0, ENVIRONMENT, ENVIRONMENT, 0, TEXEL0, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        { Gfx* segment = D_800D0510++;
        segment->words.w0 = 0xDB06003C;
        segment->words.w1 = (u32)Texture_GetData(ResourceManager_GetTexture(0x133, 0)); }
        gSPDisplayList(D_800D0510++, ((F52State *)D_86416C00)->displayList);
        GeoRender_ApplyMaterialState();
    }
}

// The shadow beneath a player's slot (func_86407D58): follows the slot (the model's callback data) on the floor.
void func_86407CE0(s32 kind, F52Node* node) {
    F52Item* item;
    F52RelatedState* relation;
    f32 first;
    f32 second;
    item = node->source;
    relation = item->related;
    if (kind == 2) {
        node->position[0] = item->position[0];
        node->position[1] = 0.0f;
        node->position[2] = item->position[2];
        node->angle = item->angles[2];
        if (relation->state20 > 0) {
            first = 2.534400225f;
            node->scale[2] = first;
            node->scale[1] = first;
            node->scale[0] = first;
        } else {
            first = 2.534400225f;
            second = 5.28f;
            node->scale[0] = first;
            node->scale[2] = second;
            node->scale[1] = second;
        }
    }
}

extern F52Item* func_87F025B8(F52Group*, void*);

void func_86407D58(void* argument) {
    F52Item* item;
    /* Keep these statements grouped: their line relationship affects IDO scheduling. */
    item = func_87F025B8(&((F52State *)D_86416C00)->group, 0); if (item != 0) { GeoNode_SetCallback((u8*)item + 0x24, func_86407CE0, argument); ModelRenderer_ClearDisplayObject((u8*)item + 0x24);
        Model_InitDisplayObject((u8*)item + 0x24, 0, -1, ((F52State *)D_86416C00)->graph);
        item->scale[0] = 2.534400225f;
        item->scale[1] = item->scale[2] = 5.28f;
        item->angles[1] = -DEG_TO_BINANG(90);
    }
}

