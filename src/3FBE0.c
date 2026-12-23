#include "229E0.h"
#include "3FBE0.h"
#include "4C2E0.h"
#include "615D0.h"
#include "C180.h"


void ModelRenderer_InitDisplayRoots(void) {
    GeoNode_CreateContainer(0, D_80126420);
    GeoNode_CreateContainer(0, D_80126438);
}

/* Attaches a display object to the main display root D_80126420. Same as
 * Stadium 1's ModelRenderer_AttachDisplayObject. */
void ModelRenderer_AttachDisplayObject(s32 arg0) {
    ModelRenderer_AttachDisplayObjectTo(arg0, D_80126420);
}

/* Sets up `arg0` as a model part node with the default position, rotation and
 * scale, appends it to `arg1` and marks it inactive. */
void ModelRenderer_AttachDisplayObjectTo(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    S1_unk_D_86002F58_004_000 *obj = (S1_unk_D_86002F58_004_000 *)(u32)arg0;

    GeoNode_CreateModelPart(NULL, (void *) arg0, -1, &D_800948D0, &D_800948DC, (S1_Vec3f *) D_800948E4);
    GraphNode_AppendChild(arg1, (void *) arg0);
    obj->unk_000.unk_01 &= ~1;
}

void ModelRenderer_AttachSecondaryDisplayObject(void *arg0) {
    S1_unk_D_86002F58_004_000 *obj = (S1_unk_D_86002F58_004_000 *)arg0;

    GeoNode_CreateModelPart(NULL, arg0, 0, &D_800948D0, &D_800948DC, (S1_Vec3f *) D_800948E4);
    GraphNode_AppendChild(D_80126438, arg0);
    obj->unk_000.unk_01 &= ~1;
}

/* Attaches `data` to a display object, resets its matrix and sets its animation
 * type, model id and default material. Same as Stadium 1's
 * Model_InitDisplayObject. */
void Model_InitDisplayObject(S1_unk_D_86002F58_004_000 *node, s16 animation, s16 model, void *data) {
    GraphNode_AppendChild(node, data);
    MtxF_Identity( (f32 *)&node->unk_060);
    node->animType = animation;
    node->modelId = model;
    node->materialAlpha = 0xFF;
    node->textureMode = 0;
    node->unk_000.unk_01 |= 1;
    node->unk_000.unk_02 &= ~4;
    node->unk_000.unk_02 |= 0x20;
    node->unk_000.unk_02 |= 0x40;
    node->unk_000.unk_02 &= ~2;
    node->unk_0A0.rgba = 0xFFFFFF00U;
    node->unk_03C.rgba = 0xFFFFFF00U;
    node->poolIndex = 0;
    node->unk_040.unk_00 = -1;
    node->unk_040.unk_04 = NULL;
    node->unk_054.unk_00 = -1;
    node->unk_054.unk_04 = NULL;
    node->unk_000.unk_02 &= ~8;
    if (model >= 0) ModelRenderer_ResetModelState(node);
    func_8006D430((s32)node);
}

/* Detaches a display object's graph and marks it inactive. Same as Stadium 1's
 * ModelRenderer_ClearDisplayObject. */
void ModelRenderer_ClearDisplayObject(S1_unk_D_86002F58_004_000 *arg0) {
    func_8006D438();
    arg0->unk_000.unk_0C = NULL;
    arg0->unk_000.unk_01 = (u8) (arg0->unk_000.unk_01 & 0xFFFE);
}

s32 ModelAnim_SetAnimation(S1_unk_D_86002F58_004_000 *object, s32 animation) {
    s32 result = 0;
    SceneAnimationBank *bank;
    if (object->unk_000.unk_0C != NULL) {
        if (((SceneAnimationAsset *)object->unk_000.unk_0C)->getAnimationBank != NULL) {
            bank = ((SceneAnimationAsset *)object->unk_000.unk_0C)->getAnimationBank(0, 0);
            if (bank != NULL) {
                if (animation == -1) {
                    ModelAnim_ClearTransformChannel((u8 *)object);
                } else if (animation < bank->transformCount) {
                    ModelAnim_BindTransformCurve(object, (s16)animation, bank->transformTracks[animation], 0x10000);
                    result = 1;
                }
            }
        }
    }
    return result;
}

