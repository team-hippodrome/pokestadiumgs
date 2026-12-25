#include "global.h"
#include "44E70.h"
#include "47580.h"
#include "4EE50.h"
#include "audio_cue_dispatch.h"
#include "35D60.h"
#include "38A00.h"
#include "39C70.h"
#include "3A00.h"
#include "3FBE0.h"
#include "40600.h"
#include "3280.h"
#include "4CC20.h"
#include "7A50.h"
#include "geo.h"
#include "fragment17.h"
#include "controller.h"

// Legacy sBackdropFadeStateAlias..D_8220EC4A views address this same loader-cleared state.
static AreaSelectFadeRenderState sBackdropFadeState;
// The constructor enumerates 100 rectangle names for each clipping buffer.

// AreaSelect_InitCursor initializes enabled in six consecutive 28-byte records.
// Loader-cleared transition record at 0x822106B0. The scene's state machine
// value is at +2 (also read as sCursorFsmState); AreaSelect_UpdateCursorBounceRecover sets the 0x14/0x18
// scales and the 0x1E screen position when its zoom finishes.
typedef struct F17TransitionRecord {
    s16 unk_00;
    AreaSelectTransitionState transition;
    u8 unk_06[0xE];
    f32 unk_14;
    f32 unk_18;
    s16 unk_1C;
    s16 unk_1E;
} F17TransitionRecord;
extern s16 sCursorPosX, sCursorPosY;
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void UiTree_Draw(s32);
/* mkdraft:AreaSelect_InitFadeState begin */
extern s32 StageContext_GetFadeMode(void);

/* Clears the 0x650-byte sBackdropFadeState, loads backdrop image 7, and starts a 5-frame cross-fade (alpha 255 -> 0) when arriving from Game Pak Check (fadeMode == 0). */
void AreaSelect_InitFadeState(void) {
    s16 *alpha = &sBackdropFadeState.alpha;
    s16 *timer = &sBackdropFadeState.timer;
    _bzero((u8 *)&sBackdropFadeStateAlias, sizeof(sBackdropFadeState));
    sBackdropFadeStateAlias = ResourceManager_LoadImage(7);
    sBackdropRedrawCountdown = -1;
    if (StageContext_GetFadeMode() == 0) {
        *alpha = 255;
        *timer = 5;
    } else {
        *alpha = 0;
        *timer = 0;
    }
}
/* mkdraft:AreaSelect_InitFadeState end */

// Counts sBackdropFadeTimer down by one per call and sets sBackdropFadeAlpha, the env color alpha drawn by
// AreaSelect_DrawBackdropFadeOverlay, to timer * 0xFF / 5. Returns that alpha; AreaSelect_UpdateFadeIn waits for 0.
/* Decrements the cross-fade timer and computes alpha = (timer * 255) / 5, returning the updated alpha. */
s32 AreaSelect_StepBackdropFade(void) {
    s16 alpha;
    s16 *timer = &sBackdropFadeTimer;

    if (*timer > 0) {
        (*timer)--;
        alpha = (*timer * 0xFF) / 5;
    } else {
        alpha = 0;
    }
    sBackdropFadeAlpha = alpha;
    return alpha;
}

/* While cross-fade alpha > 0, draws the darker previous backdrop (image 6) over the scene with env color #FFFFFF and alpha. */
void AreaSelect_DrawBackdropFadeOverlay(void) { s16 *count_ptr = &sBackdropFadeAlpha; if (*count_ptr > 0) { gSPDisplayList(D_800D0510++, sFadeOverlayGfx); gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0xFF, *count_ptr); Gfx_DrawTiledBackground(((s32 *)sSceneContext)[1]); } }

/* mkdraft:AreaSelect_DrawBackdrop begin */
extern void Gfx_SetScissorRect(Gfx **, s16, s16, s16, s16);
extern void func_81600F0C(void *, s32, s32, s32, s32);

/* Draws the full backdrop when countdown != 0; otherwise redraws only the scissor-clipped dirty rects in sBackdropFadeState.buffers[active_buffer] ('WP00..99' or 'CH00..99'). */
void AreaSelect_DrawBackdrop(void) {
    s16 *D_8220EC48_ptr = &sBackdropRedrawCountdown;
    s32 var_s2;
    u8 *var_s4;
    u8 *var_s0;
    u8 *var_s1;
    u8 *base;
    base = (u8 *)&sBackdropFadeStateAlias;
    // A count and 100 four-halfword rectangles give each buffer a 0x322-byte stride.
    var_s4 = ((u8 (*)[802])base)[(((s16 *)base)[5])] + 0xC;
    if (((s16 *)base)[4] != 0) {
        Gfx_DrawScreenBackground(*(s32 *)base);
    } else {
        var_s2 = 0;
        var_s0 = var_s4;
        var_s1 = var_s4 + 2;
        if (*(s16 *)var_s0 > 0) {
            do {
                Gfx_SetScissorRect(&D_800D0510, *(s16 *)(var_s0 + 2), *(s16 *)(var_s0 + 4), *(s16 *)(var_s0 + 6), *(s16 *)(var_s0 + 8));
                func_81600F0C(*(s32 *)base, *(s16 *)var_s1, *(s16 *)(var_s1 + 2), *(s16 *)(var_s1 + 4), *(s16 *)(var_s1 + 6));
                var_s2 += 1;
                var_s0 += 8;
                var_s1 += 8;
            } while (var_s2 < *(s16 *)var_s4);
        }
        Gfx_SetScissorRect(&D_800D0510, 0, 0, 640, 480);
    }
    if ((*D_8220EC48_ptr) > 0) {
        (*D_8220EC48_ptr)--;
    }
}
/* mkdraft:AreaSelect_DrawBackdrop end */

/* Returns (0x800 / width) & ~1, the max even row count per TMEM strip for mascot overlay textures. */
s32 AreaSelect_CalcTextureStripHeight(s32 arg0) {
    return (0x800 / arg0) & ~1;
}

