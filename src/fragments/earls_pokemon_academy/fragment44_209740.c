#include "global.h"
#include "fragment44.h"
#include "47580.h"

void func_8AF1B4D0(u8 *arg0, s32 arg1, s32 arg2) {
    *(s32 *)(arg0 + 0x28) = arg1;
    *(s32 *)(arg0 + 0x2C) = arg2;
}

void func_8AF1B4DC(void) {
    *(u16 *)(D_8AF371F4 + 2) &= 0xFFFE;
    *(u16 *)(D_8AF371F8 + 2) &= 0xFFFE;
    func_8AF1B4D0(D_8AF37204, 0xC3A05AFF, 0xE1C38CFF);
    func_8AF1B4D0(D_8AF37208, 0xC3A05AFF, 0xE1C38CFF);
    switch (D_8AF3720C) {
    case 0:
        *(u16 *)(D_8AF371F4 + 2) |= 1;
        func_8AF1B4D0(D_8AF37204, 0xFFFF00FF, 0xFFFF00FF);
        break;
    case 1:
        *(u16 *)(D_8AF371F8 + 2) |= 1;
        func_8AF1B4D0(D_8AF37208, 0xFFFF00FF, 0xFFFF00FF);
        break;
    }
}

void func_8AF1B5D4(void) {
    D_8AF3720C = 0;
}

/* mkdraft:func_8AF1B5E0 begin */
extern void *func_8AF00504(s16);
extern s32 func_8AF003A8(s16);
extern void func_8AC06E98(void *);
extern void func_8AC05E40(s32, s32, s32);
extern s32 func_8AC06D8C(s32, s32);
extern void UiNode_SetCallback(s32, s32 *, s32 *);
extern void func_8AC02C80(s32, s32, s32, void *);
extern s32 func_8AF013D8(s32, void *);

void func_8AF1B5E0(void) {
    s32 page;

    func_8AF00504(0x7A);
    func_8AF00504(0x35);
    page = func_8AF003A8(0x7A);
    func_8AC06E98((void *)page);
    D_8AF371F4 = (u8 *)func_8AC06D8C(page, 0x79756231);
    D_8AF371F8 = (u8 *)func_8AC06D8C(page, 0x79756232);
    UiNode_SetCallback((s32)D_8AF371F4, (s32 *)func_8AF013D8, NULL);
    UiNode_SetCallback((s32)D_8AF371F8, (s32 *)func_8AF013D8, NULL);
    D_8AF37204 = (u8 *)func_8AC06D8C(page, 0x6D5F3230);
    D_8AF37208 = (u8 *)func_8AC06D8C(page, 0x635F3230);
    func_8AC05E40(page, 0x736F7531, (s32)D_8AF37100);
    func_8AC05E40(page, 0x736F7532, (s32)D_8AF37178);
    D_8AF371FC = (u8 *)func_8AC06D8C(page, 0x736F7531);
    D_8AF37200 = (u8 *)func_8AC06D8C(page, 0x736F7532);
    page = func_8AF003A8(0x35);
    func_8AC02C80(page, 0x74697431, 0x74697432, D_8AF37210);
    D_8AF3723C = (u8 *)func_8AC06D8C(page, 0x7469746C);
    *(s16 *)(D_8AF3723C + 0x30) = 0x36;
    *(s16 *)(D_8AF3723C + 0x32) = 0x10;
}
/* mkdraft:func_8AF1B5E0 end */

/* mkdraft:func_8AF1B770 begin */

extern s32 func_8AC06400(u8 *, u8 *);
extern void func_8AF00130(s32);
extern void func_8AF1BB84(s32);


s16 func_8AF1B770(void) {
    s16 sp1E;
    u16 temp_v0;
    f32 scale;

    sp1E = 0x15;
    temp_v0 = *(u16 *)((u8 *)D_8AF263C0 + 8);
    if (temp_v0 & 0x8000) {
        func_8AF00130(0xC0);
        sp1E = 0x16;
        switch (D_8AF3720C) {
        case 0:
            func_8AF1BB84(0x46);
            break;
        case 1:
            func_8AF1BB84(0x27);
            break;
        }
    } else if (temp_v0 & 0x4000) {
        func_8AF00130(3);
        sp1E = 7;
    } else if (temp_v0 & 0x200) {
        if (D_8AF3720C != 0) {
            func_8AF00130(1);
        }
        D_8AF3720C = 0;
    } else if (temp_v0 & 0x100) {
        if (D_8AF3720C != 1) {
            func_8AF00130(1);
        }
        D_8AF3720C = 1;
    }
    func_8AF1B4DC();
    func_8AC06400(D_8AF37100, D_8AF371FC);
    func_8AC06400(D_8AF37178, D_8AF37200);
    switch (D_8AF3720C) {
    case 0:
        D_8AF371F0 = D_8AF37100;
        break;
    case 1:
        D_8AF371F0 = D_8AF37178;
        break;
    default:
        D_8AF371F0 = D_8AF37100;
        break;
    }
    scale = D_8AF29DF0;
    *(f32 *)(D_8AF371F0 + 0x40) = scale;
    *(f32 *)(D_8AF371F0 + 0x44) = scale;
    return sp1E;
}
/* mkdraft:func_8AF1B770 end */

void func_8AF1B910(void) {
    Font_ResetDrawState();
    Font_SetActive(0x10, 0);
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    Font_EndDraw();
}
