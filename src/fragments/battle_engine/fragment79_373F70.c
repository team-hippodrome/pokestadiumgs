#include "global.h"
#include "fragment79.h"
#include "fragments/battle_engine_support/fragment27.h"
#include "3FBE0.h"
#include "38A00.h"
#include "3EA20.h"

extern void GeoNode_CreateModelPart(s32, u8 *, s32, u8 *, u8 *, u8 *);
extern u8 D_800948E4[];
/* Initializes a pooled effect model display object, appends it under the effect root node sEffectDisplayRootNode, and hides it initially. */
void BattleAnim_AttachEffectDisplayObject(S1_unk_D_86002F58_004_000 *arg0) {
    GeoNode_CreateModelPart(0, arg0, -1, (u8 *)&D_800948D0, (u8 *)&D_800948DC, D_800948E4);
    GraphNode_AppendChild(sEffectDisplayRootNode, arg0);
    arg0->unk_000.unk_01 &= ~1;
}

/* Initializes the effect display root node sEffectDisplayRootNode and attaches all 32 pooled effect display objects in sEffectDisplayPool. */
void BattleAnim_InitEffectDisplayPool(void) {
    s32 i;

    GeoNode_CreateContainer(0, sEffectDisplayRootNode);
    for (i = 0; i < 32; i++) {
        BattleAnim_AttachEffectDisplayObject(&sEffectDisplayPool[i].shape);
        sEffectDisplayPool[i].inUse = 0;
    }
}

/* Returns the Particle record back-pointer stored in an effect display object's node callback argument. */
Particle *BattleAnim_GetEffectDisplayParticle(S1_unk_D_86002F58_004_000 *arg0) {
    return arg0->unk_000.unk_14;
}

// Claims the first entry of sEffectDisplayPool whose unk_168 is 0 and sets it to 1;
// BattleAnim_FreeEffectDisplayObject clears it again. When all 32 entries are in use, passes
// "Can't Alloc Hms Effect Dynamic"
// to func_84105CA0 and returns NULL.
S1_unk_D_86002F58_004_000 *BattleAnim_AllocEffectDisplayObject(void) {
    s32 i;
    S1_unk_D_86002F58_004_000 *entry;

    entry = NULL;
    for (i = 0; i < 32; i++) {
        if (sEffectDisplayPool[i].inUse == 0) {
            sEffectDisplayPool[i].inUse = 1;
            entry = &sEffectDisplayPool[i].shape;
            break;
        }
    }
    if (entry == NULL) {
        func_84105CA0("Can't Alloc Hms Effect Dynamic");
    }
    return entry;
}

/* Frees a pooled effect display object in sEffectDisplayPool, clears its active flag bit, and resets its renderer state. */
void BattleAnim_FreeEffectDisplayObject(S1_unk_D_86002F58_004_000 *arg0) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (arg0 == &sEffectDisplayPool[i].shape) {
            break;
        }
    }
    if (i == 32) {
        func_84105CA0("Can't Remove Hms Shape");
    }
    sEffectDisplayPool[i].inUse = 0;
    sEffectDisplayPool[i].shape.unk_000.unk_02 &= ~2;
    ModelRenderer_ClearDisplayObject(&sEffectDisplayPool[i].shape);
}
/* Frees the effect display object attached to a particle record if one is bound. */
void BattleAnim_ReleaseParticleDisplayObject(Particle *arg0) {
    S1_unk_D_86002F58_004_000 *ptr = arg0->model;
    if (ptr != NULL) BattleAnim_FreeEffectDisplayObject(ptr);
}

/* Sets the current keyframe of an effect display object's transform animation. */
void BattleAnim_SetModelAnimFrame(S1_unk_D_86002F58_004_000 *arg0, s16 arg1) {
    ModelAnim_SetFrame(arg0, arg1);
}

/* Initializes an effect display object's model geometry from battle animation asset slot sBattleAnimAssetPointers[arg1]. */
void BattleAnim_InitModel(S1_unk_D_86002F58_004_000 *arg0, s16 arg1) {
    Model_InitDisplayObject(arg0, 0, -1, sBattleAnimAssetPointers[arg1]);
}

extern void ModelAnim_BindTransformCurve(u8 *, s32, s32, s32);
/* Binds a forward-playing transform animation curve from sBattleAnimAssetPointers[arg1] to an effect display object. */
void BattleAnim_BindModelAnim(S1_unk_D_86002F58_004_000 *arg0, s16 arg1) {
    ModelAnim_BindTransformCurve(arg0, 0, sBattleAnimAssetPointers[arg1], 0x10000);
}

