#include "global.h"
#include "fragment31.h"
#include "47580.h"
#include "641E0.h"
#include "audio_cue_dispatch.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "3E40.h"
#include "fragment30_globals.h"




void func_8822AA20(void) {
    func_88001900();
    D_889041B4 = 1;
    D_880068B4 = 1;
}

void func_8822AA50(void) {
    if (*(s32 *)((u8 *)(u32)D_882348E0 + 0x204) == 0) {
        func_88001900();
        D_889041B4 = 0;
    }
    Util_Free(D_882348E0);
}


void func_8822AA9C(s32 arg0) {
    func_88004990(*(*(u8 **)((u8 *)(u32)D_882348E0 + (0))), 0);
    if (arg0 != 0) {
        D_8800EF54 = arg0;
        Audio_PlayCue(0x5D);
        Audio_PlayCue(0x63);
        func_88232B50();
        D_889041B4 = 0;
        D_880068B4 = 0;
    } else {
        D_889041B4 = 2;
    }
    (*(s32 *)((u8 *)(u32)D_882348E0 + (0x204))) = arg0;
}


extern void *Text_GetString(s32, s32);
extern s32 Font_DrawString(u8 *, s32, s32, const char *, s32);

void func_8822AB28(void) {
    gSPDisplayList(D_800D0510++, D_80094DE0);
    func_880008B0(US_JP(178, 170), 179, 204);
    Font_ResetDrawState();
    Font_SetActive(4, 1);
    Font_DrawString(D_8800687C, US_JP(178, 170), 157, Text_GetString(37, 72), 1);
    Font_DrawString(D_8800687C, US_JP(182, 174), 189, (const char *)(u32)D_882348E0 + 4, 1);
    Font_EndDraw();
}
extern s32 func_88004804(s32, s32, s16, s16, s32, s32, s32, s32, s32,
                         void (*)(void), void (*)(void), void (*)(void),
                         void (*)(void), s32, s32);

extern void func_8004C54C(s32, void *);
extern void Text_FormatString(void *, s32, s32, s32);

void func_8822ABE8(u8 *arg0) {
    s32 result;

    D_882348E0 = (s32)Util_Malloc(0x208);
    result = func_88004804(0, 3, US_JP(0xA7, 0x9F), 0x92, 0, 1, 0xDC, 0xDC, 0xB4,
                           D_88000E4C, func_8822AB28, func_8822AA20, func_8822AA50, 2, 0);
    *(void **)D_882348E0 = (u8 *)D_8800ED50 + (result * 0x4C);
    *(s16 *)(*(s32 *)D_882348E0 + 0x10) = 0xE5;
    *(s16 *)(*(s32 *)D_882348E0 + 0x12) = 0x81;
    *(s32 *)(*(s32 *)D_882348E0 + 0x2C) = 0;
    func_8004C54C(0x1A, arg0 + 0x34);
    func_8004C54C(0x1B, Item_GetName(arg0[1]));
    Text_FormatString((u8 *)D_882348E0 + 4, 0x200, 0x25, 0x49);
    D_880068B4 = 0;
    D_88234746 = 3;
}
