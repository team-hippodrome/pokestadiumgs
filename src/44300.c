#include "global.h"
#include "44300.h"
#include "641E0.h"
#include "7A50.h"
#include "39C70.h"
#include "3EA20.h"
#include "3280.h"
#include "3A00.h"
#include "40600.h"
#include "geo.h"


extern s32 D_80094CF0; s32 func_80043700(s32 arg0, s32 arg1) { if (!arg0) { D_80094CF0 = arg1; } return 0; }

extern void GeoCamera_SetViewport(void *, s16, s16, s16, s32);
extern void GeoCamera_SetPerspective(void *, f32, f32, f32);
/* Builds an icon render list's scene from geo layout D_80094CF8 in its own pool
 * and sets the camera viewport for icons of `arg1` x `arg2` pixels. Same role
 * as Stadium 1's PokeIcon_InitRenderScene. */
void PokeIcon_InitRenderScene(void *arg0, s32 arg1, s32 arg2) {
    void *camera;
    s32 state;
    PokeIconList44300 *list = (PokeIconList44300 *)arg0;

    state = MainPool_AllocState(main_pool_get_available(), 0);
    list->geoRoot = (unk_func_80043714 *)process_geo_layout(state, &D_80094CF8);
    list->model = (unk_func_80043C14 *)D_80094CF0;
    MainPool_FinalizeAllocation(state);
    camera = list->geoRoot->unk_0C;
    GeoCamera_SetViewport(camera, 0, 0, arg1, arg2);
    GeoCamera_SetPerspective(camera, 30.0f, 100.0f, 12800.0f);
}

// Render slot of a PokeIcon_CreateRenderList list, 0x24 bytes; PokeIcon_SetSlotBackdropCallback sets unk_20.

// Render list made by PokeIcon_CreateRenderList; PokeIcon_InitRenderScene sets the geo layout at 0x14 and
// D_80094CF0 at 0x18.


// Same code as Pokemon Stadium's PokeIcon_CreateRenderList (src/poke_icon.c): allocates
// arg1 slots, each with an arg2 x arg3 16-bit color image cleared to 0 and sharing the
// depth image, then sets up the scene with PokeIcon_InitRenderScene. GS clears the fields that
// Pokemon Stadium fills with -1 and gSpeciesDisplayTable, and also clears slot words
// 0x1C and 0x20.
PokeIconList44300 *PokeIcon_CreateRenderList(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    PokeIconList44300 *list = main_pool_alloc(sizeof(PokeIconList44300), 0);

    if (list != NULL) {
        list->flags = 0;
        list->count = arg1;
        list->current = 0;
        list->delay = 0;
        list->loadContext = arg0;
        list->slots = main_pool_alloc(arg1 * sizeof(PokeIconSlot44300), 0);
        list->depth = NULL;
        list->geoRoot = 0;
        list->model = 0;

        if (arg0 != NULL) {
            list->depth = GfxImage_Allocate(0, 2, arg2, arg3, 1);
        }

        for (i = 0; i < arg1; i++) {
            list->slots[i].flags = 0;
            list->slots[i].fillColor = 0;
            list->slots[i].subject = 0;
            list->slots[i].image = (GfxImage *)GfxImage_Allocate(0, 2, arg2, arg3, 0);
            list->slots[i].callback = 0;
            _bzero(list->slots[i].image->img_p, arg2 * arg3 * 2);
            if (list->depth != NULL) {
                GfxImage_AttachDepthBuffer((u8 *)list->slots[i].image, list->depth);
            }
        }

        PokeIcon_InitRenderScene(list, arg2, arg3);
    }
    return list;
}
extern s32 SpeciesModel_GetFrame(s32);
extern void SpeciesModel_GetPosition(s32, void *);
extern f32 SpeciesModel_GetScale(s32);
// Points slot arg1 at a species (arg2 == 0) or a party record (arg2 != 0, arg3 is
// the record) and marks it for rendering.
/**
 * Points icon slot arg1 of a PokeIconList44300 (made by PokeIcon_CreateRenderList; slots are 0x24 bytes, rendered by PokeIcon_RenderSlot) at a species (arg2 == 0, arg3 is the species id) or at a Pokemon record (arg2 != 0, arg3 is the record pointer; the species comes from Pokemon_GetDisplaySpecies) and flags it for rendering (slot flag 1, plus 2 for a record). Also reads the model's default offset and scale for the species via SpeciesModel_GetPosition/SpeciesModel_GetScale.
 * Called by PokeIcon_SetSlotSpecies (//@src/44300.c), PokeIcon_SetSlotPokemon (//@src/44300.c).
 * Runtime (pj64-pokestadium-debug US, Battle Now team select, where each Pokemon box shows its rendered portrait):
 * PokeIcon_SetSlotPokemon calls it for slots 0-11 with each team member's record. Its pending bit (slot flag 1) is
 * what PokeIcon_UpdateListLoads scans to load the model and call PokeIcon_RenderSlot.
 */
