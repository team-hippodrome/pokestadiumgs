#include "global.h"
#include <stdarg.h>
#include "47580.h"
#include "3280.h"
#include "44E70.h"
#include "C180.h"
#include "35D40.h"
#include "3E40.h"
#include "4420.h"
#include "4CC20.h"


extern void _bcopy(const void *, void *, s32);
extern u32 D_437670;

/* Loads the character mapping tables (ROM D_437670-D_437750, a header plus a variable-sized byte
 * array) into the resident buffers at D_80126F58, inside a main pool state pushed with tag 'ANKP'.
 * Returns the table header. */
u8 *Font_LoadAnkTables(void) {
    u8 *blob;
    s32 count;

    main_pool_push_state(0x414E4B50);
    D_80126F50 = NULL;
    D_80126F58[0] = 0xFF;
    blob = Asset_LoadCompressed((u8 *)&D_437670, (u8 *)&D_437750, 0, 0);
    if (blob != NULL) {
        *(struct FontTableHeader *)D_80126F58 = *(struct FontTableHeader *)blob;
        if (((struct FontTableHeader *)blob)->tables[0] != 0) {
            _bcopy(&((struct FontTableBlob *)blob)->bytes[((struct FontTableHeader *)blob)->tables[0]], D_80126F68, 0x60);
            ((struct FontTableHeader *)D_80126F58)->tables[0] = (u32)D_80126F68;
        }
        if (((struct FontTableHeader *)blob)->tables[1] != 0) {
            u8 *copySource;
            count = 0x60;
            copySource = &((struct FontTableBlob *)blob)->bytes[((struct FontTableHeader *)blob)->tables[1]];
            if (D_80126F58[1] < 0x21) {
                count = D_80126F58[1] + 0x60;
            }
            _bcopy(copySource, D_80126FC8, count);
            ((struct FontTableHeader *)D_80126F58)->tables[1] = (u32)D_80126FC8;
        }
        if (((struct FontTableHeader *)blob)->tables[2] != 0) {
            _bcopy(&((struct FontTableBlob *)blob)->bytes[((struct FontTableHeader *)blob)->tables[2]], D_80127048, 0x53);
            ((struct FontTableHeader *)D_80126F58)->tables[2] = (u32)D_80127048;
        }
    }
    main_pool_pop_state(0x414E4B50);
    return D_80126F58;
}

s32 Font_StackSetFont(u8 *arg0, s32 arg1, s32 arg2) {
    s32 result;
    u8 value;
    result = 1;
    if (arg1 != 0) {
        if (arg1 != 1) {
            result = 0;
        } else {
            value = arg0[0x7B];
            if (value < 3) {
                arg0[0x7B] = value + 1;
            } else {
                result = 0;
            }
        }
    }
    if (result) {
        (arg0 + arg0[0x7B])[0x74] = arg2;
    }
    return result;
}

void Font_StackPopFont(u8 *arg0) {
    if (arg0[0x7B] > 0) {
        arg0[0x7B]--;
    }
}

s32 Font_SelectLoadedFont(u8 *state, s32 mode, s32 font) {
    s32 result;
    s32 index;
    result = 0;
    if (state != NULL) {
        index = Font_IdToSlot(font);
        if (((struct FontHeightRecord *)state)[index].data != 0) {
            result = Font_StackSetFont(state, mode, font);
            state[0x7A] &= ~2;
        }
    }
    return result;
}

s32 Font_StackSetEnvColor(u8 *arg0, s32 arg1, u8 *arg2) {
    s32 result;
    u8 value;
    result = 1;
    if (arg1 != 0) {
        if (arg1 != 1) {
            result = 0;
        } else {
            value = arg0[0x7C];
            if (value < 3) {
                arg0[0x7C] = value + 1;
            } else {
                result = 0;
            }
        }
    }
    if (result) {
        *(struct PackedWord *)&((struct FontHeightState *)arg0)->unk_54[arg0[0x7C]] = *(struct PackedWord *)arg2;
    }
    return result;
}

/* Pops the text env color stack (depth at state+0x7C) and emits gDPSetEnvColor for the new top. */
void Font_PopEnvColor(u8 *arg0) {
    struct { u8 r, g, b, a; } color;
    if (arg0[0x7C] > 0) {
        arg0[0x7C]--;
        *(u32 *)&color = ((struct FontHeightState *)arg0)->unk_54[arg0[0x7C]];
        gDPPipeSync(D_800D0510++);
        gDPSetEnvColor(D_800D0510++, color.r, color.g, color.b, color.a);
    }
}

/* Puts env color (r, g, b, a) on the text color stack (mode 0 replaces the top, mode 1 pushes)
 * and emits gDPSetEnvColor if it differs from the current top. Returns 1 if applied. */
s32 Font_PushEnvColor(u8 *state, s32 mode, s32 r, s32 g, s32 b, s32 a) {
    s32 result;
    struct { u8 r, g, b, a; } color;
    result = 0;
    if (state != NULL) {
        color.r = r;
        color.g = g;
        color.b = b;
        color.a = a;
        if (*(u32 *)&color != ((struct FontHeightState *)state)->unk_54[state[0x7C]]) {
            result = Font_StackSetEnvColor(state, mode, (u8 *)&color);
            if (result != 0) {
                gDPPipeSync(D_800D0510++);
                gDPSetEnvColor(D_800D0510++, color.r, color.g, color.b, color.a);
            }
        }
    }
    return result;
}

s32 Font_StackSetPrimColor(u8 *arg0, s32 arg1, u8 *arg2) {
    s32 result;
    u8 value;
    result = 1;
    if (arg1 != 0) {
        if (arg1 != 1) {
            result = 0;
        } else {
            value = arg0[0x7D];
            if (value < 3) {
                arg0[0x7D] = value + 1;
            } else {
                result = 0;
            }
        }
    }
    if (result) {
        *(struct PackedWord *)&((struct FontHeightState *)arg0)->unk_64[arg0[0x7D]] = *(struct PackedWord *)arg2;
    }
    return result;
}

/* Pops the text prim color stack (depth at state+0x7D) and emits gDPSetPrimColor for the new top. */
void Font_PopPrimColor(u8 *arg0) {
    struct { u8 r, g, b, a; } color;
    if (arg0[0x7D] > 0) {
        arg0[0x7D]--;
        *(u32 *)&color = ((struct FontHeightState *)arg0)->unk_64[arg0[0x7D]];
        gDPPipeSync(D_800D0510++);
        gDPSetPrimColor(D_800D0510++, 0, 0, color.r, color.g, color.b, color.a);
    }
}

