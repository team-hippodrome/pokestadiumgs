#include "global.h"
#include "fragment29.h"
#include "47580.h"
#include "dp_intro.h"
#include "44E70.h"
#include "fragment30_globals.h"


extern s32 Envelope_Advance(void *);
extern s32 ResourceManager_LoadTextureFile();
extern s32 ResourceManager_GetTexture(s32, s32);
void func_88004FF0(s32 archive) {
    s32 entry;
    ResourceManager_LoadTextureFile(archive);
    switch (archive) {
    case 0x3A:
        entry = 0;
        break;
    case 0x3B:
        entry = 0;
        break;
    }
    D_8800EF3C = ResourceManager_GetTexture(archive, entry);
}

extern void func_88000288(void *, s32, s32, s32, s32, s32, s32, s32);

// n * Display_GetRefreshRate() / 60, rounded half away from zero.
#define FRAMES(n) ((s32)((f32)(n) * Display_GetRefreshRate() / 60.0f + ((Display_GetRefreshRate() * (f32)(n) / 60.0f > 0.0f) ? 0.5f : -0.5f)))

void func_88005048(void) {
    func_88000288(D_8800EF30, 0, 0xFF, 0x96, FRAMES(0), FRAMES(40), FRAMES(0), FRAMES(40));
}

void func_8800528C(s32 mode) {
    gSPDisplayList(D_800D0510++, D_88006030);
    if (mode) {
        gDPSetRenderMode(D_800D0510++, 0x00504340, 0);
        gDPSetEnvColor(D_800D0510++, 150, D_8800EF32, 255, 128);
    } else {
        gDPSetRenderMode(D_800D0510++, 0x0F0A4000, 0);
        gDPSetEnvColor(D_800D0510++, 150, Envelope_Advance(D_8800EF30), 255, 255);
    }
}