s32 ModelAnim_SetResourceAnimation(SceneLoadContext *resource, S1_unk_D_86002F58_004_000 *object, s32 animation) {
    s32 result = 0;
    SceneAnimationAsset *asset;
    SceneAnimationBank *bank;
    S1_unk_D_86002F58_004_000_040 *channel;
    asset = (SceneAnimationAsset *)((S1_unk_D_86002F58_004_000 *)object)->unk_000.unk_0C;
    bank = asset->getAnimationBank(0, 0);
    channel = &((S1_unk_D_86002F58_004_000 *)object)->unk_040;
    if (animation == -1) {
        ModelAnim_ClearTransformChannel((u8 *)object);
    } else if (animation < bank->transformCount) {
        if (channel->unk_04 != resource->loadedCurve || animation != channel->unk_00) {
            s32 format;
            format = SceneLoader_GetModelBufferIndex((u8 *)bank);
            if (format >= 0) {
                SceneLoader_RequestAnimationLoad(resource, format, *(u16 *)bank, ((SceneAnimationTransfer *)bank->transformTracks)[animation].second);
                SceneLoader_WaitAnimationLoad(resource);
            }
        }
        ModelAnim_BindTransformCurve(object, (s16)animation, resource->loadedCurve, 0x10000);
        result = 1;
    }
    return result;
}

s32 ModelAnim_SetEventTrack(S1_unk_D_86002F58_004_000 *arg0, s32 arg1) { struct CallbackData { char pad[0x2C]; void *(*callback)(s32, s32); } *data; void *result; data = arg0->unk_000.unk_0C; result = data->callback(0, 0); if (arg1 == -1) { ModelAnim_ClearEventTrack(arg0); } else if (arg1 < *(u8 *)((u8 *)result + 5)) { ModelAnim_BindEventTrack(arg0, (s16)arg1, ((s32 *)*(void **)((u8 *)result + 0x10))[arg1]); return 1; } return 0; }

/* Sets display object `arg0`'s fog blend color (unk_0A0) to RGBA `arg1`..`arg4` with Color_SetRGBA.
 * GeoRender_SetMaterialParams copies it into the material state; when the alpha is nonzero GeoRender_SubmitMaterial emits it as the RDP fog color
 * (GeoRender_SetFogColor) with a blend render mode, so the model is tinted toward the color by the alpha amount; alpha 0 turns the tint off.
 * The battle animation timeline sets it per frame from its color track and resets it to (255, 255, 255, 0) (//@src/fragments/battle_engine/fragment79_36F8B0.c).
 * //@src/3D630.c
 * pj64: battle start and move animations call it with (255, 255, 255, alpha); writing FF0000C0 to obj+0xA0 turned the target Pokemon red. */
void Model_SetFogBlendColor(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    Color_SetRGBA((Color_RGBA8 *)&((S1_unk_D_86002F58_004_000 *)(u32)arg0)->unk_0A0, arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF, (u8) (s32) arg4);
}

/* Same operation as Model_SetFogBlendColor: sets display object `arg0`'s fog blend color (unk_0A0) to RGBA `arg1`..`arg4`.
 * A separate copy in the ROM; its only caller is the model callback func_81003768, which applies color D_80128C5C on event 2
 * (//@src/fragments/model_callback_library/fragment26_15EA30.c). */
void Model_SetFogBlendColorAlt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    Color_SetRGBA((Color_RGBA8 *)&((S1_unk_D_86002F58_004_000 *)(u32)arg0)->unk_0A0, arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF, (u8) (s32) arg4);
}

/* Sets the opacity byte at 0x1D (materialAlpha) of scene object arg0 to value; 0xFF is opaque, the value that
 * Model_InitDisplayObject and GeoNode_CreateModelPart (//@src/38A00.c) store. Its readers use it as an opacity level:
 * Geo_RenderRootNode passes it to GeoRender_SetMaterialParams, the renderers put it in the LOD-fraction blend factor
 * of gDPSetPrimColor (//@src/39C70.c, ModelRenderer_SetupSlotColors //@src/6E850.c), the trade machine as env-color alpha
 * and the donphan game as prim/env alpha, and fragment26's combiner switches to its translucent form when it is not 0xFF.
 * Called by Particle_ClearActiveForMoveEnd (resets two models to 0xFF) and Particle_UpdateOwnerModelTint (sets the alpha byte env[3] of an animated
 * env color) in //@src/fragments/battle_engine/fragment79_36F8B0.c. */
