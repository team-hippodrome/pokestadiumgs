#include "global.h"
#include "fragment44.h"
#include "47580.h"
#include "638E0.h"
#include "641E0.h"
#include "4AC10.h"
#include "4F800.h"
#include "4C2E0.h"
#include "44E70.h"

extern s32 func_8004C594(s32, s32);
extern void *Text_GetString(s32, s32);
extern s32 func_8004C54C(u32, void *);
extern s16 func_8AF01530(s16);
extern void _bzero(s32 *, s32);
extern void *func_8AF00504(s16);
extern s32 func_8AF003A8(s16);
extern void func_8AC06E98(void *);
extern s32 func_8AC06D8C(s32, s32);
extern void UiNode_SetCallback(void *, void *, void *);
extern void func_8AC02C80(s32, s32, s32, void *);
extern void func_8004C4B0();
extern void func_8AC007FC(void);
extern void func_8AF00130(s32);
extern void func_8AC05E40(s32, s32, s32);
extern void func_8AC0080C(s16);

void func_8AF123C0(void) {
    s16 *source;
    s16 index;
    s16 value;
    s16 sentinel;

    source = D_8AF2BA94;
    index = 0;
    sentinel = -1;
    for (;;) {
        value = *source;
        if (sentinel != value) {
            *((u8 *)&D_8AF31C48 + index) = value;
            index++;
            index = (s16) index;
            if (index >= 250) {
                break;
            }
        }
        source++;
    }
}

u8 *func_8AF12410(u8 *pixels, s16 count) {
    s32 remainder;
    s32 i;
    remainder = count % 4;
    if (remainder > 0) {
        for (i = 0; i < 4 - (count % 4); i++) {
            pixels[0] = 0xFF;
            pixels[1] = 0xFF;
            pixels += 4;
        }
    }
    return pixels;
}



void func_8AF124A8(s16 category) {
    u8 *destination;
    s16 *entry;
    s16 count;
    s32 id;
    s16 remaining;

    count = 0;
    D_8AF31024 = 0;
    *(s16 *)&D_8AF31D42 = -1;
    sprintf(D_8AF315A0, D_8AF296C0);
    sprintf(D_8AF314A0, D_8AF296C4, Text_GetString(0x3B, category + 0x5D));
    _bzero((s32 *)D_8AF316C8, 0x3E8);
    entry = D_8AF2BA94;
    remaining = (s16)category;
    for (;;) {
        if (remaining == 0) break;
        if (*entry == -1) remaining -= 1;
        // FAKE: empty statement. It gives the entry pointer ($s1) and the category
        // parameter ($s0) their target registers; without it they swap (diff score 128).
        if (0) { }
        entry++;
    }
    destination = (u8 *)D_8AF316C8;
    for (;;) {
        id = *entry;
        // FAKE: empty statement. Split from the one above it: this one is what keeps
        // $s0/$s1 from swapping once the skip loop closes (diff score 206 without it).
        do { } while (0);
        if (id == -1) break;
        destination[0] = id;
        destination[1] = func_8AF01530(Move_GetType((u8)id));
        entry++;
        destination += 4;
        count++;
        count = (s16)count;
    }
    func_8AF12410(destination, count);
}


u8 *func_8AF125D0(s16 category) {
    u8 *output;
    u8 *destination;
    s32 index;
    s16 count;
    s16 selected;
    s16 mapped;
    s16 id;
    u16 saved;

    count = 0;
    D_8AF31024 = 1;
    *(s16 *)&D_8AF31D42 = -1;
    selected = (s16)category;
    sprintf(D_8AF315A0, D_8AF296C8);
    func_8004C54C(0x2F, (void *)Text_GetString(0xC, D_8AF263C4[selected]));
    func_8AF123C0();
    output = (u8 *)D_8AF316C8;
    _bzero((s32 *)output, 1000);
    destination = output;
    for (index = 0; index != 250; index++) {
        id = D_8AF31C48[index];
        saved = id;
        mapped = func_8AF01530(Move_GetType(id));
        if (id == 0xA5) {
            continue;
        }
        if (mapped != selected) {
            continue;
        }
        destination[0] = saved;
        destination[1] = mapped;
        destination += 4;
        count++;
    }
    return func_8AF12410(destination, count);
}

