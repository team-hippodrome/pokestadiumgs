#include "global.h"
#include "fragment84.h"
#include "47580.h"
#include "8470.h"
#include "audio_cue_dispatch.h"
#include "585D0.h"
#include "3280.h"
#include "78D0.h"
#include "44E70.h"
#include "4AC10.h"
#include "7A50.h"
#include "641E0.h"
#include "517E0.h"
#include "controller.h"


void ParticleGfx_SetPrimColor_fragment84(u8 r, u8 g, u8 b, u8 a) {
    gDPSetPrimColor(D_800D0510++, 0, 0, r, g, b, a);
}

void func_8FC00078(u16 arg0, u16 arg1, u16 arg2, u16 arg3) {
    gDPPipeSync(D_800D0510++);
    gDPSetFillColor(D_800D0510++, (((((arg0 << 8) & 0xF800) | ((arg1 << 3) & 0x7C0) | ((arg2 >> 2) & 0x3E) | (arg3 & 1)) << 16) |
        (((arg0 << 8) & 0xF800) | ((arg1 << 3) & 0x7C0) | ((arg2 >> 2) & 0x3E) | (arg3 & 1))));
}

extern s32 ResourceManager_GetTexture(s32, s32, s32, s32);
extern void Texture_LoadBlock(s32);
void func_8FC000F4(s32 arg0, s32 arg1) {
    s32 temp_a2;
    s32 temp_a3;
    unsigned long long new_var;

    new_var = 0xFFFF;
    temp_a2 = arg0 & new_var;
    temp_a3 = arg1 & new_var;
    Texture_LoadBlock(ResourceManager_GetTexture(temp_a2, temp_a3, temp_a2, temp_a3));
}
void func_8FC000F4_padding(void) {}

void func_8FC00138(s32 arg0, s32 arg1, s32 arg2) {
    gSPDisplayList(D_800D0510++, D_80094DE0);
    gDPPipeSync(D_800D0510++);
    gDPSetFillColor(D_800D0510++, 0xFFC7FFC1);
    gDPFillRectangle(D_800D0510++, arg0, arg1, arg0 + arg2, arg1 + 2);
}

void func_8FC001E8(void) {}
void func_8FC001E8_padding(void) {}
void func_8FC001E8_padding2(void) {}
void func_8FC001E8_padding3(void) {}
void func_8FC001E8_padding4(void) {}
void func_8FC001E8_padding5(void) {}

/* mkdraft:Gfx_DrawTexturedFrame16 begin */

void Gfx_DrawTexturedFrame16(s16 x, s16 y, u16 width, u16 height) {
    if (width >= 32 && height >= 32) {
        func_8FC000F4(0x101, 4);
        GfxRect_DrawTextured(x, y, (s16)(width - 16), 16, 0, 0, 0x400, 0x400, 0);
        GfxRect_DrawTextured(x, (s16)(y + 16), (s16)(width - 16), (s16)(height - 32), 0, 0x1E0, 0x400, 0, 0);
        GfxRect_DrawTextured((s16)(x + width - 16), y, 16, 16, 0, 0x200, 0x400, 0x400, 0);
        GfxRect_DrawTextured((s16)(x + width - 16), (s16)(y + 16), 16, (s16)(height - 32), 0, 0x3E0, 0x400, 0, 0);
        GfxRect_DrawTextured(x, (s16)(y + height - 16), (s16)(width - 16), 16, 0, 0x400, 0x400, 0x400, 0);
        GfxRect_DrawTextured((s16)(x + width - 16), (s16)(y + height - 16), 16, 16, 0, 0x600, 0x400, 0x400, 0);
    }
}
/* mkdraft:Gfx_DrawTexturedFrame16 end */


// Fills the rectangle at (x, y) of size width x height, inset 8 pixels on each side,
// with the RGBA5551 fill color func_8FC00078 packs from (r, g, b), then draws a
// 16-pixel textured border around the full rectangle with Gfx_DrawTexturedFrame16.
void func_8FC003F8(s16 x, s16 y, u16 width, u16 height, u8 r, u8 g, u8 b) {
    gSPDisplayList(D_800D0510++, D_80094DE0);
    func_8FC00078(r, g, b, 1);
    gDPScisFillRectangle(D_800D0510++, x + 8, y + 8, x + width - 8, y + height - 8);
    gSPDisplayList(D_800D0510++, D_8FC02518);
    ParticleGfx_SetPrimColor_fragment84(0xFF, 0xFF, 0xFF, 0xFF);
    Gfx_DrawTexturedFrame16(x, y, width, height);
}