/* Binds a reverse-playing transform animation curve from sBattleAnimAssetPointers[arg1] and seeks to its final frame. */
void BattleAnim_BindModelAnimReversed(S1_unk_D_86002F58_004_000 *arg0, s16 arg1) {
    ModelAnim_BindTransformCurve(arg0, 0, sBattleAnimAssetPointers[arg1], 0xFFFF0000);
    ModelAnim_SetFrame(arg0, (s16)((arg0->unk_040.unk_04)->unk_0A - 1));
}

/* Seeks an effect display object's bound transform animation to its final frame. */
void BattleAnim_SetModelAnimEndFrame(S1_unk_D_86002F58_004_000 *arg0) {
    ModelAnim_SetFrame(arg0, (s16)((arg0->unk_040.unk_04)->unk_0A - 1));
}

/* Returns 1 if a display object's transform animation frame counter unk_040.unk_08 has reached zero, or 0 otherwise. */
s32 BattleAnim_IsModelAnimComplete(S1_unk_D_86002F58_004_000 *arg0) {
    s32 result = 0;
    if (arg0->unk_040.unk_08 == 0) {
        result = 1;
    }
    return result;
}

/* Computes a particle's world anchor position unk_38 from a shared anchor slot, arena origin, side offset, owner bone/center, underground clamp, or cached anchor sParticleCachedAnchorPos. */
void BattleAnim_UpdateParticleAnchor(Particle *arg0) {
    BattleEffectEmitter *obj;
    s32 var;
    s32 index;

    // The vector at unk_38 is written and also passed by address; giving it a
    // named f32* local costs one more stack slot and grows the frame.
    obj = arg0->descriptor;
    if (obj->spawn != NULL && obj->spawn->anchor != NULL && obj->spawn->anchor->kind == 1) {
        arg0->anchor.x = sParticleSharedAnchors[obj->spawn->anchor->index].x;
        arg0->anchor.y = sParticleSharedAnchors[obj->spawn->anchor->index].y;
        arg0->anchor.z = sParticleSharedAnchors[obj->spawn->anchor->index].z;
    } else {
        if (ParticleMath_HasBits(&obj->flags, 0x1000000)) {
            arg0->anchor.x = 0.0f;
            arg0->anchor.y = 0.0f;
            arg0->anchor.z = 0.0f;
        } else if (ParticleMath_HasBits(&obj->flags, 0x4000000)) {
            arg0->anchor.x = BattleActor_GetSideSign(arg0->owner) * -150.0f;
            arg0->anchor.y = 0.0f;
            arg0->anchor.z = 0.0f;
        } else if (ParticleMath_HasBits(&obj->flags, 0x100000)) {
            BattleActor_GetDefaultAnchorPosition(arg0->owner, &arg0->anchor);
            if (obj != NULL) {
                if (ParticleMath_HasBits(&obj->flags, 0x40000)) {
                    arg0->anchor.y = 0.0f;
                } else if (ParticleMath_HasBits(&obj->flags, 0x80000)) {
                    arg0->anchor.y = BattleActor_GetGroundClearanceY(arg0->owner);
                }
            }
        } else {
            if (ParticleMath_HasBits(&obj->flags, 0x200000)) {
                var = 100;
            } else {
                var = arg0->side;
            }
            // The vector at unk_38 is the third argument (a2) of
            // GeoRender_FindAnchorPosition; BattleActor_GetDefaultAnchorPosition rewrites it when the call returns 0.
            if (!GeoRender_FindAnchorPosition(&arg0->owner->displayObject, var, &arg0->anchor)) {
                BattleActor_GetDefaultAnchorPosition(arg0->owner, &arg0->anchor);
            }
            if (obj != NULL) {
                if (ParticleMath_HasBits(&obj->flags, 0x40000)) {
                    arg0->anchor.y = 0.0f;
                } else if (ParticleMath_HasBits(&obj->flags, 0x80000)) {
                    arg0->anchor.y = BattleActor_GetGroundClearanceY(arg0->owner);
                }
            }
        }
        index = BattleActor_GetSideIndex(arg0->owner);
        if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
            if (!ParticleMath_HasBits(&obj->flags2, 8)) {
                if (!ParticleMath_HasBits(&obj->flags, 0x40000)) {
                    arg0->anchor.x = arg0->owner->displayObject.unk_024.x;
                    arg0->anchor.z = arg0->owner->displayObject.unk_024.z;
                    arg0->anchor.y = arg0->owner->displayObject.unk_024.y + BattleActor_GetHeightAboveBase(arg0->owner);
                    if (arg0->anchor.y >= 30.0f) {
                        arg0->anchor.y = 30.0f;
                    }
                    if (ParticleMath_HasBits(&obj->flags, 0x80000)) {
                        arg0->anchor.y = 0.0f;
                    }
                }
            }
        }
        if (ParticleMath_HasBits(&obj->flags2, 0x20)) {
            arg0->origin.x = 0.0f;
            arg0->origin.y = 0.0f;
            arg0->origin.z = 0.0f;
            arg0->anchor.x = sParticleCachedAnchorPos.x;
            arg0->anchor.y = sParticleCachedAnchorPos.y;
            arg0->anchor.z = sParticleCachedAnchorPos.z;
        }
    }
}

