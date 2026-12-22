#include "global.h"
#include "controller.h"
#include "fragment31.h"
#include "4CC20.h"
#include "fragments/lab_widget_tree/fragment38.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "3E40.h"

void func_88220F40(void) {
    D_880068B8 = 0;
}

extern void func_88220AD0(s16, s16);
void Input_SetRepeatController(s32 value);
void func_88001900(void);

void Util_Free(s32 arg0);
void func_88220F4C(void) {
    if (D_88234660 != 0) {
        func_88220AD0((D_88234810->unk_23C), (D_88234810->unk_23E));
    } else {
        Input_SetRepeatController((s32)D_80087200);
        func_88001900();
        D_880068B4 = 1;
    }
    Util_Free((s32) D_88234810);
}

void func_88220FB8(void) {
    if (D_80087200->buttonsPressed & 0xC000) {
        func_88004990(**(u8 **)D_88234810, 0);
        D_880068B8 = 1;
    }
}

void func_8822100C(void) {
    func_889033A0((((u8 *)D_88234810) + 4));
}



void func_88221034(s16 arg0, s16 arg1, s32 arg2, s32 arg3) {
    D_88234810 = Util_Malloc(576);
    D_88234810->unk_23C = arg0;
    D_88234810->unk_23E = arg1;
    func_8004C54C(23, arg2);
    func_8004C54C(24, arg3);
    D_88234810->unk_38 = Text_FormatString(((u8 *)D_88234810) + 0x3C, 512, 31, 20);
    func_88002AA8(((u8 *)D_88234810) + 4, 0, ((u8 *)D_88234810) + 0x38, 1, 8, 1, 6, 15, 18, 13, 16, 0, 0, D_88006020);
    *(s32 *)D_88234810 = func_88004804(((u8 *)D_88234810) + 4, 0, arg0, arg1, 4, 1, 219, 220, 180, &func_88220FB8,
                                       &func_8822100C, &func_88220F40, &func_88220F4C, 0, 0) * 76 + (u8 *)D_8800ED50;
    D_880068B4 = 0;
}
