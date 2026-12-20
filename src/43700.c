#include "global.h"
#include "geo.h"
#include "controller.h"
#include "43700.h"
#include "4C2E0.h"
#include "641E0.h"
#include "7A50.h"
#include "3FBE0.h"
#include "3280.h"
#include "3A00.h"
#include "39C70.h"
#include "40600.h"
#include "36300.h"


/* Geo layout callback in the model preview layout D_80094C64: on call 0 (`arg0` == 0) stores node `arg1` in D_80126F40, which ModelPreview_BuildScene
 * takes as the preview's model node right after process_geo_layout. Returns 0. Stadium 1 twin: PokeIcon_CapturePreviewGeoNode. */
s32 ModelPreview_CaptureGeoNode(s32 arg0, s32 arg1) {
    if (!arg0) {
        D_80126F40 = arg1;
    }
    return 0;
}

/* Clears selection record `arg0` (flags and value). Called by ModelPreview_Create. */
void ModelPreview_ClearSelection(u8 *arg0) {
    PreviewSelectionRecord *rec = (PreviewSelectionRecord *)arg0;

    rec->flags = 0;
    rec->value = 0;
}

extern s32 func_80064728();
/* Stores selection `arg2` in record `arg0` and marks it pending (flag 2). With `arg1` set, `arg2` is a Pokemon record: the species comes from
 * func_80064728, flag 1 is set and Model_ComputeNicknameColorVariant writes its nickname hue to `arg4`. Otherwise `arg2` is a species id and `arg4` is 0.
 * The species is written to `arg3`. Called by ModelPreview_SetSelection. */
void ModelPreview_StoreSelection(u8 *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4) {
    PreviewSelectionRecord *rec = (PreviewSelectionRecord *)arg0;

    if (arg1 != 0) {
        *arg3 = func_80064728(arg2);
        rec->flags |= 1;
        Model_ComputeNicknameColorVariant(arg4, arg2);
    } else {
        *arg3 = arg2;
        rec->flags &= 0xFFFE;
        *arg4 = 0;
    }
    rec->flags |= 2;
    rec->value = arg2;
}

/* Clears the pending flag (2) of selection record `arg0` once ModelPreview_RefreshSelection has applied the selection to the preview model. */
void ModelPreview_ClearSelectionPending(u16 *arg0) {
    *arg0 &= (u16)~2;
}

extern void GeoCamera_SetViewport(void *, s16, s16, s16, s32);
extern void GeoCamera_SetPerspective(void *, f32, f32, f32);
/* Builds the preview's scene from geo layout D_80094C64 in its own pool and
 * sets the camera viewport and a 30 degree perspective. */
void ModelPreview_BuildScene(u8 *arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4) {
    s32 temp;

    temp = MainPool_AllocState(main_pool_get_available(), 0);
    ((ModelPreviewState *)arg0)->layout = (unk_func_80042BC0 *)process_geo_layout(temp, &D_80094C64);
    ((ModelPreviewState *)arg0)->model = (unk_func_800430A0 *)D_80126F40;
    MainPool_FinalizeAllocation(temp);
    GeoCamera_SetViewport(((ModelPreviewState *)arg0)->layout->unk_0C, arg1, arg2, arg3, arg4);
    GeoCamera_SetPerspective(((ModelPreviewState *)arg0)->layout->unk_0C, 30.0f, 100.0f, 12800.0f);
}

ModelPreviewState *ModelPreview_Create(void *resource, s32 width, s32 height) {
    ModelPreviewState *state;

    state = main_pool_alloc(sizeof(ModelPreviewState), 0);
    if (state != NULL) {
        state->flags = 0x106;
        state->clearColor = 1;
        state->callback = NULL;
        state->countdown = 0;
        state->rotationStep = 0;
        state->width = width;
        state->height = height;
        state->scale = 1.0f;
        state->resource = resource;
        state->layout = NULL;
        state->model = NULL;
        state->image = (GfxImage *)GfxImage_Allocate(0, 2, width, height, 0);
        state->depth = GfxImage_Allocate(0, 2, width, height, 1);
        GfxImage_AttachDepthBuffer((u8 *)state->image, state->depth);
        ModelPreview_BuildScene((u8 *)state, 0, 0, width, height);
        ModelPreview_ClearSelection(state->selection);
    }
    return state;
}

/* Sets preview `arg0`'s clearColor, the RGBA16 fill that ModelPreview_ClearImage writes with GfxImage_FillCurrent when no background callback is set.
 * Returns 0 if `arg0` is NULL, otherwise 1. */
s32 ModelPreview_SetClearColor(u8 *arg0, u16 arg1) { s32 result = 0; if (arg0 != NULL) { ((ModelPreviewState *)arg0)->clearColor = arg1; result = 1; } return result; }