/* Puts prim color (r, g, b, a) on the text color stack (mode 0 replaces the top, mode 1 pushes)
 * and emits gDPSetPrimColor if it differs from the current top. Returns 1 if applied. */
s32 Font_PushPrimColor(u8 *state, s32 mode, s32 r, s32 g, s32 b, s32 a) {
    s32 result;
    struct { u8 r, g, b, a; } color;
    result = 0;
    if (state != NULL) {
        color.r = r;
        color.g = g;
        color.b = b;
        color.a = a;
        if (*(u32 *)&color != ((struct FontHeightState *)state)->unk_64[state[0x7D]]) {
            result = Font_StackSetPrimColor(state, mode, (u8 *)&color);
            if (result != 0) {
                gDPPipeSync(D_800D0510++);
                gDPSetPrimColor(D_800D0510++, 0, 0, color.r, color.g, color.b, color.a);
            }
        }
    }
    return result;
}

void Font_StateSetLineHeight(u8 *arg0, s32 arg1) {
    arg0[0x79] = (u8)arg1;
}

s32 func_80046F34(u16 arg0) {
    s32 result;
    s32 index;
    result = 0;
    arg0 &= 0x7F7F;
    arg0 &= 0xFFFF;
    if (arg0 >= 0x20 && arg0 < 0x80) { index = arg0 - 0x20; result = D_80126F5C[index]; }
    else if (arg0 >= 0x2120 && arg0 < 0x2180) { index = arg0 - 0x2120; result = D_80126F60[index]; }
    else if (arg0 >= 0x2330 && arg0 < 0x233A) result = arg0 - 0x2320;
    else if (arg0 >= 0x2341 && arg0 < 0x235B) result = arg0 - 0x2327;
    else if (arg0 >= 0x2361 && arg0 < 0x237B) result = arg0 - 0x22CC;
    else if (arg0 >= 0x2421 && arg0 < 0x2474) { index = arg0 - 0x2421; result = D_80126F64[index] + 0xAF; }
    else if (arg0 >= 0x2521 && arg0 < 0x2574) { index = arg0 - 0x2521; result = D_80126F64[index] + 0x45; }
    else if (arg0 == 0x2574) result = 0xFF;
    return result;
}

s32 func_80047058(u16 arg0) {
    s32 result;
    s32 code;
    arg0 &= 0xFF;
    result = 0;
    code = arg0;
    if (arg0 >= 0x20 && arg0 < 0x80) {
        result = (D_80126F5C - 0x20)[arg0];
        goto done;
    }
    if (code >= 0x90 && code < 0x100) {
        result = (D_80126F60 - 0x90)[code];
    }
done:
    return result;
}

s32 Font_GetGlyphIndex(u16 arg0) {
    s32 result;
    if (D_80126F58[0] == 0) {
        result = func_80046F34(arg0);
    } else {
        result = func_80047058(arg0);
    }
    return result;
}

s32 Font_IdToSlot(s32 arg0) {
    s32 result = 0;

    switch (arg0) {
        case 1:
            break;
        case 2:
            result = 1;
            break;
        case 4:
            result = 2;
            break;
        case 8:
            result = 3;
            break;
        case 16:
            result = 4;
            break;
        case 32:
            result = 5;
            break;
    }
    return result;
}
/* mkdraft:Font_SizeToId begin */
s32 Font_SizeToId(s32 arg0) {
    s32 result = 0;

    switch (arg0) {
        case 10:
            result = 1;
            break;
        case 12:
            result = 2;
            break;
        case 16:
            result = 4;
            break;
        case 20:
            result = 8;
            break;
        case 24:
            result = 16;
            break;
        case 32:
            result = 32;
            break;
    }
    return result;
}
/* mkdraft:Font_SizeToId end */

extern void *memcpy(void *, const void *, s32); void *func_800471B4(void *dest, const void *src, s32 size) { return (u8 *)memcpy(dest, src, size) + size; }

s32 Font_GetGlyphAdvance(u8 *font, s32 unused, u16 glyph) {
    s32 index;
    s32 width;

    index = Font_GetGlyphIndex(glyph);
    /* The font record stores its byte-width table pointer at +4. */
    width = ((struct FontHeightRecord *)font)->data[index];
    if (func_8003514C() == 0 && (D_80094FB4 & 1)) {
        width = ((struct FontHeightRecord *)font)->height;
    }
    return width;
}

s32 Font_GetFontHeight(u8 *state, s32 font) {
    s32 index;
    struct FontHeightRecord *record;
    s32 result;
    result = 0;
    if (font == 0) {
        index = Font_IdToSlot(((struct FontHeightState *)state)->fontStack[state[0x7B]]);
    } else {
        index = Font_IdToSlot(font);
    }
    record = &((struct FontHeightState *)state)->fonts[index];
    if (record->data != 0) {
        result = record->height;
    }
    return result;
}

/* Returns the cell height of font arg0 (0 = the current font), or 0 if it is not loaded. */
s32 Font_GetHeight(s32 arg0) {
    return Font_GetFontHeight(D_80126F50, arg0);
}

/* Returns the number of lines in a zero-terminated string: one plus its '\n' count. */
s32 Text_CountLines(u8 *arg0) {
    s32 count;
    s32 value;
    u8 *next;

    count = 1;
    value = *arg0;
    next = arg0;
    next++;
    if (value != 0) {
        do {
            if (value == 10) {
                count++;
            }
            value = *next;
            next++;
        } while (value != 0);
    }
    return count;
}

s32 func_80047318(u8 *arg0)
{
  s32 var_v1;
  u8 new_var;
  u8 *var_a1;
  u8 temp_v0;
  var_v1 = 1;
  new_var = *arg0;
  var_a1 = arg0 + 1;
  if (new_var != 0)
  {
    do
    {
      temp_v0 = *var_a1;
      var_v1 += 1;
      var_a1 += 1;
    }
    while (temp_v0 != 0);
  }
  return var_v1;
}

void Font_OnStateFreed(s32 arg0, s32 arg1) {
    D_80126F50 = 0;
}

void Font_FreeSetAsset(s32 arg0, s32 arg1) {
    if (D_80126F50 != 0) {
        ((struct FontHeightState *)D_80126F50)->fonts[arg1].data = NULL;
        ((struct FontHeightState *)D_80126F50)->fonts[arg1].unk08 = 0;
    }
}

