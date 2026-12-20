#include "global.h"

typedef struct { f32 x, y, z; } AuxPosition3;
#include "fragment50.h"
#include "fragments/minigame_shared_library/fragment64.h"
#include "38A00.h"
#include "3A00.h"
#include "3D630.h"
#include "40600.h"
#include "3280.h"
#include "4CC20.h"
#include "geo.h"


struct S1_GraphNode;
struct S1_MemoryBlock;

extern u32 D_862091F0[];
extern s32 ResourceManager_GetTexture(s32, s32);
extern u8 *Texture_GetData(u8 *);
extern void GeoRender_ApplyMaterialState(void);
extern u8 *func_87F025B8(void *, void (*)(void));
extern void ModelRenderer_ClearDisplayObject(void *);
extern void Model_InitDisplayObject(u8 *, s16, s16, void *);
extern void func_87F024F4(void *, u8 *, s32);

void SceneAux_UpdatePosition(s32 event, S1_unk_D_86002F58_004_000 *node) {
    u32 index;
    if (event == 2) {
        index = ((u32)node->unk_000.unk_14);
        switch (index) {
            case 0:
                *(AuxPosition3 *)&node->unk_024 = *(AuxPosition3 *)(((u8 *)D_8620E198) + 466576);
                break;
            case 1:
                *(AuxPosition3 *)&node->unk_024 = *(AuxPosition3 *)(((u8 *)D_8620E198) + 466560);
                break;
            case 2:
                *(AuxPosition3 *)&node->unk_024 = *(AuxPosition3 *)(((u8 *)D_8620E198) + 466608);
                break;
            case 3:
                *(AuxPosition3 *)&node->unk_024 = *(AuxPosition3 *)(((u8 *)D_8620E198) + 466592);
                break;
        }
        node->unk_024.y += 1.0f;
    }
}

void SceneAux_RenderModel(s32 event, void *node) {
    S1_unk_D_86002F58_004_000 *current;
    if (event == 5) {
        current = D_8009491C;
        gDPPipeSync(D_800D0510++);
        gDPSetCombineLERP(D_800D0510++, 0, 0, 0, TEXEL0, ENVIRONMENT, 0, TEXEL0, 0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        gDPSetEnvColor(D_800D0510++, 0, 0, 0, 150);
        gSPSegment(D_800D0510++, 15, Texture_GetData((u8 *)ResourceManager_GetTexture(434, (*(AuxTextureIds *)(((u8 *)D_8620E198) + 474296))[((u32)current->unk_000.unk_14)])));
        gSPDisplayList(D_800D0510++, ((Gfx *)D_8620E198->unk_73B80));
        GeoRender_ApplyMaterialState();
    }
}

void SceneAux_CreateModels(void) {
    s32 index;
    u8 *item;
    for (index = 0; index < 4; index++) {
        item = func_87F025B8(((u8 *)D_8620E198) + 472380, 0);
        if (item != 0) {
            GeoNode_SetCallback((struct S1_GraphNode *)(item + 36), (AuxGraphCallback)SceneAux_UpdatePosition, item);
            ModelRenderer_ClearDisplayObject(item + 36);
            Model_InitDisplayObject(item + 36, 0, -1, D_8620E198->unk_170);
            *(s32 *)(item + 56) = index;
            *(f32 *)(item + 92) = 9.0f;
            *(f32 *)(item + 88) = 9.0f;
            *(f32 *)(item + 84) = 9.0f;
            *(s16 *)(item + 66) = -14199;
            switch (index) {
                case 0: *(s16 *)(item + 68) = 8192; break;
                case 1: *(s16 *)(item + 68) = 24576; break;
                case 2: *(s16 *)(item + 68) = -8192; break;
                case 3: *(s16 *)(item + 68) = -24576; break;
            }
        }
    }
}

void SceneAux_LoadResources(void) {
    u8 *state;
    state = MainPool_AllocState(main_pool_get_available(), 0);
    D_8620E198->unk_170 = process_geo_layout((struct S1_MemoryBlock *)state, D_862091F0);
    MainPool_FinalizeAllocation((struct S1_MemoryBlock *)state);
    *(s32 *)(((u8 *)D_8620E198) + 473984) = func_87F08DF8((void *)ResourceManager_GetTexture(434, 6), 0.0f, -12.0f, 0x0F000000);
    func_87F024F4(((u8 *)D_8620E198) + 472380, ((u8 *)D_8620E198) + 472400, 4);
    SceneAux_CreateModels();
}