/* Sets preview `arg0`'s background callback, which ModelPreview_ClearImage calls (then clearing only the depth buffer) instead of filling the image
 * with clearColor. Returns 0 if `arg0` is NULL, otherwise 1. */
s32 ModelPreview_SetBackgroundCallback(u8 *arg0, s32 arg1) { s32 result = 0; if (arg0 != NULL) { ((ModelPreviewState *)arg0)->callback = (void *)arg1; result = 1; } return result; }

extern s32 func_80064728(u8 *);
extern f32 SpeciesModel_GetScale(s32);
extern s32 SpeciesModel_GetPosition(s32, Vec3f *);
extern void ModelRenderer_ClearDisplayObject(S1_unk_D_86002F58_004_000 *);
extern void Model_InitDisplayObject(S1_unk_D_86002F58_004_000 *, s16, s16, void *);
extern s32 SceneObject_SetModelVariant(S1_unk_D_86002F58_004_000 *, s32, u16);
extern s32 ModelAnim_SetResourceAnimation(SceneLoadContext *, S1_unk_D_86002F58_004_000 *, s32);
// Resolve the pending record/species selection into the preview display object.
void ModelPreview_RefreshSelection(void *state) {
    PreviewSelectionRecord *selection = (PreviewSelectionRecord *)((ModelPreviewState *)state)->selection;
    unk_func_80042D94 *record;
    s32 species;
    u16 variant;
    if (selection->flags & 1) {
        record = (unk_func_80042D94 *)selection->value;
        species = func_80064728((u8 *)record);
        variant = record->unk_16;
    } else {
        species = selection->value;
        variant = 0;
    }
    ((ModelPreviewState *)state)->rotationStep = 256;
    ((ModelPreviewState *)state)->countdown = 0;
    ((ModelPreviewState *)state)->scale = SpeciesModel_GetScale(species);
    SpeciesModel_GetPosition(species, (Vec3f *)((u8 *)((ModelPreviewState *)state)->model + 0x24));
    *(Vec3s *)((u8 *)((ModelPreviewState *)state)->model + 0x1E) = D_800948DC;
    ModelRenderer_ClearDisplayObject(((ModelPreviewState *)state)->model);
    Model_InitDisplayObject((u8 *)((ModelPreviewState *)state)->model, 0, (s16)species, ((PreviewResourceView *)((ModelPreviewState *)state)->resource)->model->models[0]);
    SceneObject_SetModelVariant(((ModelPreviewState *)state)->model, species, variant);
    ModelAnim_SetResourceAnimation((SceneLoadContext *)((ModelPreviewState *)state)->resource, ((ModelPreviewState *)state)->model, 1);
    ((u8 *)((ModelPreviewState *)state)->model)[2] &= ~0x40;
    ((u8 *)((ModelPreviewState *)state)->model)[2] |= 0x80;
    ModelPreview_ClearSelectionPending((u16 *)selection);
}

extern s32 SceneLoader_RequestModelLoad(s32, u16, Func80041FA0State, s32);
extern void SceneLoader_WaitModelLoad(s32);
s32 ModelPreview_SetSelection(u8 *root, s32 from_record, s32 value, s32 load) {
    s32 result = 0;
    s32 species;
    Func80041FA0State adjustment;
    PreviewSelectionRecord *selection;
    s32 variant;
    selection = (PreviewSelectionRecord *)((ModelPreviewState *)root)->selection;
    if ((selection->flags & 2) == 0) {
        variant = 0;
        ModelPreview_StoreSelection((u8 *)selection, from_record, value, &species, &adjustment.word);
        if (from_record != 0) {
            variant = Pokemon_IsShinyDvs(((unk_func_80042D94 *)value)->unk_16);
        }
        if (load != 0) {
            result = SceneLoader_RequestModelLoad((s32)((ModelPreviewState *)root)->resource, (u16)species, adjustment, variant);
        } else {
            result = 1;
        }
        if (((ModelPreviewState *)root)->flags & 0x100) {
            if (load != 0) {
                SceneLoader_WaitModelLoad((s32)((ModelPreviewState *)root)->resource);
            }
            ModelPreview_RefreshSelection(root);
        }
    }
    return result;
}

/* Shows the Pokemon in party record `arg1` (species, form and shiny DVs),
 * loading its model. */
void ModelPreview_SetPokemon(void* arg0, void* arg1) {
    ModelPreview_SetSelection(arg0, 1, arg1, 1);
}

// Return the model-selection load status consumed by the preview browser.
//@src/fragments/32/fragment32_1B1330.c
s32 ModelPreview_SetSpecies(void *state, s32 species) {
    return ModelPreview_SetSelection(state, 0, species, 1);
}

/* Selects species `arg1` for preview `arg0` without requesting a model load (ModelPreview_SetSelection with from_record 0 and load 0);
 * the Pokedex uses it when the species' model is already loaded in the preview's resource. */