void SceneObject_SetMaterialAlpha(S1_unk_D_86002F58_004_000 *arg0, u8 value) { arg0->materialAlpha = value; }

/* Sets display object `arg0`'s environment-map mode (textureMode, 0x1C). GeoRender_SelectEnvMapVariant copies it to the material's textureVariant and
 * GeoRender_EnableTextureGeneration then draws the model with G_TEXTURE_GEN using the 32x32 texture D_1000000 (mode 1) or D_10019D0 (mode 2); 0 is off.
 * The battle engine sets 1 for Harden (move 106) and 2 for Mirror Coat, Metal Claw, Iron Tail and Steel Wing (moves 243, 232, 231, 211)
 * (//@src/fragments/battle_engine/fragment79_381170.c). Stadium 1 used mode 1 as Harden's gold shine.
 * //@src/3D630.c
 * pj64 (Dec 20 hunt on a382167): hit during Harden and Iron Tail battle animations, called from BattleAnim_UpdateMoveTimeline. */
void Model_SetEnvMapMode(S1_unk_D_86002F58_004_000 *arg0, u8 value) { arg0->textureMode = value; }

/* Returns the animation bank record `arg1` of display object `arg0` (D_8009491C when `arg0` is NULL) by calling its asset's getAnimationBank (+0x2C)
 * with (`arg1`, 0); returns 0 when there is no object. Same as Stadium 1's ModelAnim_GetAnimationRecord. No caller found statically in the US build. */
s32 ModelAnim_GetAnimationRecord(S1_unk_D_86002F58_004_000 *arg0, s32 arg1) {
    s32 result = 0;
    SceneAnimationAsset *entry;
    if (arg0 == NULL) arg0 = D_8009491C;
    if (arg0 != NULL) {
        entry = arg0->unk_000.unk_0C;
        result = (*(s32 (**)())((u8 *)entry + 0x2C))(arg1, 0);
    }
    return result;
}

/* Returns the per-model vertex animation state of display object `arg0`: the unknown18 block of its asset's animation bank (getAnimationBank(0, 0)),
 * resolved with Util_ConvertAddrToVirtAddr, or NULL when the object or block is missing.
 * ModelRenderer_ResetModelState, ModelRenderer_AdvanceFrame, ModelRenderer_UpdateModel and ModelRenderer_Draw use it as the state holding the
 * model's three soft-body vertex entries (//@src/6E850.c). */
void *ModelAnim_GetAnimatedModelState(S1_unk_D_86002F58_004_000 *arg0) {
    void *result = NULL;
    SceneAnimationAsset *entry;
    SceneAnimationBank *value;

    entry = arg0->unk_000.unk_0C;
    if (entry != NULL) {
        value = entry->getAnimationBank(0, 0);
        if (value->unknown18 != NULL) {
            result = Util_ConvertAddrToVirtAddr(value->unknown18);
        }
    }
    return result;
}

/* mkdraft:Model_ComputeNicknameColorVariant begin */
extern char *func_80060F68(char *arg0, char *arg1);


/* Derives a Pokemon's model color variant from its nickname, OT id and OT name
 * (nothing for a default nickname). Same as Stadium 1's
 * Model_ComputeNicknameColorVariant. */
