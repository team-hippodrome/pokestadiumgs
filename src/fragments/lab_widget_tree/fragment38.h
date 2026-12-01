#ifndef _FRAGMENT38_H_
#define _FRAGMENT38_H_

#include "global.h"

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

/* Function prototypes */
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
void LabPC_DrawMoveDetails(LabPCControllerMovePane *pane);
void func_88903B00(void);
void LabPC_CloseMessageDialog(void);
void func_88903BB4(void);
void func_88903C28(void);


s32 func_88900528(s32 arg0);
void LabPC_OpenChoiceWindow(s32 mode);
void func_88902624(s32 mode, u8 *pokemon, s8 level);
s32 func_88902BA0(void *arg0, u8 arg1);
char * LabPC_FormatColoredMoveName(char *output, u8 move);
s32 func_88902CF0(void *arg0, u8 *arg1, s8 arg2);
s32 func_88902E4C(u32 *cursor, u8 *pokemon, s8 slot);
void LabPC_OpenMessageDialog(s8 *title,s16 x,s16 y,s32 style,u8 red,u8 green,u8 blue,u8 delay,u8 kind,s32 *done,s32 *cancel,s32 *extra,void (*callback)(void));

#endif // _FRAGMENT38_H_
