#include "global.h"
#include "controller.h"
#include "fragment38.h"
#include "47580.h"
#include "4CC20.h"
#include "638E0.h"
#include "63CF0.h"
#include "C180.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "3E40.h"
#include "fragment30_globals.h"


void func_889033A0(void *arg0) {
    Font_ResetDrawState();
    Font_SetActive((*(s32 *)((u8 *)(arg0) + (0x10))), (*(s16 *)((u8 *)(arg0) + (0x14))));
    Font_SetLineHeight(0x1A);
    Font_DrawAlignedText((*(s16 *)((u8 *)(arg0) + (0))), (*(s16 *)((u8 *)(arg0) + (2))), (*(s32 *)((u8 *)(arg0) + (4))), *(*(s32 **)((u8 *)(arg0) + (8))));
    Font_DrawQueuedItems();
}

typedef struct LabPCChoiceDialog {
    u8 *window;
    LabPCTextList layout;
    u8 *strings[2];
    s32 result;
} LabPCChoiceDialog;
extern void func_88002820(s16,s16,s8,u8 **,u16,s16,LabPCTextMask *);
extern u8 *func_88002AA8(u8 *,s32,u8 **,u16,s32,s16,s16,s16,s16,s16,s16,s32,s16,void *);
extern u8 func_88004804(s32,s32,s16,s16,s32,s32,u8,u8,u8,s32 *,s32 *,s32 *,s32 *,u8,u8);
extern void Input_SetRepeatController(s32);


void LabPC_DrawSelectableTextList(void *parent, LabPCTextList *list) {
    u8 height = Font_GetHeight(list->font);

    Font_ResetDrawState();
    Font_SetActive(list->font, list->spacing_x);
    func_88002820(list->x,list->y,list->align,list->strings,list->count,list->spacing_y,&list->mask);
    Font_DrawQueuedItems();
    func_880009A8(*(s32 *)((u8 *)parent + 44),
        *(s16 *)((u8 *)parent + 12) + list->left,
        *(s16 *)((u8 *)parent + 14) + list->top + list->selected * (height + list->spacing_y), list->width, height, 8, 6);
}

void LabPC_InitTwoChoiceDialog(LabPCChoiceDialog *dialog) {
    s32 i;

    for (i = 0; i < 2; i++) {
        dialog->strings[i] = Text_GetString(69, i);
    }
    func_88002AA8((u8 *)&dialog->layout,0,dialog->strings,2,8,1,6,15,16,13,16,0,0,D_88006020);
    dialog->result = 0;
}

void func_889035A0(void *arg0, u8 *arg1, s16 arg2, s16 arg3) {
    (*(s16 *)((u8 *)(arg0) + (4))) = arg2;
    (*(s16 *)((u8 *)(arg0) + (6))) = arg3;
    (*(u8 **)((u8 *)(arg0) + (8))) = arg1;
    (*(s16 *)((u8 *)(arg0) + (0xC))) = 0;
    (*(s8 *)((u8 *)(arg0) + (0xE))) = func_88902B70(arg1);
    (*(s32 *)((u8 *)(arg0) + (0x10))) = 0;
}



