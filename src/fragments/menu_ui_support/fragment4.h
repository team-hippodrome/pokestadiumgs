#ifndef _FRAGMENT4_H_
#define _FRAGMENT4_H_

#include "global.h"
#include "controller.h"

typedef struct { s16 x; s16 y; s16 w; s16 h; } Rect818017A8;

typedef struct { u8 bytes[8]; } Bytes818017A8;

typedef struct { u32 words[2]; } Words818017A8;

typedef struct { s16 left, top, right, bottom; } WidgetFrameInsets;

typedef struct { s16 s, t, scale, unk_06; } WidgetFrameCornerTile;

typedef struct {
    s16 archive, entry;
    WidgetFrameInsets border;
    u8 *border_style;
    WidgetFrameCornerTile corners[4];
    s16 center_archive, center_entry;
    WidgetFrameInsets center;
    u8 *center_style;
    s16 center_s, center_t, center_width, center_height;
} WidgetFrameNineSlicePrefix;

typedef struct {
    s16 archive;
    s16 entry;
    s16 x;
    s16 y;
    u8 text_settings[8];
    s32 blend;
    void *styles[3];
} Fragment4TextRecordView;

typedef struct { f32 angles[4]; } WidgetSelection_DirectionAngles;

typedef struct {
    unsigned int : 1;
    unsigned int reset_selection : 1;
    unsigned int hide_masked_selection : 1;
    unsigned int : 29;
} Fragment4SelectionFlags;

typedef void (*Fragment4SelectionCallback)(u8 *, s32);

typedef struct {
    u8 unk_00[24];
    s32 comparison_key;
    void *unk_1C;
    void *unk_20;
    u8 *unk_24;
    u8 *unk_28;
} Fragment4ResourceView;

typedef struct {
    void (*initialize)(void *, void *);
    Fragment4ResourceView resources;
    void *variants;
} Fragment4DefinitionView;

typedef struct {
    Fragment4DefinitionView **definitions;
    s32 unk_04;
    ControllerState *controller;
    u8 unk_0C[8];
    u16 unk_14;
    u16 unk_16;
    u16 unk_18;
    u16 unk_1A;
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E;
    u8 unk_1F;
    u8 count;
    u8 unk_21;
    f32 progress;
    f32 unk_28;
    f32 unk_2C;
    // Status words produced by WidgetState_RefreshTransitionStatus.
    s32 unk_30;
    s32 unk_34;
} Fragment4StateView;

typedef struct {
    u8 unk_00[12];
    void (*bounds)(void *, void *, s16 *);
} Fragment4BoundsResourceView;

typedef struct {
    unsigned int enter_left : 1;
    unsigned int enter_right : 1;
    unsigned int enter_other : 1;
    unsigned int leave_left : 1;
    unsigned int leave_right : 1;
    unsigned int leave_other : 1;
    unsigned int grow : 1;
    unsigned int shrink : 1;
    unsigned int : 24;
} Fragment4TransitionFlags;

typedef struct {
    void (*activate)(void *, void *);
    s32 (*update)(void *, void *);
    void (*draw)(void *, void *, s16 *);
    void (*bounds)(void *, void *, s16 *);
} Fragment4UpdateResourceView;

typedef struct {
    u8 unk_00[8];
    void (*draw)(void *, void *, s16 *);
    void (*bounds)(void *, void *, s16 *);
    u8 unk_10[12];
    void *content;
} Fragment4DrawResourceView;

