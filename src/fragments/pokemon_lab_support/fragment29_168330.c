#include "global.h"
#include "controller.h"
#include "fragment29.h"
#include "35D40.h"
#include "44E70.h"
#include "47580.h"
#include "4AC10.h"
#include "4CC20.h"
#include "audio_cue_dispatch.h"
#include "dp_intro.h"
#include "fragment30_globals.h"




extern s32 func_88002958(u8 **, u16, s32, s16);
extern s32 Font_MeasureString(s32, s32, const char *);

extern u8 D_8800ED40; extern u8 D_8800ED41;
void func_880022F0(void) { D_8800ED40 = 10; D_8800ED41 = 1; }

s16 func_8800230C(Fragment29Node *node) {
    s16 selected = 0;
    s16 enabled = *(s16 *)((u8 *)node + 0x18);

    if ((enabled & 0x200) && (*(u16 *)((u8 *)D_80087200 + 8) & 0x200)) {
        selected = 0x200;
    } else if ((enabled & 0x100) && (*(u16 *)((u8 *)D_80087200 + 8) & 0x100)) {
        selected = 0x100;
    } else if ((enabled & 0x20) && (*(u16 *)((u8 *)D_80087200 + 8) & 0x20)) {
        selected = 0x20;
    } else if ((enabled & 0x10) && (*(u16 *)((u8 *)D_80087200 + 8) & 0x10)) {
        selected = 0x10;
    }
    if (selected != 0) {
        func_880022F0();
        Audio_PlayCue(*(s32 *)((u8 *)node + 0x1C));
    } else if (node->alt != 0) {
        (*(s8 *)&D_8800ED40)--;
        if (*(s8 *)&D_8800ED40 <= 0) {
            D_8800ED40 = 0;
            if ((enabled & 0x200) && (*(u16 *)((u8 *)D_80087200 + 6) & 0x200)) {
                selected = 0x200;
            } else if ((enabled & 0x100) && (*(u16 *)((u8 *)D_80087200 + 6) & 0x100)) {
                selected = 0x100;
            } else if ((enabled & 0x20) && (*(u16 *)((u8 *)D_80087200 + 6) & 0x20)) {
                selected = 0x20;
            } else if ((enabled & 0x10) && (*(u16 *)((u8 *)D_80087200 + 6) & 0x10)) {
                selected = 0x10;
            }
            if (selected != 0) {
                D_8800ED40 = 1;
                (*(s8 *)&D_8800ED41)--;
                if (*(s8 *)&D_8800ED41 <= 0) {
                    D_8800ED41 = *(s8 *)((u8 *)node + 0x1A);
                    Audio_PlayCue(*(s32 *)((u8 *)node + 0x1C));
                }
            }
        }
    }
    return selected;
}

void func_880024FC(Fragment29Node *node, s8 *selection, u8 count, u16 period,
                   u16 step, u16 alternate, s16 enabled, s8 repeat, s32 sound) {
    *(s8 **)node = selection;
    *(s16 *)((u8 *)node + 4) = 0;
    *(s32 *)((u8 *)node + 8) = 0;
    *(u8 *)((u8 *)node + 0xC) = count;
    *(u16 *)((u8 *)node + 0xE) = period;
    *(u16 *)((u8 *)node + 0x10) = step;
    *(u16 *)((u8 *)node + 0x12) = alternate;
    *(s16 *)((u8 *)node + 0x14) = 0;
    *(s16 *)((u8 *)node + 0x16) = 0;
    *(s16 *)((u8 *)node + 0x18) = enabled;
    *(s8 *)((u8 *)node + 0x1A) = repeat;
    *(s32 *)((u8 *)node + 0x1C) = sound;
}

void func_8800254C(Fragment29Node *node) {
    s32 changed;

    if (node->mode != 0) {
        changed = 0;
        *(s16 *)((u8 *)node + 0x16) += node->out;
        if (*(s16 *)((u8 *)node + 0x16) < 0) {
            *(s16 *)((u8 *)node + 0x16) += *(u16 *)((u8 *)node + 0xE);
            if (node->status == 0 || *(s16 *)((u8 *)node + 0x16) == 0) {
                --**(s8 **)node;
                if (**(s8 **)node < 0) {
                    **(s8 **)node = *(u8 *)((u8 *)node + 0xC) - 1;
                }
            }
            changed = 1;
        } else if (*(s16 *)((u8 *)node + 0x16) >= *(u16 *)((u8 *)node + 0xE)) {
            *(s16 *)((u8 *)node + 0x16) -= *(u16 *)((u8 *)node + 0xE);
            ++**(s8 **)node;
            if (**(s8 **)node >= *(u8 *)((u8 *)node + 0xC)) {
                **(s8 **)node = 0;
            }
            changed = 1;
        }
        if (changed && node->status) {
            *(s16 *)((u8 *)node + 0x16) = 0;
            node->out = 0;
            node->status = 0;
            node->mode = 0;
        }
    }
}

