#include "global.h"
#include "controller.h"
#include "fragment79.h"
#include "geo.h"
// ControllerState (//@include/controller.h) read as halfwords: [3] buttonsHeld, [4] buttonsPressed.

/* Empty retail stub with no body or callers in the battle scene module. */
void func_8410A600(void) {
}

// Defined void in fragment79_38EBD0.c; retail callers here treat it as returning int
// (as if implicitly declared), which keeps the sSide1ThumbnailRoot loads in place.
extern s32 BattleThumbnail_RenderToBuffer(u32, u32);
/* Clears debug pause flags and updates battle actors, cameras, off-screen thumbnails, and battle effects for one normal frame. */
void BattleScene_UpdateFrame(void) {
    sBattleDebugPaused = 0;
    sBattleDebugStepFrame = 0;
    BattleAnim_DispatchLifecycle(2);
    BattleAnim_DispatchCameraLifecycle(2, &sMainBattleCamera, &sSubBattleCamera);
    BattleThumbnail_DispatchLifecycle(2, &sSide0ThumbnailCamera, &sSide1ThumbnailCamera);
    BattleThumbnail_RenderToBuffer(sSide0ThumbnailRoot, sSide0ThumbnailImage);
    BattleThumbnail_RenderToBuffer(sSide1ThumbnailRoot, sSide1ThumbnailImage);
    BattleAnim_DispatchPresentation(2, &sMainBattleCamera, 0);
}

// ControllerState (//@include/controller.h) read as halfwords: [3] buttonsHeld, [4] buttonsPressed.

/* Runs the debug pause and single-step frame update path using Start (0x1000) to toggle pause and B (0x4000) to advance one step. */
void BattleScene_UpdateDebugStepFrame(void) {

    sDebugStepInputReady = func_841242B0(D_80087200, (u8 *) &sBattleSceneDebugState->unk_86, (u8 *) &sBattleSceneDebugState->unk_88);
    if (D_80087200->buttonsPressed & 0x1000) {
        sBattleDebugPaused = ~sBattleDebugPaused + 2;
    }
    if (sBattleDebugPaused != 0) {
        if ((D_80087200->buttonsHeld & 0x4000) && sDebugStepInputReady != 0) {
            sBattleDebugStepFrame = 1;
        } else {
            sBattleDebugStepFrame = 0;
        }
    }
    if (sBattleDebugPaused == 0) {
        BattleAnim_DispatchLifecycle(30);
        BattleAnim_DispatchCameraLifecycle(2, &sMainBattleCamera, &sSubBattleCamera);
        BattleThumbnail_DispatchLifecycle(2, &sSide0ThumbnailCamera, &sSide1ThumbnailCamera);
        BattleThumbnail_RenderToBuffer(sSide0ThumbnailRoot, sSide0ThumbnailImage);
        BattleThumbnail_RenderToBuffer(sSide1ThumbnailRoot, sSide1ThumbnailImage);
        BattleAnim_DispatchPresentation(2, &sMainBattleCamera, 0);
    } else {
        BattleAnim_DispatchLifecycle(30);
        BattleAnim_DispatchCameraLifecycle(2, &sMainBattleCamera, &sSubBattleCamera);
        if (sBattleDebugStepFrame != 0) {
            BattleThumbnail_DispatchLifecycle(2, &sSide0ThumbnailCamera, &sSide1ThumbnailCamera);
        }
        if (sBattleDebugStepFrame != 0) {
            BattleThumbnail_RenderToBuffer(sSide0ThumbnailRoot, sSide0ThumbnailImage);
        }
        if (sBattleDebugStepFrame != 0) {
            BattleThumbnail_RenderToBuffer(sSide1ThumbnailRoot, sSide1ThumbnailImage);
        }
        if (sBattleDebugStepFrame != 0) {
            BattleAnim_DispatchPresentation(2, &sMainBattleCamera, 0);
        }
    }
}