/* Preserve this logical source line for IDO's instruction scheduling. */
u8 *func_8AF1271C(u8 *output, s16 *table, u16 mask) { \
    u8 *entry; \
    u8 *end; \
    u8 *destination; \
    s32 id; \
    s16 count; \
    destination = output;
    count = 0;
    entry = D_8AF31C48; end = &D_8AF31D42;
    do {
        id = *entry;
        if (table[id - 1] & mask) {
            destination[0] = id;
            destination[1] = func_8AF01530(Move_GetType(id));
            destination += 4;
            count++;
        }
        entry++;
    } while (entry != end);
    return func_8AF12410(destination, count);
}


void func_8AF127E8(s16 group, s16 selected) {
    char *heading;
    char *detail;
    u8 *output;
    u8 *destination;
    u16 *entry;
    s32 i;

    *(s16 *)&D_8AF31D42 = selected;
    D_8AF31024 = 2;
    heading = Text_GetString(0x3B, group + 0x68);
    if (selected >= 0) {
        detail = Text_GetString(0x3B, D_8AF26EF8[group][0] + selected);
    } else {
        detail = D_8AF296F0;
    }
    if (selected >= 0) {
        sprintf(D_8AF314A0, D_8AF29730, heading);
        sprintf(D_8AF315A0, D_8AF29734, detail);
    } else {
        sprintf(D_8AF314A0, D_8AF29738, heading);
        sprintf(D_8AF315A0, D_8AF2973C);
    }
    func_8AF123C0();
    output = (u8 *)D_8AF316C8;
    _bzero((s32 *)output, 1000);
    destination = output;
    switch (group) {
    case 0:
        for (i = 0; i != 9; i++) {
            destination = func_8AF1271C(destination, D_8AF2BA90[2], 0x8000 >> i);
        }
        break;
    case 1:
        for (i = 0; i != 7; i++) {
            destination = func_8AF1271C(destination, D_8AF2BA90[2], 0x40 >> i);
        }
        func_8AF1271C(destination, D_8AF2BA90[3], 0x8000);
        break;
    default:
        entry = D_8AF26F4C[group][selected];
        func_8AF1271C(output, D_8AF2BA90[entry[0] + 1], entry[1]);
        break;
    }
}

s32 func_8AF129F8(u8 arg0) {
    u8 *ptr;
    s32 index;
    ptr = &D_8AF26F34;
    index = 0;
    for (;;) {
        if (*ptr != 0xFF) {
            if (arg0 == *ptr) return index;
            ptr++;
            index++;
            index = (s16)index;
        } else {
            return -1;
        }
    }
}