void func_88002640(Fragment29Node *arg0) {
    s16 mode;
    s16 current;

    if (arg0->status != 0) goto done;
    mode = func_8800230C(arg0);
    current = arg0->mode;
    if (mode == current) goto done;
    if (current != 0) goto set_status;
    arg0->mode = mode;
    if (mode == 0x10) goto positive;
    if (mode == 0x20) goto negative;
    if (mode == 0x100) goto positive;
    if (mode != 0x200) goto done;
negative:
    if (*(u16 *)((u8 *)D_80087200 + 8) & 0x220) arg0->out = -arg0->x;
    else arg0->out = -arg0->alt;
    goto done;
positive:
    if (*(u16 *)((u8 *)D_80087200 + 8) & 0x110) arg0->out = arg0->x;
    else arg0->out = arg0->alt;
    goto done;
set_status:
    arg0->status = 1;
done:
    func_8800254C(arg0);
}

/* mkdraft:func_88002720 begin */
// func_88002720 -- dpad-driven selection advance, from
// asm/us/nonmatchings/fragments/29/fragment29_168330/func_88002720.s.
//
// Input_GetRepeatedDPad returns 0, 0x100, 0x200, 0x400 or 0x800 (//@src/4AAD0.c), so a
// 16-bit declaration represents every value it can produce. The value is only compared
// against the 0x800/0x400 masks, and the 16-bit declared return makes the assignment to
// `button` a plain copy. With the s32 prototype visible, IDO emits a shift pair to
// truncate the call result for the s16 local and the frame becomes 0x28; retail keeps the
// result unreduced in $v0 and a 0x20 frame.
extern s16 Input_GetRepeatedDPad(void); // FAKE: declared s16 (real return type s32, //@src/4AAD0.c); diff score 58 with the s32 prototype.


void func_88002720(s16 *arg0, u16 arg1, s32 *arg2) {
    s16 button;
    s16 prev;

    if (arg1 >= 2) {
        button = Input_GetRepeatedDPad();
        prev = *arg0;
        // Sound only advances while a dpad direction is held.
        if ((button == 0x800) || (button == 0x400)) {
            do {
                if (button == 0x800) {
                    (*arg0)--;
                    if (*arg0 < 0) {
                        *arg0 = arg1 - 1;
                    }
                } else if (button == 0x400) {
                    (*arg0)++;
                    if (*arg0 >= arg1) {
                        *arg0 = 0;
                    }
                }
                // Stop on a slot with no sound id; arg2[1] is the s8 id table.
                if ((*arg2 == 0) || (((u8 *)*(void **)((u8 *)arg2 + 4))[*arg0] == 0)) {
                    break;
                }
            } while (1);
            if (prev != *arg0) {
                if (D_80128C60 < 4) {
                    Audio_PlayCue(70);
                } else {
                    Audio_PlayCue(1);
                }
            }
        }
    }
}
/* mkdraft:func_88002720 end */

void func_88002820(s16 x, s16 y, s8 style, u8 **text, u16 count,
                   s16 spacing, F29TextMask *mask) {
    s32 row;
    u8 **cursor;
    s16 step = Font_GetHeight(0) + spacing;
    row = 0;
    if (count != 0) {
        cursor = text;
        do {
            if (mask->enabled && mask->flags[row]) {
                Font_SetEnvColor(255, 255, 255, 100);
            }
            Font_DrawAlignedText(x, y, style, *cursor);
            y += step;
            if (mask->enabled && mask->flags[row]) {
                Font_SetEnvColor(255, 255, 255, 255);
            }
            row++;
            cursor++;
        } while (row != count);
    }
}

s32 func_88002958(u8 **strings, u16 count, s32 font, s16 style) {
    u16 width = 0;
    s32 i = 0;
    u8 **text;

    if (count != 0) {
        text = strings;
        do {
            width = (Font_MeasureString(font, style, (const char *)*text) < width
                         ? width
                         : Font_MeasureString(font, style, (const char *)*text));
            i++;
            text++;
        } while (i != count);
    }
    return width;
}

s32 func_88002A08(u8 **arg0, u16 arg1, s32 arg2, s16 arg3) {
    s32 temp_s2;
    s32 temp_s3;
    s32 var_s0;
    s32 var_s2;
    u8 **var_s1;
    s32 result;

    temp_s3 = arg1;
    var_s2 = 0;
    var_s0 = 0;
    if (temp_s3 != 0) {
        var_s1 = arg0;
        do {
            temp_s2 = Text_CountLines(*var_s1);
            var_s0 += 1;
            var_s2 += temp_s2;
            var_s1 += 1;
            var_s2 &= 0xFFFF;
        } while (var_s0 != temp_s3);
    }
    result = Font_GetHeight(arg2);
    return (result * var_s2 + (arg3 * (var_s2 - 1))) & 0xFFFF;
}