extern void func_8FC003F8(s16, s16, u16, u16, u8, u8, u8);
void func_8FC00558(void) {
    func_8FC003F8(0x3C, 0x4B, 0x91, 0x7D, 0x50, 0x50, 0xFF);
    func_8FC003F8(0xC8, 0x4B, 0x190, 0x7D, 0x50, 0x50, 0xFF);
    func_8FC003F8(0x8C, 0xC3, 0x168, 0x32, 0x50, 0x50, 0xFF);
    func_8FC003F8(0x3C, 0xF0, 0x109, 0xC8, 0x5A, 0x96, 0xFF);
    func_8FC003F8(0x140, 0xF0, 0x109, 0xC8, 0, 0xFF, 0x64);
    func_8FC003F8(0x82, 0xFF, 0x6E, 0x3C, 0xA, 0x78, 0xEB);
    func_8FC003F8(0x186, 0xFF, 0x6E, 0x3C, 0, 0xE1, 0x50);
}

extern void Icon_Draw(s32, s32, void *, s32, s32);
void func_8FC0069C(void) {
    s32 p;
    s32 j;

    gSPDisplayList(D_800D0510++, D_80094E38);
    for (p = 0; p < 2; p++) {
        for (j = 0; j < 6; j++) {
            Icon_Draw(D_8FC02448[p] + j * 0x26 + 0xF, 0x15E, (u8 *)&D_8FC02830 + p * US_JP(0x4D40, 0x4D28) + j * 0xC80 + 0x58, 0, 0);
        }
    }
}

void func_8FC00774(void) {
    u8 *record = (u8 *)((D_8FC02832 * 0x10) + &D_8FC0244C);

    switch (record[0]) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        Ui_DrawAnimatedTextureMarker(*(u16 *)(record + 4) - 0x28, *(s16 *)(record + 6));
        break;
    }
}

s32 Text_GetString(s32, u8);
extern u8 D_8FC02831;
void func_8FC007E0(void) {
    if (D_8FC02831 != 0) {
        Font_DrawAlignedText(0xDC, 0x64, 0, Text_GetString(0x4B, *(&D_8FC0242F + D_8FC02831)));
    }
}

extern s32 Text_GetString(s32, u8);
void func_8FC0082C(u8 *item) {
    s8 *str;

    switch (item[0]) {
    case 0:
    case 1:
    case 2:
    case 3:
        Font_DrawAlignedText(*(u16 *)(item + 4), *(u16 *)(item + 6), 0, Text_GetString(0x4B, item[1]));
        break;
    case 4:
        str = *(s8 **)(item + 0xC);
        if (str[0] == 0) {
            Font_DrawAlignedText(0x140, *(u16 *)(item + 6), 1, Text_GetString(0x4B, item[1]));
        } else {
            Font_DrawAlignedText(0x140, *(u16 *)(item + 6), 1, (s32)str);
        }
        break;
    case 5:
        str = *(s8 **)(item + 0xC);
        if (str[0] == 0) {
            Font_DrawAlignedText(*(u16 *)(item + 4), *(u16 *)(item + 6), 0, Text_GetString(0x4B, item[1]));
        } else {
            Font_DrawAlignedText(*(u16 *)(item + 4), *(u16 *)(item + 6), 0, (s32)str);
        }
        break;
    case 6:
        if ((&D_8FC02830)[0] == 1 && item == &D_8FC0244C + (&D_8FC02830)[2] * 16) {
            Font_SetEnvColor(0xFF, 0xFF, 0, 0xFF);
        }
        Font_Printf(*(u16 *)(item + 4), *(u16 *)(item + 6), "%s %3d", Text_GetString(0x4B, item[1]), **(u8 **)(item + 0xC));
        Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
        break;
    }
}

/* mkdraft:func_8FC009C4 begin */


void func_8FC009C4(void) {
    s32 j;
    u8 *records;
    u16 *ids;
    u8 *names;

    // FAKE: the preheader assignments and the loop must share one source line; with the loop on separate lines IDO emits the "%d" address addiu last instead of first, moving four prologue addiu instructions (diff score 55)
    if (D_8FC0C6FB > 0) { records = (u8 *)&D_8FC0C2D8; ids = D_8FC02448; names = D_8FC02859; do { Font_DrawAlignedText(*ids + 0x1E, 0x136, 0, (s32)names); for (j = 0; j < 3; j++) { Font_Printf(*ids + *(u8 *)(records + US_JP(0x1D4, 0x1CC) + j) * 0x26 + 0x19, 0x17C, "%d", j + 1); } records += US_JP(0x1DC, 0x1D4); ids++; names += US_JP(0x4D40, 0x4D28); } while (names != &D_8FC0C2D9); }
}
/* mkdraft:func_8FC009C4 end */

