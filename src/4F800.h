#ifndef _4F800_H_
#define _4F800_H_

#include "global.h"

typedef struct Pair4EC00G { u8 bytes[4]; } Pair4EC00G;

typedef struct unk_func_8004EC00 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
} unk_func_8004EC00;

typedef void (*CallbackNode_8004ECD4)();

typedef void (*RenderNode_8004ECD4)();

typedef struct Node_8004ECD4 {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u16 flags;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ u8 pad_10[4];
    /* 0x14 */ struct Node_8004ECD4 *next;
    /* 0x18 */ struct Node_8004ECD4 *children;
    /* 0x1C */ CallbackNode_8004ECD4 callback;
    /* 0x20 */ u8 pad_20[4];
} Node_8004ECD4;

typedef union UiPanelImageKey {
    struct { u16 archive, entry; } id;
    u32 packed;
} UiPanelImageKey;

typedef union UiPanelTint {
    u32 packed;
    u8 rgba[4];
    struct { u8 r, g, b, a; } channels;
} UiPanelTint;

typedef struct UiAnimationEntry {
    /* 0x00 */ s16 frames;
    /* 0x02 */ s16 value;
} UiAnimationEntry;

typedef struct UiAnimationTrack {
    /* 0x00 */ u16 flags; // bit 0: hold the last entry
    /* 0x02 */ u16 entryCount;
    /* 0x04 */ UiAnimationEntry *entries;
} UiAnimationTrack;

typedef struct UiAnimationCursor {
    /* 0x00 */ s16 frame;
    /* 0x02 */ s16 entryIndex;
    /* 0x04 */ u16 flags; // bit 0: running
    /* 0x06 */ u8 pad_06[2];
    /* 0x08 */ UiAnimationTrack *track;
} UiAnimationCursor;

typedef struct unk_func_8004F350 {
    /* 0x00 */ Node_8004ECD4 unk_00;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ u16 unk_2C;
    /* 0x2E */ u16 unk_2E;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u16 unk_3A;
    /* 0x3C */ UiPanelTint unk_3C;
    /* 0x40 */ UiPanelTint unk_40;
    /* 0x44 */ UiPanelTint unk_44;
} unk_func_8004F350;

typedef struct unk_func_8004FC50 {
    /* 0x00 */ Node_8004ECD4 unk_00;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u16 unk_26;
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A;
    /* 0x2B */ u8 unk_2B;
    /* 0x2C */ Color_RGBA8 unk_2C;
    /* 0x30 */ Color_RGBA8 unk_30;
    /* 0x34 */ UiAnimationCursor *unk_34;
} unk_func_8004FC50;

typedef struct unk_func_800501F0 {
    /* 0x00 */ Node_8004ECD4 unk_00;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ s8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ UiPanelTint unk_28;
    /* 0x2C */ UiPanelTint unk_2C;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unk_32;
} unk_func_800501F0;

typedef void (*Callback_800503A4)();

typedef struct TreeNode_80050428 {
    u8 pad0[4];
    s32 id;
    u8 pad8[12];
    struct TreeNode_80050428 *next;
    struct TreeNode_80050428 *children;
} TreeNode_80050428;

typedef void (*CallbackThread_80050700)();

typedef void (*CallbackThread_800507B8)();

typedef struct Copy8_80050994 { u8 bytes[8]; } Copy8_80050994;

typedef struct unk_D_801281B0 {
    /* 0x0000 */ u8 pad_0000[0x21E0];
    /* 0x21E0 */ OSMesg unk_21E0[1];
    /* 0x21E4 */ OSMesgQueue unk_21E4;
    /* 0x21FC */ s32 unk_21FC;
    /* 0x2200 */ s32 unk_2200;
    /* 0x2204 */ u8 *unk_2204;
    /* 0x2208 */ Copy8_80050994 unk_2208;
} unk_D_801281B0;

/* Function prototypes */
s32 Ui_IsOnScreen(s16 x, s16 y);
void Color_CopyRGB(u8 *arg0, const u8 *arg1);
void func_8004EE94(void);
void Ui_DrawMirroredTextureBorder(s32 x, s32 y, s32 width, s32 height, TextureRenderHeader *texture);
void UiPanelNode_Draw(u8 *node, s32 x, s32 y);
void UiImageNode_SetRenderState(u8 *node);
void UiImageNode_DrawTiled(u8 *node, s32 x, s32 y);
void UiImageNode_Draw(u8 *arg0, s32 arg1, s32 arg2);
void UiTextNode_Draw(u8 *node, s32 x, s32 y);
void UiTree_Draw(u8 *arg0);
void * UiTree_FindNode(TreeNode_80050428 *arg0, s32 arg1);
void UiTree_GetDrawOrigin(s16 *arg0);
void func_80050528(u8 *arg0);
void UiImageNode_SetAnimationCursor(void *arg0, u8 *arg1);
void UiImageNode_PlayAnimation(u8 *arg0, s32 arg1);
s32 UiAnimationCursor_NextFrame(u8 *cursor);
s32 UiAnimationCursor_Step(u8 *cursor);
s32 UiImageNode_IsAnimationOnLastFrame(u8 *arg0);
void GbTower_AudioThread(s32 arg0);
void GbTower_EmuThread(s32 arg0);
u8 * GbTower_LoadPartyIcons(void);
void GbTower_Start(void *arg0);
void * GbTower_RecvExitMesg(void);
void GbTower_Stop(void *arg0);


void UiNode_PushDrawOrigin(s32 arg0, s32 arg1);
void UiNode_DrawChildren(void *arg0, s32 arg1, s32 arg2);
void func_8004EE04(u8 *arg0, s32 arg1, s32 arg2);
void UiImageNode_DrawUnscaled(u8 *node, s32 x, s32 y);
u8 UiText_GetAlignment(u8 arg0);

#endif // _4F800_H_