u8 *func_88002AA8(u8 *node, s32 align, u8 **strings, u16 count,
                  s32 font, s16 spacingX, s16 spacingY, s16 left, s16 right,
                  s16 top, s16 bottom, s32 constrain, s16 selection, void *mask) {
    *(s32 *)(node + 4) = align;
    *(u8 ***)(node + 8) = strings;
    *(u16 *)(node + 12) = count;
    *(s32 *)(node + 16) = font;
    if (Game_GetLanguageMode() == 0) {
        *(s16 *)(node + 20) = spacingX;
    } else {
        *(s16 *)(node + 20) = 0;
    }
    *(s16 *)(node + 22) = spacingY;
    *(s16 *)(node + 24) = left;
    *(s16 *)(node + 26) = right;
    *(s16 *)(node + 28) = top;
    *(s16 *)(node + 30) = bottom;
    *(s32 *)(node + 32) = constrain;
    *(s32 *)(node + 36) = 1;
    *(s16 *)(node + 40) = selection;
    *(F29TextMask *)(node + 44) = *(F29TextMask *)mask;
    if (*(s32 *)mask) {
again:
        if (*(*(s16 *)(node + 40) + *(u8 **)((u8 *)mask + 4))) {
            ++*(s16 *)(node + 40);
            if (*(s16 *)(node + 40) >= count) {
                *(s16 *)(node + 40) = 0;
            }
            goto again;
        }
    }
    return node;
}

void func_88002BA0(u8 arg0, u8 arg1, u8 arg2) {
    gDPPipeSync(D_800D0510++);
    gDPSetEnvColor(D_800D0510++, arg0, arg1, arg2, 0xFF);
    gDPSetRenderMode(D_800D0510++, 0x0F0A7008, 0);
}

void func_88002C2C(u8 arg0, u8 arg1, u8 arg2) {
    gDPPipeSync(D_800D0510++);
    gDPSetEnvColor(D_800D0510++, arg0, arg1, arg2, 0xFF);
    gDPSetRenderMode(D_800D0510++, 0x0F0A4000, 0);
}

void func_88002CB8(s16 x,s16 y,u16 width,u16 height) {
    if (width < 14 || height < 12) {
        return;
    }
    GfxRect_DrawTexturedTile(x + 5, y, width - 13, 5, 224, 0, 0, 1024, 0, 1);
    GfxRect_DrawTexturedTile(x, y, 5, height - 8, 0, 0, 1024, 1024, 0, 1);
    GfxRect_DrawTexturedTile(x + width - 8, y, 8, height - 8, 256, 0, 1024, 1024, 0, 1);
    GfxRect_DrawTexturedTile(x, y + height - 8, 5, 8, 512, 0, 1024, 1024, 0, 1);
    GfxRect_DrawTexturedTile(x + width - 8, y + height - 8, 8, 8, 768, 0, 1024, 1024, 0, 1);
    GfxRect_DrawTexturedTile(x + 5, y + height - 8, width - 13, 8, 736, 0, 0, 1024, 0, 1);
}

void func_88002EC0(s16 x, s16 y, u16 width, u16 height, u8 mode) {
    switch (mode) {
        case 2: {
            GfxRect_DrawTexturedTile(x, y, 2, height - 2, 384, 0, 1024, 0, 0, 2);
            GfxRect_DrawTexturedTile(x + 2, y, width - 4, 2, 384, 0, 0, 1024, 0, 2);
            GfxRect_DrawTexturedTile(x + width - 2, y, 2, 2, 448, 0, 1024, 1024, 0, 2);
            GfxRect_DrawTexturedTile(x, y + height - 2, 2, 2, 384, 64, 1024, 1024, 0, 2);
            GfxRect_DrawTexturedTile(x + width - 2, y + 2, 2, height - 2, 448, 64, 1024, 0, 0, 2);
            GfxRect_DrawTexturedTile(x + 2, y + height - 2, width - 4, 2, 448, 64, 0, 1024, 0, 2);
            break;
        }
        case 3: {
            GfxRect_DrawTexturedTile(x, y, 3, height - 3, 0, 0, 1024, 0, 0, 2);
            GfxRect_DrawTexturedTile(x + 3, y, width - 6, 3, 0, 0, 0, 1024, 0, 2);
            GfxRect_DrawTexturedTile(x + width - 3, y, 3, 3, 96, 0, 1024, 1024, 0, 2);
            GfxRect_DrawTexturedTile(x, y + height - 3, 3, 3, 192, 0, 1024, 1024, 0, 2);
            GfxRect_DrawTexturedTile(x + width - 3, y + 3, 3, height - 3, 288, 0, 1024, 0, 0, 2);
            GfxRect_DrawTexturedTile(x + 3, y + height - 3, width - 6, 3, 288, 0, 0, 1024, 0, 2);
            break;
        }
    }
}


u8 func_880032C4(void) {
    u8 count = 0;
    s32 i;
    u8 *node = (u8 *)D_8800ED50;

    for (i = 0; i < 6; i++, node += 0x4C) {
        if (*(s32 *)(node + 0x20) != 0) {
            count++;
        }
    }
    return count;
}