extern Gfx *Gfx_AllocDisplayList(s32);
extern void Gfx_LoadTextureBlock(s32, s32, s32, u32, u32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Allocates strip_count * 4 white vertices, binds sStrippedQuadGfx, and renders a textured quad in horizontal TMEM strips using gSPVertex and gSP2Triangles. */
void AreaSelect_DrawStrippedTextureQuad(s32 x, s32 y, s32 width, s32 remaining_height, u8 *image,
                   s32 format, s32 size, s32 rows_per_strip, s32 strip_count, s32 swapped) {
    s32 index;
    s32 right_x;
    s16 bottom_y;
    Vtx *vertices;
    s32 strip_height;
    u32 offset;
    s32 bottom_edge;
    u8 *strip_image;

    vertices = (Vtx *)Gfx_AllocDisplayList(strip_count * 4 * sizeof(Vtx));
    if (vertices != NULL) {
        gSPDisplayList(D_800D0510++, sStrippedQuadGfx);
        right_x = x + width;
        for (index = 0; index < strip_count; index++) {
            if (remaining_height < rows_per_strip) {
                strip_height = remaining_height;
            } else {
                strip_height = rows_per_strip;
            }
            offset = index * (width * rows_per_strip);
            if (size == G_IM_SIZ_16b) {
                strip_image = offset * 2 + image;
            } else {
                strip_image = offset + image;
            }
            bottom_edge = y - strip_height;
            Gfx_SetVertexAttributes(vertices, (s16)x, (s16)y, 0, 0, 0, 255, 255, 255, 255);
            // The pixel address is complete; reuse offset for the strip's 10.5 T coordinate.
            offset = (s16)(strip_height << 5);
            bottom_y = bottom_edge;
            Gfx_SetVertexAttributes(vertices + 1, (s16)x, bottom_y, 0, 0, (s16)offset,
                                    255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 2, (s16)right_x, bottom_y, 0, (s16)(width << 5),
                                    (s16)offset, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 3, (s16)right_x, (s16)y, 0, (s16)(width << 5), 0,
                                    255, 255, 255, 255);
            Gfx_LoadTextureBlock((s32)strip_image, format, size, width, strip_height, swapped,
                          0, 2, 2, 0, 0, 0, 0);
            gSPVertex(D_800D0510++, vertices, 4, 0);
            gSP2Triangles(D_800D0510++, 0, 1, 2, 0, 0, 2, 3, 0);
            remaining_height -= rows_per_strip;
            y -= rows_per_strip;
            vertices += 4;
        }
    }
}

/* Geo transform callback for Slowking's 5 animated center-gate parts (head/arms/feet). Places parts at z = -579 and sets rotationZ via sin(sSlowkingAnimAngle) * 4096 (0,3,4) or 2048 (1,2). */
s32 AreaSelect_SlowkingPartGeoCb(s32 mode, S1_unk_D_86002F58_004_000 *node) {
    s32 index = ((s32)node->unk_000.unk_14);
    f32 amplitude;

    switch (mode) {
    case 0: {
        s16 *entry = (s16 *)((u8 *)sSlowkingPartPositions + (index << 2));
        Vec3f_SetComponentsDuplicate( (f32 *)&node->unk_024,
            (f32)entry[0] - 320.0f, 240.0f - (f32)entry[1], -579.0f);
        break;
    }
    case 2:
        switch (index) {
        case 0:
        case 3:
        case 4:
            amplitude = 4096.0f;
            break;
        default:
            amplitude = 2048.0f;
            break;
        }
        node->unk_01E.z = amplitude * D_80087E50[((u16)sSlowkingAnimAngle) >> 4];
        break;
    }
    return 0;
}

extern void GeoRender_ApplyMaterialState(void);

/* Geo draw callback for Slowking's 5 animated parts (sSlowkingPartRecords). Loads archive-1 textures and draws each part with a small vertical bob min(sin*12, 2) on parts 3-4. */
s32 AreaSelect_SlowkingPartDrawCb(s32 mode, S1_GraphNode *node)
{
  s32 index = ((s32)node->unk_14);
  AreaSelectTextureRecord *record = &sSlowkingPartRecords[index];
  s32 offset = index * 4;
  s16 asset = ((s16 *) (((s32) sSlowkingPartTextureIds) + offset))[0];
  AreaSelectTextureHeader *texture;
  s16 y;
  switch (mode)
  {
    case 0:
      if (asset < 0)
    {
      record = &sSlowkingPartRecords[index];
      record->texture = (AreaSelectTextureHeader *) ResourceManager_GetTexture(0, 0);
      record->tile_height = 5;
      record->tile_count = 1;
    }
    else
    {
      record = &sSlowkingPartRecords[index];
      record->texture = (AreaSelectTextureHeader *) ResourceManager_GetTexture(1, asset);
      record->tile_height = AreaSelect_CalcTextureStripHeight(record->texture->width);
      record->tile_count = AreaSelect_DivCeil(record->texture->height, record->tile_height);
    }
      break;

    case 5:
      record = &sSlowkingPartRecords[index];
      // FAKE: two empty blocks with no effect on the result; they change how IDO
      // schedules the record and texture loads that follow.
      if (1) { } if (1) { }
      texture = record->texture;
      switch (index)
    {
      case 3:

      case 4:
      {
        s16 amount = D_80087E50[((u16) sSlowkingAnimAngle) >> 4] * 12.0f;
        if (amount >= 3)
        {
          amount = 2;
        }
        y = ((s16 *) (((s32) sSlowkingPartOffsets) + offset))[1] + amount;
        break;
      }

      default:
        y = ((s16 *) (((s32) sSlowkingPartOffsets) + offset))[1];
        break;

    }

      AreaSelect_DrawStrippedTextureQuad(((s16 *) (((s32) sSlowkingPartOffsets) + offset))[0], y, texture->width, texture->height, Texture_GetData((u8 *) texture), texture->format, texture->size, record->tile_height, record->tile_count, 1);
      GeoRender_ApplyMaterialState();
      break;

  }

  return 0;
}

extern u8 sMarillPartPositions[];
extern s16 sMarillAnimAngle;
/* Geo transform callback for Marill's 4 animated left-gate parts (arms & feet). Sets symmetric rotationZ = sin(sMarillAnimAngle) * 6144 (negated for indices 2-3). */
s32 AreaSelect_MarillPartGeoCb(s32 arg0, S1_unk_D_86002F58_004_000 *arg1)
{
  s32 temp_v1;
  u16 angle;
  s32 index;
  temp_v1 = ((s32)arg1->unk_000.unk_14);
  switch (arg0)
  {
    case 0:
    {
      s16 *entry;
      entry = (s16 *) (((u8 *) sMarillPartPositions) + (temp_v1 << 2));
      Vec3f_SetComponentsDuplicate( (f32 *)&arg1->unk_024, ((f32) entry[0]) - 320.0f, 240.0f - ((f32) entry[1]), -579.0f);
      break;
    }

    case 2:
      angle = sMarillAnimAngle;
      ;
      arg1->unk_01E.z = (s16) (D_80087E50[((u16) sMarillAnimAngle) >> 4] * 6144.0f);
      if (temp_v1 >= 2)
    {
      arg1->unk_01E.z = -(arg1->unk_01E.z);
    }
      break;

  }

  return 0;
}

/* Geo draw callback for Marill's 4 animated parts (sMarillPartRecords). Loads archive-1 textures (2, 0, 3, 1) and renders via AreaSelect_DrawStrippedTextureQuad. */
s32 AreaSelect_MarillPartDrawCb(s32 mode, S1_GraphNode *node) {
    s32 index = ((s32)node->unk_14);
    s32 offset = index * 4;
    s32 asset = *(s16 *)((u8 *)sMarillPartTextureIds + offset);
    AreaSelectTextureRecord *record;
    AreaSelectTextureHeader *texture;
    u8 *pixels;

    switch (mode) {
    case 0:
        record = &sMarillPartRecords[index];
        record->texture = (AreaSelectTextureHeader *)ResourceManager_GetTexture(1, asset);
        record->tile_height = AreaSelect_CalcTextureStripHeight(record->texture->width);
        record->tile_count = AreaSelect_DivCeil(record->texture->height, record->tile_height);
        break;
    case 5:
        record = &sMarillPartRecords[index];
        texture = record->texture;
        pixels = Texture_GetData((u8 *)texture);
        AreaSelect_DrawStrippedTextureQuad(((s16 *)((s32)sMarillPartOffsets + offset))[0],
                     ((s16 *)((s32)sMarillPartOffsets + offset))[1],
                     texture->width, texture->height, pixels, texture->format,
                     texture->size, record->tile_height, record->tile_count, 1);
        GeoRender_ApplyMaterialState();
        break;
    }
    return 0;
}

/* Geo transform callback for Sentret's 4 animated right-gate parts. Slides parts 0,2 horizontally by (sin+1)*5 and rotates parts 1,3 by sin*6144 (mirrored for indices 2-3). */
s32 AreaSelect_SentretPartGeoCb(s32 mode, S1_unk_D_86002F58_004_000 *node) {
    s32 index = ((s32)node->unk_000.unk_14);
    s16 offset;

    switch (mode) {
    case 0: {
        s16 *entry = (s16 *)((u8 *)sSentretPartPositions + (index << 2));
        Vec3f_SetComponentsDuplicate( (f32 *)&node->unk_024,
            (f32)entry[0] - 320.0f, 240.0f - (f32)entry[1], -579.0f);
        break;
    }
    case 2:
        switch (index) {
        case 0:
        case 2:
            offset = ((D_80087E50[((u16)sSentretAnimAngle) >> 4] + 1.0) * 10.0) * 0.5;
            if (index >= 2) {
                offset = -offset;
            }
            node->unk_024.x =
                (*(s16 *)((u8 *)sSentretPartPositions + index * 4) + offset) - 320.0f;
            break;
        case 1:
        case 3:
            node->unk_01E.z = D_80087E50[((u16)sSentretAnimAngle) >> 4] * 6144.0f;
            if (index >= 2) {
                node->unk_01E.z = -node->unk_01E.z;
            }
            break;
        }
        break;
    }
    return 0;
}

/* Geo draw callback for Sentret's 4 animated parts (sSentretPartRecords). Loads archive-1 textures (10, 8, 11, 9) and renders via AreaSelect_DrawStrippedTextureQuad. */
s32 AreaSelect_SentretPartDrawCb(s32 mode, S1_GraphNode *node) {
    s32 index = ((s32)node->unk_14);
    s32 offset = index * 4;
    s32 asset = *(s16 *)((u8 *)sSentretPartTextureIds + offset);
    AreaSelectTextureRecord *record;
    AreaSelectTextureHeader *texture;
    u8 *pixels;

    switch (mode) {
    case 0:
        record = &sSentretPartRecords[index];
        record->texture = (AreaSelectTextureHeader *)ResourceManager_GetTexture(1, asset);
        record->tile_height = AreaSelect_CalcTextureStripHeight(record->texture->width);
        record->tile_count = AreaSelect_DivCeil(record->texture->height, record->tile_height);
        break;
    case 5:
        record = &sSentretPartRecords[index];
        texture = record->texture;
        pixels = Texture_GetData((u8 *)texture);
        AreaSelect_DrawStrippedTextureQuad(((s16 *)((s32)sSentretPartOffsets + offset))[0],
                     ((s16 *)((s32)sSentretPartOffsets + offset))[1],
                     texture->width, texture->height, pixels, texture->format,
                     texture->size, record->tile_height, record->tile_count, 1);
        GeoRender_ApplyMaterialState();
        break;
    }
    return 0;
}

struct S1_MemoryBlock;

/* Processes the root geo layout and all 13 mascot part layouts (5 Slowking + 4 Marill + 4 Sentret) and attaches their transform callbacks. */
void AreaSelect_InitMascotSpriteGroups(s32 arg0) {
    struct S1_MemoryBlock *pool;
    AreaSelectTextureRecord *record;
    AreaSelectTextureRecord *entry;
    s32 index;

    pool = (struct S1_MemoryBlock *)MainPool_AllocState(main_pool_get_available(), 0);
    sSceneRootGeoNode = (s32)process_geo_layout(pool, sSceneRootGeoLayout);
    for (index = 0; index < 5; index++) {
        entry = &sSlowkingPartRecords[index];
        entry->layout = process_geo_layout(pool, sSlowkingPartLayouts[index]);
    }
    for (index = 0; index < 4; index++) {
        entry = &sMarillPartRecords[index];
        entry->layout = process_geo_layout(pool, sMarillPartLayouts[index]);
    }
    for (index = 0; index < 4; index++) {
        entry = &sSentretPartRecords[index];
        entry->layout = process_geo_layout(pool, sSentretPartLayouts[index]);
    }
    MainPool_FinalizeAllocation(pool);
    for (index = 0; index < 5; index++) {
        record = &sSlowkingPartRecords[index];
        ModelRenderer_AttachDisplayObject((s32)record->model);
        GeoNode_SetCallback(record->model, AreaSelect_SlowkingPartGeoCb, (void *)index);
        Model_InitDisplayObject(record->model, 0, -1, record->layout);
    }
    for (index = 0; index < 4; index++) {
        record = &sMarillPartRecords[index];
        ModelRenderer_AttachDisplayObject((s32)record->model);
        GeoNode_SetCallback(record->model, AreaSelect_MarillPartGeoCb, (void *)index);
        Model_InitDisplayObject(record->model, 0, -1, record->layout);
    }
    for (index = 0; index < 4; index++) {
        record = &sSentretPartRecords[index];
        ModelRenderer_AttachDisplayObject((s32)record->model);
        GeoNode_SetCallback(record->model, AreaSelect_SentretPartGeoCb, (void *)index);
        Model_InitDisplayObject(record->model, 0, -1, record->layout);
    }
}

extern void Save_GetOptions(u8 *);
extern s32 Save_IsRivalBeaten(s32);
extern void AreaSelect_InitFadeState(void);
extern s32 UiTree_FindNode(s32, s32);
extern void UiNode_SetCallback(s32, s32 (*)(s32, void *), s32);
extern void UiImageNode_SetAnimationCursor(s32, u8 *);
extern void UiImageNode_PlayAnimation(s32, void *);
extern s32 AreaSelect_OptionTextColorCb(s32, void *);
extern s32 AreaSelect_MessageWindowSlideCb(s32, void *);

// Defined in src/fragments/17/fragment17_113A60.c.

/* Initializes phase 1 (Mode Select): reads options save & Round 2 unlock flag, inits fade, allocates 3 offscreen 32x32 gate images, builds main/message/submenu UI trees, binds all 4CC callbacks, collects 'WP00..99' and 'CH00..99' dirty rects, preloads texture banks, and inits mascots, Ditto cursor (Mobile Stadium disabled in US), burst, landing ring, and suspend prompt. */
extern s32 StageContext_GetFadeMode(void); extern void StageLoader_RunFrames(s32); extern void StageFade_StartFromOpaque(s32); extern void Game_ReadInputs(void); extern void AreaSelect_UpdateLandingEffects(void); extern void AreaSelect_UpdateSuspendPrompt(void); extern void AreaSelect_UpdateMessageWindowAnim(void); extern s32 AreaSelect_StepStateMachine(s32); extern void Save_SetOptions(void *); extern void Save_CommitTypedRecord(s32, s32); extern s32 sInitialRound2Toggle; extern u8 sOptionsSaveData[];
void AreaSelect_InitScene(void *arg0, s32 arg1) {
    s32 pad0;
    s32 pad1;
    s32 pad2;
    s32 pad3;
    s32 pad4;
    s16 sp80[2];
    u8 *temp_s0_2;
    u8 *var_s2;
    u8 *var_s2_2;
    s32 node;
    u32 tag;
    s32 var_s1;
    u8 *temp_v0;
    void *temp_s0;
    s8 sp5C[4];
    u8 *temp_v1;
    u8 *temp_v1_2;
    u16 digits;

    temp_s0 = (*(void **)((u8 *)(arg0) + 0x20));
    sSceneContext = arg0;
#ifdef VERSION_JP
    pad1 = 0;
#endif
    Save_GetOptions(sOptionsSaveData);
#ifdef VERSION_JP
    // `node` first holds options flag 4: a separate variable gets another saved register.
    node = ((*(u16 *)((u8 *)(sOptionsSaveData) + 2)) & 4) != 0;
    if (node && !(((u8 *)sOptionsSaveData)[5] & 1)) {
        ((u8 *)sOptionsSaveData)[5] |= 1;
        Save_SetOptions(sOptionsSaveData);
        pad1 = 1;
    }
    if (node && pad1) {
        arg1 = 5;
    }
    AreaSelect_InitSceneState(arg1, node, pad1);
#else
    AreaSelect_InitSceneState(arg1, 0, 0);
#endif
    sBattleNowMenuState = 0;
    sRound2Unlocked = Save_IsRivalBeaten(0);
    if ((*(u16 *)((u8 *)(sOptionsSaveData) + 2)) & 1) {
        (*(s16 *)((u8 *)(temp_s0) + 0)) = 1;
    } else {
        (*(s16 *)((u8 *)(temp_s0) + 0)) = 0;
    }
    sInitialRound2Toggle = (s32) (*(s16 *)((u8 *)(temp_s0) + 0));
    (*(s16 *)((u8 *)(temp_s0) + 2)) = 0;
    (*(s16 *)((u8 *)(temp_s0) + 4)) = 0;
    (sSceneContext->unk_00) = -1;
    AreaSelect_InitFadeState();
    var_s2_2 = (u8 *)&sGatePanelStates, var_s2 = sGatePanelStatesEnd;
    do {
        temp_s0_2 = var_s2_2;
        (*(s32 *)((u8 *)(temp_s0_2) + 4)) = GfxImage_Allocate(0, 2, 0x20, 0x20, 1);
        (*(f32 *)((u8 *)(temp_s0_2) + 0xC)) = 0.0f;
        (*(f32 *)((u8 *)(temp_s0_2) + 8)) = 0.0f;
        (*(f32 *)((u8 *)(temp_s0_2) + 0x14)) = 0.0f;
        (*(f32 *)((u8 *)(temp_s0_2) + 0x10)) = 0.0f;
        var_s2_2 += 0x18;
    } while ((u32) var_s2_2 < (u32) var_s2);
    temp_v0 = MainPool_AllocState(main_pool_get_available(), 0);
    sAreaSelectMainUiTree = UiScript_Build(temp_v0, (sSceneContext->unk_10));
    sMessageWindowUiTree = UiScript_Build(temp_v0, (sSceneContext->unk_14));
    sSubMenuUiTree = UiScript_Build(temp_v0, (sSceneContext->unk_18));
    MainPool_FinalizeAllocation((struct S1_MemoryBlock *) temp_v0);
    for (var_s1 = 0; var_s1 < 3; var_s1++) {
        UiNode_SetCallback(UiTree_FindNode(sAreaSelectMainUiTree, var_s1 + 0x47544530), AreaSelect_GateNodeCb, var_s1);
    }
    UiNode_SetCallback(UiTree_FindNode(sAreaSelectMainUiTree, 0x6572616E), AreaSelect_TitleTextNodeCb, 0);
    UiNode_SetCallback(UiTree_FindNode(sAreaSelectMainUiTree, 0x635F725F), AreaSelect_RoundToggleIconNodeCb, 0);
    UiNode_SetCallback(UiTree_FindNode(sAreaSelectMainUiTree, 0x73745F6D), AreaSelect_RoundToggleTextNodeCb, 0);
    UiNode_SetCallback(UiTree_FindNode(sAreaSelectMainUiTree, 0x66757369), AreaSelect_OptionPanelColorCb, 3);
    UiNode_SetCallback(UiTree_FindNode(sAreaSelectMainUiTree, 0x6F70746E), AreaSelect_OptionPanelColorCb, 4);
    UiNode_SetCallback(UiTree_FindNode(sAreaSelectMainUiTree, 0x636F6D69), AreaSelect_OptionPanelColorCb, 5);
    UiNode_SetCallback(UiTree_FindNode(sAreaSelectMainUiTree, 0x66755F6D), AreaSelect_OptionTextColorCb, 3);
    UiNode_SetCallback(UiTree_FindNode(sAreaSelectMainUiTree, 0x6F705F6D), AreaSelect_OptionTextColorCb, 4);
    UiNode_SetCallback(UiTree_FindNode(sAreaSelectMainUiTree, 0x636F5F6D), AreaSelect_OptionTextColorCb, 5);
    UiNode_SetCallback(UiTree_FindNode(sAreaSelectMainUiTree, 0x63617274), (s32 (*)(s32, void *)) AreaSelect_MobileIconNodeCb, 0);
    UiNode_SetCallback(UiTree_FindNode(sAreaSelectMainUiTree, 0x6D6F5F6C), (s32 (*)(s32, void *)) AreaSelect_MobileFlashNodeCb, 0);
    UiNode_SetCallback(sMessageWindowUiTree, AreaSelect_MessageWindowSlideCb, 0);
    UiNode_SetCallback(UiTree_FindNode(sMessageWindowUiTree, 0x4D57494E), AreaSelect_MessageWindowPanelCb, 0);
    UiNode_SetCallback(UiTree_FindNode(sMessageWindowUiTree, 0x4D534731), AreaSelect_MessageTextCb, 0);
    for (var_s1 = 0; var_s1 != 2; var_s1++) {
        UiNode_SetCallback(UiTree_FindNode(sSubMenuUiTree, var_s1 + 0x736C6630), AreaSelect_SubmenuPageNodeCb, var_s1);
    }
    UiNode_SetCallback(UiTree_FindNode(sSubMenuUiTree, 0x31703170), AreaSelect_PlayerModeTextNodeCb, 0);
    UiNode_SetCallback(UiTree_FindNode(sSubMenuUiTree, 0x32703270), AreaSelect_PlayerModeTextNodeCb, 1);
    UiNode_SetCallback(UiTree_FindNode(sSubMenuUiTree, 0x796F7761), AreaSelect_DifficultyTextNodeCb, 0);
    UiNode_SetCallback(UiTree_FindNode(sSubMenuUiTree, 0x66757475), AreaSelect_DifficultyTextNodeCb, 1);
    UiNode_SetCallback(UiTree_FindNode(sSubMenuUiTree, 0x7475796F), AreaSelect_DifficultyTextNodeCb, 2);
    node = UiTree_FindNode(sSubMenuUiTree, 0x31705F6D);
    UiNode_SetCallback(node, AreaSelect_PlayerModeIconNodeCb, 0);
    UiImageNode_SetAnimationCursor(node, &sSubMenuIconCursor0);
    UiImageNode_PlayAnimation(node, &sSubMenuIconAnimDesc);
    node = UiTree_FindNode(sSubMenuUiTree, 0x3270306D);
    UiNode_SetCallback(node, AreaSelect_PlayerModeIconNodeCb, 1);
    UiImageNode_SetAnimationCursor(node, &sSubMenuIconCursor1);
    UiImageNode_PlayAnimation(node, &sSubMenuIconAnimDesc);
    node = UiTree_FindNode(sSubMenuUiTree, 0x3270316D);
    UiNode_SetCallback(node, AreaSelect_PlayerModeIconNodeCb, 1);
    UiImageNode_SetAnimationCursor(node, &sSubMenuIconCursor2);
    UiImageNode_PlayAnimation(node, &sSubMenuIconAnimDesc);
    node = UiTree_FindNode(sSubMenuUiTree, 0x6D615F30);
    UiNode_SetCallback(node, AreaSelect_DifficultyIconNodeCb, 0);
    UiImageNode_SetAnimationCursor(node, &sSubMenuIconCursor3);
    UiImageNode_PlayAnimation(node, &sSubMenuIconAnimDesc);
    node = UiTree_FindNode(sSubMenuUiTree, 0x6D615F31);
    UiNode_SetCallback(node, AreaSelect_DifficultyIconNodeCb, 1);
    UiImageNode_SetAnimationCursor(node, &sSubMenuIconCursor4);
    UiImageNode_PlayAnimation(node, &sSubMenuIconAnimDesc);
    node = UiTree_FindNode(sSubMenuUiTree, 0x6D615F32);
    UiNode_SetCallback(node, AreaSelect_DifficultyIconNodeCb, 2);
    UiImageNode_SetAnimationCursor(node, sSubMenuIconCursor5);
    // Layout is load-bearing for IDO 7.1 here: the head statements below stay on
    // one source line, and the `do { ... } while (0)` keeps the row-pointer setup
    // as one statement; splitting either changes the register allocation.
    // The byte offset is added with `+=` on a pointer copy because
    // `temp_v1 + off` emits `addu idx,base`, while the increment emits
    // `addu base,idx`.
    UiImageNode_PlayAnimation(node, &sSubMenuIconAnimDesc); var_s2_2 = sOptionsSaveData + 0x18; do { (*(s16 *)((u8 *)(var_s2_2) + 0xC)) = 0; var_s1 = 0; loop_11: if (var_s2_2 == (u8 *)&sBackdropFadeStateAlias) {
            tag = 0x57503030;
        } else {
            tag = 0x43483030;
        }
        sprintf(sp5C, "%02d", var_s1);
        digits = (sp5C[0] << 8) | sp5C[1];
        tag = (tag & 0xFFFF0000) | (digits & 0xFFFF);
        node = UiTree_FindNode(sAreaSelectMainUiTree, tag);
        var_s1 += 1;
        if (node != 0) {
            do { temp_v1 = var_s2_2 + 0xC; } while (0);
            temp_v1_2 = temp_v1;
            temp_v1_2 += (*(s16 *)((u8 *)(temp_v1) + 0)) * 8;
            (*(s16 *)((u8 *)(temp_v1_2) + 2)) = (s16) (*(s16 *)((u8 *)(node) + 8));
            temp_v1_2 += 2;
            (*(s16 *)((u8 *)(temp_v1_2) + 2)) = (s16) (*(s16 *)((u8 *)(node) + 0xA));
            (*(s16 *)((u8 *)(temp_v1_2) + 4)) = (s16) (*(s16 *)((u8 *)(node) + 0xC));
            (*(s16 *)((u8 *)(temp_v1_2) + 6)) = (s16) (*(s16 *)((u8 *)(node) + 0xE));
            (*(s16 *)((u8 *)(temp_v1) + 0)) = (s16) ((*(s16 *)((u8 *)(temp_v1) + 0)) + 1);
        }
        if (var_s1 != 0x64) {
            goto loop_11;
        }
        var_s2_2 += 0x322;
    } while (var_s2_2 != sBackdropClipBuffersEnd);
    ResourceManager_LoadTextureFile(1);
    ResourceManager_LoadTextureFile(0);
    ResourceManager_LoadTextureFile(8);
    ResourceManager_LoadTextureFile(9);
    ResourceManager_LoadTextureFile(2);
    ResourceManager_LoadTextureFile(3);
    ResourceManager_LoadTextureFile(0xC5);
    ResourceManager_LoadTextureFile(0xC6);
    ResourceManager_LoadTextureFile(0x93);
    ModelRenderer_InitDisplayRoots();
    AreaSelect_InitMascotSpriteGroups(arg1);
#ifdef VERSION_JP
    AreaSelect_InitCursor(arg1, ((*(u16 *)((u8 *)(sOptionsSaveData) + 2)) & 4) != 0);
#else
    AreaSelect_InitCursor(arg1, 0);
#endif
    node = UiTree_FindNode(sAreaSelectMainUiTree, 0x6B6E5F74);
    if (node != 0) {
        AreaSelect_GetAreaCursorPosition(0, sp80);
        sp80[0] = (*(s16 *)((u8 *)(node) + 8)) - sp80[0];
        sp80[1] = (*(s16 *)((u8 *)(node) + 0xA)) - sp80[1];
        AreaSelect_SetAreaCursorOffset(0, sp80);
    }
    node = UiTree_FindNode(sAreaSelectMainUiTree, 0x6B6E5F77);
    if (node != 0) {
        AreaSelect_GetAreaCursorPosition(1, sp80);
        sp80[0] = (*(s16 *)((u8 *)(node) + 8)) - sp80[0];
        sp80[1] = (*(s16 *)((u8 *)(node) + 0xA)) - sp80[1];
        AreaSelect_SetAreaCursorOffset(1, sp80);
    }
    node = UiTree_FindNode(sAreaSelectMainUiTree, 0x6B6E5F65);
    if (node != 0) {
        AreaSelect_GetAreaCursorPosition(2, sp80);
        sp80[0] = (*(s16 *)((u8 *)(node) + 8)) - sp80[0];
        sp80[1] = (*(s16 *)((u8 *)(node) + 0xA)) - sp80[1];
        AreaSelect_SetAreaCursorOffset(2, sp80);
    }
    node = UiTree_FindNode(sAreaSelectMainUiTree, 0x6D745F66);
    if (node != 0) {
        sp80[0] = (*(s16 *)((u8 *)(node) + 8));
        sp80[1] = (*(s16 *)((u8 *)(node) + 0xA));
        AreaSelect_SetAreaCursorPosition(3, sp80);
        node = UiTree_FindNode(sAreaSelectMainUiTree, 0x6B6E5F66);
        if (node != 0) {
            sp80[0] = (*(s16 *)((u8 *)(node) + 8)) - sp80[0];
            sp80[1] = (*(s16 *)((u8 *)(node) + 0xA)) - sp80[1];
            AreaSelect_SetAreaCursorOffset(3, sp80);
        }
    }
    node = UiTree_FindNode(sAreaSelectMainUiTree, 0x6D745F6F);
    if (node != 0) {
        sp80[0] = (*(s16 *)((u8 *)(node) + 8));
        sp80[1] = (*(s16 *)((u8 *)(node) + 0xA));
        AreaSelect_SetAreaCursorPosition(4, sp80);
        node = UiTree_FindNode(sAreaSelectMainUiTree, 0x6B6E5F6F);
        if (node != 0) {
            sp80[0] = (*(s16 *)((u8 *)(node) + 8)) - sp80[0];
            sp80[1] = (*(s16 *)((u8 *)(node) + 0xA)) - sp80[1];
            AreaSelect_SetAreaCursorOffset(4, sp80);
        }
    }
    node = UiTree_FindNode(sAreaSelectMainUiTree, 0x6D745F63);
    if (node != 0) {
        sp80[0] = (*(s16 *)((u8 *)(node) + 8));
        sp80[1] = (*(s16 *)((u8 *)(node) + 0xA));
        AreaSelect_SetAreaCursorPosition(5, sp80);
        node = UiTree_FindNode(sAreaSelectMainUiTree, 0x6B6E5F63);
        if (node != 0) {
            sp80[0] = (*(s16 *)((u8 *)(node) + 8)) - sp80[0];
            sp80[1] = (*(s16 *)((u8 *)(node) + 0xA)) - sp80[1];
            AreaSelect_SetAreaCursorOffset(5, sp80);
        }
    }
    AreaSelect_InitMessageWindowAnim(UiTree_FindNode(sMessageWindowUiTree, 0x4D57494E));
    AreaSelect_InitConfirmBurst();
    AreaSelect_InitLandingEffectPool();
    AreaSelect_InitSuspendPrompt((((s32)sSceneContext->unk_20)) + 8);
}

/* mkdraft:AreaSelect_DrawPromptTextNode begin */
extern u8 UiText_GetAlignment(u8);

/* Manually draws the saved 'eran' ('Please Select') text node above the rest of the scene, supporting two-cycle gradient colors when primary != secondary. */
void AreaSelect_DrawPromptTextNode(void) {
    u8 *obj = sPromptTextNode;
    u8 *position;
    u8 *first_rect;
    u8 *second_rect;
    void *result;
    s32 same;
    // FAKE: unused; its stack home is the unreferenced 0x2C slot that the
    // retail frame (0x48) reserves. Removing it shrinks the frame and
    // shifts the 0x30/0x34 slots (score 16).
    s32 junk;
    first_rect = obj + 0x28;
    result = Text_GetString(*(u16 *)(obj + 0x30), *(u16 *)(obj + 0x32));
    position = first_rect;
    second_rect = obj + 0x2C;
    same = 0;
    Font_ResetDrawState();
    Font_SetActive(*(u16 *)(obj + 0x24), 0);
    Font_SetEnvColor(position[0], position[1], position[2], position[3]);
    if (*(u32 *)second_rect != *(u32 *)position) {
        same = 1;
        Font_EnableTwoCycleTexturing();
        Font_SetPrimColor(second_rect[0], second_rect[1], second_rect[2], second_rect[3]);
    }

    if (result) {
        switch (UiText_GetAlignment(obj[0x27])) {
            case 2:
                Font_Printf(*(s16 *)(obj + 8), *(s16 *)(obj + 0xA), result);
                break;
            case 0:
                Font_PrintfAligned(*(s16 *)(obj + 8), *(s16 *)(obj + 0xA), 1, result);
                break;
            case 1:
                Font_PrintfAligned(*(s16 *)(obj + 8), *(s16 *)(obj + 0xA), 2, result);
                break;
        }
    }
    if (same) {
        Font_DisableTwoCycleTexturing();
    }
    Font_SetActive(8, 0);
    Font_SetEnvColor(0, 0xFF, 0xFF, 0xFF);
    Font_EndDraw();
}
/* mkdraft:AreaSelect_DrawPromptTextNode end */

extern void BgStage_AdvanceFrame();
extern void BgStage_DrawFrame();
/* Draws a complete Mode Select frame in layer order: backdrop, main UI, mascot geo root, cross-fade overlay, message/submenu UI, landing ring, 16-star confirm burst, 'Please Select' text, Maiko, and suspend prompt; advances mascot oscillation angles. */
void AreaSelect_DrawScene(void) {
    BgStage_DrawFrame();
    AreaSelect_DrawBackdrop();
    UiTree_Draw(sAreaSelectMainUiTree);
    Geo_RenderRootNode(sSceneRootGeoNode);
    AreaSelect_DrawBackdropFadeOverlay();
    AreaSelect_DrawMessageAndSubmenu();
    AreaSelect_DrawLandingEffects();
    AreaSelect_DrawConfirmBurst();
    AreaSelect_DrawPromptTextNode();
    UiTree_Draw((*(s32 *)((u8 *)sSceneContext + 0x1C)));
    AreaSelect_DrawSuspendPrompt();
    if (sSceneFlags & 1) {
        sSlowkingAnimAngle += 0x200;
        sMarillAnimAngle += 0x400;
        sSentretAnimAngle += 0x400;
    }
    BgStage_AdvanceFrame();
}

/* Waits for the backdrop cross-fade to hit alpha 0, enables menu animations (flags |= 1), launches the Ditto cursor drop-in, triggers the Mobile Stadium flash if pending, and plays entry SFX 52. */
s32 AreaSelect_UpdateFadeIn(void) {
    s32 var_v0 = 0;
    u8 *var_v1 = (u8 *)sSceneHeaderAlias;

    if (AreaSelect_StepBackdropFade() == 0) {
        var_v0 = 1;
        *(u16 *)(var_v1 + 2) |= 1;
        AreaSelect_StartCursorDropIn();
        if (*(s32 *)(var_v1 + 0x14) != 0) {
            AreaSelect_StartMobileFlash();
        }
        if ((*(s16 *)var_v1 == -1) || (AreaSelect_GetAreaGateFlag(*(s16 *)var_v1) != 0)) {
            Audio_PlayCue(52);
        }
    }
    return var_v0;
}

/* mkdraft:AreaSelect_UpdateBattleNowSubMenu begin */
extern u32 func_800060E8(void);


// Selection update for the two modes of this fragment's menu, dispatched on sBattleNowMenuState.
// Mode 1 clamps the s16 cursor at node + 0x2, mode 2 the one at node + 0x4, where "node" is
// the object at sSceneContext + 0x20. Every test reads the input halfword at D_80087200 + 8
// afresh; the pointer itself is re-materialized after each Audio_PlayCue call. flags[] holds
// whether
// bit 0 and bit 1 of func_800060E8's low byte are set, i.e. whether cursor entry 0 or 1 may
// be confirmed. Confirming cursor 0 in mode 1 switches to mode 2 (sBattleNowMenuState = 2) with that
// mode's cursor set to 1; bit 0x4000 in mode 2 switches back to mode 1. Returns 1 when a
// confirmation was accepted (AreaSelect_StartCursorConfirm is then called for its switch side effects) and
// -1 when bit 0x4000 was seen in mode 1.

/* Handles input for the Battle Now! submenu: state 1 picks 1P/2P (rejecting unplugged P2 with SFX 5), state 2 picks COM difficulty (Easy/Normal/Hard). Confirming starts the cursor dive via AreaSelect_StartCursorConfirm. */
s32 AreaSelect_UpdateBattleNowSubMenu(void) {
    s32 old_cursor;
    s32 result = 0;
    s32 i;
    u8 *node;
    s32 flags[2];
    u8 mask;

    node = ((u8 *)sSceneContext->unk_20);
    mask = func_800060E8();
    for (i = 0; i < 2; i++) {
        flags[i] = (mask & (1 << i)) != 0;
    }
    switch (sBattleNowMenuState) {
    case 1:
        old_cursor = *(s16 *)(node + 2);
        if (*(u16 *)((u8 *)D_80087200 + 8) & 0x200) {
            *(s16 *)(node + 2) = *(s16 *)(node + 2) - 1;
            if (*(s16 *)(node + 2) < 0) {
                *(s16 *)(node + 2) = 0;
            }
        }
        if (*(u16 *)((u8 *)D_80087200 + 8) & 0x100) {
            *(s16 *)(node + 2) = *(s16 *)(node + 2) + 1;
            if (*(s16 *)(node + 2) >= 2) {
                *(s16 *)(node + 2) = 1;
            }
        }
        if (old_cursor != *(s16 *)(node + 2)) {
            Audio_PlayCue(1);
        }
        if (*(u16 *)((u8 *)D_80087200 + 8) & 0x8000) {
            if (flags[*(s16 *)(node + 2)] != 0) {
                if (*(s16 *)(node + 2) == 0) {
                    sBattleNowMenuState = 2;
                    *(s16 *)(node + 4) = 1;
                    Audio_PlayCue(144);
                } else {
                    result = 1;
                }
            } else {
                Audio_PlayCue(5);
            }
        } else if (*(u16 *)((u8 *)D_80087200 + 8) & 0x4000) {
            result = -1;
            Audio_PlayCue(3);
        }
        break;
    case 2:
        old_cursor = *(s16 *)(node + 4);
        if (*(u16 *)((u8 *)D_80087200 + 8) & 0x200) {
            *(s16 *)(node + 4) = *(s16 *)(node + 4) - 1;
            if (*(s16 *)(node + 4) < 0) {
                *(s16 *)(node + 4) = 0;
            }
        }
        if (*(u16 *)((u8 *)D_80087200 + 8) & 0x100) {
            *(s16 *)(node + 4) = *(s16 *)(node + 4) + 1;
            if (*(s16 *)(node + 4) >= 3) {
                *(s16 *)(node + 4) = 2;
            }
        }
        if (old_cursor != *(s16 *)(node + 4)) {
            Audio_PlayCue(1);
        }
        if (*(u16 *)((u8 *)D_80087200 + 8) & 0x8000) {
            result = 1;
        } else if (*(u16 *)((u8 *)D_80087200 + 8) & 0x4000) {
            sBattleNowMenuState = 1;
            Audio_PlayCue(3);
        }
        break;
    }
    if (result == 1) {
        AreaSelect_StartCursorConfirm();
    }
    return result;
}
/* mkdraft:AreaSelect_UpdateBattleNowSubMenu end */

/* Polls the suspend-battle prompt result; once != -1, stores (result != 0) into sAreaSelectContext.resumeSuspendFlag (+0x24) and returns 1. */
s32 AreaSelect_PollSuspendPromptResult(void) { s32 result = 0; s32 value = AreaSelect_GetSuspendPromptResult(); if (value != -1) { result = 1; if (value == 0) { sSceneContext->unk_24 = 0; } else { sSceneContext->unk_24 = 1; } } return result; }

extern void AreaSelect_StartConfirmBurst(s16, s16, u8 *, u8 *);
/* Resets the exit delay timer and spawns the 16-star radial burst at the Ditto cursor's position for gate entries (Battle Now! #FFFFFF/#FFFF00, White City #FFFFFF/#00FFFF, Event Battle #FFFFFF/#FF0000). */
void AreaSelect_TriggerConfirmBurst(s32 arg0) {
    s16 coords[2];
    s32 pad[2];
    u8 *record;

    record = sAreaConfigs + arg0 * 0x34;
    sSceneExitTimer = 0;
    if (*(s16 *)(record + 4) != 0) {
        AreaSelect_GetCursorPosition(coords);
        AreaSelect_StartConfirmBurst(coords[0], coords[1], record + 0x24, record + 0x27);
    }
}

/* Counts frames between the confirm burst and fade-out to white: 15 frames if the suspend prompt is active, else 30 frames. */
s32 AreaSelect_UpdateExitDelay(void) { s32 result = 0; s32 limit; if (AreaSelect_IsSuspendPromptActive()) limit = 15; else limit = 30; sSceneHeaderAlias[2] = sSceneHeaderAlias[2] + 1; if (sSceneHeaderAlias[2] >= limit) result = 1; return result; }

extern s32 Save_SuspendHeaderIsValid(s32);
extern void Audio_FadeOutMusic(s32);
extern void StageContext_SetClearColor(u16);
extern s32 StageFade_StartFromTransparent(s32);
/* Drives Mode Select states 0..9: fade-in, browse (including C-Right Round 2 toggle with SFX 0x12 when unlocked), Battle Now! submenu (3-4), suspend prompt (6), exit delay (7), fade-out to white/black (8), and exit (9). */
s32 AreaSelect_StepStateMachine(s32 arg0) {
    s32 state = arg0;
    s32 v;
    s16 *countdown = &sBackdropFadeState.countdown;
    s16 *activeBuffer = &sBackdropFadeState.active_buffer;

    switch (state) {
    case 0:
        if (StageContext_GetFadeMode() == 0) {
            state = 1;
        }
        break;
    case 1:
        if (AreaSelect_UpdateFadeIn() != 0) {
            state = 2;
            *countdown = 2;
        }
        break;
    case 2:
        guRandom();
        if (AreaSelect_IsCursorIdle() != 0 && sRound2Unlocked != 0 && (*(u16 *)((u8 *)D_80087200 + 8) & 1)) {
            s16 *p = ((s16 *)sSceneContext->unk_20);
            *p ^= 1;
            Audio_PlayCue(0x12);
        }
        v = AreaSelect_GetCursorResult();
        switch (v) {
        case 0:
            *(s32 *)sSceneContext = v;
            state = 3;
            sSceneExitTimer = 0;
            AreaSelect_SetMessageWindowAnimMode(3);
            sBattleNowMenuState = 1;
            break;
        case 1:
            *(s32 *)sSceneContext = v;
            if (Save_SuspendHeaderIsValid(((s32)sSceneContext->unk_20) + 8) != 0) {
                state = 6;
                AreaSelect_OpenSuspendPrompt();
                sSceneContext->unk_26 = 1;
            } else {
                state = 7;
                AreaSelect_TriggerConfirmBurst(v);
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            *(s32 *)sSceneContext = v;
            state = 7;
            AreaSelect_TriggerConfirmBurst(v);
            break;
        case -2:
            *(s32 *)sSceneContext = -1;
            state = 8;
            StageContext_SetClearColor(1);
            StageFade_StartFromTransparent(5);
            Audio_FadeOutAllForStage(0xF);
            break;
        }
        switch (state) {
        case 7:
            *countdown = -1;
            break;
        case 6:
            *countdown = 0x14;
            *activeBuffer = 1;
            break;
        }
        break;
    case 3:
        v = AreaSelect_UpdateBattleNowSubMenu();
        if (v != 0) {
            if (v == 1) {
                state = 4;
                sSceneExitTimer = 0;
            } else if (v == -1) {
                state = 2;
                sSceneExitTimer = 0;
                AreaSelect_SetMessageWindowAnimMode(4);
                sBattleNowMenuState = 0;
                AreaSelect_ClearCursorResult();
            }
        }
        break;
    case 4:
        v = AreaSelect_GetCursorResult();
        if (v == 0) {
            state = 7;
            AreaSelect_TriggerConfirmBurst(v);
        }
        if (state == 7) {
            *countdown = -1;
        }
        break;
    case 6:
        if (AreaSelect_PollSuspendPromptResult() != 0) {
            state = 7;
            sSceneExitTimer = 0;
            *countdown = -1;
        }
        break;
    case 7:
        if (AreaSelect_UpdateExitDelay() != 0) {
            state = 8;
            StageContext_SetClearColor(0xFFFF);
            StageFade_StartFromTransparent(5);
            arg0 = (s32)(sAreaConfigs + *(s32 *)sSceneContext * 52);
            if (sSceneContext->unk_24 != 0) {
                Audio_FadeOutAllForStage(5);
            } else {
                switch (*(s16 *)arg0) {
                case 1:
                    Audio_FadeOutAllForStage(5);
                    break;
                case 2:
                    Audio_FadeOutMusic(10);
                    break;
                }
            }
        }
        break;
    case 8:
        if (StageContext_GetFadeMode() == 1) {
            state = 9;
        }
        break;
    }
    return state;
}

/* Runs the Mode Select main loop until state 9. On exit, persists any change to the Round 2 toggle bit back into the options save block (slot 0x14). */
void AreaSelect_RunMainLoop(void) {
    s32 temp_v0;
    s16 temp_v0_2;
    s32 var_s0;
    s32 var_s1;
    s32 new_var;

    var_s0 = 1;
    new_var = StageContext_GetFadeMode();
    if (new_var != 0) {
        var_s0 = 0;
        StageLoader_RunFrames(2);
        StageFade_StartFromOpaque(5);
    }
    var_s1 = 9;
    do {
        Game_ReadInputs();
        AreaSelect_UpdateLandingEffects();
        AreaSelect_UpdateSuspendPrompt();
        AreaSelect_UpdateMessageWindowAnim();
        AreaSelect_DrawScene();
        temp_v0 = AreaSelect_StepStateMachine(var_s0);
        var_s0 = temp_v0;
    } while (temp_v0 != var_s1);
    ;
    if (sInitialRound2Toggle != (*((s16 *) (((u8 *)sSceneContext->unk_20))))) {
        if ((*((s16 *) (((u8 *)sSceneContext->unk_20)))) == 0) {
            *((u16 *) (sOptionsSaveData + 2)) &= 0xFFFE;
        } else {
            *((u16 *) (sOptionsSaveData + 2)) |= 1;
        }
        Save_SetOptions((void *) sOptionsSaveData);
    }
    Save_CommitTypedRecord(0x14, 0);
}