extern s32 Texture_LoadBlock(u8 *);
extern void GfxRect_DrawTextured(s16, s16, s16, s16, s16, s16, s16, s16, s32);
/* The legacy wrapper forwards an opaque fourth argument that retail ignores. */
#ifdef CC_CHECK
void func_88005390(s32 mode, s16 width, s16 height, void *unused) {
#else
void func_88005390(mode, width, height)
s32 mode;
s16 width;
s16 height;
{
#endif
    s16 textureWidth = *(s16 *)(u32)D_8800EF3C;
    s16 textureHeight = *(s16 *)((u8 *)(u32)D_8800EF3C + 2);
    s16 halfWidth = width >> 1;
    s16 halfHeight = height >> 1;
    s32 stepX = (s32)((((f32)textureWidth * 1024.0f / (f32)halfWidth > 0.0f) ? 0.5f : -0.5f) +
                     ((f32)textureWidth * 1024.0f / (f32)halfWidth));
    s32 stepY;
    stepY = (s32)((((f32)textureHeight * 1024.0f / (f32)halfHeight > 0.0f) ? 0.5f : -0.5f) +
                 ((f32)textureHeight * 1024.0f / (f32)halfHeight));
    func_8800528C(mode);
    Texture_LoadBlock((u8 *)(u32)D_8800EF3C);
    GfxRect_DrawTextured(0, 0, halfWidth, halfHeight, -16, -16, stepX, stepY, 0);
    GfxRect_DrawTextured(halfWidth, 0, halfWidth, halfHeight, ((textureWidth - 1) << 5) + 16, -16, -stepX, stepY, 0);
    GfxRect_DrawTextured(0, halfHeight, halfWidth, halfHeight, -16, ((textureHeight - 1) << 5) + 16, stepX, -stepY, 0);
    GfxRect_DrawTextured(halfWidth, halfHeight, halfWidth, halfHeight, ((textureWidth - 1) << 5) + 16,
                  ((textureHeight - 1) << 5) + 16, -stepX, -stepY, 0);
    if ((width & 1) || (height & 1)) {
        gSPDisplayList(D_800D0510++, D_80094DE0);
        gDPSetFillColor(D_800D0510++, 0x00010001);
        if (width & 1) gDPFillRectangle(D_800D0510++, width - 1, 0, width - 1, height - 1);
        if (height & 1) gDPFillRectangle(D_800D0510++, 0, height - 1, width - 1, height - 1);
    }
}

void func_88005714(void *arg0) {
    func_88005390(0, (*(s16 *)((u8 *)(arg0) + (4))), (*(s16 *)((u8 *)(arg0) + (6))), arg0);
}




extern void func_8004C594(s32, s32);
extern void *Text_GetString(s32, s32);
extern void *Text_FormatString(void *, s32, s32, s32);
extern s32 func_88002958(u8 **, u16, s32, s16);
extern s32 Texture_LoadMultiBlock(u8 *, s32, s32);
extern s32 Texture_GetWidth(u8 *);
extern void func_88002C2C(u8, u8, u8);
extern void func_88002BA0(u8, u8, u8);
extern void func_88002CB8(s16, s16, u16, u16);

#define MAX_88005740(a, b) ((a) > (b) ? (a) : (b))

void func_88005740(void) {
    s32 i;
    s16 x;
    s16 y;
    s16 w;
    u8 buf[0x80];
    u8 *strs[4];
    u8 lens[4];
    u8 count;
    s16 ys[4];
    s32 n;

    func_8004C594(1, *(u8 *)&D_8800EF41 + 1);
    strs[0] = Text_GetString(0x27, 9);
    strs[1] = Text_FormatString(buf, 0x80, 0x27, 10);
    strs[2] = Text_GetString(0x27, 11);
    strs[3] = Text_GetString(0x27, 12);
    for (i = 0; i < 4; i++) {
        lens[i] = Text_CountLines(strs[i]);
    }
    n = MAX_88005740(lens[0], MAX_88005740(lens[1], lens[2]));
    count = lens[3] + n + 1;
    w = func_88002958(strs, 4, 8, 1) + 0x21;
    x = D_8800EF42 - (w >> 1);
    y = D_8800EF44 - ((s16)(count * 20 + count * 6 + 23) >> 1);
    for (i = 0; i < 3; i++) {
        ys[i] = y + 13;
    }
    // FAKE: keeps lens[1]/lens[2] live past the box height so its spill lands at 0x3C.
    if (lens[1] > lens[2] && lens[2] > lens[1]) {}
    ys[3] = y + (count - lens[3]) * 26 + 13;
    Texture_LoadBlock(D_8800ECC4);
    Texture_LoadMultiBlock(D_8800ECC0, 0x80, 1);
    gSPDisplayList(D_800D0510++, D_80094E38);
    func_88002C2C(0xFF, 0xAA, 0x8C);
    // One line: as1 fills the delay slot as retail does.
    n = Texture_GetWidth(D_8800ECC4); GfxRect_DrawTextured(x + 5, y + 5, w - 13, (s16)(count * 20 + count * 6 + 23) - 13, 0, 0, (s32)((((f32)Texture_GetWidth(D_8800ECC4) * 1024.0f / (f32)(w - 13)) > 0.0f ? 0.5f : -0.5f) + 1024.0f * (f32)n / (f32)(w - 13)), 0, 0);
    func_88002BA0(0xFF, 0xAA, 0x8C);
    func_88002CB8(x, y, w, (s16)(count * 20 + count * 6 + 23));
    gSPDisplayList(D_800D0510++, D_80094F50);
    Font_ResetDrawState();
    Font_SetActive(8, 1);
    Font_SetLineHeight(0x1A);
    switch (D_8800EF40) {
        case 0:
            Font_DrawAlignedText(D_8800EF42, ys[0], 1, strs[0]);
            break;
        case 2:
            Font_DrawAlignedText(D_8800EF42, ys[1], 1, strs[1]);
            break;
        case 3:
            Font_DrawAlignedText(D_8800EF42, ys[2], 1, strs[2]);
            break;
    }
    if (D_8800EF40 != 0) {
        Font_DrawAlignedText(D_8800EF42, ys[3], 1, strs[3]);
    }
    Font_EndDraw();
}