void ModelPreview_SelectSpeciesNoLoad(void* arg0, void* arg1) {
    ModelPreview_SetSelection(arg0, 0, arg1, 0);
}

// Reuse a selection only when both preview states share the same resource.
s32 ModelPreview_TryCopySelection(PreviewSelectionView *dest, PreviewSelectionView *source) {
    s32 result = 0;
    if (dest->resource == source->resource) {
        dest->selection = source->selection;
        dest->resource = source->resource;
        result = 1;
        ModelPreview_RefreshSelection(dest);
    }
    return result;
}

extern s32 SceneLoader_PollModelLoad();
/* Polls the preview's pending 3D model load (SceneLoader_PollModelLoad on its load context). Once the load has finished it applies the selection with
 * ModelPreview_RefreshSelection and returns the first word of the loaded model; otherwise returns 0.
 * The Pokedex and the debug model/icon screens poll it each frame. */
s32 ModelPreview_PollModelLoad(u8 *arg0) {
    s32 result = 0;
    if (SceneLoader_PollModelLoad(((ModelPreviewState *)arg0)->resource, arg0) != 0) {
        result = ((PreviewResourceView *)((ModelPreviewState *)arg0)->resource)->model->unk_00;
        ModelPreview_RefreshSelection((ModelPreviewState *)arg0);
    }
    return result;
}

// Modes 1-3 edit position, 4 edits rotationY, 5 scale, and 6 animation frame.
void ModelPreview_ApplyEditControls(ModelPreviewState *state) {
    state->flags &= ~4;
    state->model->unk_02 &= ~0x20;
    state->model->unk_1E.x = 0;
    switch (D_80094C60) {
    case 1:
        if (D_80087200->buttonsHeld & 0x200) {
            state->model->unk_24.x -= 1.0f;
        }
        if (D_80087200->buttonsHeld & 0x100) {
            state->model->unk_24.x += 1.0f;
        }
        break;
    case 2:
        if (D_80087200->buttonsHeld & 0x200) {
            state->model->unk_24.y -= 1.0f;
        }
        if (D_80087200->buttonsHeld & 0x100) {
            state->model->unk_24.y += 1.0f;
        }
        break;
    case 3:
        if (D_80087200->buttonsHeld & 0x200) {
            state->model->unk_24.z -= 1.0f;
        }
        if (D_80087200->buttonsHeld & 0x100) {
            state->model->unk_24.z += 1.0f;
        }
        break;
    case 4:
        if (D_80087200->buttonsHeld & 0x200) {
            state->model->unk_1E.y -= 64;
        }
        if (D_80087200->buttonsHeld & 0x100) {
            state->model->unk_1E.y += 64;
        }
        break;
    case 5:
        if (D_80087200->buttonsHeld & 0x200) {
            state->scale -= 0.1f;
        }
        if (D_80087200->buttonsHeld & 0x100) {
            state->scale += 0.1f;
        }
        break;
    case 6: {
        unk_func_800430A0 *model = state->model;
        s16 maximum = model->unk_44->unk_0A - 1;
        s16 frame = model->unk_48 >> 16;
        s32 buttons = D_80087200->buttonsRepeat;
        if ((buttons & 0x200) && frame > 0) {
            frame--;
        }
        if ((buttons & 0x100) && frame < maximum) {
            frame++;
        }
        model->unk_48 = frame << 16;
        break;
    }
    }
}

/*
 * Reads buttonsHeld from D_80087200 and nudges arg1 (Vec3s) by 0x400 per held direction. arg0 == 0
 * selects buttons 0x800 (+x), 0x400 (-x), 0x200 (+y) and 0x100 (-y); any other arg0 selects 8, 4, 2
 * and 1 for the same four directions. Returns 1 if any of the four buttons was held, otherwise 0.
 * Called by ModelPreview_Update (same file).
 * pj64 (Dec 20 hunt on a382167): hit in scene "pokedex entry", called from ModelPreview_Update+0x44. */
s32 func_8004335C(s32 arg0, u8 *arg1) {
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_v0;
    s32 result;

    result = 0;
    if (arg0 == 0) {
        var_v0 = 0x800;
        var_a0 = 0x400;
        var_a1 = 0x200;
        var_a2 = 0x100;
    } else {
        var_v0 = 8;
        var_a0 = 4;
        var_a1 = 2;
        var_a2 = 1;
    }
    if ((D_80087200->buttonsHeld & var_v0) != 0) {
        result = 1;
        ((Vec3s *)arg1)->x = ((Vec3s *)arg1)->x + 0x400;
    }
    if ((D_80087200->buttonsHeld & var_a0) != 0) {
        result = 1;
        ((Vec3s *)arg1)->x = ((Vec3s *)arg1)->x - 0x400;
    }
    if ((D_80087200->buttonsHeld & var_a1) != 0) {
        result = 1;
        ((Vec3s *)arg1)->y = ((Vec3s *)arg1)->y + 0x400;
    }
    if ((D_80087200->buttonsHeld & var_a2) != 0) {
        result = 1;
        ((Vec3s *)arg1)->y = ((Vec3s *)arg1)->y - 0x400;
    }
    return result;
}