/* Loads the glyph file of font mask arg0 from the font archive with arg1 x arg2 cells,
 * unless it is already loaded, and makes it the default font. */
void Font_LoadSet(s32 font, s32 width, s32 height) {
    s32 index;
    struct FontHeightRecord *record;
    u8 *data;

    index = Font_IdToSlot(font);
    record = &((struct FontHeightState *)D_80126F50)->fonts[index];
    if (record->data == NULL) {
        data = Font_GetFontAsset((s32)((struct FontHeightState *)D_80126F50)->unk_48, font);
        record->unk00 = width;
        record->height = height;
        record->data = data;
        record->unk08 = D_80126F5A + (s32)data;
        main_pool_set_func(data, index, (s32)Font_FreeSetAsset);
        D_80126F50[0x7E] = font;
    }
}

/* Loads every font set whose bit is in mask arg0: 0x20 16x16, 0x10 24x24, 8 24x20, 4 16x16,
 * 2 16x12, 1 16x10. */
void Font_LoadSizes(s32 arg0) {
    if (D_80126F50 != NULL) {
        if (arg0 & 0x20) {
            Font_LoadSet(0x20, 0x10, 0x10);
        }
        if (arg0 & 0x10) {
            Font_LoadSet(0x10, 0x18, 0x18);
        }
        if (arg0 & 8) {
            Font_LoadSet(8, 0x18, 0x14);
        }
        if (arg0 & 4) {
            Font_LoadSet(4, 0x10, 0x10);
        }
        if (arg0 & 2) {
            Font_LoadSet(2, 0x10, 0xC);
        }
        if (arg0 & 1) {
            Font_LoadSet(1, 0x10, 0xA);
        }
    }
}

extern u32 D_446E30;
extern void *BinArchive_Open(void *, void *, s32, s32);
/* Opens the font glyph archive (ROM D_437750-D_446E30). */
void *Font_OpenArchive(void) {
    return BinArchive_Open(&D_437750, &D_446E30, 1, 1);
}

s32 Font_IdToSlot(s32);

u8 *Font_GetFontAsset(s32 arg0, s32 arg1) {
    return BinArchive_GetFile(arg0, Font_IdToSlot(arg1));
}

extern void _bzero(void *, s32);
/* Allocates the 0x80-byte text state (main pool tag 'PRNT') on side arg1, opens the font archive
 * and loads the font sizes in mask arg0. Returns the state, or NULL. */
u8 *Font_Init(s32 flags, s32 side) {
    D_80126F50 = (u8 *)main_pool_alloc_with_func(0x80, side, 0x50524E54, (s32)Font_OnStateFreed);
    if (D_80126F50 != NULL) {
        _bzero(D_80126F50, 0x80);
        Font_DisableLineBreak();
        ((struct FontHeightState *)D_80126F50)->unk_48 = Font_OpenArchive();
        Font_LoadSizes(flags);
        D_80094FB4 = 0;
    }
    return D_80126F50;
}

extern u8 *D_80126F50; void func_80047610(void) { main_pool_try_free(D_80126F50); }

void Font_SetFlags(u16 arg0) { D_80094FB4 |= arg0; }

extern u16 D_80094FB4; void func_80047650(u16 arg0) { D_80094FB4 &= ~arg0; }


void Font_DisableLineBreak(void) {
    D_80126F50[0x7A] |= 4;
}

void Font_EnableLineBreak(void) { D_80126F50[0x7A] = (u8)(D_80126F50[0x7A] & ~4); }

extern void _bzero(void *, s32);
/* Zeroes arg1 16-byte text item groups at arg0. */
void Font_ClearItemGroups(u8 *arg0, s32 arg1) {
    s32 index;

    for (index = 0; index < arg1; index++) {
        _bzero(arg0 + index * 0x10, 0x10);
    }
}

/* Registers arg1 (1-255) text item groups at arg0 with the text state. Returns 1 on success. */
s32 Font_SetItemGroups(s32 arg0, s32 arg1) {
    s32 result = 0;
    if (arg1 > 0 && arg1 < 0x100 && D_80126F50 != NULL) {
        ((struct FontHeightState *)D_80126F50)->unk_50 = (struct FontItemGroup *)arg0;
        D_80126F50[0x7F] = arg1;
        result = 1;
    }
    return result;
}

/* Sets the asset arg1, draw callback arg2 and parameter arg3 of registered text item group arg0.
 * Returns 1 on success. */
s32 Font_SetItemGroupAsset(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    struct FontItemGroup *groups;
    s32 var_v1;

    var_v1 = 0;
    if (D_80126F50 != NULL) {
        groups = ((struct FontHeightState *)D_80126F50)->unk_50;
        if (groups != NULL) {
            if (arg0 < (s32)((struct FontHeightState *)D_80126F50)->attributes[7]) {
                groups[arg0].asset = (u16 *)arg1;
                groups[arg0].unk_08 = (void (*)(void *, void *))arg2;
                groups[arg0].unk_0C = arg3;
                var_v1 = 1;
            }
        }
    }
    return var_v1;
}

s32 Font_IsTagSeparator(s32 arg0) {
    s32 var_v1;

    var_v1 = 0;
    if ((arg0 == 9) || (arg0 == 0x20) || (arg0 == 0x2C) || (arg0 == 0x3E)) {
        var_v1 = 1;
    }
    return var_v1;
}

u8 *Font_NextTagToken(u8 *dest, u8 *input) {
    s32 character;
    u8 *output;
    u8 *cursor;
    s32 started;

    character = *input;
    output = dest;
    started = 0;
    cursor = input + 1;
    if (character != 0) {
        do {
            if (started == 0) {
                if (Font_IsTagSeparator(character) == 0) {
                    *output++ = character;
                    started = 1;
                }
            } else {
                if (Font_IsTagSeparator(character) != 0) {
                    break;
                }
                *output++ = character;
            }
        } while ((character = *cursor++) != 0);
    }
    *output = 0;
    return cursor;
}

/* Maps a text markup tag name to its id: FONT 0, COL1 1, COL2 2, TEX 3, LINE 4, FACE 5, DIST 6,
 * WAZA (move) 7, KOKA (effect) 8, status icons NEMURI-MEROMERO 9-18, NOROI 19, AKUMU 20, YADORIGI 21,
 * weather HARE 22, AME 23, SUNA 24. Unknown tags return 25. */