void func_8AF12A4C(u8 *record) {
    u8 id;
    u8 category;
    s32 texture_index;
    u8 rate;

    id = record[0];
    category = record[1];
    texture_index = id - 1;
    D_8AF31178->unk_30 = 6;
    D_8AF31178->unk_32 = texture_index;
    D_8AF3117C->unk_30 = 7;
    D_8AF3117C->unk_32 = texture_index;
    D_8AF316B2[0] = Move_GetPower(id);
    D_8AF316B2[1] = Move_GetBasePp(id);
    rate = Move_GetAccuracy(id);
    D_8AF316B4 = (s32)((((Move_GetAccuracy(id) * 100.0f / 255.0f) > 0.0f) ? 0.5f : -0.5f) +
                      (rate * 100.0f / 255.0f));
    sprintf(D_8AF312A0, D_8AF29740, D_8AF316B2[1]);
    sprintf(D_8AF313A0, D_8AF29744, D_8AF316B4);
    switch (D_8AF31024) {
    case 0:
        func_8004C54C(0x2F, (void *)Text_GetString(0xC, D_8AF263C4[category]));
        func_8004C54C(0x3D, (void *)D_8AF314A0);
        func_8004C54C(0x3F, (void *)D_8AF315A0);
        D_8AF31188->unk_30 = 0x3B;
        D_8AF31188->unk_32 = 0x9F;
        break;
    case 1:
        func_8004C54C(0x3F, (void *)D_8AF315A0);
        D_8AF31188->unk_30 = 0x3B;
        D_8AF31188->unk_32 = 0xA0;
        break;
    case 2:
        func_8004C54C(0x2F, (void *)Text_GetString(0xC, D_8AF263C4[category]));
        func_8004C54C(0x3E, (void *)D_8AF314A0);
        func_8004C54C(0x3F, (void *)D_8AF315A0);
        D_8AF31188->unk_30 = 0x3B;
        D_8AF31188->unk_32 = 0xA1;
        break;
    }
    func_8004C54C(0x31, (void *)D_8AF312A0);
    func_8004C54C(0x32, (void *)D_8AF313A0);
    func_8004C594(2, D_8AF316B0);
    D_8AF31D78 = func_8AF129F8(id);
    if (D_8AF31D78 >= 0) {
        D_8AF3118C->unk_32 = D_8AF31D78 + 0xA8;
        D_8AF3118C->unk_02 |= US_JP(1, 2);
        D_8AF31190->unk_02 |= US_JP(1, 2);
    } else {
        D_8AF3118C->unk_02 &= ~US_JP(1, 2);
        D_8AF31190->unk_02 &= ~US_JP(1, 2);
    }
    if (record[2] != 0) {
        D_8AF31180->unk_32 = 0xA2;
    } else {
        D_8AF31180->unk_32 = 0x67;
    }
    if (D_8AF316B2[0] >= 2) {
        sprintf(D_8AF311A0, D_8AF29778, D_8AF316B2[0]);
    } else {
        sprintf(D_8AF311A0, D_8AF2977C, D_8AF316AC);
    }
    func_8004C54C(0x30, (void *)D_8AF311A0);
}


s32 func_8AF12E30(s16 arg0) {
    u16 *entry;
    s32 result;

    /* Byte-scaled base with an explicit shift; D_8AF2BA9C + arg0 would scale the
     * index first and swap the base-load/scale temp colors (t6/t7). Same idiom as
     * func_8AF16EB0's family of checks against D_8AF2BAA4.
     * //@src/fragments/44/fragment44_204950.c */
    entry = (u16 *)((u8 *)D_8AF2BA9C + (arg0 << 1));
    result = 0;
    if (*--entry & 1) {
        return 1;
    }
    return result;
}

/* Standalone empty function: the retail ROM has a lone jr ra; nop at 0x8AF12E74
 * between func_8AF12E30 and func_8AF12E7C with no symbol in the map file, so it
 * had static linkage and its body compiled out. Keeping it here preserves the
 * fragment's byte layout. */
static void func_8AF12E74(void) {
}
extern struct MenuScrollState D_8AF316B8;

void func_8AF12E7C(void) {
    D_8AF316A4 = 0;
    D_8AF316A6 = 0;
    _bzero((s32 *)&D_8AF316B8, 0xE);
    D_8AF26F30 = 0;
}

extern void func_8004C4B0(s32);
extern s32 Fragment43_FillRectangleCallback(s32, void *);
extern void func_8AC06400(void *, void *);
extern void func_8AC0651C(void *, s16, s16, s16, s16);
extern void func_8AC05ED4(s32, s32, s32);
extern struct MenuScrollState D_8AF31DF8;