s32 PokeIcon_SetSlotSubject(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 pad_frame[2];
    s32 sp24;
    PokeIconSlot44300 *slots;
    s32 var_a0;
    PokeIconSlot44300 *temp_s0;
    s32 offset;
    s32 var_v1 = 0;

    if ((arg0 != NULL) && (arg1 < ((PokeIconList44300 *)arg0)->count)) {
        slots = ((PokeIconList44300 *)arg0)->slots;
        if (slots != NULL) {
            offset = arg1 * sizeof(PokeIconSlot44300);
            temp_s0 = (PokeIconSlot44300 *)((u32)slots + offset);
            temp_s0->flags = 0;
            if (arg2 != 0) {
                var_a0 = Pokemon_GetDisplaySpecies((u8 *)arg3);
                temp_s0->flags |= 2;
            } else {
                var_a0 = arg3;
            }
            temp_s0->rotationY = 0;
            temp_s0->flags |= 1;
            sp24 = var_a0;
            temp_s0->frame = SpeciesModel_GetFrame(var_a0);
            SpeciesModel_GetPosition(sp24, &temp_s0->position);
            temp_s0->scale = SpeciesModel_GetScale(sp24);
            var_v1 = 1;
            temp_s0->subject = arg3;
        }
    }
    return var_v1;
}

/**
 * Points icon slot arg1 at species arg2 (PokeIcon_SetSlotSubject with arg2 == 0).
 * Called by func_8690580C (//@src/fragments/cleffa_game/fragment59_code.c), func_8AF0F2EC
 * (//@src/fragments/earls_pokemon_academy/fragment44_1FD260.c), func_8F400C58
 * (//@src/fragments/debug_creating_icon/fragment72_code.c).
 * PokeIcon_RenderSlot uses the stored value directly as the species when slot flag 2 is clear.
 */
void PokeIcon_SetSlotSpecies(void* arg0, void* arg1, s32 arg2) {
    PokeIcon_SetSlotSubject(arg0, arg1, 0, arg2);
}

/**
 * Points icon slot arg1 at the Pokemon record arg2 (PokeIcon_SetSlotSubject with arg2 != 0).
 * Called by func_8260F7FC (//@src/fragments/battle_prep/fragment20_12C460.c), func_826101B4
 * (//@src/fragments/battle_prep/fragment20_12C460.c).
 * Runtime (pj64-pokestadium-debug US, Battle Now team select, where each Pokemon box shows its rendered portrait):
 * battle_prep's func_8260F7FC calls it for slots 0-11 with the team records. PokeIcon_RenderSlot gets the species with
 * Pokemon_GetDisplaySpecies and the variant from the record's DVs.
 */
void PokeIcon_SetSlotPokemon(void* arg0, void* arg1, s32 arg2) {
    PokeIcon_SetSlotSubject(arg0, arg1, 1, arg2);
}