extern s32 Font_DrawString(u8 *,s32,s32,const char *,s32);
extern s32 Font_MeasureString(s32,s32,const char *);
void LabPC_DrawMoveDetails(LabPCControllerMovePane *pane) {
    u32 i;
    const char *header;
    const char *names[4];
    LabPCMoveNameColor color;
    s8 type;
    s16 x;
    s16 y;
    u8 value;
    u8 move;

    header = Text_GetString(69, 2);
    gSPDisplayList(D_800D0510++, D_80094DE0);
    func_880008B0(pane->x + 354, pane->y + 269, 157);
    Font_ResetDrawState();
    func_880006BC(&D_88005FA0);
    Font_SetActive(8, 1);
    y = pane->y + 165;
    for (i = 0; i < pane->count; i++, y += 26) {
        move = pane->pokemon[i + 2];
        func_880006E0(func_88000510(&color, move == 252 ? 0 : Move_GetType(move)));
        names[i] = move == 252 ? Text_GetString(69, 19) : (const char *)Move_GetName(move);
        Font_DrawString(D_8800687C, pane->x + 354, y, names[i], 1);
    }
    func_880006E0(&D_88005FA0);
    Font_SetActive(4, 0);
    x = pane->x + 354;
    y = pane->y + 277;
    Font_DrawString(D_8800687C, x, y, header, 1);
    move = pane->pokemon[pane->selected + 2];
    if (move != 252) {
        value = Move_GetPower(move);
        y += 20;
        if (value == 0 || value == 1) {
            Font_PrintfAligned(x, y, 0, D_88904170, Text_GetString(69, 3), Text_GetString(69, 5));
        } else {
            Font_PrintfAligned(x, y, 0, D_88904178, Text_GetString(69, 3), value);
        }
        y += 20;
        Font_PrintfAligned(x, y, 0, D_88904180, Text_GetString(69, 4),
            (s32)((Move_GetAccuracy(move) * 100) / 255.0f +
                (0.0f < (Move_GetAccuracy(move) * 100) / 255.0f ? 0.5f : -0.5f)));
        type = Move_GetType(move);
        func_880006E0(func_88000510(&color, type));
    }
    Font_DrawString(D_8800687C, x + *(s8 *)(D_8800687C + 120) + Font_MeasureString(0, *(s8 *)(D_8800687C + 120), header), pane->y + 277,
        (const char *)Type_GetName(move == 252 ? 19 : type), 1);
    func_88002BA0(255,255,255);
    TextureFont_Begin(239,0);
    TextureFont_SetSpacing(1);
    y = pane->y + 171;
    for (i = 0; i < pane->count; i++, y += 26) {
        if (pane->pokemon[i + 2] != 252) {
            TextureFont_Printf(pane->x + 494, y, 0, D_88904188,
                Move_GetMaxPp(pane->pokemon[i + 2], pane->pokemon[i + 24]) & 63);
        }
    }
    func_880009A8(*(s32 *)(pane->window + 44), pane->x + 354,
        pane->y + pane->selected * 26 + 165, 157, 20, 6, 6);
}

void func_88903B00(void) {
    s32 *temp_v0;

    temp_v0 = (*(s32 **)((u8 *)(D_889041B0) + (0x240)));
    if (temp_v0 == NULL) {
        D_880068B8 = 0;
        return;
    }
    *temp_v0 = 0;
}

void LabPC_CloseMessageDialog(void) {
    void (*callback)(void);
    LabPCMessageDialog *dialog;

    Input_SetRepeatController((s32)D_80087200);
    func_88001900();
    dialog = (LabPCMessageDialog *)D_889041B0;
    {
        s32 *done = dialog->done;
        if (done != NULL) {
            *done = 1;
        }
        dialog = (LabPCMessageDialog *)D_889041B0;
    }
    if (dialog->cancel == NULL) {
        D_889041B8 = 2;
        D_889041B4 = 0;
    }
    callback = dialog->callback;
    Util_Free((s32)dialog);
    callback();
}

void func_88903BB4(void) {
    s32 *temp_v0;

    if ((D_80087200->buttonsPressed) & 0xC000) {
        func_88004990(*(*(u8 **)((u8 *)(D_889041B0) + (0))), 0);
        temp_v0 = (*(s32 **)((u8 *)(D_889041B0) + (0x240)));
        if (temp_v0 != NULL) {
            *temp_v0 = 1;
            return;
        }
        D_880068B8 = 1;
    }
}

void func_88903C28(void) {
    func_889033A0(D_889041B0 + 4);
}

void LabPC_OpenMessageDialog(s8 *title,s16 x,s16 y,s32 style,u8 red,u8 green,u8 blue,u8 delay,u8 kind,s32 *done,s32 *cancel,s32 *extra,void (*callback)(void)) {

    D_889041B0 = Util_Malloc(sizeof(LabPCMessageDialog));
    ((LabPCMessageDialog *)D_889041B0)->done = done;
    ((LabPCMessageDialog *)D_889041B0)->cancel = cancel;
    HAL_Strcpy(((LabPCMessageDialog *)D_889041B0)->title,title);
    ((LabPCMessageDialog *)D_889041B0)->text = (u8 *)((LabPCMessageDialog *)D_889041B0)->title;
    func_88002AA8((u8 *)&((LabPCMessageDialog *)D_889041B0)->layout,0,&((LabPCMessageDialog *)D_889041B0)->text,1,8,1,6,15,18,13,16,0,0,D_88006020);
    ((LabPCMessageDialog *)D_889041B0)->window = (u8 *)D_8800ED50 + func_88004804((s32)&((LabPCMessageDialog *)D_889041B0)->layout,0,x,y,style,1,red,green,blue,(s32 *)func_88903BB4,(s32 *)func_88903C28,extra,(s32 *)LabPC_CloseMessageDialog,delay,kind) * 76;
    ((LabPCMessageDialog *)D_889041B0)->callback = callback;
    if (done != NULL) {
        *done = 0;
    }
    if (((LabPCMessageDialog *)D_889041B0)->cancel == NULL) {
        D_880068B8 = 1;
        D_889041B4 = 4;
    }
}