void func_8AF12EB8(void) {
    s32 page;
    struct MenuGridEntry *entry;
    s32 i;
    void *node;
    s32 first;
    s32 second;
    s32 third;
    s32 fourth;
    s32 fifth;
    s32 sixth;
    s16 visible_rows;

    D_8AF31198 = 0;
    func_8004C4B0(6);
    func_8004C4B0(7);
    func_8004C4B0(0x3B);
    func_8AF00504(0x65);
    page = func_8AF003A8(0x65);
    func_8AC06E98((void *)page);
    D_8AF316B0 = 0;
    D_8AF31C40 = 0;
    entry = D_8AF316C8;
    for (i = 0; i != 250; i++, entry++) {
        if (entry->kind <= 0) {
            break;
        }
        D_8AF31C40++;
        if (entry->kind == 0xFF) {
            continue;
        }
        D_8AF316B0++;
        if (func_8AF12E30(entry->kind)) {
            entry->unknown = 1;
        }
        if (func_8AF129F8(entry->kind) >= 0) {
            entry->blink = 1;
        }
    }
    first = func_8AC06D8C(page, 0x65727331);
    second = func_8AC06D8C(page, 0x65727332);
    third = func_8AC06D8C(page, 0x65727333);
    fourth = func_8AC06D8C(page, 0x65727334);
    fifth = func_8AC06D8C(page, 0x65727335);
    sixth = func_8AC06D8C(page, 0x65727336);
    UiNode_SetCallback(first, (void *)Fragment43_FillRectangleCallback, (s32 *)0xFFF1);
    UiNode_SetCallback(second, (void *)Fragment43_FillRectangleCallback, (s32 *)0xFFF1);
    UiNode_SetCallback(third, (void *)Fragment43_FillRectangleCallback, (s32 *)0xFFF1);
    UiNode_SetCallback(fourth, (void *)Fragment43_FillRectangleCallback, (s32 *)0xFFF1);
    UiNode_SetCallback(fifth, (void *)Fragment43_FillRectangleCallback, (s32 *)0xFFF1);
    UiNode_SetCallback(sixth, (void *)Fragment43_FillRectangleCallback, (s32 *)0xFFF1);
    D_8AF31188 = (void *)func_8AC06D8C(page, 0x7469746C);
    D_8AF31188->unk_30 = 0x3B;
    D_8AF31188->unk_32 = 0x9F;
    D_8AF3118C = (void *)func_8AC06D8C(page, 0x62756E32);
    D_8AF3118C->unk_30 = 0x3B;
    D_8AF3118C->unk_32 = 0xA8;
    D_8AF31180 = (void *)func_8AC06D8C(page, 0x736C6966);
    D_8AF31180->unk_30 = 0x3B;
    D_8AF31180->unk_32 = 0xA2;
    D_8AF31178 = (void *)func_8AC06D8C(page, 0x77617A61);
    D_8AF3117C = (void *)func_8AC06D8C(page, 0x62756E5F);
    D_8AF31190 = (void *)func_8AC06D8C(page, 0x6D61726B);
    D_8AF31194 = (void *)func_8AC06D8C(page, 0x626F6F6B);
    D_8AF31D7C = (void *)func_8AC06D8C(page, 0x6162746E);
    func_8AC05E40(page, 0x6162746E, (s32)D_8AF31D80);
    func_8AC06400(D_8AF31D80, D_8AF31D7C);
    D_8AF31184 = (void *)func_8AC06D8C(page, 0x77615F31);
    D_8AF316A0 = D_8AF31184->unk_08;
    D_8AF316A2 = D_8AF31184->unk_0A;
    visible_rows = D_8AF31184->unk_0E / 20 - 1;
    D_8AF316A8 = (s32)Text_GetString(0x3B, 0x3D);
    D_8AF316AC = (s32)Text_GetString(0x3B, 0x46);
    func_8AC05ED4(page, 0x79615F75, (s32)D_8AF31088);
    func_8AC05ED4(page, 0x79615F73, (s32)D_8AF31100);
    func_8AC02C80(page, 0x725F6C5F, 0x725F725F, D_8AF31028);
    if (*(s16 *)&D_8AF31D42 >= 0) {
        func_8AC02C80(page, 0x725F6C32, 0x725F7232, D_8AF31058);
    } else {
        node = (void *)func_8AC06D8C(page, 0x725F6C32);
        *(u16 *)((u8 *)node + 2) &= ~1;
        node = (void *)func_8AC06D8C(page, 0x725F7232);
        *(u16 *)((u8 *)node + 2) &= ~1;
    }
    func_8AF12A4C(&D_8AF316C8[D_8AF316A4 + D_8AF316A6 * 4].kind);
    func_8AC0651C(&D_8AF316B8, (D_8AF31C40 - 1) / 4, 20, visible_rows, 10);
    if (D_8AF26F30 != 0) {
        D_8AF316B8 = D_8AF31DF8;
        D_8AF26F30 = 0;
    }
}