u8 func_8800335C(void) {
    u8 count = 0;
    s32 i;
    u8 *node = (u8 *)D_8800ED50;

    for (i = 0; i < 6; i++, node += 0x4C) {
        if (*(s32 *)(node + 0x20) == 1 || *(s32 *)(node + 0x20) == 3) {
            count++;
        }
    }
    return count;
}

// Returns 1 if any of the six 0x4C-byte D_8800ED50 nodes has id byte +1 equal to id
// and a nonzero state word at +0x20 (the word func_880032C4 counts), else 0.
s32 func_88003430(u8 id) {
    s32 i;
    s32 found = 0;
    u8 *node;

    for (i = 0, node = (u8 *)D_8800ED50; i < 6; i++, node += 0x4C) {
        if (id == node[1] && *(s32 *)(node + 0x20) != 0) {
            found = 1;
            break;
        }
    }
    return found;
}

void func_88003480(s32 mode, u16 width, u16 height, s16 *x, s16 *y) {
    switch (mode) {
        case 1:
        case 4:
        case 7:
            *x = *x - (width >> 1);
            break;
        case 2:
        case 5:
        case 8:
            *x = *x - width + 1;
            break;
    }
    switch (mode) {
        case 3:
        case 4:
        case 5:
            *y = *y - (height >> 1);
            break;
        case 6:
        case 7:
        case 8:
            *y = *y - height + 1;
            break;
    }
}

void func_88003534(F29Rect *rect, F29TextLayout *text) {
    s16 excessX, excessY;

    text->width = func_88002958(text->strings, text->count, text->font, text->spacingX);
    rect->width = text->width + text->left + text->right;
    rect->height = func_88002A08(text->strings, text->count, text->font, text->spacingY) + text->top + text->bottom;
    func_88003480(rect->anchor, rect->width, rect->height, &rect->x, &rect->y);
    switch (text->constrain) {
    case 1:
        excessX = rect->x + rect->width - 592;
        if (excessX > 0) {
            rect->x = rect->x - excessX;
        }
        break;
    case 2:
        excessY = rect->y + rect->height - 427;
        if (excessY > 0) {
            rect->y = rect->y - excessY;
        }
        break;
    }
    switch (text->align) {
    case 0:
        text->x = rect->x + text->left;
        break;
    case 1:
        text->x = rect->x + text->left + (text->width >> 1);
        break;
    case 2:
        text->x = rect->x + text->left + text->width - 1;
        break;
    }
    text->y = rect->y + text->top;
}

#define DATA ((unk_func_880036CC *)data)
void func_880036CC(F29Rect *rect, u8 *data) {
    unk_func_880036CC_list *group;
    u16 size;

    group = DATA->lists[0].count >= DATA->lists[1].count ? &DATA->lists[0] : &DATA->lists[1];
    size = func_88002958(DATA->lists[0].strings, DATA->lists[0].count, DATA->font, DATA->spacingX);
    if (size > func_88002958(DATA->lists[1].strings, DATA->lists[1].count, DATA->font, DATA->spacingX)) {
        DATA->width = func_88002958(DATA->lists[0].strings, DATA->lists[0].count, DATA->font, DATA->spacingX);
    } else {
        DATA->width = func_88002958(DATA->lists[1].strings, DATA->lists[1].count, DATA->font, DATA->spacingX);
    }
    DATA->width = DATA->width < 40 ? 40 : DATA->width;
    // FAKE: dead store; keeps 7 and &D_80128C60 in registers like retail.
    size = D_80128C60 == 7 ? 0x24 : 0x19;
    DATA->total_width = DATA->width + 0x34;
    if (DATA->unk_00 != 0) {
        DATA->total_width += 0x16;
    }
    rect->width = (D_80128C60 == 7 ? 0x2A : 0x26) + DATA->total_width;
    size = func_88002A08(group->strings, group->count, DATA->font, DATA->spacingY);
    rect->height = (D_80128C60 == 7 ? 0x24 : 0x19) + size;
    func_88003480(rect->anchor, rect->width, rect->height, &rect->x, &rect->y);
}
#undef DATA

void func_88003858(F29Rect *rect, u8 *data) {
    u16 headingHeight;
    F29TextLayout *text;

    headingHeight = func_88002A08((u8 **)(data + 8), 1, *(s32 *)(data + 12), *(s16 *)(data + 18));
    text = (F29TextLayout *)(data + 0x1C);
    text->width = func_88002958(text->strings, text->count, text->font, text->spacingX);
    rect->width = (Font_MeasureString(*(s32 *)(data + 12), *(s16 *)(data + 16), *(u8 **)(data + 8)) < text->width + 8
                       ? text->width + 8
                       : Font_MeasureString(*(s32 *)(data + 12), *(s16 *)(data + 16), *(u8 **)(data + 8))) + 25;
    rect->height = func_88002A08(text->strings, text->count, text->font, text->spacingY) + headingHeight + 43;
    func_88003480(rect->anchor, rect->width, rect->height, &rect->x, &rect->y);
    *(s16 *)data = rect->x + 11;
    *(s16 *)(data + 2) = rect->y + 11;
    switch (text->align) {
    case 0:
        text->x = rect->x + 15;
        break;
    case 1:
        text->x = rect->x + (text->width >> 1) + 15;
        break;
    case 2:
        text->x = rect->x + text->width + 14;
        break;
    }
    text->y = rect->y + headingHeight + 27;
    *(s16 *)(data + 0x14) = *(s16 *)data;
    *(s16 *)(data + 0x16) = text->y - 10;
    *(s16 *)(data + 0x18) = rect->width - 25;
}