void func_8FC00AC4(void) {
    s32 temp_v0;
    u8 *var_s0;
    u8 *var_s1;

    Font_ResetDrawState();
    Font_SetActive(16, 0);
    temp_v0 = Text_GetString(75, 0);
    Font_DrawAlignedText(320, 45, 1, temp_v0);
    func_8FC009C4();
    Font_SetActive(8, -1);
    Font_SetLineHeight(22);
    // FAKE: the loops and their do-while(0) wrapper must stay on one source line; split over lines it does not match (diff score 30)
    do { func_8FC007E0(); var_s0 = &D_8FC0244C; var_s1 = D_8FC024DC; do { func_8FC0082C(var_s0); var_s0 += 0x10; } while (var_s0 != var_s1); } while (0);
    Font_EndDraw();
}



Fragment84TextEntryState D_8FC0C768;


void func_8FC00B68(void) {
    Fragment84TextEntryState *state;
    s32 i;
    s32 count;
    s32 row;
    s32 column;
    s32 step;
    u16 *table;
    u16 *table_end;
    u16 code;

    state = (Fragment84TextEntryState *)&D_8FC0C768;
    count = 0;
    step = 18;
    i = 0;
    while (i != state->cursor) {
        if (state->text[i] & 0x80) {
            i += 2;
        } else {
            i++;
        }
        count++;
    }
    func_8FC00138(state->x + count * step, state->y + 20, 20);
    func_8FC00138(state->x + state->column * 20 + (state->column / 5) * 5 - 15, state->y + state->row * 20 + 46, 16);
    Font_ResetDrawState();
    Font_SetActive(8, 0);
    Font_SetEnvColor(255, 255, 255, 255);
    count = 0;
    i = 0;
    while (state->text[i] != 0) {
        if (state->text[i] & 0x80) {
            code = state->text[i];
            code <<= 8;
            code |= (u8)state->text[i + 1];
            i += 2;
        } else {
            code = state->text[i];
            i++;
        }
        if (code != 10) {
            Font_DrawChar(state->x + count * 18, state->y, code);
        } else {
            Font_SetEnvColor(255, 128, 100, 255);
            Font_DrawChar(state->x + count * 20 - 5, state->y, -24105);
            Font_SetEnvColor(255, 255, 255, 255);
        }
        count++;
    }
    Font_SetActive(4, 0);
    for (table = D_8FC025C0[0], table_end = &D_8FC025C0[14][0], row = 0; table != table_end; table += 15, row++) {
        for (column = 0; column < 15; column++) {
            Font_DrawChar(state->x + column * 20 + (column / 5) * 5 - 15, state->y + row * 20 + 30, table[column]);
        }
    }
    Font_EndDraw();
}

extern void func_8FC003F8(s16, s16, u16, u16, u8, u8, u8);
void func_8FC00E90(void) {
    BgStage_DrawFrame();
    if (D_8FC02830 == 2) {
        func_8FC003F8(0x96, 0x64, 0x154, 0x14A, 0x50, 0x50, 0xFF);
        func_8FC00B68();
    } else {
        GfxImage_FillCurrent(&D_800D0510, 0x89);
        func_8FC00558();
        func_8FC0069C();
        func_8FC00774();
        func_8FC00AC4();
    }
    BgStage_AdvanceFrame();
}

void func_8FC00F34(u8 *arg0, s32 arg1) {
    s32 *ptr = &arg1;
    s32 high = arg1 >> 8;
    arg0[0] = (u8)arg1;
    arg0[1] = (u8)((high & 0xFFFF) & 0xFFFF);
}

s32 func_8FC00F48(u32 *arg0, s32 arg1) {
    s32 result = 0;
    while ((u32)arg1-- > 0) {
        result += *(u8 *)arg0;
        result &= 0xFFFF;
        arg0 = (u32 *)((u8 *)arg0 + 1);
    }
    result += 0x83;
    return result & 0xFFFF;
}

s32 func_8FC00F48(u32 *, s32);
void func_8FC00F88(void) {
    (*(s8 *)((u8 *)(&D_8FC0C2D8) + (US_JP(0x48C, 0x47C)))) = 0x50;
    (*(s8 *)((u8 *)(&D_8FC0C2D8) + (US_JP(0x48D, 0x47D)))) = 0x33;
    func_8FC00F34(&D_8FC0C766, func_8FC00F48(&D_8FC0C2D8, US_JP(0x48C, 0x47C)) & 0xFFFF);
}

void func_8FC00FD0(void) {
    func_80060358(0, &D_8FC0C2D8);
}