s32 Text_LookupMarkupTag(const s8 * arg0) {
    s32 result = 25;
    if (HAL_Strcmp(arg0, "FONT") == 0) {
        result = 0;
    }
    else if (HAL_Strcmp(arg0, "COL1") == 0) {
        result = 1;
    }
    else if (HAL_Strcmp(arg0, "COL2") == 0) {
        result = 2;
    }
    else if (HAL_Strcmp(arg0, "TEX") == 0) {
        result = 3;
    }
    else if (HAL_Strcmp(arg0, "LINE") == 0) {
        result = 4;
    }
    else if (HAL_Strcmp(arg0, "FACE") == 0) {
        result = 5;
    }
    else if (HAL_Strcmp(arg0, "DIST") == 0) {
        result = 6;
    }
    else if (HAL_Strcmp(arg0, "WAZA") == 0) {
        result = 7;
    }
    else if (HAL_Strcmp(arg0, "KOKA") == 0) {
        result = 8;
    }
    else if (HAL_Strcmp(arg0, "NEMURI") == 0) {
        result = 9;
    }
    else if (HAL_Strcmp(arg0, "DOKU") == 0) {
        result = 10;
    }
    else if (HAL_Strcmp(arg0, "DOKUDOKU") == 0) {
        result = 11;
    }
    else if (HAL_Strcmp(arg0, "YAKEDO") == 0) {
        result = 12;
    }
    else if (HAL_Strcmp(arg0, "KOHRI") == 0) {
        result = 13;
    }
    else if (HAL_Strcmp(arg0, "MAHI") == 0) {
        result = 14;
    }
    else if (HAL_Strcmp(arg0, "HIRUMI") == 0) {
        result = 15;
    }
    else if (HAL_Strcmp(arg0, "SHIBARI") == 0) {
        result = 16;
    }
    else if (HAL_Strcmp(arg0, "KONRAN") == 0) {
        result = 17;
    }
    else if (HAL_Strcmp(arg0, "MEROMERO") == 0) {
        result = 18;
    }
    else if (HAL_Strcmp(arg0, "NOROI") == 0) {
        result = 19;
    }
    else if (HAL_Strcmp(arg0, "AKUMU") == 0) {
        result = 20;
    }
    else if (HAL_Strcmp(arg0, "YADORIGI") == 0) {
        result = 21;
    }
    else if (HAL_Strcmp(arg0, "HARE") == 0) {
        result = 22;
    }
    else if (HAL_Strcmp(arg0, "AME") == 0) {
        result = 23;
    }
    else if (HAL_Strcmp(arg0, "SUNA") == 0) {
        result = 24;
    }
    return result;
}



/* Maps a markup operation name to its id: LOAD 0, PUSH 1, POP 10, otherwise -1. */
s32 Text_LookupMarkupOperation(const s8 *arg0) {
    s32 result = -1;
    if (HAL_Strcmp(arg0, "LOAD") == 0) {
        result = 0;
    } else if (HAL_Strcmp(arg0, "PUSH") == 0) {
        result = 1;
    } else if (HAL_Strcmp(arg0, "POP") == 0) {
        result = 10;
    }
    return result;
}

s32 Font_ParseTagInt(u8 *arg0) {
    u8 *p;
    u8 *start;
    s32 total;
    s32 place;

    total = 0;
    place = 1;
    p = arg0;
    start = arg0;
    while (*p != 0) {
        p++;
    }
    p--;
    while (start != p) {
        total += place * (*p - '0');
        place *= 10;
        p--;
    }
    if (*p == '-') {
        total = -total;
    } else {
        total += place * (*p - '0');
    }
    return total;
}

void Font_TagFont(u8 *arg0, u8 *arg1) {
    u8 buffer[32];
    s32 mode;
    s32 value;

    arg1 = Font_NextTagToken(buffer, arg1);
    if (arg0 != 0) {
        mode = Text_LookupMarkupOperation((const s8 *)buffer);
        switch (mode) {
        case 0:
        case 1:
            Font_NextTagToken(buffer, arg1);
            value = Font_SizeToId(Font_ParseTagInt(buffer));
            if (value != 0) {
                Font_SelectLoadedFont(arg0, mode, value);
            }
            break;
        case 10:
            Font_StackPopFont(arg0);
            break;
        }
    }
}


void Font_TagEnvColor(u8 *arg0, u8 *arg1) {
    u8 buffer[0x20];
    s32 type;
    u8 value3;
    u8 value2;
    u8 value1;

    arg1 = Font_NextTagToken(buffer, arg1);
    type = Text_LookupMarkupOperation(buffer);

    switch (type) {
        case 0:
        case 1:
            arg1 = Font_NextTagToken(buffer, arg1);
            value3 = Font_ParseTagInt(buffer);

            arg1 = Font_NextTagToken(buffer, arg1);
            value2 = Font_ParseTagInt(buffer);

            arg1 = Font_NextTagToken(buffer, arg1);
            value1 = Font_ParseTagInt(buffer);

            arg1 = Font_NextTagToken(buffer, arg1);
            Font_PushEnvColor(arg0, type, value3, value2, value1, Font_ParseTagInt(buffer) & 0xFF);
            break;

        case 10:
            Font_PopEnvColor(arg0);
            break;
    }
}

void func_80047EC4(u8 *arg0, u8 *arg1) {
    u8 buffer[0x20];
    s32 type;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u32 current;
    u8 color[4];

    arg1 = Font_NextTagToken(buffer, arg1);
    type = Text_LookupMarkupOperation((s8 *)buffer);
    switch (type) {
        case 0:
        case 1:
            arg1 = Font_NextTagToken(buffer, arg1);
            red = Font_ParseTagInt(buffer);
            arg1 = Font_NextTagToken(buffer, arg1);
            green = Font_ParseTagInt(buffer);
            arg1 = Font_NextTagToken(buffer, arg1);
            blue = Font_ParseTagInt(buffer);
            arg1 = Font_NextTagToken(buffer, arg1);
            alpha = Font_ParseTagInt(buffer);
            if (Font_PushPrimColor(arg0, type, red, green, blue, alpha)) {
                current = ((struct FontHeightState *)arg0)->unk_54[arg0[0x7C]];
                color[0] = red;
                color[1] = green;
                color[2] = blue;
                color[3] = alpha;
                if (arg0[0x7A] & 1) {
                    if (current == *(u32 *)color) {
                        Font_DisableTwoCycleTexturing();
                    }
                } else if (current != *(u32 *)color) {
                    Font_EnableTwoCycleTexturing();
                }
            }
            break;
        case 10:
            Font_PopPrimColor(arg0);
            break;
    }
}

