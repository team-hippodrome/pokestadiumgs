#include "global.h"
#include "fragment50.h"
#include "fragments/minigame_shared_library/fragment64.h"
#include "36300.h"
#include "3EA20.h"
#include "4CC20.h"
#include "3280.h"
#include "3A00.h"


#include "fragment64_shared.h"
extern void ModelRenderer_ClearDisplayObject(void *);
extern void Model_InitDisplayObject(u8 *, s16, s16, void *);
extern s32 ModelAnim_SetAnimation(void *, s32);
extern u8 *func_87F025B8(void *, void (*)(void));
extern void func_87F02684(void *);

extern void func_87F0252C(void *, void *, void *, s32);

void SceneModels_SelectAlternateAnimation(void) {
    switch (D_8620E198->unk_E8) {
    case 1: break;
    case 2:
        if (D_87F119DC->unk_64 == 0) {
            ModelRenderer_ClearDisplayObject(((u8 *)D_87F119DC) + 36);
            Model_InitDisplayObject(((u8 *)D_87F119DC) + 36, 0, -1, (*(SceneModelResources *)(((u8 *)D_8620E198) + 332))[((s32)D_87F119DC->unk_20)][1]);
            if (Math_NextLcg() % 5 == 0) {
                ModelAnim_SetAnimation(((u8 *)D_87F119DC) + 36, 4);
                ModelAnim_SetFrame(((u8 *)D_87F119DC) + 36, 7);
            } else {
                ModelAnim_SetAnimation(((u8 *)D_87F119DC) + 36, 3);
                ModelAnim_SetFrame(((u8 *)D_87F119DC) + 36, 7);
            }
        }
        break;
    }
}

void func_8620736C(void) {
    func_87F02684(((u8 *)D_8620E198) + 0x728C8);
}

void func_8620739C(void) {
    func_87F0277C(((u8 *)D_8620E198) + 0x728C8);
}

void SceneModels_CreatePairs(void) {
    s32 index;
    u8 *item;
    for (index = 0; index < 4; index++) {
        item = func_87F025B8(((u8 *)D_8620E198) + 469192, SceneModels_SelectAlternateAnimation);
        if (item != 0) {
            ModelRenderer_ClearDisplayObject(item + 36);
            Model_InitDisplayObject(item + 36, 0, -1, (*(SceneModelResources *)(((u8 *)D_8620E198) + 332))[index][0]);
            ModelAnim_SetAnimation(item + 36, 0);
            ModelAnim_SetFrame(item + 36, Math_NextLcg() % (*(u16 *)(*(u8 **)(item + 104) + 10) + 1));
            func_87F06430((f32 *)(item + 72), index);
            *(f32 *)(item + 92) = 0.08f;
            *(f32 *)(item + 88) = 0.08f;
            *(f32 *)(item + 84) = 0.08f;
            *(f32 *)(item + 76) -= 7.0f;
            *(s32 *)(item + 32) = index;
        }
        item = func_87F025B8(((u8 *)D_8620E198) + 469192, 0);
        if (item != 0) {
            ModelRenderer_ClearDisplayObject(item + 36);
            Model_InitDisplayObject(item + 36, 0, -1, D_8620E198->unk_16C);
            func_87F06430((f32 *)(item + 72), index);
            *(f32 *)(item + 92) = 0.125f;
            *(f32 *)(item + 88) = 0.125f;
            *(f32 *)(item + 84) = 0.125f;
            *(f32 *)(item + 72) += 2.5f;
            *(f32 *)(item + 76) -= 23.0f;
        }
    }
}

void func_862075BC(void) {
    s32 handle;
    ModelLibrary_Load(0xB7);
    handle = MainPool_AllocState(main_pool_get_available(), 0);
    *(s32 *)(((u8 *)D_8620E198) + 0x16C) = WidgetTree_RunMessagePanelSilent(handle, 0xB7);
    MainPool_FinalizeAllocation(handle);
    func_87F0252C(D_87F15B70, ((u8 *)D_8620E198) + 0x728C8, ((u8 *)D_8620E198) + 0x728DC, 8);
}