/**
 * Stores the Y rotation of icon slot arg1 (slot +0x02, copied by PokeIcon_RenderSlot into the model's rotation field
 * at +0x20). PokeIcon_SetSlotPose fills it from the pose table.
 * Called by PokeIcon_SetSlotPose (//@src/44300.c).
 * PokeIcon_RenderSlot copies it into the display object (geo.h S1_unk_D_86002F58_004_000) at +0x20, the Y component of
 * its rotation Vec3s at 0x1E. Runtime (pj64-pokestadium-debug US, Battle Now team select, where each Pokemon box shows
 * its rendered portrait): PokeIcon_SetSlotPose sets values such as 0 and 0x680 here.
 */
s32 PokeIcon_SetSlotRotationY(void *arg0, s32 arg1, s16 arg2) {
    PokeIconSlot44300 *slot;
    s32 var_v1 = 0;

    if ((arg0 != NULL) && (arg1 < ((PokeIconList44300 *)arg0)->count)) {
        if (((PokeIconList44300 *)arg0)->slots != NULL) {
            slot = &((PokeIconList44300 *)arg0)->slots[arg1];
            slot->rotationY = arg2;
            var_v1 = 1;
        }
    }
    return var_v1;
}

/**
 * Stores the animation frame of icon slot arg1 (slot +0x06, passed to ModelAnim_SetFrame by PokeIcon_RenderSlot).
 * PokeIcon_SetSlotPose fills it from the pose table.
 * Called by PokeIcon_SetSlotPose (//@src/44300.c).
 * PokeIcon_RenderSlot passes it to ModelAnim_SetFrame. Runtime (pj64-pokestadium-debug US, Battle Now team select,
 * where each Pokemon box shows its rendered portrait): set by PokeIcon_SetSlotPose.
 */
s32 PokeIcon_SetSlotAnimFrame(void *arg0, s32 arg1, s16 arg2) {
    PokeIconSlot44300 *slot;
    s32 var_v1 = 0;

    if ((arg0 != NULL) && (arg1 < ((PokeIconList44300 *)arg0)->count)) {
        if (((PokeIconList44300 *)arg0)->slots != NULL) {
            slot = &((PokeIconList44300 *)arg0)->slots[arg1];
            slot->frame = arg2;
            var_v1 = 1;
        }
    }
    return var_v1;
}


/**
 * Copies a 12-byte vector into icon slot arg1's position (slot +0x08, which PokeIcon_RenderSlot copies to the model's
 * global position at +0x24). PokeIcon_SetSlotPose fills it from the pose table.
 * Called by PokeIcon_SetSlotPose (//@src/44300.c).
 * PokeIcon_RenderSlot copies it into the display object (geo.h S1_unk_D_86002F58_004_000) at +0x24, its position
 * Vec3f. Runtime (pj64-pokestadium-debug US, Battle Now team select, where each Pokemon box shows its rendered
 * portrait): set by PokeIcon_SetSlotPose.
 */
s32 PokeIcon_SetSlotPosition(CopyState_80043AEC *arg0, s32 arg1, void *arg2) {
    s32 result = 0;

    if (arg0 != NULL && arg1 < arg0->count) {
        if (arg0->rows != NULL && arg2 != NULL) {
            arg0 = (CopyState_80043AEC *)&arg0->rows[arg1];
            ((CopyRow_80043AEC *)arg0)->value = *(CopyValue_80043AEC *)arg2;
            result = 1;
        }
    }
    return result;
}

/**
 * Stores the scale factor of icon slot arg1 (slot +0x14; PokeIcon_RenderSlot writes it to all three model scale
 * components). PokeIcon_SetSlotPose fills it from the pose table.
 * Called by PokeIcon_SetSlotPose (//@src/44300.c).
 * PokeIcon_RenderSlot copies it into the display object (geo.h S1_unk_D_86002F58_004_000) as all three components of
 * its scale Vec3f at +0x30. Runtime (pj64-pokestadium-debug US, Battle Now team select, where each Pokemon box shows
 * its rendered portrait): PokeIcon_SetSlotPose passes values such as 9.25 and 14.0.
 */