/* Draws the arena backdrop, advances the geo frame counter, renders primary and split-screen battle scene graphs, and draws the split-screen divider bar. */
void BattleScene_RenderFrame(void) {
    BattleStage_DrawBackdrop();
    if (sBattleDebugPaused == 0) {
        GeoRender_AdvanceFrameCounter();
    } else if (sBattleDebugStepFrame != 0) {
        GeoRender_AdvanceFrameCounter();
    }
    if (sMainBattleCameraFlags & 0x10) {
        Geo_RenderRootNode(sBattleMainSceneGraphRoot);
    }
    BattleAnim_DispatchPresentation(5, &sMainBattleCamera, 4);
    if (sSubBattleCameraFlags & 0x10) {
        Geo_RenderRootNode(sBattleSplitSceneGraphRoot);
    }
    if (sSubBattleCameraFlags & 0x10) {
        if (sSubCamController->unk_9C != 0) {
            Ui_DrawGradientQuad(0, sSubCamController->unk_9C - 1, 320, 2, &sSplitDividerTopColor, &sSplitDividerBottomColor);
        } else {
            Ui_DrawGradientQuad(sSubCamController->unk_9A - 1, 0, 2, 240, &sSplitDividerTopColor, &sSplitDividerBottomColor);
        }
    }
}

/* Dispatches operation 5 to the battle actor subsystem during debug phase 8 rendering. */
void BattleScene_DispatchDebugDraw(void) {
    BattleAnim_DispatchLifecycle(5);
}

/* Geo layout render callback that draws the battle effect layer identified by node parameter unk_14 when invoked with event 2. */
s32 BattleScene_GeoEffectRenderCallback(s32 arg0, S1_GraphNode *arg1) {
    if (arg0 == 2) {
        BattleAnim_DispatchPresentation(5, &sMainBattleCamera, ((s32)arg1->unk_14));
    }
    return 0;
}
/* Empty retail padding stub immediately following BattleScene_GeoEffectRenderCallback. */
void func_8410A9D4_tail_void(void) {
}

/* mkdraft:BattleScene_Init begin */

s32 BinArchive_Open(s32, s32, s32, s32);
void GfxImage_AttachDepthBuffer(u32, s32);
void GfxImage_Initialize(s32, s32, s32, s32, s32, s32);
s32 MainPool_AllocState(s32, s32);
void MainPool_FinalizeAllocation(s32);
void ModelRenderer_InitDisplayRoots(void);
s32 BinArchive_GetFile(s32, s32);
u32 GfxImage_Allocate(s32, s32, s32, s32, s32);
s32 RomTable_GetArchiveAddress(s32);
void GeoNode_CreateCamera(s32, u8 *, s32, s32, s32, s32);
u32 process_geo_layout(s32, void *);
s32 PokeIcon_AllocLoadContext(s32);
s32 PokeIcon_AllocSpecialModelContext(s32);
void PokeIcon_InitResourceArchives(void);
void func_80041FA0(s32, u16, Func80041FA0State);
void SceneLoader_WaitModelLoad(s32);
s32 main_pool_alloc(s32, s32);
s32 main_pool_get_available(void);
extern s32 sSpeciesCueArchive;