/* mkdraft:BattleAnim_CreateParticleModel begin */
// Allocates an effect object with BattleAnim_AllocEffectDisplayObject (an entry of sEffectDisplayPool),
// cross-links it with the record arg1 and
// binds the model and animation named by model->unk_14. The object's position
// becomes the sum of the four vectors unk_38, unk_2C, unk_44 and unk_50 of
// arg1; when bit 0x10 of model->unk_08 is set, sParticleCachedAnchorPos also receives the sum
// of the first two.

/* Allocates and links an effect display object for a particle, resolves its initial anchor position, and binds its model geometry and animation. */
S1_unk_D_86002F58_004_000 *BattleAnim_CreateParticleModel(BattleEffectSpawn *arg0, Particle *arg1, s32 arg2) {
    S1_unk_D_86002F58_004_000 *obj;
    ActivePokemon *state;
    BattleEffectEmitter *model;

    obj = BattleAnim_AllocEffectDisplayObject();
    state = arg1->owner;
    model = arg0->source;
    if (obj != NULL) {
        obj->unk_000.unk_14 = arg1;
        arg1->model = obj;
        arg1->side = arg2;
        if (ParticleMath_HasBits(&model->flags, 1)) {
            BattleAnim_GetPointAlongCameraRay(&arg1->anchor, model->look->rayDistance);
        } else {
            BattleAnim_UpdateParticleAnchor(arg1);
        }
        obj->unk_024.x = arg1->anchor.x + arg1->origin.x + arg1->offset.x + arg1->travel.x;
        obj->unk_024.y = arg1->anchor.y + arg1->origin.y + arg1->offset.y + arg1->travel.y;
        obj->unk_024.z = arg1->anchor.z + arg1->origin.z + arg1->offset.z + arg1->travel.z;
        if (ParticleMath_HasBits(&model->flags2, 0x10)) {
            sParticleCachedAnchorPos.x = arg1->anchor.x + arg1->origin.x;
            sParticleCachedAnchorPos.y = arg1->anchor.y + arg1->origin.y;
            sParticleCachedAnchorPos.z = arg1->anchor.z + arg1->origin.z;
        }
        Particle_RecordAnchorPosition(arg1->model, model);
        if (model->look->modelId) {
            BattleAnim_InitModel(obj, model->look->modelId);
            if (state->displayObject.unk_000.unk_02 & 2) {
                obj->unk_000.unk_02 |= 2;
            }
            if (ParticleMath_HasBits(&model->flags2, 2)) {
                obj->animType = 3;
            }
        }
        if (model->look->animId) {
            if (ParticleMath_HasBits(&model->flags, 0x4000)) {
                BattleAnim_BindModelAnimReversed(obj, model->look->animId);
            } else {
                BattleAnim_BindModelAnim(obj, model->look->animId);
            }
            if (ParticleMath_HasBits(&model->flags, 0x8000)) {
                BattleAnim_SetModelAnimEndFrame(obj);
            }
        }
        obj->materialAlpha = arg1->primA;
    }
    return obj;
}
/* mkdraft:BattleAnim_CreateParticleModel end */

/* Allocates an effect display object placed 50 units along the camera ray and initializes asset 0x130 for a mode-4 screen overlay. */
S1_unk_D_86002F58_004_000 *BattleAnim_CreateCameraOverlayModel(Particle *arg0) {
    S1_unk_D_86002F58_004_000 *value;
    value = BattleAnim_AllocEffectDisplayObject();
    if (value != NULL) {
        value->unk_000.unk_14 = arg0;
        arg0->model = value;
        BattleAnim_GetPointAlongCameraRay(&value->unk_024, 50.0f);
        BattleAnim_InitModel(value, 0x130);
    }
    return value;
}
