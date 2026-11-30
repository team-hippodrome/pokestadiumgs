#ifndef _4F800_H_
#define _4F800_H_

#include "global.h"

#ifdef VERSION_US

typedef struct Pair4EC00G { u8 bytes[4]; } Pair4EC00G;

typedef void (*CallbackNode_8004ECD4)();

typedef void (*RenderNode_8004ECD4)();

typedef struct Node_8004ECD4 {
    u8 type; u8 pad1; u16 flags; u8 pad4[4]; s16 x; s16 y; u8 padC[8];
    struct Node_8004ECD4 *next; u8 pad18[4]; CallbackNode_8004ECD4 callback;
} Node_8004ECD4;

typedef struct Copy4_8004ECD4 { u8 bytes[4]; } Copy4_8004ECD4;

typedef struct TextureRenderHeader {
    u16 width;
    u16 height;
    u8 format;
    u8 size;
    u16 unk_06;
} TextureRenderHeader;

typedef union UiPanelImageKey {
    struct { u16 archive, entry; } id;
    u32 packed;
} UiPanelImageKey;

typedef union UiPanelTint {
    u32 packed;
    u8 rgba[4];
    struct { u8 r, g, b, a; } channels;
} UiPanelTint;

typedef struct UiImageStateColor {
    u8 r, g, b, a;
} UiImageStateColor;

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

typedef struct Copy8_80050B40 { u8 bytes[8]; } Copy8_80050B40;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_8004EC7C(s16 x, s16 y);
void func_8004EE30(u8 *arg0, const u8 *arg1);
#endif
void func_8004EE94(void);
#ifdef VERSION_US
void Ui_DrawMirroredTextureBorder(s32 x, s32 y, s32 width, s32 height, TextureRenderHeader *texture);
void UiPanelNode_Draw(u8 *node, s32 x, s32 y);
void UiImageNode_SetRenderState(u8 *node);
void UiImageNode_DrawTiled(u8 *node, s32 x, s32 y);
void func_800501A0(u8 *arg0, s32 arg1, s32 arg2);
void UiTextNode_Draw(u8 *node, s32 x, s32 y);
void func_800503A4(u8 *arg0);
void * func_8005049C(TreeNode_80050428 *arg0, s32 arg1);
void func_800504BC(s16 *arg0);
void func_80050528(u8 *arg0);
void func_8005053C(void *arg0, u8 *arg1);
void func_80050578(u8 *arg0, s32 arg1);
s32 UiAnimationCursor_NextFrame(u8 *cursor);
s32 UiAnimationCursor_Step(u8 *cursor);
s32 func_800506A4(u8 *arg0);
void GbTower_AudioThread(s32 arg0);
void GbTower_EmuThread(s32 arg0);
u8 * GbTower_LoadPartyIcons(void);
void func_80050994(void *arg0);
void * GbTower_RecvExitMesg(void);
void func_80050B40(void *arg0);
#endif

#endif // _4F800_H_
