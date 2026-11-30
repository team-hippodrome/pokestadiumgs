#ifndef _43700_H_
#define _43700_H_

#include "global.h"

#ifdef VERSION_US

typedef struct ModelPreviewState {
    u16 flags, clearColor;
    s16 width, height;
    void *callback;
    s16 countdown, rotationStep;
    f32 scale;
    void *resource;
    void *layout;
    u8 *model;
    u8 *image;
    u8 *depth;
    u8 selection[8];
} ModelPreviewState;

typedef struct { f32 x, y, z; } FleetVec3f4C2E0;

typedef struct { s16 x, y, z; } PreviewRotation;

typedef struct PreviewSelectionRecord { u16 flags, unknown02; u32 value; } PreviewSelectionRecord;

typedef struct { u8 unknown00[8]; void **models; } PreviewResourceModel;

typedef struct { u8 unknown00[56]; PreviewResourceModel *model; } PreviewResourceView;

typedef struct { u8 unknown00[64]; void *loadedCurve; } SceneAnimationResource;

typedef union { s32 word; s8 bytes[4]; } Func80041FA0State;

typedef struct PreviewSelectionPair {
    u32 first, second;
} PreviewSelectionPair;

typedef struct PreviewSelectionView {
    u8 unknown00[20];
    void *resource;
    u8 unknown18[16];
    PreviewSelectionPair selection;
} PreviewSelectionView;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_80042B00(s32 arg0, s32 arg1);
void func_80042B14(u8 *arg0);
void func_80042B20(u8 *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4);
void func_80042BB0(u16 *arg0);
void func_80042BC0(u8 *arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4);
ModelPreviewState * ModelPreview_Create(void *resource, s32 width, s32 height);
s32 func_80042D54(u8 *arg0, u16 arg1);
s32 func_80042D74(u8 *arg0, s32 arg1);
void ModelPreview_RefreshSelection(void *state);
s32 ModelPreview_SetSelection(u8 *root, s32 from_record, s32 value, s32 load);
void func_80042F94(void* arg0, void* arg1);
s32 func_80042FBC(void *state, s32 species);
void func_80042FE4(void* arg0, void* arg1);
s32 ModelPreview_TryCopySelection(PreviewSelectionView *dest, PreviewSelectionView *source);
s32 func_80043064(u8 *arg0);
void ModelPreview_ApplyEditControls(ModelPreviewState *state);
s32 func_80043444(u8 *arg0);
void ModelPreview_UpdateAutoRotation(u8 *state);
s32 func_80043678(u8 *arg0);
void func_800436CC(s32 value);
s32 func_800436E8(void);
#endif

#endif // _43700_H_