extern void func_8AC0686C(void *, s16);
extern s32 func_8AC0660C(s16);
extern s32 func_8AC06630(s16, void *);
extern void func_8AC0619C(void *, u16);
extern void func_8AC06220(void *, u16);
extern void func_8AC063AC(void *, u16);

s32 func_8AF133C0(void) {
    s16 result;
    s32 pressed;
    s16 old_column;
    s16 old_row;
    s32 was_scrolling;
    s32 changed;
    u16 repeat;
    u16 buttons;

    was_scrolling = 0;
    old_column = D_8AF316A4;
    old_row = D_8AF316A6;
    func_8AC007FC();
    if (D_8AF31198 < 4) {
        D_8AF31194->unk_02 |= 2;
    } else {
        D_8AF31194->unk_02 &= 0xFFFD;
    }
    result = 14;
    if (D_8AF316BC != 0) {
        was_scrolling = 1;
    }
    func_8AC0686C(&D_8AF316B8, D_8AF316A6);
    pressed = ((struct MenuInputState *)D_8AF263C0)->pressed;
    if ((pressed & 0x8000) && D_8AF316C8[D_8AF316A4 + D_8AF316A6 * 4].kind != 0xFF) {
        func_8AF00130(0xC2);
        result = 15;
        D_8AF31E40 = D_8AF316C8[D_8AF316A4 + D_8AF316A6 * 4].kind;
        D_8AF31DF8 = D_8AF316B8;
        D_8AF26F30 = 1;
    } else if (pressed & 0x4000) {
        func_8AF00130(3);
        result = 13;
#ifdef VERSION_JP
        func_8AC0080C(4);
#endif
    } else {
        repeat = ((struct MenuInputState *)D_8AF263C0)->repeat;
        if ((repeat & 0x100) && D_8AF316A4 < 3) {
            func_8AF00130(1);
            D_8AF316A4++;
        } else if ((repeat & 0x200) && D_8AF316A4 > 0) {
            func_8AF00130(1);
            D_8AF316A4--;
        } else if (D_8AF316BC == 0) {
            changed = 0;
            buttons = repeat;
            if (was_scrolling != 0) {
                buttons = ((struct MenuInputState *)D_8AF263C0)->held;
            }
            if ((buttons & 0x800) && func_8AC0660C(D_8AF316A6)) {
                func_8AF00130(1);
                D_8AF316A6--;
                changed = 1;
            } else if ((buttons & 0x400) && func_8AC06630(D_8AF316A6, &D_8AF316B8)) {
                func_8AF00130(1);
                D_8AF316A6++;
                changed = 1;
            }
            if (changed != 0) {
                func_8AC0686C(&D_8AF316B8, D_8AF316A6);
            }
        }
    }
    if (old_column != D_8AF316A4 || old_row != D_8AF316A6) {
        func_8AF12A4C(&D_8AF316C8[D_8AF316A4 + D_8AF316A6 * 4].kind);
    }
    func_8AC0619C(D_8AF31088, D_8AF2BDC6);
    func_8AC06220(D_8AF31100, D_8AF2BDC6);
    func_8AC063AC(D_8AF31D80, D_8AF2BDC6);
    return result;
}

extern void func_8AC0077C(s32, s32, s32, s32);
extern void func_8AC00738(void);
extern s32 func_8AC0665C(void *, s16);
extern s32 func_8AC0672C(void *, s16);
extern void func_8AC05F00(void *);

