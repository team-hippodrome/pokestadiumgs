#ifndef _FRAGMENT38_H_
#define _FRAGMENT38_H_

#include "global.h"

#ifdef VERSION_US

typedef struct ModelPreviewState ModelPreviewState;

typedef struct LabPCTextMask {
    s32 enabled;
    u8 *flags;
} LabPCTextMask;

typedef struct LabPCTextList {
    s16 x, y;
    s32 align;
    u8 **strings;
    u16 count, width;
    s32 font;
    s16 spacing_x, spacing_y, left, right, top, bottom;
    s32 constrain;
    s32 active;
    s16 selected;
    LabPCTextMask mask;
} LabPCTextList;

typedef struct LabPCControllerMovePane {
    u8 *window;
    s16 x, y;
    u8 *pokemon;
    s16 selected;
    u8 count, unk_0F;
    s32 state;
} LabPCControllerMovePane;

typedef struct { u8 r, g, b, a; } LabPCControllerColor;

typedef struct LabPCMoveNameColor {
    u8 red;
    u8 green;
    u8 blue;
} LabPCMoveNameColor;

typedef struct LabPCMessageDialog {
    u8 *window;
    LabPCTextList layout;
    u8 *text;
    s8 title[512];
    s32 *done;
    s32 *cancel;
    void (*callback)(void);
} LabPCMessageDialog;

typedef struct LabPCMoveDetails {
    u8 *window;
    s16 x, y;
    u8 *pokemon;
    s16 selected;
    u8 count;
    u8 unk_0F;
    s32 state;
} LabPCMoveDetails;

typedef struct LabPCMoveDetailsColor {
    u8 red, green, blue;
} LabPCMoveDetailsColor;

#endif


/* Function prototypes */
#ifdef VERSION_US
u8 * fragment38_main(void);
void LabPC_InitEvolutionView(void);
void func_88900494(void);
s32 func_889004C4(void);
void func_8890055C(void);
void func_88900638(void);
void func_88900754(void);
void func_8890077C(void);
void LabPC_HandleChoiceInput(void);
void func_88900ADC(void);
void func_88900C54(void);
void LabPC_HandleMovePaneInput(void);
void func_88900D8C(void);
void func_88900DB4(void);
void func_88900EE4(void);
void func_88900F54(void);
void func_88901A24(void);
s32 func_88902B70(u8 *arg0);
s32 LabPC_FindLevelUpEvolution(u8 *pokemon, s32 use_clock);
u8 func_88903084(u8 arg0);
u8 LabPC_FindFireStoneEvolution(u8 species);
u8 func_8890311C(u8 arg0);
u8 LabPC_FindWaterStoneEvolution(u8 species);
u8 LabPC_FindLeafStoneEvolution(u8 species);
u8 func_889031EC(u8 arg0);
s32 func_88903220(u8 *arg0, s8 arg1);
void func_889033A0(void *arg0);
void LabPC_DrawSelectableTextList(void *parent, LabPCTextList *list);
void LabPC_DrawMoveDetails(LabPCMoveDetails *pane);
void func_88903B00(void);
void LabPC_CloseMessageDialog(void);
void func_88903BB4(void);
void func_88903C28(void);
#endif

#endif // _FRAGMENT38_H_
