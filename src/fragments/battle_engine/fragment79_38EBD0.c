#include "global.h"
#include "fragment79.h"
#include "7A50.h"
#include "3FBE0.h"
#include "3280.h"

/* mkdraft:BattleThumbnail_RenderToBuffer begin */
extern void func_80007328(Gfx **, void *);
extern void Geo_RenderRootNode(u8 *);
/* Renders a side's frozen Pokémon portrait into its 32x32 off-screen GfxImage when camera refresh flag 0x10 is set, then clears flag 0x10 and restores the viewport. */
void BattleThumbnail_RenderToBuffer(S1_unk_D_86002F34_00C *arg0, GfxImage *arg1) {
    S1_unk_D_86002F34_00C *sub = (S1_unk_D_86002F34_00C *)arg0->unk_00.unk_0C;
    S1_unk_D_86002F34_00C_018 saved;

    if (sub->unk_00.unk_01 & 0x10) {
        saved = sub->unk_18;
        sub->unk_18.x = 0;
        sub->unk_18.y = 0;
        sub->unk_18.width = 0x20;
        sub->unk_18.height = 0x20;
        GfxImage_SetRenderTarget(&D_800D0510, arg1);
        GfxImage_FillCurrent(&D_800D0510, 0x4A53);
        Geo_RenderRootNode(arg0);
        sub->unk_00.unk_01 &= ~0x10;
        sub->unk_18 = saved;
    }
}
/* mkdraft:BattleThumbnail_RenderToBuffer end */

/* Initializes a side's off-screen thumbnail display object from the active Pokémon's loaded model, shiny/color DVs, animation 0, and frozen portrait frame (unk_668->unk_10). */
void BattleThumbnail_InitActorModel(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    S1_unk_D_86002F58_004_000 *node;
    s32 animation;
    s32 index;

    if (arg1 == sSide0BattleActor) {
        node = &sSide0ThumbnailState->displayObject;
        animation = 1;
    } else {
        node = &sSide1ThumbnailState->displayObject;
        animation = 2;
    }
    ModelRenderer_ClearDisplayObject(node);
    Model_InitDisplayObject(node, animation, arg1->unk_658,
                  *arg1->unk_5C0->loadedModel->unknown08);
    index = BattleActor_GetSideIndex(arg1);
    SceneObject_SetModelVariant(node, arg1->displayObject.modelId, sActiveSnapshotPtr->sides[index].dvs);
    ModelAnim_SetResourceAnimation(arg1->unk_5C0, node, 0);
    ModelAnim_SetFrame(node, arg1->unk_668->unk_10);
    node->unk_000.unk_02 &= ~0x40;
    Vec3f_SetComponentsDuplicate(&node->unk_024, 0.0f, 0.0f, 0.0f);
}

/* Positions a side's thumbnail camera look-at and eye coordinates from the species thumbnail framing table (arg1->unk_668). */
void BattleThumbnail_UpdateCameraAngles(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.at, arg1->unk_668->unk_08, arg1->unk_668->unk_0C, 0.0f);
    Camera_ComputeEyeFromAngles(&arg0->unk_60.at, &arg0->unk_60.eye, arg1->unk_668->unk_04, arg1->unk_668->unk_00, arg1->unk_668->unk_02);
}

/* Rebuilds a side's thumbnail model and camera framing and sets refresh flag 0x10 so it re-renders on the next frame. */
void BattleThumbnail_RefreshActor(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    BattleThumbnail_InitActorModel(arg0, arg1);
    BattleThumbnail_UpdateCameraAngles(arg0, arg1);
    arg0->unk_00.unk_01 |= 0x10;
}

/* Allocates the two 0x19C-byte per-side thumbnail state contexts (sSide0ThumbnailState and sSide1ThumbnailState) from main_pool. */
void BattleThumbnail_AllocateContexts(void) {
    sThumbnailStates[0] = main_pool_alloc(0x19C, 0);
    sThumbnailStates[1] = main_pool_alloc(0x19C, 0);
    sSide0ThumbnailState = sThumbnailStates[0];
    sSide1ThumbnailState = sThumbnailStates[1];
}

/* Binds both thumbnail cameras, attaches both thumbnail display objects to ModelRenderer, and initializes both sides' models and framing. */
void BattleThumbnail_SetupBothSides(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1) {
    sSide0ThumbnailState->camera = arg0;
    ModelRenderer_AttachDisplayObject(&sSide0ThumbnailState->displayObject);
    BattleThumbnail_InitActorModel(arg0, sSide0BattleActor);
    BattleThumbnail_UpdateCameraAngles(arg0, sSide0BattleActor);
    sSide1ThumbnailState->camera = arg1;
    ModelRenderer_AttachDisplayObject(&sSide1ThumbnailState->displayObject);
    BattleThumbnail_InitActorModel(arg1, sSide1BattleActor);
    BattleThumbnail_UpdateCameraAngles(arg1, sSide1BattleActor);
}

/* Empty per-frame thumbnail lifecycle update stub called for operations 1 and 2. */
void func_8411F688(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1) {}

/* Dispatches thumbnail subsystem lifecycle operations: 0 allocates contexts, 1/2 runs the per-frame update hook, and 3 sets up both sides. */
s32 BattleThumbnail_DispatchLifecycle(s32 arg0, S1_unk_D_86002F34_00C *arg1, S1_unk_D_86002F34_00C *arg2) {
    switch (arg0) {
    case 0: BattleThumbnail_AllocateContexts(); break;
    case 1:
    case 2: func_8411F688(arg1, arg2); break;
    case 3: BattleThumbnail_SetupBothSides(arg1, arg2); break;
    }
    return 0;
}