s32 PokeIcon_SetSlotScale(void *arg0, s32 arg1, f32 arg2) {
    PokeIconSlot44300 *slot;
    s32 var_v1 = 0;

    if ((arg0 != NULL) && (arg1 < ((PokeIconList44300 *)arg0)->count)) {
        if (((PokeIconList44300 *)arg0)->slots != NULL) {
            slot = &((PokeIconList44300 *)arg0)->slots[arg1];
            slot->scale = arg2;
            var_v1 = 1;
        }
    }
    return var_v1;
}

/**
 * Sets the background fill color of icon slot arg1 (slot +0x04, an RGBA5551 value such as 0x7BDE; PokeIcon_RenderSlot
 * passes it to GfxImage_FillCurrent when the slot has no backdrop callback).
 * Called by func_8F4009A4 (//@src/fragments/debug_creating_icon/fragment72_code.c).
 * PokeIcon_RenderSlot passes it to GfxImage_FillCurrent to clear the slot image when no backdrop callback is set.
 */
s32 PokeIcon_SetSlotFillColor(void *arg0, s32 arg1, u16 arg2) {
    PokeIconSlot44300 *slot;
    s32 var_v1 = 0;

    if ((arg0 != NULL) && (arg1 < ((PokeIconList44300 *)arg0)->count)) {
        if (((PokeIconList44300 *)arg0)->slots != NULL) {
            slot = &((PokeIconList44300 *)arg0)->slots[arg1];
            slot->fillColor = arg2;
            var_v1 = 1;
        }
    }
    return var_v1;
}

/**
 * Sets the backdrop callback of icon slot arg1 (slot +0x20). When set, PokeIcon_RenderSlot calls it with the slot
 * instead of filling the image with the fill color, then clears the depth rectangle.
 * Called by func_8260F7FC (//@src/fragments/battle_prep/fragment20_12C460.c), func_826101B4
 * (//@src/fragments/battle_prep/fragment20_12C460.c), func_8AF0F2EC
 * (//@src/fragments/earls_pokemon_academy/fragment44_1FD260.c). Address taken by PokeIcon_InitRenderScene
 * (//@src/44300.c:31), func_8260F49C (//@src/fragments/battle_prep/fragment20_12C460.c:4151).
 * Runtime (pj64-pokestadium-debug US, Battle Now team select, where each Pokemon box shows its rendered portrait):
 * func_8260F7FC sets the same callback (0x80157124) for every slot.
 */
s32 PokeIcon_SetSlotBackdropCallback(Func80043BD4State *arg0, s32 arg1, s32 arg2) {
    s32 var_v1 = 0;
    if ((arg0 != NULL) && (arg1 < arg0->count)) {
        if (arg0->base != NULL) {
            arg0 = (Func80043BD4State *)&arg0->base[arg1];
            ((PokeIconSlot44300 *)arg0)->callback = arg2;
            var_v1 = 1;
        }
    }
    return var_v1;
}

/* mkdraft:PokeIcon_RenderSlot begin */
extern s8 D_80094CF4;
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void ModelRenderer_ClearDisplayObject(S1_unk_D_86002F58_004_000 *);
extern void Model_InitDisplayObject(S1_unk_D_86002F58_004_000 *, s16, s16, void *);
extern void GeoRender_AdvanceFrameCounter(void);
extern void func_8003C964(s32);
extern void GfxImage_ClearDepthRectangle(Gfx **, s32, s32, s32, s32);
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s16);
extern void ModelAnim_SetResourceAnimation(void *, S1_unk_D_86002F58_004_000 *, s32);
extern s32 SceneObject_SetModelVariant(S1_unk_D_86002F58_004_000 *, s32, u16);
extern void ModelAnim_SetFrame(S1_unk_D_86002F58_004_000 *, s16);

// Three-component vector copied into the model's 0x24 field.