extern void _bzero(void *, s32);
extern s32 Texture_GetWidth(u16 *);
extern s32 Texture_GetHeight(u16 *);
void func_8004803C(u8 *state, u8 *input, s32 *x, s32 y, s32 append) {
    u8 buffer[32];
    s32 index;
    struct FontItemGroup *group;
    u16 *asset;
    struct FontQueuedItem *node;
    struct FontQueuedItem **link;
    Font_NextTagToken(buffer, input);
    index = Font_ParseTagInt(buffer);
    if (state != NULL && x != NULL && ((struct FontHeightState *)state)->unk_50 != NULL && index < state[0x7F]) {
        group = &((struct FontHeightState *)state)->unk_50[index];
        asset = group->asset;
        if (asset != NULL) {
            if (append != 0) {
                node = Util_Malloc(sizeof(*node));
                link = &group->head;
                while (*link != NULL) {
                    link = &(*link)->next;
                }
                _bzero(node, sizeof(*node));
                *link = node;
                node->x = *x;
                node->y = y - Texture_GetHeight(asset) / 2;
                node->flags |= 1;
                node->flags |= 2;
                node->next = NULL;
            }
            *x += Texture_GetWidth(asset) + (s8)state[0x78];
        }
    }
}

void Font_TagLineHeight(u8 *arg0, u8 *arg1) { u8 temp[0x20]; Font_NextTagToken(temp, arg1); Font_StateSetLineHeight(arg0, Font_ParseTagInt(temp)); }

s32 Font_StateSetLetterSpacing(u8 *arg0, s32 value) { if (func_8003514C() != 0) value = 0; arg0[0x78] = value; return 1; }

s32 Font_TagLetterSpacing(u8 *arg0, u8 *arg1) { u8 temp[0x20]; Font_NextTagToken(temp, arg1); return Font_StateSetLetterSpacing(arg0, Font_ParseTagInt(temp)); }

void func_80048234(u8 *text) {
    u8 buffer[0x20];

    text = Font_NextTagToken(buffer, text);
    if (buffer[0] != 0) {
        D_80094FA0 = Font_ParseTagInt(buffer);
    } else {
        D_80094FA0 = -1;
    }
    Font_NextTagToken(buffer, text);
    if (buffer[0] != 0) {
        D_80094FA4 = Font_ParseTagInt(buffer);
    } else {
        D_80094FA4 = -1;
    }
}

void func_800482C0(u8 *text) {
    u8 buffer[0x40];

    text = Font_NextTagToken(buffer, text);
    if (buffer[0] != 0) {
        D_80094FB0 = Font_ParseTagInt(buffer);
    } else {
        D_80094FB0 = 0;
    }
    Font_NextTagToken(buffer, text);
    if (buffer[0] != 0) {
        D_80094FAC = Font_ParseTagInt(buffer);
    } else {
        D_80094FAC = 0;
    }
}

void Font_TagStatusIcon(u8 *arg0) {
    u8 buffer[0x40];

    Font_NextTagToken(buffer, arg0);
    if (buffer[0] != 0) {
        D_80094FAC = Font_ParseTagInt(buffer);
    } else {
        D_80094FAC = 0;
    }
}

u8 *func_80048390(u8 *state, u8 *input, s32 *x, s32 y, s32 draw) {
    u8 token[32];
    u8 buffer[128];
    u8 *output;
    s32 finished;
    s32 character;

    output = buffer;
    finished = 0;
    while (finished == 0) {
        character = *input;
        switch (character) {
        case 0:
            finished = -1;
            break;
        case '>':
            finished = 1;
            break;
        }
        if (finished == 0) {
            *output++ = character;
            input++;
        }
    }
    *output = 0;
    output = Font_NextTagToken(token, buffer);
    if (draw != 0) {
        switch (Text_LookupMarkupTag((const s8 *)token)) {
        case 0:
            Font_TagFont(state, output);
            break;
        case 1:
            Font_TagEnvColor(state, output);
            break;
        case 2:
            func_80047EC4(state, output);
            break;
        case 3:
            func_8004803C(state, output, x, y, draw);
            break;
        case 4:
            Font_TagLineHeight(state, output);
            break;
        case 6:
            Font_TagLetterSpacing(state, output);
            break;
        }
    } else {
        switch (Text_LookupMarkupTag((const s8 *)token)) {
        case 0:
            Font_TagFont(state, output);
            break;
        case 3:
            func_8004803C(state, output, x, y, draw);
            break;
        case 5:
            func_80048234(output);
            break;
        case 6:
            Font_TagLetterSpacing(state, output);
            break;
        case 7:
            D_80094FA8 = 8;
            func_800482C0(output);
            break;
        case 8:
            D_80094FA8 = 12;
            func_800482C0(output);
            break;
        case 9:
            D_80094FA8 = 6;
            D_80094FB0 = 1;
            Font_TagStatusIcon(output);
            break;
        case 10:
            D_80094FA8 = 6;
            D_80094FB0 = 2;
            Font_TagStatusIcon(output);
            break;
        case 11:
            D_80094FA8 = 6;
            D_80094FB0 = 3;
            Font_TagStatusIcon(output);
            break;
        case 12:
            D_80094FA8 = 6;
            D_80094FB0 = 4;
            Font_TagStatusIcon(output);
            break;
        case 13:
            D_80094FA8 = 6;
            D_80094FB0 = 5;
            Font_TagStatusIcon(output);
            break;
        case 14:
            D_80094FA8 = 6;
            D_80094FB0 = 6;
            Font_TagStatusIcon(output);
            break;
        case 15:
            D_80094FA8 = 6;
            D_80094FB0 = 7;
            Font_TagStatusIcon(output);
            break;
        case 16:
            D_80094FA8 = 6;
            D_80094FB0 = 8;
            Font_TagStatusIcon(output);
            break;
        case 17:
            D_80094FA8 = 6;
            D_80094FB0 = 9;
            Font_TagStatusIcon(output);
            break;
        case 18:
            D_80094FA8 = 6;
            D_80094FB0 = 10;
            Font_TagStatusIcon(output);
            break;
        case 19:
            D_80094FA8 = 6;
            D_80094FB0 = 11;
            Font_TagStatusIcon(output);
            break;
        case 20:
            D_80094FA8 = 6;
            D_80094FB0 = 12;
            Font_TagStatusIcon(output);
            break;
        case 21:
            D_80094FA8 = 6;
            D_80094FB0 = 13;
            Font_TagStatusIcon(output);
            break;
        case 22:
            D_80094FA8 = 6;
            D_80094FB0 = 14;
            Font_TagStatusIcon(output);
            break;
        case 23:
            D_80094FA8 = 6;
            D_80094FB0 = 15;
            Font_TagStatusIcon(output);
            break;
        case 24:
            D_80094FA8 = 6;
            D_80094FB0 = 16;
            Font_TagStatusIcon(output);
            break;
        }
    }
    if (finished == 1) {
        input++;
    }
    return input;
}