extern void Dma_ReadRomChunks(u8 *, u8 *, u8 *, s32);
void _bcopy(s32 *, s32, s32);
void func_8FC00FF8(void *dst, u8 index) {
    u8 scratch[0x44 + 16];
    u8 *end;

    if (!index) {
        return;
    }
    Dma_ReadRomChunks((u8 *)((u32)scratch & ~7U), (end = D_15833A0 + index * 0x44) - 0x44, end, 0);
    _bcopy((s32 *)((u32)scratch & ~7U), (s32)dst, 0x44);
}

void _bcopy(s32 *, s32, s32);
#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

M2C_UNK Deck_WriteEntries(u32 *, M2C_UNK, s32);     /* extern */
M2C_UNK Dma_CopyChunks(u32 *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK Save_FlushBank(M2C_UNK);                     /* extern */
M2C_UNK Save_EnsureBankLoaded(M2C_UNK);                     /* extern */
s32 Deck_Open(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Deck_Close(s32);                         /* extern */
extern M2C_UNK D_8FC0C2E5;
extern M2C_UNK D_8FC0C468;
extern M2C_UNK D_8FC0C4C1;
extern M2C_UNK D_8FC0C644;
extern M2C_UNK D_8FC0C740;

void func_8FC01068(void) {
    s32 sp1C;
    s32 temp_v0;

    if (D_8FC02831 == 0) {
        _bcopy(&D_8FC02865, (s32) &D_8FC0C2E5, 0x16);
        _bcopy(&D_8FC075A5, (s32) &D_8FC0C4C1, 0x16);
        _bcopy(&D_8FC02833, (s32) &D_8FC0C740, 0x20);
        func_8FC00FF8(&D_8FC0C468, D_8FC02858);
        func_8FC00FF8(&D_8FC0C644, D_8FC07598);
        func_8FC00F88();
        Dma_CopyChunks(&D_8FC0C2D8, 0x03FEF000, US_JP(0x03FEF490, 0x03FEF480));
        Save_EnsureBankLoaded(3);
        temp_v0 = Deck_Open(0x19, 0, 0, 1);
        sp1C = temp_v0;
        Deck_WriteEntries(&D_8FC0C2D8, 1, temp_v0);
        Deck_Close(sp1C);
        Save_FlushBank(3);
        Audio_PlayCue(2);
        return;
    }
    Audio_PlayCue(5);
}

/* mkdraft:func_8FC0117C begin */
extern u8 *Icon_LoadForPokemon(u8 *, s32, u8 *);
extern void GbText_DecodeName(void *, void *);


void func_8FC0117C(void) {
    s32 pad[6];
    u8 *sp44;
    u8 *temp_v0;
    s32 var_s3;
    s8 temp_v0_2;
    u8 *var_fp;
    u8 *var_s5;
    u8 *var_s0;
    u8 *var_s1;
    u8 *var_s2;
    u8 *var_s4;
    u8 *var_s7;

    sp44 = D_8FC02859;
    // FAKE: the two la macros share this line, so they get one .loc. as1 then
    // keeps the lui pair in statement order (D_8FC02858 first) but issues the
    // addiu pair in use order (var_fp first), as retail does. Split onto
    // separate lines, as1 keeps both pairs in statement order: var_s7 first
    // swaps the addiu pair, var_fp first swaps the lui pair.
    var_s7 = &D_8FC02858, var_fp = (u8 *) &D_8FC0C2D8;
    do {
        GbText_DecodeName(sp44, var_fp);
        var_s3 = 0;
        var_s0 = var_s7;
        var_s4 = var_s7 + 0x30;
        var_s2 = var_s7;
        var_s1 = var_s7 + 0x4B30;
        var_s5 = var_fp + US_JP(0x28, 0x20);
loop_2:
        func_80051830(var_s1, var_s5);
        var_s0[0x23] = var_s2[0x4B30];
        temp_v0_2 = Pokemon_GetDisplaySpecies(var_s1);
        var_s0[0x29] = temp_v0_2;
        Icon_LoadForPokemon(var_s4, temp_v0_2 & 0xFF, NULL);
        var_s3 += 0xC80;
        var_s0 += 1;
        var_s4 += 0xC80;
        var_s2 += US_JP(0x58, 0x54);
        var_s1 += US_JP(0x58, 0x54);
        var_s5 += 0x3C;
        if (var_s3 != 0x4B00) {
            goto loop_2;
        }
        temp_v0 = sp44 + US_JP(0x4D40, 0x4D28);
        sp44 = temp_v0;
        var_fp += US_JP(0x1DC, 0x1D4);
        var_s7 += US_JP(0x4D40, 0x4D28);
        // FAKE: dead read of the copy cursor at the outer loop tail. It emits
        // no instruction and has no runtime effect; the read only makes the
        // copy web live here, which colours the copy cursor s2 and the counter
        // s3 as retail does. Without it they are s4 and s2.
        if (var_s2 == 0) {
        }
    } while (temp_v0 != &D_8FC0C2D9);
}
/* mkdraft:func_8FC0117C end */

extern s32 func_8005D92C(s32);
void func_8FC01288(void) {
    if ((func_8005D92C(0) != 0xD) &&
        (*(u8 *)((u8 *)&D_8FC0243C + 0) != 0)) {
        *(u8 *)((u8 *)&D_8FC02830 + 1) = 2;
        return;
    }
    if (D_8FC0C6FB == 0) {
        *(u8 *)((u8 *)&D_8FC02830 + 1) = 3;
        return;
    }
    if (*(s8 *)((u8 *)&D_8FC02830 + 3) == 0) {
        *(u8 *)((u8 *)&D_8FC02830 + 1) = 5;
        return;
    }
    if ((*(s8 *)((u8 *)&D_8FC02830 + 0x35) == 0) ||
        (*(s8 *)((u8 *)&D_8FC02830 + US_JP(0x4D75, 0x4D5D)) == 0)) {
        *(u8 *)((u8 *)&D_8FC02830 + 1) = 6;
        return;
    }
    if ((*(u8 *)((u8 *)&D_8FC02830 + 0x28) == 0) ||
        (*(u8 *)((u8 *)&D_8FC02830 + US_JP(0x4D68, 0x4D50)) == 0)) {
        *(u8 *)((u8 *)&D_8FC02830 + 1) = 7;
        return;
    }
    *(u8 *)((u8 *)&D_8FC02830 + 1) = 0;
}

extern u8 D_8FC02831; extern u8 D_8FC0C6FB; extern u8 func_8005D8CC(s32); extern s32 func_8005D92C(s32); extern void func_8FC00FD0(void); extern void GbPak_EnablePullShutdown(u8); extern void func_8FC0117C(void); extern void func_8FC01288(void);
void func_8FC0135C(void) {
    s32 result;
    D_8FC02831 = 4;
    result = func_8005D8CC(0);
    if (result != 0) {
        if (result == 2) D_8FC02831 = 1;
    } else if (func_8005D92C(0) == 0xD) {
        func_8FC00FD0();
        GbPak_EnablePullShutdown(0);
        if ((s32)D_8FC0C6FB > 0) { func_8FC0117C(); func_8FC01288(); } else D_8FC02831 = 3;
    } else D_8FC02831 = 2;
}

extern void func_8FC0117C();
extern void func_8FC01288();
void func_8FC01408(void) {
    Dma_ReadRomChunks((u8 *) &D_8FC0C2D8, (u8 *)0x03FEF000, (u8 *)US_JP(0x03FEF490, 0x03FEF480), 0);
    D_8FC0243C = 0;
    if ((s32) D_8FC0C6FB > 0) {
        func_8FC0117C();
        func_8FC01288();
    } else {
        D_8FC02831 = 3;
    }
    Audio_PlayCue(2);
}

extern void _bcopy(s32 *, s32, s32);
void func_8FC01480(void) {
    u8 *record = (u8 *)((D_8FC02832 * 0x10) + &D_8FC0244C);
    switch (record[0]) {
    case 4:
        _bcopy(*(s32 *)(record + 0xC), (s32)&D_8FC0C776, 0x20);
        *(u16 *)((u8 *)&D_8FC0C768 + 0x2E) = 0x1F;
        *(u16 *)((u8 *)&D_8FC0C768 + 0xC) = 0;
        *(s32 *)((u8 *)&D_8FC0C768 + 0x30) = 0;
        break;
    case 5:
        _bcopy(*(s32 *)(record + 0xC), (s32)&D_8FC0C776, 0x16);
        *(u16 *)((u8 *)&D_8FC0C768 + 0x2E) = 0x15;
        *(u16 *)((u8 *)&D_8FC0C768 + 0xC) = 0;
        *(s32 *)((u8 *)&D_8FC0C768 + 0x30) = 1;
        break;
    }
}

extern void _bcopy(s32 *, s32, s32);
void func_8FC01530(void) {
    u8 temp_v1;
    void *temp_v0;

    temp_v0 = (D_8FC02832 * 0x10) + &D_8FC0244C;
    temp_v1 = (*(u8 *)((u8 *)(temp_v0) + (0)));
    switch (temp_v1) {                              /* irregular */
    case 4:
        _bcopy(&D_8FC0C776, (*(s32 *)((u8 *)(temp_v0) + (0xC))), 0x20);
        return;
    case 5:
        _bcopy(&D_8FC0C776, (*(s32 *)((u8 *)(temp_v0) + (0xC))), 0x16);
        return;
    }
}

extern void func_8FC01480();
void func_8FC015AC(void) {
    (*(s16 *)((u8 *)(&D_8FC0C768) + (0))) = 0xB4;
    (*(s16 *)((u8 *)(&D_8FC0C768) + (2))) = 0x6E;
    (*(s16 *)((u8 *)(&D_8FC0C768) + (4))) = 0x12C;
    (*(s16 *)((u8 *)(&D_8FC0C768) + (6))) = 0xD2;
    (*(s16 *)((u8 *)(&D_8FC0C768) + (8))) = 0;
    (*(s16 *)((u8 *)(&D_8FC0C768) + (0xA))) = 0;
    func_8FC01480();
}

// Same routine as func_8FB002BC in fragment 9, on the global text-entry buffer.
// The cursor and capacity are read through pointer locals so each read is a fresh lui/lh.
// The shift loops are written with goto: as for/while loops IDO hoists the cursor address
// into a register, retail reloads it with a lui on every pass.
void func_8FC015F8(u16 arg1) {
    Fragment84TextEntryState *p;
    s16 *pp = &D_8FC0C768.cursor;
    u16 *pc = &D_8FC0C768.cap;
    u16 prev;
    s32 i;
    s32 k;
    s32 j;

    p = &D_8FC0C768;
    prev = (*(u8 *)&D_8FC0C768.text[D_8FC0C768.cursor - 2] << 8) | *(u8 *)&D_8FC0C768.text[D_8FC0C768.cursor - 1];
    switch (arg1) {
    case 0x212B:
        if (*pp > 0) {
            for (i = 0; i < 40; i++) {
                if (prev == D_8FC02764[i]) {
                    p->text[*pp - 1] += 1;
                }
            }
        }
        return;
    case 0x212C:
        if (*pp > 0) {
            for (i = 0; i < 10; i++) {
                if (prev == D_8FC027B4[i]) {
                    p->text[*pp - 1] += 2;
                }
            }
        }
        return;
    default:
        if (arg1 >= 0x100) {
            if (*pp < *pc - 1) {
                k = *pc - 4;
                if (prev == 0) {} // FAKE
                if (k >= *pp) {
                loop4:
                    p->text[k + 2] = p->text[k];
                    k--;
                    if (k >= *pp) {
                        goto loop4;
                    }
                }
                p->text[*pp] = (arg1 >> 8) & 0xFF;
                (*pp)++;
                p->text[*pp] = arg1 & 0xFF;
                (*pp)++;
            }
        } else {
            if (*pp < *pc) {
                k = *pc - 3;
                if (k >= *pp) {
                loop3:
                    p->text[k + 1] = p->text[k];
                    k--;
                    if (k >= *pp) {
                        goto loop3;
                    }
                }
                p->text[*pp] = arg1;
                (*pp)++;
            }
        }
        break;
    }
    k = 0;
    j = 0;
    if (*pc - 1 > 0) {
        if (p->text[0] != 0) {
            do {
                k += 2;
                if (p->text[j] & 0x80) {
                    j += 2;
                } else {
                    j += 1;
                }
            } while (k < *pc - 1 && p->text[j] != 0);
        }
    }
    p->text[j] = 0;
    if (j < *pp) {
        *pp = j;
    }
}

extern void func_8FC015F8(u16);
extern char *strchr(const char *, s32);
s32 func_8FC019B8(void) {
    s32 result;
    s8 *st = (s8 *)&D_8FC0C768;
    u16 ch;
    s32 m;
    s32 i;
    s32 btn;

    result = 0;
    btn = D_8FC0C7A0;
    if (btn & 0x800) {
        Audio_PlayCue(1);
        (*(s16 *)(st + 0xA)) = (*(s16 *)(st + 0xA)) - 1;
        if ((*(s16 *)(st + 0xA)) < 0) {
            (*(s16 *)(st + 0xA)) = 13;
        }
    } else if (btn & 0x400) {
        Audio_PlayCue(1);
        (*(s16 *)(st + 0xA)) = (*(s16 *)(st + 0xA)) + 1;
        if ((*(s16 *)(st + 0xA)) >= 14) {
            (*(s16 *)(st + 0xA)) = 0;
        }
    } else if (btn & 0x200) {
        Audio_PlayCue(1);
        (*(s16 *)(st + 8)) = (*(s16 *)(st + 8)) - 1;
        if ((*(s16 *)(st + 8)) < 0) {
            (*(s16 *)(st + 8)) = 14;
        }
    } else if (btn & 0x100) {
        Audio_PlayCue(1);
        (*(s16 *)(st + 8)) = (*(s16 *)(st + 8)) + 1;
        if ((*(s16 *)(st + 8)) >= 15) {
            (*(s16 *)(st + 8)) = 0;
        }
    }
    btn = D_8FC0C79E;
    if (btn & 0x8000) {
        ch = D_8FC025C0[(*(s16 *)(st + 0xA))][(*(s16 *)(st + 8))];
        Audio_PlayCue(2);
        btn = D_8FC0C79C;
        if (btn & 0x10) {
            if ((ch >= 0xA4AB && ch < 0xA4C9) || (ch >= 0xA4CF && ch < 0xA4DC) ||
                (ch >= 0xA5AB && ch < 0xA5C9) || (ch >= 0xA5CF && ch < 0xA5DC)) {
                ch += 1;
            }
        } else if (btn & 0x20) {
            if ((ch >= 0xA4CF && ch < 0xA4DC) || (ch >= 0xA5CF && ch < 0xA5DC)) {
                ch += 2;
            }
        }
        if (ch != 0x5E) {
            func_8FC015F8(ch);
        } else {
            result = 1;
        }
    } else if (btn & 0x4000) {
        if ((*(s16 *)(st + 0xC)) > 0) {
            if (D_8FC0C768.text[(*(s16 *)(st + 0xC)) - 1] & 0x80) {
                m = (*(s16 *)(st + 0xC)) - 2;
            } else {
                m = (*(s16 *)(st + 0xC)) - 1;
            }
            if (m < 0) {
                m = 0;
            }
            for (i = 0; i < (*(u16 *)(st + 0x2E)) - (*(s16 *)(st + 0xC)); i++) {
                D_8FC0C768.text[m + i] = D_8FC0C768.text[(*(s16 *)(st + 0xC)) + i];
            }
            (*(s16 *)(st + 0xC)) = m;
        } else {
            result = 2;
        }
    } else if (btn & 0x1000) {
        (*(s16 *)(st + 0xA)) = 8;
        (*(s16 *)(st + 8)) = 14;
    } else if (btn & 0x8) {
        st[0xE] = 0;
        (*(s16 *)(st + 0xC)) = 0;
    } else if (btn & 0x4) {
        if (D_8FC0C798 != 0 && strchr((char *)(st + 0xE), '\n') == NULL) {
            func_8FC015F8('\n');
        }
    } else if (btn & 0x2) {
        if ((*(s16 *)(st + 0xC)) > 0) {
            if (D_8FC0C768.text[(*(s16 *)(st + 0xC)) - 1] & 0x80) {
                (*(s16 *)(st + 0xC)) = (*(s16 *)(st + 0xC)) - 2;
            } else {
                (*(s16 *)(st + 0xC)) = (*(s16 *)(st + 0xC)) - 1;
            }
            if ((*(s16 *)(st + 0xC)) < 0) {
                (*(s16 *)(st + 0xC)) = 0;
            }
        }
    } else if (btn & 0x1) {
        if (D_8FC0C768.text[(*(s16 *)(st + 0xC))] & 0x80) {
            (*(s16 *)(st + 0xC)) = (*(s16 *)(st + 0xC)) + 2;
        } else if (D_8FC0C768.text[(*(s16 *)(st + 0xC))] != 0) {
            (*(s16 *)(st + 0xC)) = (*(s16 *)(st + 0xC)) + 1;
        }
    }
    return result;
}

extern void func_8FC01288(void);
s32 func_8FC01E28(void) {
    s32 sp1C;

    sp1C = func_8FC019B8();
    func_8FC00B68();
    if (sp1C == 1) {
        func_8FC01530();
        func_8FC01288();
        *(u8 *)&D_8FC02830 = 0;
    } else if (sp1C == 2) {
        Audio_PlayCue(3);
        *(u8 *)&D_8FC02830 = 0;
    }
    return 1;
}

void func_8FC01E9C(void) {
    u8 *state = (u8 *)&D_8FC0244C + (D_8FC02832 << 4);

    if (state[0] != 6) {
        return;
    }

    if (D_8FC0C7A0 & 0x800) {
        Audio_PlayCue(19);
        **(u8 **)(state + 0xC) += 1;
    } else if (D_8FC0C7A0 & 0x400) {
        Audio_PlayCue(19);
        **(u8 **)(state + 0xC) -= 1;
    } else if (D_8FC0C7A0 & 0x200) {
        Audio_PlayCue(19);
        **(u8 **)(state + 0xC) -= 10;
    } else if (D_8FC0C7A0 & 0x100) {
        Audio_PlayCue(19);
        **(u8 **)(state + 0xC) += 10;
    }

    if (D_8FC0C79E & 0xC000) {
        Audio_PlayCue(2);
        func_8FC01288();
        D_8FC02830 = 0;
    }
}

void func_8FC01FBC(void) {
}

extern void func_8FC01288(void);
void func_8FC01FC4(u8 *arg0) {
    switch (arg0[0]) {
    case 1:
        func_8FC01068();
        return;
    case 2:
        func_8FC01408();
        return;
    case 0:
        GbSave_FormatCarrierCartridge(0);
        func_8FC01288();
        Audio_PlayCue(2);
        return;
    case 4:
    case 5:
        func_8FC015AC();
        D_8FC02830 = 2;
        break;
    case 6:
        D_8FC02830 = 1;
        break;
    case 3:
        D_8FC02830 = 3;
        break;
    }
}

#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

void func_8FC02074(void) {
    u8 *temp_s0;

    temp_s0 = (M2C_FIELD(&D_8FC02830, u8 *, 2) * 0x10) + &D_8FC0244C;
    if (D_8FC0C7A0 & 0x800) {
        M2C_FIELD(&D_8FC02830, u8 *, 2) = (u8) M2C_FIELD(temp_s0, u8 *, 8);
        Audio_PlayCue(1);
    } else if (D_8FC0C7A0 & 0x400) {
        M2C_FIELD(&D_8FC02830, u8 *, 2) = (u8) M2C_FIELD(temp_s0, u8 *, 9);
        Audio_PlayCue(1);
    } else if (D_8FC0C7A0 & 0x200) {
        M2C_FIELD(&D_8FC02830, u8 *, 2) = (u8) M2C_FIELD(temp_s0, u8 *, 0xA);
        Audio_PlayCue(1);
    } else if (D_8FC0C7A0 & 0x100) {
        M2C_FIELD(&D_8FC02830, u8 *, 2) = (u8) M2C_FIELD(temp_s0, u8 *, 0xB);
        Audio_PlayCue(1);
    }
    if (D_8FC0C79E & 0x8000) {
        func_8FC01FC4(temp_s0);
        return;
    }
    if (D_8FC0C79E & 0x4000) {
        func_8FC01FBC();
    }
}

extern void func_8FC01E9C();
extern void func_8FC02074();
void func_8FC02168(void) {
    switch (D_8FC02830) {                           /* irregular */
    case 0:
        func_8FC02074();
        return;
    case 2:
        func_8FC01E28();
        return;
    case 1:
        func_8FC01E9C();
        return;
    }
}


void func_8FC021D0(void) {
    Game_ReadInputs();
    if (D_8FC02438 != 0) {
        D_8FC0C79C = (*(u16 *)((u8 *)(D_80087200) + (6)));
        D_8FC0C79E = (*(u16 *)((u8 *)(D_80087200) + (8)));
        D_8FC0C7A0 = (*(u16 *)((u8 *)(D_80087200) + (0xC)));
        return;
    }
    D_8FC0C79C = 0;
    D_8FC0C79E = 0;
    D_8FC0C7A0 = 0;
}

extern void func_8FC00E90();
extern void func_8FC02168();
extern void func_8FC021D0();
void func_8FC02248(void) {
    do {
        func_8FC021D0();
        func_8FC02168();
        func_8FC00E90();
    } while (D_8FC02830 != 3);
}

extern void ResourceManager_LoadTextureFile(s32);
void func_8FC0229C(void) {
    ResourceManager_LoadTextureFile(0x154);
    ResourceManager_LoadTextureFile(0xC1);
    ResourceManager_LoadTextureFile(0x101);
    ResourceManager_LoadTextureFile(0x102);
    ResourceManager_LoadTextureFile(0x79);
    ResourceManager_LoadTextureFile(0x1B);
    ResourceManager_LoadTextureFile(0x1C);
    ResourceManager_LoadTextureFile(0xAF);
}

extern void func_8004C4B0();
void func_8FC022F4(void) { func_8004C4B0(6); func_8004C4B0(75); }

extern void _bzero(s32 *, s32);
extern void func_8FC0135C();
void func_8FC0231C(s32 arg0) {
    func_8FC0229C();
    func_8FC022F4();
    _bzero(&D_8FC02830, US_JP(0x9AA8, 0x9A78));
    (*(s8 *)((u8 *)(&D_8FC02830) + (0))) = 0;
    (*(s8 *)((u8 *)(&D_8FC02830) + (2))) = 0;
    func_8FC0135C();
}

extern void ResourceManager_Init(s32);
extern void func_80047610(void);
s32 fragment84_main(s32 arg0, s32 arg1) {
    s32 sp24;

    main_pool_push_state(0x52434544);
    sp24 = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    Font_Init(0x1C, 0);
    ResourceManager_Init(0xB);
    func_8FC0231C(0);
    StageContext_Activate(sp24);
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(0xA);
    func_8FC02248();
    StageContext_Deactivate();
    func_80047610();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x52434544);
    return 0;
}