// Textures the icon slots into a shared color/depth pair, choosing one of two
// render paths per slot.


/* Renders slot `arg1`'s Pokemon model (species or party record) into the slot's
 * image over its clear color or background callback. Same as Stadium 1's
 * PokeIcon_RenderSlot. */
void PokeIcon_RenderSlot(PokeIconList44300 *arg0, s32 arg1) {
    void *camera;
    PokeIconSlot44300 *slot;
    void *model0;
    s32 species;
    unk_func_80043E70 *record;
    u16 variant;

    camera = arg0->geoRoot->unk_0C;
    slot = &arg0->slots[arg1];
    model0 = *((unk_func_80043C14_08 *)arg0->loadContext)->unk_38->unk_08;
    if (slot->flags & 2) {
        record = (unk_func_80043E70 *)slot->subject;
        species = Pokemon_GetDisplaySpecies((u8 *)record);
        variant = record->unk_16;
    } else {
        species = slot->subject;
        variant = 0;
    }
    arg0->model->unk_24 = slot->position;
    Vec3f_SetComponentsDuplicate(arg0->model->unk_30, slot->scale, slot->scale, slot->scale);
    arg0->model->unk_20 = slot->rotationY;
    ModelRenderer_ClearDisplayObject(arg0->model);
    // The high halfword of species is the second s16 the model setup reads; the
    // byte-cast form keeps the load as the retail lh rather than a shift.
    Model_InitDisplayObject((u8 *)arg0->model, 0, *(s16 *)((u8 *)&species + 2), model0);
    SceneObject_SetModelVariant((u8 *)arg0->model, species, variant);
    if (D_80094CF4 != -1) {
        arg0->model->unk_A6 = D_80094CF4;
        D_80094CF4 = -1;
    }
    ModelAnim_SetResourceAnimation(arg0->loadContext, arg0->model, 1);
    ModelAnim_SetFrame((u8 *)arg0->model, slot->frame);
    arg0->model->unk_02 &= ~0x40;
    arg0->model->unk_02 |= 0x80;
    Camera_ComputeEyeFromAngles((u8 *)camera + 0xB4, (u8 *)camera + 0xA8, 1250.0f, DEG_TO_BINANG(10), -0xE39);
    GfxImage_SetRenderTarget(&D_800D0510, (s32)arg0->slots[arg1].image);
    GeoRender_AdvanceFrameCounter();
    func_8003C964(3);
    Geo_RenderRootNode((s32)arg0->geoRoot);
    if (slot->callback == 0) {
        GfxImage_FillCurrent(&D_800D0510, slot->fillColor);
    } else {
        // The callback's value is discarded. Declaration-only change: `s32`
        // instead of `void` keeps that return in $v0 across the two packet
        // writes, which is the retail allocation. With `void` the differ scores
        // 420 plain / 385 with FD_RELOC=1.
        // FAKE: the return type does not describe the callee; it exists to hold
        // $v0 live. Score without this cast: 420 plain, 385 relocated.
        ((s32 (*)())slot->callback)(slot);
        gDPPipeSync(D_800D0510++);
        gDPSetTexturePersp(D_800D0510++, G_TP_PERSP);
        GfxImage_ClearDepthRectangle(&D_800D0510, 0, 0, slot->image->width, slot->image->height);
    }
    func_8003C964(1);
    Geo_RenderRootNode((s32)arg0->geoRoot);
}
/* mkdraft:PokeIcon_RenderSlot end */


extern u16 Color_AdjustRGB5551(u16, Func80041FA0State);
extern s32 SceneLoader_PollModelLoad(s32);
extern s32 SceneLoader_WaitModelLoad(s32);
extern s32 SceneLoader_RequestModelLoad(s32, u16, Func80041FA0State, s32);
extern Func80041FA0State Model_ComputeNicknameColorVariant(u8 *);