/* Draws character arg3 of the current font at (arg1, arg2) when arg4 is set and the position is
 * on screen. Returns the glyph's advance width. */
s32 Font_DrawGlyph(u8 *state, s32 x, s32 y, s32 character, s32 draw) {
    s32 index;
    struct FontHeightRecord *record;
    s32 width;
    s32 offset;
    s32 tile;

    index = Font_IdToSlot(((struct FontHeightState *)state)->fontStack[state[0x7B]]);
    record = &((struct FontHeightState *)state)->fonts[index];
    width = Font_GetGlyphAdvance((u8 *)record, index, character);
    if (x < -0x27F || x >= 0x281) {
        draw = 0;
    } else if (y < -0x1DF || y >= 0x1E1) {
        draw = 0;
    }
    if (draw != 0) {
        offset = Font_GetGlyphIndex(character) * record->unk00 * record->height;
        if (state[0x7A] & 1) {
            if (!(state[0x7A] & 2)) {
                state[0x7A] |= 2;
                gDPLoadMultiBlock(
                    D_800D0510++,
                    record->unk08 + D_80126F5A * record->unk00 * record->height,
                    0x100,
                    1,
                    G_IM_FMT_I,
                    G_IM_SIZ_8b,
                    record->unk00,
                    record->height,
                    0,
                    G_TX_NOMIRROR | G_TX_CLAMP,
                    G_TX_NOMIRROR | G_TX_CLAMP,
                    G_TX_NOMASK,
                    G_TX_NOMASK,
                    G_TX_NOLOD,
                    G_TX_NOLOD
                );
            }
        }
        if (((struct FontHeightState *)state)->unk_4C != (0, record->unk08 + offset)) {
            ((struct FontHeightState *)state)->unk_4C = record->unk08 + offset;
            gDPLoadTextureBlock(
                D_800D0510++,
                record->unk08 + offset,
                G_IM_FMT_IA,
                G_IM_SIZ_8b,
                record->unk00,
                record->height,
                0,
                G_TX_NOMIRROR | G_TX_CLAMP,
                G_TX_NOMIRROR | G_TX_CLAMP,
                G_TX_NOMASK,
                G_TX_NOMASK,
                G_TX_NOLOD,
                G_TX_NOLOD
            );
        }
        tile = (state[0x7A] & 1) == 0 ? 1 : 0;
        if (state[0x7A] & 4) {
            GfxRect_DrawTextured(x, y, record->unk00 - 1, record->height, tile << 5, 0, 0x400, 0x400, 0);
        } else {
            gSPTextureRectangle(
                D_800D0510++,
                x << 2,
                y << 2,
                (x + tile + record->unk00 - 1) << 2,
                (y + record->height) << 2,
                G_TX_RENDERTILE,
                tile << 5,
                0,
                0x400,
                0x400
            );
        }
    }
    x += width + (s8)state[0x78];
    return x;
}

/* Draws a string at (x, y) with the text state arg0, handling newlines and markup tags.
 * With draw = 0 it only measures. Returns the widest line's width. */
s32 Font_DrawString(u8 *state, s32 x, s32 y, const char *text, s32 draw) {
    s32 maximum;
    s32 character;
    struct {
        s32 start;
        s32 baseline;
    } metrics;
    const u8 *cursor;

    maximum = 0;
    metrics.baseline = Font_GetHeight(((struct FontHeightState *)state)->fontStack[state[0x7B]]);
    metrics.baseline = y + metrics.baseline;
    x--;
    metrics.start = x;
    cursor = (const u8 *)text;
    while ((character = *cursor++) != 0) {
        switch (character) {
        case 10:
            x = metrics.start;
            y += (s8)state[0x79];
            metrics.baseline = Font_GetHeight(((struct FontHeightState *)state)->fontStack[state[0x7B]]);
            metrics.baseline = y + metrics.baseline;
            break;
        case 60:
            cursor = func_80048390(state, (u8 *)cursor, &x, metrics.baseline - Font_GetHeight(((struct FontHeightState *)state)->fontStack[state[0x7B]]) / 2, draw);
            break;
        default:
            if (D_80126F58[0] == 0 && character >= 0x80 && *cursor != 0) {
                character = (character << 8) | *cursor++;
            }
            x = Font_DrawGlyph(state, x, metrics.baseline - Font_GetHeight(((struct FontHeightState *)state)->fontStack[state[0x7B]]), character, draw);
            if (draw == 0 && *cursor == 0) {
                x -= (s8)state[0x78];
            }
            if (D_80126F58[0] == 0) {
                if (Font_IdToSlot(((struct FontHeightState *)state)->fontStack[state[0x7B]]) >= 2) {
                    x -= 2;
                } else {
                    x--;
                }
            } else {
                if (Font_IdToSlot(((struct FontHeightState *)state)->fontStack[state[0x7B]]) > 0) {
                    x -= 2;
                } else {
                    x--;
                }
            }
            break;
        }
        if (maximum < x - metrics.start) {
            maximum = x - metrics.start;
        }
    }
    return maximum;
}

extern s32 Font_MeasureString(s32, s32, const char *);
extern s32 Font_DrawString(u8 *, s32, s32, const char *, s32);
void Font_DrawAlignedText(s32 x, s32 y, s32 mode, const char *text) {
    u8 *state;
    state = D_80126F50;
    Font_GetHeight(((struct FontHeightState *)state)->fontStack[state[0x7B]]);
    switch (mode) {
    case 1:
    case 3:
        x -= Font_MeasureString(((struct FontHeightState *)state)->fontStack[state[0x7B]], (s8)state[0x78], text) / 2;
        break;
    case 2:
    case 4:
        x -= Font_MeasureString(((struct FontHeightState *)state)->fontStack[state[0x7B]], (s8)state[0x78], text);
        break;
    }
    Font_DrawString(state, x, y, text, 1);
}