/* Function prototypes */
f32 func_818006B4(void);
void func_818006FC(s32 arg0, s32 arg1, s32 arg2, f32 alpha, s16 arg4, s16 arg5);
s32 func_818008E4(s32 arg0);
void Gfx_SetupOrthoProjection(void);
void func_81800C18(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_81800D70(s32 arg0, s32 arg1);
s32 func_81800DE4(f32 arg0);
void func_81800E30(void);
void func_818011EC(s16 arg0, s16 arg1, u16 arg2, u16 arg3, void *arg4);
s32 func_8180128C(u8 *arg0);
s32 func_8180132C(s32 arg0);
s32 func_81801388(s32 duration, s32 audio_fade);
void func_81801420(void);
f32 func_818014A8(void);
f32 func_81801748(void *arg0);
void func_81801780(void);
void func_81801794(void);
void func_818017A8(void);
f32 func_8180181C(void *arg0);
void func_81801854(u8 *arg0, u8 *arg1, u8 *arg2);
void func_81801878(u8 *arg0, u8 *arg1, u8 *arg2);
void func_8180189C(u8 *arg0, void *arg1, f32 arg2);
s32 func_818019B8(u8 *arg0, u8 *arg1);
void func_818019E8(u8 *arg0);
void func_81801A10(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_81801A28(u8 *arg0, u8 *arg1, u8 *arg2);
s32 func_81801A94(s32 arg0, s32 arg1);
s32 func_81801AB0(s32 arg0, s32 arg1);
void func_81801ACC(u8 *arg0, u8 *arg1, u8 *arg2);
void func_81801B7C(u8 *arg0, u8 *arg1, u8 *arg2);
s32 func_81801BC0(u8 *arg0, u8 *arg1);
s32 func_81801C30(u8 *arg0, u8 *arg1);
s32 func_81801C90(u8 *arg0);
void func_81801D04(u8 *arg0);
void func_81801E3C(u8 *arg0, u8 *arg1);
s32 func_81801E70(u8 *arg0, u8 *arg1);
void func_81801EB8(u8 *arg0);
void func_81801EC0(u8 *arg0, u8 *arg1);
void func_81801F04(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_81801F1C(u8 *arg0, u8 *arg1, u8 *arg2);
void func_81801F60(u8 *arg0);
void func_81801F80(u8 *arg0);
u8 * WidgetTexture_GetDescriptor(void *arg0);
void WidgetTexture_TileViewport(void *arg0, u8 red, u8 green, u8 blue);
u8 * WidgetText_GetString(void *arg0);
u8 * WidgetText_GetBufferedString(void *arg0);
void WidgetTexture_SetWeightedColors(void *arg0, f32 weight);
void func_81802690(u8 *arg0, f32 arg1);
void WidgetTexture_ApplyStyle(void *style, f32 weight);
s32 func_81802C14(u8 *arg0);
u8 * func_81802CA8(void *arg0, s32 arg1);
void func_81802D98(void *arg0);
void func_81802DC8(u8 *arg0);
void func_81802DE8(u8 *arg0);
void func_81802E34(u8 *arg0);
void func_81802E54(u8 *arg0);
void WidgetFrame_DrawNineSlice(WidgetFrameNineSlicePrefix *record, s32 x, s32 y, s32 width, s32 height);
void func_8180351C(void *arg0);
void WidgetText_DrawRecord(void *arg0, void *arg1, f32 weight, s32 variant);
void WidgetText_DrawRecordList(u8 *record, void *origin, f32 weight, s32 variant);
void WidgetText_DrawRecordWithSetup(void *record, void *origin, f32 weight, s32 variant);
void WidgetText_DrawRecordListWithSetup(u8 *record, void *origin, f32 weight, s32 variant);
void func_818037A0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
void func_81803868(u8 *arg0, void *arg1, void *arg2);
void func_81803868_padding(void);
void WidgetTexture_DrawRecord(u8 *record, u8 *origin, f32 weight, s32 variant);
void func_81803A74(u8 *arg0, u8 *arg1, f32 arg2, s32 arg3);
s32 func_81803AE4(u16 arg0);
void func_81803B18(void *arg0);
u8 * WidgetSelection_GetValuePointer(void *arg0, void *state);
s32 WidgetSelection_GetMask(void *arg0, void *state);
s32 func_81803C14(s32 arg0, s32 arg1);
void WidgetSelection_ResetToDefault(void *script, void *state);
f32 WidgetSelection_WrapAngle(f32 arg0);
f32 WidgetSelection_AngleDifference(f32 from, f32 to);
s32 func_81804088(void *arg0, u8 *arg1);
void WidgetSelection_DrawMarker(u8 *script, void *origin, s32 selected, f32 weight, s32 active);
void WidgetResources_Release(s32 arg0);
void func_818047E0(s32 arg0);
void WidgetDefinitions_Initialize(Fragment4DefinitionView **list, Fragment4StateView *state);
void WidgetState_Initialize(Fragment4StateView *state, s32 controller, s32 count, void *definitions, s32 arg4);
void WidgetTree_OpenMessagePanel_fragment4(u8 *arg0);
s32 func_81804A20(u8 *arg0);
s32 WidgetState_AdvanceTransition(Fragment4StateView *state, s32 duration);
f32 func_81804AE8(f32 arg0);
void func_81804AE8_padding(void);
s32 WidgetResources_UseTransitionWeight(void *arg0, void *arg1);
void WidgetState_RefreshTransitionStatus(void *arg0);
void WidgetState_Update(Fragment4StateView *state);
void WidgetDefinitions_Draw(Fragment4StateView *state);
void WidgetSelection_ResetFlaggedVariant(s32 arg0, s32 arg1);
void func_81805474(void *arg0, u8 *arg1, void *arg2);
s32 func_81805524(void *arg0, u8 *arg1);
s32 func_81805594(u8 *arg0, u8 *arg1);
s32 func_818055A4(void *arg0, u8 *arg1);
f32 func_818055E0(void *arg0, u8 *arg1);
void func_81805644(s32 arg0, s32 arg1, s32 arg2);


void func_81800E38(s16 x, s16 y, u16 w, u16 h, u16 imgw, u16 imgh, u8 *img, s32 fmt, s32 size, s32 swapped);
void func_81801810(u8 *arg0, s32 arg1, s32 arg2);
void func_8180194C(u8 *arg0, u8 *arg1, u8 *arg2, f32 arg3);
void func_81802208(s32 arg0, f32 arg1);
void func_81802308(s32 arg0);
void func_81802438(s32 arg0);
void func_81802754(void *arg0, void *arg1, f32 arg2);
s32 func_81802BF0(s32 arg0);
s32 func_81803D80(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_81804858(s32 arg0);
u8 * func_818054D0(void *arg0, u8 arg1);
void WidgetResources_DrawSelection(s32 arg0, s32 arg1, s32 arg2);
void WidgetResources_DrawRecords(s32 arg0, s32 arg1, s32 arg2);

#endif // _FRAGMENT4_H_