/* Per-frame step of Pokemon icon list arg0, whose slots are rendered from 3D models into small images. If no load is
 * running, requests the model of the first slot with a pending load (SceneLoader_RequestModelLoad: species from the slot's Pokemon or
 * species id, shiny variant from its DVs). While a load runs, waits for it (arg1 nonzero) or polls it, then renders the
 * slot (PokeIcon_RenderSlot); D_80094D80 frames later it clears the slot's pending bit, recolors its pixels when the list
 * asks for it and returns the slot index. Returns -1 otherwise. Battle prep runs it (hits.tsv). */
s32 PokeIcon_UpdateListLoads(u8 *arg0, s32 arg1) {
    s32 result = -1;

    if (((PokeIconList44300 *)arg0)->delay > 0) {
        ((PokeIconList44300 *)arg0)->delay = ((PokeIconList44300 *)arg0)->delay - 1;
        if (((PokeIconList44300 *)arg0)->delay == 0) {
            PokeIconSlot44300 *slot = &((PokeIconList44300 *)arg0)->slots[((PokeIconList44300 *)arg0)->current];
            Func80041FA0State adjustment;

            result = ((PokeIconList44300 *)arg0)->current;
            slot->flags &= ~1;
            ((PokeIconList44300 *)arg0)->current++;
            if (((PokeIconList44300 *)arg0)->current >= ((PokeIconList44300 *)arg0)->count) {
                ((PokeIconList44300 *)arg0)->current = 0;
            }
            if (((PokeIconList44300 *)arg0)->flags & 2) {
                if (slot->flags & 2) {
                    adjustment = Model_ComputeNicknameColorVariant((u8 *)slot->subject);
                } else {
                    adjustment.word = 0;
                }
                if (adjustment.word != 0) {
                    GfxImage *image = slot->image;
                    s32 total = image->width * image->height;
                    s32 i = 0;
                    u16 *pixels = (u16 *)image->img_p;

                    for (i = 0; i < total; i++, pixels++) {
                        *pixels = Color_AdjustRGB5551(*pixels, adjustment);
                    }
                }
            }
        }
    } else if (((PokeIconList44300 *)arg0)->flags & 1) {
        if ((arg1 != 0) ? SceneLoader_WaitModelLoad((s32)((PokeIconList44300 *)arg0)->loadContext)
                        : SceneLoader_PollModelLoad((s32)((PokeIconList44300 *)arg0)->loadContext)) {
            ((PokeIconList44300 *)arg0)->flags &= ~1;
            PokeIcon_RenderSlot((PokeIconList44300 *)arg0, ((PokeIconList44300 *)arg0)->current);
            ((PokeIconList44300 *)arg0)->delay = D_80094D80;
        }
    } else {
        s32 i;
        PokeIconSlot44300 *slot;

        for (i = 0; i < ((PokeIconList44300 *)arg0)->count; i++) {
            slot = &((PokeIconList44300 *)arg0)->slots[i];
            if (slot->flags & 1) {
                s32 species;
                Func80041FA0State adjustment2;
                s32 variant = 0;
                u16 monId;

                ((PokeIconList44300 *)arg0)->flags |= 1;
                if (slot->flags & 2) {
                    unk_func_80043E70 *mon = (unk_func_80043E70 *)slot->subject;

                    species = Pokemon_GetDisplaySpecies((u8 *)mon);
                    if (((PokeIconList44300 *)arg0)->flags & 2) {
                        adjustment2.word = 0;
                    } else if (((PokeIconList44300 *)arg0)->flags & 4) {
                        adjustment2.word = 0;
                    } else {
                        adjustment2 = Model_ComputeNicknameColorVariant((u8 *)mon);
                    }
                    monId = mon->unk_16;
                    variant = Pokemon_IsShinyDvs(monId);
                } else {
                    species = slot->subject;
                    adjustment2.word = 0;
                }
                if (((PokeIconList44300 *)arg0)->flags & 0x100) {
                    variant = 1;
                }
                SceneLoader_RequestModelLoad((s32)((PokeIconList44300 *)arg0)->loadContext, (u16)species, adjustment2, variant);
                ((PokeIconList44300 *)arg0)->current = i;
                break;
            }
        }
    }
    return result;
}