void func_88003A00(u8 *arg0) {
    s32 width;
    s32 duration;
    s32 height;
    s32 half;
    f32 ratio;
    f32 scaled;
    f32 width_scaled;
    f32 height_scaled;
    f32 bias;
    duration = *(s32 *)(arg0 + 20) == 3 ? 4 : D_8800EF18;
    switch (*(s32 *)(arg0 + 28)) {
    case 1:
        if (D_80128C60 >= 5 && *(s8 *)(arg0 + 32) == 0) Audio_PlayCue(4);
        (*(s8 *)(arg0 + 32))++;
        if (*(s8 *)(arg0 + 32) <= 0) return;
        break;
    case 3:
        (*(s8 *)(arg0 + 32))--;
        break;
    case 2:
        if (*(s8 *)(arg0 + 32) > duration) {
            (*(s8 *)(arg0 + 32))--;
            if (*(s8 *)(arg0 + 32) == duration) {
                *(s32 *)(arg0 + 28) = 3;
                if (D_80128C60 < 4) Audio_PlayCue(91);
                else Audio_PlayCue(6);
                (*(s8 *)(arg0 + 32))--;
            } else return;
        } else return;
        break;
    default:
        return;
    }
    if (*(s32 *)(arg0 + 20) == 3) {
        switch (*(s8 *)(arg0 + 32)) {
        case 0: {
            *(s32 *)(arg0 + 28) = 0;
            (*(void (**)(void))(arg0 + 64))();
            return;
        }
        case 4: {
            *(s32 *)(arg0 + 28) = 2;
            *(s16 *)arg0 = *(s16 *)(arg0 + 8);
            *(s16 *)(arg0 + 2) = *(s16 *)(arg0 + 10);
            *(s16 *)(arg0 + 4) = *(u16 *)(arg0 + 12);
            *(s16 *)(arg0 + 6) = *(u16 *)(arg0 + 14);
            if (D_80128C60 < 4) Audio_PlayCue(74);
            if (arg0[24] == 255 && arg0[25] == 170 && arg0[26] == 140) {
                if (D_80128C60 < 4) Audio_PlayCue(97);
                else Audio_PlayCue(5);
            }
            (*(void (**)(void))(arg0 + 60))();
            return;
        }
        default: {
            ratio = (f32)*(s8 *)(arg0 + 32) / duration;
            width = *(u16 *)(arg0 + 12);
            width_scaled = (width - 32) * ratio;
            bias = width_scaled > 0.0f ? 0.5f : -0.5f;
            *(s16 *)(arg0 + 4) = (s32)(bias + width_scaled) + 32;
            height = *(u16 *)(arg0 + 14);
            height_scaled = (height - 32) * ratio;
            bias = height_scaled > 0.0f ? 0.5f : -0.5f;
            *(s16 *)(arg0 + 6) = (s32)(bias + height_scaled) + 32;
            *(s16 *)(arg0 + 0) = *(s16 *)(arg0 + 8) + (width >> 1) - (*(u16 *)(arg0 + 4) >> 1);
            *(s16 *)(arg0 + 2) = *(s16 *)(arg0 + 10) + (height >> 1) - (*(u16 *)(arg0 + 6) >> 1);
        }

        }    } else {
        if (*(s8 *)(arg0 + 32) == 0) {
            *(s32 *)(arg0 + 28) = 0;
            (*(void (**)(void))(arg0 + 64))();
        } else if (*(s8 *)(arg0 + 32) == D_8800EF18) {
            *(s32 *)(arg0 + 28) = 2;
            *(s16 *)arg0 = *(s16 *)(arg0 + 8);
            *(s16 *)(arg0 + 2) = *(s16 *)(arg0 + 10);
            *(s16 *)(arg0 + 4) = *(u16 *)(arg0 + 12);
            *(s16 *)(arg0 + 6) = *(u16 *)(arg0 + 14);
            if (D_80128C60 < 4) {
                Audio_PlayCue(74);
                if (arg0[24] == 219 && arg0[25] == 220 && arg0[26] == 180) Audio_PlayCue(80);
            }
            if (arg0[24] == 255 && arg0[25] == 170 && arg0[26] == 140) {
                if (D_80128C60 < 4) Audio_PlayCue(97);
                else Audio_PlayCue(5);
            }
            (*(void (**)(void))(arg0 + 60))();
        } else {
            half = duration >> 1;
            if (*(s8 *)(arg0 + 32) <= half) {
                ratio = (f32)*(s8 *)(arg0 + 32) / half;
                width = *(u16 *)(arg0 + 12);
                scaled = (width - 14) * ratio;
                bias = scaled > 0.0f ? 0.5f : -0.5f;
                *(s16 *)(arg0 + 4) = (s32)(bias + scaled) + 14;
                *(s16 *)(arg0 + 6) = 12;
                height = *(u16 *)(arg0 + 14);
            } else {
                *(s16 *)(arg0 + 4) = /* FAKE: prevent reuse of the later width reload. */ *(volatile u16 *)(arg0 + 12);
                ratio = (f32)(*(s8 *)(arg0 + 32) - half) / half;
                height = *(u16 *)(arg0 + 14);
                scaled = (height - 12) * ratio;
                bias = scaled > 0.0f ? 0.5f : -0.5f;
                width = *(u16 *)(arg0 + 12);
                *(s16 *)(arg0 + 6) = (s32)(bias + scaled) + 12;
            }
            *(s16 *)(arg0 + 0) = *(s16 *)(arg0 + 8) + (width >> 1) - (*(u16 *)(arg0 + 4) >> 1);
            *(s16 *)(arg0 + 2) = *(s16 *)(arg0 + 10) + (height >> 1) - (*(u16 *)(arg0 + 6) >> 1);
        }
    }
}
extern void func_88003A00();
void func_88003FBC(void *arg0) {
    s8 var_v0;

    if ((*(s32 *)((u8 *)(arg0) + (0x1C))) == 3) {
        if ((*(s32 *)((u8 *)(arg0) + (0x14))) == 3) {
            var_v0 = 4;
        } else {
            var_v0 = D_8800EF18;
        }
        if (var_v0 == (*(s8 *)((u8 *)(arg0) + (0x20)))) {
            func_88003A00(arg0);
        }
    }
}