extern s32 _Printf(void *(*)(void *, const void *, s32), void *, const char *, va_list);
extern s32 Font_DrawString(u8 *, s32, s32, const char *, s32);
/* Formats the printf-style text and returns its width in font arg0 with letter spacing arg1,
 * measured on a copy of the text state. */
s32 Font_MeasureTextExtent(s32 font, s32 flags, const char *format, ...) {
    const s32 renderFlag = 0;
    struct {
        char text[513];
        s32 width;
    } work;
    u8 *state;
    s32 length;
    s32 index;
    struct FontHeightRecord *record;
    char *text;
    va_list args;

    work.width = 0;
    if (D_80126F58[0] != 0) {
        flags = 0;
    }
    state = Util_Malloc(0x80);
    if (state == NULL) {
        return 0;
    }
    *(struct FontHeightState *)state = *(struct FontHeightState *)D_80126F50;
    if (font == 0) {
        font = ((struct FontHeightState *)state)->fontStack[state[0x7B]];
    } else {
        Font_StackSetFont(state, 0, font);
    }
    state[0x78] = flags;
    index = Font_IdToSlot(font);
    record = &((struct FontHeightState *)state)->fonts[index];
    if (record->data != NULL) {
        text = work.text;
        va_start(args, format);
        length = _Printf(func_800471B4, text, format, args);
        va_end(args);
        if (length > 0) {
            text[length] = 0;
            work.width = Font_DrawString(state, 0, 0, text, renderFlag);
        }
    }
    Util_Free(state);
    return work.width;
}

extern s32 Font_DrawString(u8 *, s32, s32, const char *, s32);
/* Returns the width of an unformatted string in font arg0 (0 = current) with letter spacing arg1. */
s32 Font_MeasureString(s32 font, s32 flags, const char *text) {
    u8 *state;
    s32 result;
    struct FontStateView {
        struct { s32 unk00, unk04, unk08; } fonts[6];
        u8 unk48[0x2C];
        u8 fontStack[4];
        u8 attributes[8];
    };

    result = 0;
    if (D_80126F58[0] != 0) {
        flags = 0;
    }
    state = Util_Malloc(0x80);
    if (state == 0) {
        return 0;
    }
    *(struct FontStateView *)state = *(struct FontStateView *)D_80126F50;
    if (font == 0) {
        font = ((struct FontStateView *)state)->fontStack[state[0x7B]];
    } else {
        Font_StackSetFont(state, 0, (s32)font);
    }
    state[0x78] = (u8)flags;
    if (((struct FontStateView *)state)->fonts[Font_IdToSlot((s32)font)].unk04 != 0) {
        result = Font_DrawString(state, 0, 0, text, 0);
    }
    Util_Free(state);
    return result;
}

void Font_DrawFormattedV(s32 x, s32 y, s32 mode, const char *format, va_list args) {
    s8 formatted[512];
    char line[512];
    s32 length;
    const s32 renderFlag = 1;
    s32 offset;
    s32 output;
    s32 finished;
    s32 font;
    s32 width;
    s32 drawX;
    s32 drawY;
    struct FontHeightState *state;

    offset = 0;
    drawX = x;
    drawY = y;
    length = _Printf(func_800471B4, formatted, format, args);
    if (length > 0) {
        formatted[length] = 0;
        do {
            output = 0;
            if (mode == 3 || mode == 4) {
                while (1) {
                    finished = 0;
                    switch ((s8)formatted[offset]) {
                    case 0:
                    case 10:
                        finished = 1;
                        line[output] = 0;
                        output++;
                        offset++;
                        break;
                    default:
                        line[output] = (s8)formatted[offset];
                        output++;
                        offset++;
                        break;
                    }
                    state = (struct FontHeightState *)D_80126F50;
                    if (finished) {
                        break;
                    }
                }
            } else {
                _bcopy(formatted, line, length + 1);
                state = (struct FontHeightState *)D_80126F50;
            }
            switch (mode) {
            case 1:
            case 3:
                font = state->fontStack[state->attributes[3]];
                width = Font_MeasureTextExtent(font, (s8)state->attributes[0], line);
                drawX = x - width / 2;
                break;
            case 2:
            case 4:
                font = state->fontStack[state->attributes[3]];
                width = Font_MeasureTextExtent(font, (s8)state->attributes[0], line);
                drawX = x - width;
                break;
            }
            state = (struct FontHeightState *)D_80126F50;
            Font_DrawString((u8 *)state, drawX, drawY, line, renderFlag);
            drawY += (s8)D_80126F50[0x79];
        } while ((mode == 3 || mode == 4) && offset < length);
    }
}

/* Draws printf-style text left-aligned at (arg0, arg1). */
void Font_Printf(s32 arg0, s32 arg1, const char *arg2, ...) {
    void *args;
    if (arg2 != 0) {
        args = (void *)(&arg2 + 1);
        Font_DrawFormattedV(arg0, arg1, 0, arg2, args);
    }
}

/* Draws printf-style text at (x, y) with alignment mode: 1/3 centered, 2/4 right-aligned;
 * 3 and 4 also split it into lines. */
void Font_PrintfAligned(s32 x, s32 y, s32 mode, const char *format, ...) {
    va_list args;
    if (format != 0) {
        va_start(args, format);
        Font_DrawFormattedV(x, y, mode, format, args);
        va_end(args);
    }
}


void func_80049628(s32 arg0, s32 arg1, s32 arg2) {
    Font_DrawGlyph(D_80126F50, arg0, arg1, arg2, 1);
}

/* Sets the letter spacing of the text state (forced to 0 when func_8003514C returns nonzero). */
s32 Font_SetLetterSpacing(s32 value) { s32 result=0; if (D_80126F50 != NULL) result=Font_StateSetLetterSpacing(D_80126F50,value); return result; }

extern s32 Font_SetLetterSpacing(s32);
/* Replaces the current font with font mask a0 and sets letter spacing a1. */
void Font_SetActive(s32 a0, s32 a1) { Font_SelectFont(0, a0); Font_SetLetterSpacing(a1); }


void Font_SelectFont(s32 arg0, s32 arg1) {
    Font_SelectLoadedFont(D_80126F50, arg0, arg1);
}

extern u8 *D_80126F50; void func_80049708(void) { Font_StackPopFont(D_80126F50); }

