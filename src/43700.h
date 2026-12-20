#ifndef _43700_H_
#define _43700_H_

#include "global.h"

typedef struct unk_func_80042BC0 {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ void *unk_0C;
} unk_func_80042BC0;

typedef struct unk_func_800430A0_44 {
    /* 0x00 */ u8 pad_00[0xA];
    /* 0x0A */ u16 unk_0A;
} unk_func_800430A0_44;

typedef struct unk_func_800430A0 {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 pad_03[0x1B];
    /* 0x1E */ Vec3s unk_1E;
    /* 0x24 */ Vec3f unk_24;
    /* 0x30 */ f32 unk_30[3];
    /* 0x3C */ u8 pad_3C[0x8];
    /* 0x44 */ unk_func_800430A0_44 *unk_44;
    /* 0x48 */ s32 unk_48;
} unk_func_800430A0;

typedef struct unk_func_80042D94 {
    /* 0x00 */ u8 pad_00[0x16];
    /* 0x16 */ u16 unk_16;
} unk_func_80042D94;

typedef struct ModelPreviewState {
    u16 flags, clearColor;
    s16 width, height;
    void *callback;
    s16 countdown, rotationStep;
    f32 scale;
    void *resource;
    unk_func_80042BC0 *layout;
    unk_func_800430A0 *model;
    GfxImage *image;
    u8 *depth;
    u8 selection[8];
} ModelPreviewState;

typedef struct PreviewSelectionRecord { u16 flags, unknown02; u32 value; } PreviewSelectionRecord;

typedef struct { u16 unk_00; u8 unknown02[6]; void **models; } PreviewResourceModel;

typedef struct { u8 unknown00[56]; PreviewResourceModel *model; } PreviewResourceView;

typedef struct { u8 unknown00[64]; void *loadedCurve; } SceneAnimationResource;

typedef struct PreviewSelectionPair {
    u32 first, second;
} PreviewSelectionPair;

typedef struct PreviewSelectionView {
    u8 unknown00[20];
    void *resource;
    u8 unknown18[16];
    PreviewSelectionPair selection;
} PreviewSelectionView;

/* Function prototypes */
s32 ModelPreview_CaptureGeoNode(s32 arg0, s32 arg1);
void ModelPreview_ClearSelection(u8 *arg0);
void ModelPreview_StoreSelection(u8 *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4);
void ModelPreview_ClearSelectionPending(u16 *arg0);
void ModelPreview_BuildScene(u8 *arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4);
ModelPreviewState * ModelPreview_Create(void *resource, s32 width, s32 height);
s32 ModelPreview_SetClearColor(u8 *arg0, u16 arg1);
s32 ModelPreview_SetBackgroundCallback(u8 *arg0, s32 arg1);
void ModelPreview_RefreshSelection(void *state);
s32 ModelPreview_SetSelection(u8 *root, s32 from_record, s32 value, s32 load);
void ModelPreview_SetPokemon(void* arg0, void* arg1);
s32 ModelPreview_SetSpecies(void *state, s32 species);
void ModelPreview_SelectSpeciesNoLoad(void* arg0, void* arg1);
s32 ModelPreview_TryCopySelection(PreviewSelectionView *dest, PreviewSelectionView *source);
s32 ModelPreview_PollModelLoad(u8 *arg0);
void ModelPreview_ApplyEditControls(ModelPreviewState *state);
s32 func_80043444(u8 *arg0);
void ModelPreview_UpdateAutoRotation(u8 *state);
s32 ModelPreview_Render(u8 *arg0);
void func_800436CC(s32 value);
s32 func_800436E8(void);


s32 func_8004335C(s32 arg0, u8 *arg1);
void ModelPreview_Update(u8 *arg0);
void ModelPreview_ClearImage(u8 *arg0);

#endif // _43700_H_