void func_88004014(void) {
    s32 i;
    u8 *node = (u8 *)D_8800ED50;

    for (i = 0; i < 6; i++, node += 0x4C) {
        node[0] = i;
        *(s32 *)(node + 0x20) = 0;
    }
    if (Display_GetRefreshRate() == 60) D_8800EF18 = 8; else D_8800EF18 = 6;
    D_8800EF40 = -1;
    D_8800EF41 = 0;
    D_8800EF42 = 320;
    D_8800EF44 = 240;
}

extern void func_88003A00(u8 *);
void func_880040D4(void) {
    u8 *entry;
    u32 i;
    s32 state;
    u8 *child;
    void (*callback)(void);

    entry = (u8 *)D_8800ED50;
    i = 0;
    state = 2;
    do {
        child = entry + 4;
        if ((*(s32 *)(entry + 0x20) == state) && (*(s32 *)(child + 0x28) != 0)) {
            callback = (void (*)(void))(u32)*(u32 *)(child + 0x34);
            if (callback != 0) {
                callback();
            }
        }
        i += 1;
        entry += 0x4C;
    } while (i < 6);

    entry = (u8 *)D_8800ED50;
    i = 0;
    do {
        if (*(s32 *)(entry + 0x20) != 0) {
            func_88003A00(entry + 4);
        }
        i += 1;
        entry += 0x4C;
    } while (i != 6);
}





extern s32 Texture_GetWidth(u16 *);