ColorAdjustment *Model_ComputeNicknameColorVariant(ColorAdjustment *arg0, unk_func_8003F5AC_arg1 *arg1) {
    char sp50[0x10];
    char sp40[0x10];
    ColorAdjustment sp3C;
    s16 sp3A;
    s16 sp38;
    u8 var_a0;
    UNUSED s32 pad; // FAKE: 4-byte hole between var_a0 and var_v1 keeps the frame at 0x60; without it: 120.
    s8 *var_v1;

    sp3A = SpeciesTable_GetNicknameHueLimit(arg1->species, 0);
    sp38 = SpeciesTable_GetNicknameHueLimit(arg1->species, 1);
    sp3C.raw = 0;
    Text_CopySpeciesName((s32)sp50, arg1->species);
    func_80060F68(sp40, (char *)arg1->unk_34);
    if (arg1->species != 0xEB && HAL_Strcmp((const s8 *)sp40, (const s8 *)sp50) != 0) {
        var_a0 = ((arg1->unk_06 >> 8) & 0xFF) + (arg1->unk_06 & 0xFF);
        if (1) {} // FAKE: empty statement closes the sum before the pointers go live, which is what
                  // keeps var_a0 in a0 and var_v1 in v1; without it the two swap registers: 110.

        var_v1 = arg1->unk_34;
        while (*var_v1) {
            var_a0 += *var_v1++ & 0xFF;
            var_a0 += 0; // FAKE: no-op add; places `andi a0,a0,0xFF` in the loop delay slot. Without it: 120.
        }
        var_v1 = arg1->unk_40;
        while (*var_v1) {
            var_a0 += *var_v1++ & 0xFF;
            var_a0 += 0; // FAKE: same delay-slot filler for the second loop. Without both: 240.
        }
        sp3C.unk_00 = ((((sp38 - sp3A) << 6) * var_a0) / 255) + (sp3A << 6);
    }
    *arg0 = sp3C;
    return arg0;
}
/* mkdraft:Model_ComputeNicknameColorVariant end */

/* mkdraft:Model_ComputeNicknameColorForSpecies begin */
extern char *func_80060F68(char *arg0, char *arg1);


// The same icon tint as Model_ComputeNicknameColorVariant, with the species given separately: Transform (BattleEffect_ApplyTransform) recolours the
// user's form with the target's species and the user's own nickname and trainer. Returns the struct by value like
// Model_ComputeNicknameColorVariant (IDO passed the result through a hidden pointer in a0; was typed SizeResult).
/* Computes a Pokemon's nickname hue shift like Model_ComputeNicknameColorVariant (sum of OT id, nickname and OT name bytes scaled into the
 * species' nickname hue range), but takes that range from species `arg2` instead of the Pokemon's own species.
 * Returns 0 when the Pokemon (`arg1`) is a Smeargle (0xEB) or its nickname equals its species name. Only the hue (unk_00) is set.
 * The battle engine calls it when Transform copies the target species (//@src/fragments/battle_engine/fragment79_393CA0.c).
 * pj64 (Dec 20 hunt on a382167): hit when a nicknamed Ditto used Transform in Free Battle, called from BattleEffect_ApplyTransform+0x2B0. */
SizeResult Model_ComputeNicknameColorForSpecies(u8 *arg1, s32 arg2)
{
    char speciesName[16];
    char nickname[16];
    SizeResult result;
    s16 low;
    s16 high;
    s8 *storedName;
    s8 *p;
    u8 sum;
    low = SpeciesTable_GetNicknameHueLimit(arg2, 0);
    high = SpeciesTable_GetNicknameHueLimit(arg2, 1);
    result.raw = 0;
    Text_CopySpeciesName((s32)speciesName, ((unk_func_8003F5AC_arg1 *)arg1)->species);
    storedName = ((unk_func_8003F5AC_arg1 *)arg1)->unk_34;
    func_80060F68(nickname, (char *)storedName);
    if (((unk_func_8003F5AC_arg1 *)arg1)->species != 0xEB && HAL_Strcmp((const s8 *)nickname, (const s8 *)speciesName) != 0) {
        sum = ((u8)(((unk_func_8003F5AC_arg1 *)arg1)->unk_06 >> 8)) + ((u8)((unk_func_8003F5AC_arg1 *)arg1)->unk_06);
        for (p = ((unk_func_8003F5AC_arg1 *)arg1)->unk_34; *p; p++) {
            sum += *p & 0xff;
        }
        for (p = ((unk_func_8003F5AC_arg1 *)arg1)->unk_40; *p; p++) {
            sum += *p & 0xff;
        }
        result.value = (s16)(((high - low) << 6) * sum / 255 + (low << 6));
    }
    return result;
}
/* mkdraft:Model_ComputeNicknameColorForSpecies end */