void func_8AF13718(void) {
    s32 pad;
    s16 *top;
    Color_RGBA8 *color;
    struct MenuGridEntry *entry;
    s32 col;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s16 rows;
    u8 kind;
    u8 alpha;
    s16 py;
    s16 px;
    Color_RGBA8 *p;
    Color_RGBA8 tmp;
    s32 row;

    rows = (D_8AF31C40 - 1) / 4 + 1;
    if (D_8AF31198 < 10) {
        D_8AF31198++;
    }
    x = *(s16 *)((u8 *)D_8AF31184 + 8) - 3;
    y = *(s16 *)((u8 *)D_8AF31184 + 0xA);
    x2 = *(s16 *)((u8 *)D_8AF31184 + 0xC) + *(s16 *)((u8 *)D_8AF31184 + 8);
    y2 = *(s16 *)((u8 *)D_8AF31184 + 0xE) + *(s16 *)((u8 *)D_8AF31184 + 0xA);
    func_8AC0077C(x, y, x2, y2);
#ifndef VERSION_JP
    D_8AF3118C->unk_02 &= 0xFFFD;
    D_8AF31190->unk_02 &= 0xFFFD;
#endif
    Font_ResetDrawState();
    Font_SetActive(4, 0);
    entry = D_8AF316C8;
    for (row = 0; row < rows; row++) {
        for (col = 0; col < 4; col++, entry++) {
            kind = entry->kind;
            if (kind == 0) {
                row = rows;
                break;
            }
            if (kind != 0xFF) {
                top = &D_8AF316BA;
                if (*top - 2 < row && row < *top + 11) {
                    px = *(s16 *)((u8 *)D_8AF31184 + 8) + col * 130 + 6;
                    py = *(s16 *)((u8 *)D_8AF31184 + 0xA) + row * 20 - D_8AF316B8.fields[0] + 4;
                    if (y - 20 < py && py < y2 + 20) {
                        if (entry->blink == 0) {
                            alpha = 0xFF;
                        } else {
                            alpha = (D_8AF2BDC4 % 20 >= 10) ? 0x80 : 0xFF;
                        }
                        color = &D_8AC081B0[entry->palette];
                        Font_SetEnvColor(color->r, color->g, color->b, alpha);
#ifdef VERSION_JP
                        if (col == D_8AF316A4 && row == D_8AF316A6) {
#else
                        if (col == D_8AF316A4 && row == D_8AF316A6 && (D_8AF3118C->unk_02 & 1)) {
#endif
                            p = &tmp;
                            *p = *color;
                            tmp.a = 0xFF;
                            *(F8AF13718_Word *)((u8 *)D_8AF3118C + 0x28) = *(F8AF13718_Word *)p;
                            *(F8AF13718_Word *)((u8 *)D_8AF3118C + 0x2C) = *(F8AF13718_Word *)p;
                            *(F8AF13718_Word *)((u8 *)D_8AF31190 + 0x2C) = *(F8AF13718_Word *)p;
#ifndef VERSION_JP
                            D_8AF3118C->unk_02 |= 2;
                            D_8AF31190->unk_02 |= 2;
#endif
                        }
                        Font_Printf(px, py, Text_GetString(6, kind - 1));
                    }
                }
            }
        }
    }
    Font_EndDraw();
    func_8AC00738();
    if (func_8AC0665C(&D_8AF316B8, D_8AF316A6)) {
        func_8AC05F00(D_8AF31088);
    }
    if (func_8AC0672C(&D_8AF316B8, D_8AF316A6)) {
        func_8AC05F00(D_8AF31100);
    }
    if (D_8AF316BC == 0) {
        D_8AF31E06 = D_8AF316A0 + D_8AF316A4 * 130 - 4;
        D_8AF31E08 = D_8AF316A2 + D_8AF316A6 * 20 - D_8AF316B8.fields[0] - 6;
    }
    Ui_DrawGoldCorners(D_8AF31E06, D_8AF31E08, 130, 36);
}