void func_88004180(void)
{
  u8 *node;
  u8 *child;
  u32 i;
  s32 n;
  s32 drawn;
  s32 drawn2;
  s32 state;
  s32 value;
  if (func_880032C4() != 0)
  {
    n = 0;
    do
    {
      if (func_88003430(n) != 0)
      {
        if (D_80128C60 == 7)
        {
          node = (u8 *)D_8800ED50;
          i = 0;
          do
          {
            if (n == node[1])
            {
              child = node + 4;
              if ((((*((s32 *) (node + 0x20))) != 0) && ((*((s32 *) (child + 0x30))) != 0)) && ((*((s32 *) (child + 0x14))) == 3))
              {
                Ui_DrawGradientQuad((*((s16 *) child)) + 6, (*((s16 *) (child + 2))) + 6, (*((u16 *) (child + 4))) - 12, (*((u16 *) (child + 6))) - 12, D_88006028, D_8800602C);
              }
            }
            i += 1;
            node += 0x4C;
          }
          while (i != 6);
        }
 { Gfx *_g = (Gfx *) (D_800D0510++); _g->words.w0 = (((unsigned int) ((((unsigned int) 0xde) & ((0x01 << 8) - 1)) << 24)) | ((unsigned int) ((((unsigned int) 0x00) & ((0x01 << 8) - 1)) << 16))) | ((unsigned int) ((((unsigned int) 0) & ((0x01 << 16) - 1)) << 0)); _g->words.w1 = (unsigned int) D_80094E38; ; _g = (Gfx *) (D_800D0510++); _g->words.w0 = (((unsigned int) ((((unsigned int) 0xe2) & ((0x01 << 8) - 1)) << 24)) | ((unsigned int) ((((unsigned int) ((32 - 0) - 2)) & ((0x01 << 8) - 1)) << 8))) | ((unsigned int) ((((unsigned int) (2 - 1)) & ((0x01 << 8) - 1)) << 0)); _g->words.w1 = (unsigned int) (0 << 0); } ; drawn = 0; drawn2 = 0; if (D_80128C60 == 7) { i = 0; node = (u8 *)D_8800ED50; do { if (n == node[1]) { child = node + 4; if ((((*((s32 *) (node + 0x20))) != 0) && ((*((s32 *) (child + 0x30))) != 0)) && ((*((s32 *) (child + 0x14))) == 3)) { Ui_DrawMirroredTextureFrame(*((s16 *) child), *((s16 *) (child + 2)), *((u16 *) (child + 4)), *((u16 *) (child + 6)), ResourceManager_GetTexture(0x14E, 1)); } } i += 1; node += 0x4C; } while (i != 6); } node = (u8 *)D_8800ED50; i = 0; do { if (n == node[1]) { child = node + 4; if ((((*((s32 *) (node + 0x20))) == 2) && ((*((s32 *) (child + 0x14))) == 1)) && ((*((s32 *) (child + 0x30))) != 0)) { if (drawn == 0) { Texture_LoadBlock(D_8800ECC4); drawn = 1; func_88002C2C(*((u8 *) (child + 0x18)), *((u8 *) (child + 0x19)), *((u8 *) (child + 0x1A))); } else { { Gfx *_g = (Gfx *) (D_800D0510++); _g->words.w0 = (unsigned int) ((((unsigned int) 0xe7) & ((0x01 << 8) - 1)) << 24); _g->words.w1 = 0; ; _g = (Gfx *) (D_800D0510++); _g->words.w0 = (unsigned int) ((((unsigned int) 0xfb) & ((0x01 << 8) - 1)) << 24); _g->words.w1 = (unsigned int) ((((unsigned int) ((((unsigned int) (*((u8 *) (child + 0x19)))) & ((0x01 << 8) - 1)) << 16)) | ((unsigned int) ((((unsigned int) (*((u8 *) (child + 0x1A)))) & ((0x01 << 8) - 1)) << 8))) | ((unsigned int) ((((unsigned int) (*((u8 *) (child + 0x18)))) & ((0x01 << 8) - 1)) << 24)) | ((unsigned int) ((((unsigned int) 255) & ((0x01 << 8) - 1)) << 0))); } ; } value = Texture_GetWidth((u16 *) D_8800ECC4); GfxRect_DrawTextured((*((s16 *) child)) + 5, (*((s16 *) (child + 2))) + 5, (*((u16 *) (child + 4))) - 13, (*((u16 *) (child + 6))) - 13, 0, 0, (s32) (((1024.0f * ((f32) value)) / ((f32) ((*((u16 *) (child + 4))) - 13))) + (((((f32) Texture_GetWidth((u16 *) D_8800ECC4)) * 1024.0f) / ((f32) ((*((u16 *) (child + 4))) - 13))) > 0.0f ? 0.5f : -0.5f)), 0, 0); } } i += 1; node += 0x4C; } while (i < 6); node = (u8 *)D_8800ED50; i = 0;
        do
        {
          if (n == node[1])
          {
            child = node + 4;
            if (((*((s32 *) (node + 0x20))) != 0) && ((*((s32 *) (child + 0x30))) != 0))
            {
              if ((*((s32 *) (child + 0x14)) == 1) || (*((s32 *) (child + 0x14)) == 2))
              {
                if (drawn2 == 0)
                {
                  Texture_LoadMultiBlock(D_8800ECC0, 128, 1);
                  drawn2 = 1;
                  func_88002BA0(*((u8 *) (child + 0x18)), *((u8 *) (child + 0x19)), *((u8 *) (child + 0x1A)));
                }
                else
                {
                  {
                    Gfx *_g = (Gfx *) (D_800D0510++);
                    _g->words.w1 = 0;
                    _g->words.w0 = (unsigned int) ((((unsigned int) 0xe7) & ((0x01 << 8) - 1)) << 24);
                  }
                  ;
                  {
                    Gfx *_g = (Gfx *) (D_800D0510++);
                    _g->words.w0 = (unsigned int) ((((unsigned int) 0xfb) & ((0x01 << 8) - 1)) << 24);
                    _g->words.w1 = (unsigned int) ((((unsigned int) ((((unsigned int) (*((u8 *) (child + 0x19)))) & ((0x01 << 8) - 1)) << 16)) | ((unsigned int) ((((unsigned int) (*((u8 *) (child + 0x1A)))) & ((0x01 << 8) - 1)) << 8))) | ((unsigned int) ((((unsigned int) (*((u8 *) (child + 0x18)))) & ((0x01 << 8) - 1)) << 24)) | ((unsigned int) ((((unsigned int) 255) & ((0x01 << 8) - 1)) << 0)));
                  }
                  ;
                }
                func_88003FBC(child);
                func_88002CB8(*((s16 *) child), *((s16 *) (child + 2)), *((u16 *) (child + 4)), *((u16 *) (child + 6)));
              }
            }
          }
          i += 1;
          node += 0x4C;
        }
        while (i < 6);
        {
          Gfx *_g = (Gfx *) (D_800D0510++);
          _g->words.w0 = (((unsigned int) ((((unsigned int) 0xde) & ((0x01 << 8) - 1)) << 24)) | ((unsigned int) ((((unsigned int) 0x00) & ((0x01 << 8) - 1)) << 16))) | ((unsigned int) ((((unsigned int) 0) & ((0x01 << 16) - 1)) << 0));
          _g->words.w1 = (unsigned int) D_80094F50;
        }
        ;
        node = (u8 *)D_8800ED50;
        i = 0;
        do
        {
          if (n == node[1])
          {
            child = node + 4;
            if (((*((s32 *) (node + 0x20))) == 2) && ((*((s32 *) (child + 0x2C))) != 0))
            {
              if ((*((void (**)(void)) (child + 0x38))) != 0)
              {
                (*((void (**)(void)) (child + 0x38)))();
              }
            }
            n = n;
          }
          i += 1;
          node += 0x4C;
        }
        while (i != 6);
      }
      n += 1;
    }
    while (n != 4);
  }
  if (D_8800EF40 != (-1))
  {
    func_88005740();
  }
}