/* Initializes the battle 3D scene: allocates 32x32 thumbnail buffers, configures main/split/thumbnail cameras, loads the arena archive, builds geo roots, preloads model 0xFC, and initializes all battle subsystems. */
void BattleScene_Init(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 sp30;
    s32 sp2C;
    s32 pad;
    s32 sp24;
    s32 temp_v0_2;

    sBattleArenaId = arg1;
    temp_v0 = main_pool_alloc(0x10, 0);
    sp30 = temp_v0;
    GfxImage_Initialize(temp_v0, 0, 2, 0x20, 0x20, *(s32 *)(*(u8 **)(*(u8 **)((u8 *)arg0 + 0x18) + 0xC) + 8));
    sSide0ThumbnailImage = GfxImage_Allocate(0, 2, 0x20, 0x20, 0);
    sSide1ThumbnailImage = GfxImage_Allocate(0, 2, 0x20, 0x20, 0);
    GfxImage_AttachDepthBuffer(sSide0ThumbnailImage, sp30);
    GfxImage_AttachDepthBuffer(sSide1ThumbnailImage, sp30);
    GeoNode_CreateCamera(0, &sMainBattleCamera, 0, 0x14, 0x140, 0x64);
    GeoNode_CreateCamera(0, &sSubBattleCamera, 0, 0x78, 0x140, 0x64);
    GeoNode_CreateCamera(0, &sMainBattleCamera, 0, 0, 0x140, 0xF0);
    GeoNode_CreateCamera(0, &sSide0ThumbnailCamera, 0x1E, -0x50, 0x20, 0x20);
    GeoNode_CreateCamera(0, &sSide1ThumbnailCamera, 0x104, -0x50, 0x20, 0x20);
    GeoCamera_SetPerspective(&sMainBattleCamera, 45.0f, 20.0f, 6400.0f);
    GeoCamera_SetPerspective(&sSubBattleCamera, 45.0f, 20.0f, 6400.0f);
    GeoCamera_SetPerspective(&sSide0ThumbnailCamera, 10.0f, 10.0f, 1280.0f);
    GeoCamera_SetPerspective(&sSide1ThumbnailCamera, 10.0f, 10.0f, 1280.0f);
    sSubBattleCamera.unk_00.unk_01 = sSubBattleCamera.unk_00.unk_01 & 0xFFEF;
    ModelRenderer_InitDisplayRoots();
    PokeIcon_InitResourceArchives();
    sp24 = BinArchive_GetFile(BinArchive_Open(RomTable_GetArchiveAddress(0x10), 0, 1, 1), arg1);
    temp_v0_2 = MainPool_AllocState(main_pool_get_available(), 0);
    sp2C = temp_v0_2;
    BattleStage_InitMainSceneGraph(arg1, temp_v0_2, sp24);
    BattleStage_InitSecondarySceneGraph(arg1, sp2C, sp24);
    sSide0ThumbnailRoot = process_geo_layout(sp2C, sSide0ThumbnailGeoLayout);
    sSide1ThumbnailRoot = process_geo_layout(sp2C, sSide1ThumbnailGeoLayout);
    MainPool_FinalizeAllocation(sp2C);
    BattleAnim_DispatchLifecycle(0);
    BattleAnim_DispatchCameraLifecycle(0, &sMainBattleCamera, &sSubBattleCamera);
    BattleThumbnail_DispatchLifecycle(0, &sSide0ThumbnailCamera, &sSide1ThumbnailCamera);
    BattleAnim_DispatchPresentation(0, &sMainBattleCamera, 0);
    sSide0BattleActor->unk_5C0 = PokeIcon_AllocLoadContext(5);
    sSide1BattleActor->unk_5C0 = PokeIcon_AllocLoadContext(5);
    sMoveVfxLoadContext = PokeIcon_AllocLoadContext(2);
    sSubstituteModelContext = PokeIcon_AllocSpecialModelContext(0xFC);
    sSide0BattleActor->unk_5BC.word = 0;
    func_80041FA0(sSubstituteModelContext, 0xFC, sSide0BattleActor->unk_5BC);
    SceneLoader_WaitModelLoad(sSubstituteModelContext);
    sSpeciesCueArchive = BinArchive_Open(RomTable_GetArchiveAddress(0), 0, 1, 1);
    sActiveSnapshotPtr = arg2;
    BattleAnim_DispatchLifecycle(3);
    BattleAnim_DispatchCameraLifecycle(3, &sMainBattleCamera, &sSubBattleCamera);
    BattleThumbnail_DispatchLifecycle(3, &sSide0ThumbnailCamera, &sSide1ThumbnailCamera);
    BattleAnim_DispatchPresentation(3, &sMainBattleCamera, 0);
    sBattleSceneDebugState->unk_82 = 0;
    sBattleSceneDebugState->unk_80 = 0;
}
/* mkdraft:BattleScene_Init end */

/* Unreferenced stub returning 0. */
s32 func_8410AE34(s32 arg0, s32 arg1) {
    return 0;
}
