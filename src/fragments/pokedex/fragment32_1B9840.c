#include "global.h"
#include "fragment32.h"
#include "44E70.h"
#include "4CC20.h"


/* mkdraft:func_88308530 begin */
// Texture-page descriptor with the header Texture_GetData expects: the compressed pixel data starts
// at the end of the header. Same layout as TextureRenderHeader in 4F800.c.
//@src/4F800.c

extern void Gfx_LoadTextureBlock(s32, u8, u8, u16, s32, s32, s32, s32, s32, s32, s32, s32, s32);

// Draws one 20x20 glyph at (x, y) out of the four-column glyph atlas that ResourceManager_GetTexture(0x7B, 0)
// returns. `code` is a character code whose glyphs start at 0x61 ('a'): the atlas row is
// (code - 0x61) / 4 and the column is (code - 0x61) % 4, so that row's pixels start
// width * 20 bytes into the atlas. func_8830865C draws a whole string with this, one glyph per
// character and 19 pixels apart.
//@src/fragments/32/fragment32_1B9840.c


void func_88308530(s32 x, s32 y, s32 code) {
    unk_func_88308530 *texture; // 0x54
    s32 pad;                    // FAKE: unused; only this seven-local set gives the 0x58-byte
                                // frame, and with the pad removed the score is 82.
    s32 pixels;
    u16 width;
    s32 glyph;   // glyph index, spilled to 0x44 across the Gfx_LoadTextureBlock call
    s32 palette; // copy of `code`, then reused for Gfx_LoadTextureBlock's palette argument
    s32 row_offset;

    palette = code;
    texture = ResourceManager_GetTexture(0x7B, 0);
    pixels = Texture_GetData(texture);
    width = texture->width;
    glyph = palette - 0x61;
    palette = 0;
    row_offset = (((s32)(width * 0x14 * (glyph / 4)) / 2) * 2);
    Gfx_LoadTextureBlock(pixels + row_offset, texture->format, texture->size, width, 0x14, 1, palette, 2, 2, 0, 0, 0, 0);
    GfxRect_DrawTextured(x, y, 0x14, 0x14, (((glyph % 4) * 0x14) << 5) - 0x10, -0x10, 0x400, 0x400, 0);
}
/* mkdraft:func_88308530 end */

#define GLYPH_WIDTH 20
#define GLYPH_SPACING -1

// Draws `str` one glyph at a time with func_88308530, 19 pixels apart (20-pixel glyphs that
// overlap by one). `align` 1 centers the string on x and 2 right-aligns it.
void func_8830865C(s32 x, s32 y, s32 align, s8 *str) {
    s8 c;

    if (align != 0) {
        s32 len = strlen(str);

        switch (align) {
            case 1:
                x -= (len * GLYPH_WIDTH + len * GLYPH_SPACING + 1) >> 1;
                break;
            case 2:
                x = x + -(len * GLYPH_WIDTH + len * GLYPH_SPACING) - 1;
                break;
        }
    }
    while ((c = *str++) != 0) {
        func_88308530(x, y, c);
        x += GLYPH_WIDTH + GLYPH_SPACING;
    }
}