/*
 * Stub that ignores arg0 and returns 0. Called by ModelPreview_Update (same file).
 * pj64 (Dec 20 hunt on a382167): hit in scene "pokedex entry", called from ModelPreview_Update+0x58. */
s32 func_80043444(u8 *arg0) { return 0; }

// Advance rotationY while damping rotationX back to zero.
void ModelPreview_UpdateAutoRotation(u8 *state) {
    s16 step;
    s16 increment;
    Vec3s *rotation = &((ModelPreviewState *)state)->model->unk_1E;

    if (((ModelPreviewState *)state)->rotationStep < 256) {
        ((ModelPreviewState *)state)->rotationStep += 16;
    }
    rotation->y += ((ModelPreviewState *)state)->rotationStep;
    increment = ((ModelPreviewState *)state)->rotationStep;
    step = (rotation->x < 0 ? -rotation->x : rotation->x) / 12;
    if (step < 8) {
        step = 8;
    }
    if (step < increment) {
        increment = step;
    }
    rotation->x = Math_StepToS(rotation->x, 0, increment);
}

extern s32 func_8004335C();
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
/* Per-frame update: applies the edit controls when enabled, handles stick
 * rotation (flag 2) and resumes auto rotation (flag 4) 120 frames after the
 * last input, then applies the preview scale to the model. */
void ModelPreview_Update(u8 *arg0) {
    s32 result;
    u16 flags;
    s16 countdown;
    f32 scale;

    result = 0;
    if (D_80094C60 != 0) {
        ModelPreview_ApplyEditControls((ModelPreviewState *)arg0);
    }
    flags = ((ModelPreviewState *)arg0)->flags;
    if (((ModelPreviewState *)arg0)->flags & 2) {
        result = func_8004335C((((ModelPreviewState *)arg0)->flags & 1) != 0, &((ModelPreviewState *)arg0)->model->unk_1E);
        if (result == 0) {
            result = func_80043444((u8 *)&((ModelPreviewState *)arg0)->model->unk_1E);
        }
    }
    if (result != 0) {
        ((ModelPreviewState *)arg0)->rotationStep = 0;
        ((ModelPreviewState *)arg0)->countdown = 0x78;
    } else if (((ModelPreviewState *)arg0)->flags & 4) {
        countdown = ((ModelPreviewState *)arg0)->countdown;
        if (countdown > 0) {
            ((ModelPreviewState *)arg0)->countdown = countdown - 1;
        } else {
            ModelPreview_UpdateAutoRotation(arg0);
        }
    }
    scale = ((ModelPreviewState *)arg0)->scale;
    Vec3f_SetComponentsDuplicate(((ModelPreviewState *)arg0)->model->unk_30, scale, scale, scale);
}

extern void GfxImage_ClearDepthRectangle();
/* Clears the preview image to its clear color, or draws the preview's
 * background callback and clears only the depth buffer. */
void ModelPreview_ClearImage(u8 *arg0) {
    ModelPreviewState *state = (ModelPreviewState *)arg0;
    void (*callback)();
    callback = (void (*)())state->callback;
    if (callback == NULL) {
        GfxImage_FillCurrent(&D_800D0510, state->clearColor);
    } else {
        callback(state);
        gDPPipeSync(D_800D0510++);
        gDPSetTexturePersp(D_800D0510++, G_TP_PERSP);
        GfxImage_ClearDepthRectangle(&D_800D0510, 0, 0, state->width, state->height);
    }
}

extern void ModelPreview_Update();
extern void ModelPreview_ClearImage();
/* Updates the preview, renders its scene into the preview image and returns
 * the image's pixels. */
s32 ModelPreview_Render(u8 *arg0) {
    ModelPreviewState *state = (ModelPreviewState *)arg0;

    ModelPreview_Update(state);
    GfxImage_SetRenderTarget(&D_800D0510, state->image);
    ModelPreview_ClearImage(state);
    GeoRender_AdvanceFrameCounter();
    Geo_RenderRootNode((u8 *)state->layout);
    return (s32)state->image->img_p;
}

/*
 * Stores value in D_80094C60 when 0 <= value < 7; other values are ignored. No caller found in code or data statically.
 */
void func_800436CC(s32 value) { if (value >= 0 && value < 7) D_80094C60 = value; }


/*
 * Returns D_80094C60. No caller found in code or data statically.
 */
s32 func_800436E8(void) {
    return D_80094C60;
}