typedef struct B4410Value B4410Value; typedef struct B4410Entry B4410Entry; typedef struct B4410State B4410State; struct B4410Value { u8 pad[8]; s32 value; }; struct B4410Entry { u8 pad[0x18]; B4410Value *value; u8 tail[8]; }; struct B4410State { u8 pad0[2]; s16 count; u8 pad4[8]; B4410Entry *entries; };
// The pixels of icon arg1's image.
/**
 * Returns the pixel pointer (img_p) of the color image of icon slot arg1. Same role as PokeIcon_GetImage in the
 * Stadium 1 decomp.
 * Called by 5 functions: func_82609A88, func_82609D84 in //@src/fragments/battle_prep/; func_8690C7F0 in
 * //@src/fragments/cleffa_game/; func_8AF1043C in //@src/fragments/earls_pokemon_academy/; func_8F400C58 in
 * //@src/fragments/debug_creating_icon/.
 * Runtime (pj64-pokestadium-debug US, Battle Now team select, where each Pokemon box shows its rendered portrait):
 * called by battle_prep's func_82609A88 while it draws the portraits.
 */
s32 PokeIcon_GetImage(B4410State *arg0, s32 arg1) { s32 result = 0; if (arg1 < arg0->count) { result = arg0->entries[arg1].value->value; } return result; }


/* Returns 1 when no slot of icon list arg0 has its pending-load bit (bit 0, cleared by PokeIcon_UpdateListLoads) set,
 * else 0. Operation fully determined by the body. Battle prep polls it (hits.tsv). */
s32 PokeIcon_IsListIdle(unk_func_80044144_arg0* arg0) {
    s32 var_v1 = 1;
    s32 var_v0;

    for (var_v0 = 0; var_v0 < arg0->unk_02; var_v0++) {
        if (arg0->unk_0C[var_v0].unk_00 & 1) {
            var_v1 = 0;
            break;
        }
    }
    return var_v1;
}

extern s32 IconPose_GetRotationY(s32, s32);
extern s32 IconPose_GetFrame(s32, s32);
extern f32 IconPose_GetScale(s32, s32);
extern void IconPose_GetPosition(s32, s32, void *);
// Poses icon arg1 from row arg3 of the pose table arg2 (PokeIcon_LoadPoseTable).
/**
 * Poses icon slot arg1 from row arg3 of the pose table arg2 (ROM data loaded by PokeIcon_LoadPoseTable): sets rotation
 * Y, animation frame, scale and position from the row.
 * Called by func_8260F7FC (//@src/fragments/battle_prep/fragment20_12C460.c), func_826101B4
 * (//@src/fragments/battle_prep/fragment20_12C460.c), func_8690580C (//@src/fragments/cleffa_game/fragment59_code.c).
 * Runtime (pj64-pokestadium-debug US, Battle Now team select, where each Pokemon box shows its rendered portrait):
 * called by func_8260F7FC for each slot right after PokeIcon_SetSlotPokemon.
 */
s32 PokeIcon_SetSlotPose(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_v1;
    u8 sp28[0xC];
    var_v1 = 0;
    if ((arg0 != 0) && (arg2 != 0)) {
        PokeIcon_SetSlotRotationY(arg0, arg1, (s16)IconPose_GetRotationY(arg2, arg3));
        PokeIcon_SetSlotAnimFrame(arg0, arg1, (s16)IconPose_GetFrame(arg2, arg3));
        PokeIcon_SetSlotScale(arg0, arg1, IconPose_GetScale(arg2, arg3));
        IconPose_GetPosition(arg2, arg3, sp28);
        PokeIcon_SetSlotPosition(arg0, arg1, sp28);
        var_v1 = 1;
    }
    return var_v1;
}

extern s8 D_80094CF4; void func_80044250(s8 value) { D_80094CF4 = value; }