extern void Font_SetEnvColor(s32,s32,s32,s32,s32); void func_8004972C(s32 a0,s32 a1,s32 a2,s32 a3){Font_SetEnvColor(0,a0,a1,a2,a3);}

void Font_SetEnvColor(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Font_PushEnvColor(D_80126F50, arg0, arg1, arg2, arg3, arg4);
}

extern u8 *D_80126F50; void func_800497C0(void) { Font_PopEnvColor(D_80126F50); }

extern void Font_SetPrimColorMode(s32, s32, s32, s32, s32);
/* Replaces the top of the text prim color stack with (arg0, arg1, arg2, arg3). */
void Font_SetPrimColor(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Font_SetPrimColorMode(0, arg0, arg1, arg2, arg3);
}

void Font_SetPrimColorMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Font_PushPrimColor(D_80126F50, arg0, arg1, arg2, arg3, arg4);
}

extern u8 *D_80126F50; void func_80049878(void) { Font_PopPrimColor(D_80126F50); }

/* Sets the line advance used after a newline. */
void Font_SetLineHeight(s32 arg0) {
    Font_StateSetLineHeight(D_80126F50, arg0);
}

/* Resets the text state for a new frame: line height 0x28, default font, white env and prim colors,
 * empty item group queues. Emits the text setup display list. */
void Font_ResetDrawState(void) {
    s32 color;
    s32 i;
    u8 flags;

    flags = D_80126F50[0x7A];
    D_80126F50[0x7A] = 0;
    if (flags & 4) {
        Font_DisableLineBreak();
    }
    D_80126F50[0x79] = 0x28;
    ((struct FontHeightState *)D_80126F50)->unk_4C = 0;
    D_80126F50[0x7B] = 0;
    Font_StackSetFont(D_80126F50, 0, D_80126F50[0x7E]);
    D_80126F50[0x7C] = 0;
    color = -1;
    Font_StackSetEnvColor(D_80126F50, 0, (u8 *)&color);
    D_80126F50[0x7D] = 0;
    color = -1;
    Font_StackSetPrimColor(D_80126F50, 0, (u8 *)&color);
    if (((struct FontHeightState *)D_80126F50)->unk_50 != NULL) {
        for (i = 0; i < D_80126F50[0x7F]; i++) {
            ((struct FontHeightState *)D_80126F50)->unk_50[i].head = NULL;
        }
    }
    gSPDisplayList(D_800D0510++, D_80094FB8);
}

/* Draws and frees the items queued in each registered text item group, running the group's
 * callback and drawing its asset for items with flag 2. */
void Font_DrawQueuedItems(void) {
    s32 i;
    struct FontItemGroup *group;
    struct FontQueuedItem **link;
    struct FontQueuedItem *node;
    void (*callback)(void *, void *);

    if (((struct FontHeightState *)D_80126F50)->unk_50 != NULL) {
        gSPDisplayList(D_800D0510++, D_80094E38);
        for (i = 0; i < D_80126F50[0x7F]; i++) {
            group = &((struct FontHeightState *)D_80126F50)->unk_50[i];
            link = &group->head;
            while (*link != NULL) {
                node = *link;
                if (node->flags & 1) {
                    callback = group->unk_08;
                    if (callback != NULL) {
                        callback(group, node);
                    }
                    if (node->flags & 2) {
                        Texture_Draw(node->x, node->y, (s32)group->asset, 0, 0);
                    }
                }
                link = &(*link)->next;
                Util_Free(node);
            }
        }
    }
    gSPDisplayList(D_800D0510++, D_80095000);
}

extern u8 *D_80126F50; extern u8 D_80095018[];
void Font_EnableTwoCycleTexturing(void) {
    D_80126F50[0x7A] |= 1;
    D_80126F50[0x7A] &= 0xFFFD;
    gSPDisplayList(D_800D0510++, D_80095018);
}

extern u8 D_80095040[]; void Font_DisableTwoCycleTexturing(void) { D_80126F50[0x7A] &= 0xFFFC; gSPDisplayList(D_800D0510++, D_80095040); }

/* Resets the text prim color stack to white and emits D_80095068. */
void Font_ResetPrimColorStack(void) {
    s32 color;

    D_80126F50[0x7D] = 0;
    color = -1;
    Font_StackSetPrimColor(D_80126F50, 0, (u8 *)&color);
    gSPDisplayList(D_800D0510++, D_80095068);
}

void Font_EndTexturedTextRendering(void) { Gfx *temp_v1 = D_800D0510++; temp_v1->words.w0 = 0xDE000000; temp_v1->words.w1 = (u32)D_80095098; }

/* Scans text for markup tags and returns the two arguments of its last FACE tag in first and second. */
void Text_GetFaceTagArgs(s32 *first, s32 *second, u8 *text) {
    u8 *cursor;
    s32 character;

    if (first != NULL) {
        *first = 0;
    }
    if (second != NULL) {
        *second = 0;
    }
    character = *text;
    cursor = text + 1;
    if (character != 0) {
        do {
            switch (character) {
            case '<':
                cursor = func_80048390(NULL, cursor, NULL, 0, 0);
                if (first != NULL && D_80094FA0 != -1) {
                    *first = D_80094FA0;
                    D_80094FA0 = -1;
                }
                if (second != NULL && D_80094FA4 != -1) {
                    *second = D_80094FA4;
                    D_80094FA4 = -1;
                }
                break;
            default:
                if (D_80126F58[0] == 0 && character >= 0x80 && *cursor != 0) {
                    cursor += 1;
                }
                break;
            }
        } while ((character = *cursor++) != 0);
    }
}

/* Scans text for markup tags and returns the icon size, kind and status values set by its last
 * WAZA, KOKA or status icon tag. */
void Text_GetIconTagArgs(u8 *first, u8 *second, u8 *third, u8 *text) {
    u8 *cursor;
    s32 character;

    *first = 0;
    *second = 0;
    *third = 0;
    D_80094FA8 = 0;
    D_80094FAC = 0;
    D_80094FB0 = 0;
    character = *text;
    cursor = text + 1;
    if (character != 0) {
        do {
            switch (character) {
            case '<':
                cursor = func_80048390(NULL, cursor, NULL, 0, 0);
                *first = D_80094FA8;
                *second = D_80094FAC;
                *third = D_80094FB0;
                break;
            default:
                if (D_80126F58[0] == 0 && character >= 0x80 && *cursor != 0) {
                    cursor++;
                }
                break;
            }
        } while ((character = *cursor++) != 0);
    }
}