/* Zeroes resource list request `arg0` (0x10 bytes) and sets its load context to `arg1`. The battle engine
 * uses these requests to load move effect resources. */
void SceneLoader_InitResourceListRequest(SceneBackgroundRequest *arg0, SceneLoadContext *arg1) {
    _bzero(arg0, 0x10);
    arg0->context = arg1;
}

/*
 * Queues a SceneBackgroundRequest: sets flag 0x80, stores value1 in source and value2 in background.
 * PokeIcon_RequestBackgroundForObject (same file) acts on a request once flag 0x80 is set.
 * Called by BattleAnim_RequestMoveResourcesDefault, BattleAnim_RequestMoveResources and BattleAnim_RequestMoveResourcesAlt (//@src/fragments/battle_engine/fragment79_372DE0.c).
 */
void func_8003F84C(SceneBackgroundRequest *arg0, u32 value1, u32 value2) { arg0->flags |= 0x80; arg0->source = value1; arg0->background = value2; }

/*
 * Clears flag 0x10 of a SceneBackgroundRequest. PokeIcon_RequestBackgroundForObject (same file) also clears it.
 * Called by BattleAnim_RegisterAllAssetTables (//@src/fragments/battle_engine/fragment79_372DE0.c).
 */
void func_8003F864(SceneBackgroundRequest *arg0) { arg0->flags = (u8)(arg0->flags & ~0x10); }

void PokeIcon_RequestBackgroundForObject(SceneBackgroundRequest *request) {
    if (!(request->flags & 0x40) && (request->flags & 0x80)) {
        SceneLoader_RequestResourceListLoad(request->context, request->source, request->background);
        request->flags |= 0x40;
        request->flags &= ~0x10;
        if (request->flags & 0x20) {
            PokeIcon_WaitBackgroundLoad(request->context);
            request->background = (s32)request->context->loadedBackground;
            request->flags &= ~0xE0;
        }
    }
}

/* When SceneLoader_PollResourceListLoad reports the load finished, stores the loaded list in request
 * `arg0`, clears its flags 0xE0 and sets 0x10. */
void SceneLoader_PollResourceListRequest(SceneBackgroundRequest *arg0) {
    if (SceneLoader_PollResourceListLoad(arg0->context)) {
        arg0->background = (s32)arg0->context->loadedBackground, arg0->flags = (arg0->flags & ~0xE0), arg0->flags |= 0x10;
    }
}

/*
 * Returns value % 9. Used as a model variant index for entity kind 0xEB by Pokemon_GetSmeargleVariant (same file).
 * Called by Pokemon_GetSmeargleVariant (same file) and ResourceManager_LoadTextureFile (//@src/4CC20.c, through an extern declaration).
 * pj64 (Dec 20 hunt on a382167): hit in Debug Creating Icon, called from Pokemon_GetSmeargleVariant+0x1C.
 */
s32 func_8003F954(u16 value) { return value % 9; }

/* Returns the model/icon variant of a Pokemon: `arg1` % 9 (func_8003F954) for Smeargle (species 0xEB), 0 for every other species.
 * `arg1` is the Pokemon's DVs word (+0x16, the value Pokemon_IsShinyDvs tests), so a Smeargle's variant 0-8 follows its DVs.
 * SceneObject_SetModelVariant stores it in a display object; Icon_LoadForPokemon picks the matching icon variant (//@src/4CC20.c);
 * battle_prep compares it to tell identical-looking Pokemon apart (//@src/fragments/battle_prep/fragment20_12C460.c). */
s32 Pokemon_GetSmeargleVariant(s32 arg0, u16 arg1) {
    s32 result = 0;
    if (arg0 == 0xEB) {
        result = func_8003F954(arg1);
    }
    return result;
}

s32 SceneObject_SetModelVariant(S1_unk_D_86002F58_004_000 *object, s32 kind, u16 value) {
    s32 result = 0;
    if (object != NULL) {
        object->poolIndex = Pokemon_GetSmeargleVariant(kind, value);
        result = 1;
    }
    return result;
}