void func_880046EC(s32 payload, s32 mode, s16 x, s16 y, s32 a, s32 b,
                   u8 r, u8 g, u8 blue, s32 *p0, s32 *p1, s32 *p2, s32 *p3,
                   u8 delay, u8 kind, void *storage) {
    u8 *node = storage;

    node[1] = kind;
    *(s32 *)(node + 0x48) = payload;
    *(s32 *)(node + 0x28) = mode;
    *(s16 *)(node + 0xC) = x;
    *(s16 *)(node + 0xE) = y;
    *(s32 *)(node + 0x14) = a;
    *(s32 *)(node + 0x18) = b;
    node[0x1C] = r; node[0x1D] = g; node[0x1E] = blue;
    *(s32 *)(node + 0x2C) = *(s32 *)(node + 0x30) = *(s32 *)(node + 0x34) = 1;
    *(s32 **)(node + 0x38) = p0;
    *(s32 **)(node + 0x3C) = p1;
    *(s32 **)(node + 0x40) = p2;
    *(s32 **)(node + 0x44) = p3;
    *(s16 *)(node + 6) = 0; *(s16 *)(node + 4) = 0;
    *(s16 *)(node + 10) = 0; *(s16 *)(node + 8) = 0;
    *(s32 *)(node + 0x20) = 1;
    node[0x24] = -delay;
    switch (mode) {
    case 0:
        func_88003534((F29Rect *)(node + 4), (F29TextLayout *)(u32)*(s32 *)(node + 0x48));
        break;
    case 1:
        func_880036CC((F29Rect *)(node + 4), (u8 *)(u32)*(s32 *)(node + 0x48));
        break;
    case 2:
        func_88003858((F29Rect *)(node + 4), (u8 *)(u32)*(s32 *)(node + 0x48));
        break;
    }
}

u8 func_88004804(s32 payload, s32 mode, s16 x, s16 y, s32 a, s32 b,
                 u8 r, u8 g, u8 blue, s32 *p0, s32 *p1, s32 *p2, s32 *p3,
                 u8 delay, u8 kind) {
    s32 i;
    u8 *node;
    for (i = 0, node = (u8 *)D_8800ED50; i != 6; i++, node += 0x4C) {
        if (*(s32 *)(node + 0x20) == 0) {
            func_880046EC(payload, mode, x, y, a, b, r, g, blue, p0, p1, p2, p3, delay, kind, node);
            return i;
        }
    }
}

extern void func_880046EC(s32, s32, s16, s16, s32, s32, u8, u8, u8,
                          s32 *, s32 *, s32 *, s32 *, u8, u8, void *);

void func_880048D4(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5,
                   u8 arg6, u8 arg7, u8 arg8, s32 *arg9, s32 *arg10,
                   s32 *arg11, s32 *arg12, u8 arg13, u8 arg14, s32 arg15) {
    u8 *entry;

    entry = (u8 *)D_8800ED50 + ((u8)arg15 * 0x4C);
    if (*(s32 *)(entry + 0x20) == 0) {
        func_880046EC(arg0, arg1, arg2, arg3, arg4, arg5,
                       arg6, arg7, arg8, arg9, arg10, arg11, arg12,
                       arg13, arg14, entry);
    }
}

void func_88004990(u8 slot, u8 amount) {
    u8 *node = (u8 *)D_8800ED50 + slot * 0x4C;
    u8 *inner = node + 4;

    if (*(s32 *)(node + 0x20) != 0) {
        *(s8 *)(inner + 0x20) += amount + 1;
    }
}
