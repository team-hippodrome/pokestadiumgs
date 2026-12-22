#include "global.h"
#include <PR/os_internal_reg.h>
extern Gfx D_80097218[];
#include "4F800.h"
#include "44E70.h"
#include "4AC10.h"
#include "4CC20.h"
#include "56F90.h"
#include "585D0.h"
#include "615D0.h"
#include "65820.h"
#include "dp_intro.h"
#include "8470.h"
#include "3280.h"
#include "3E40.h"
#include "47580.h"
#include "57C0.h"
extern void _bzero(void *, s32);


/* Pushes draw origin (`arg0`, `arg1`) on the UI origin stack D_80128128 (index D_80128120, up to 32 entries; the previous top is copied up
 * before the new top is written). func_8004EC5C pops it. Used by the UI node drawing in this file around child draws. */
void UiNode_PushDrawOrigin(s32 arg0, s32 arg1) {
    s32 index;
    Pair4EC00G *entry;
    unk_func_8004EC00 *entry2;
    index = D_80128120;
    if (index < 0x1F) {
        entry = (Pair4EC00G *)(D_80128128 + index * 4);
        entry[1] = entry[0];
        D_80128120 = index + 1;
        index = D_80128120;
    }
    entry2 = (unk_func_8004EC00 *)(D_80128128 + index * 4);
    entry2->unk_00 = arg0;
    entry2->unk_02 = arg1;
}

extern s32 D_80128120; void func_8004EC5C(void) { if (D_80128120 > 0) { D_80128120--; } }

// Returns 1 if (x, y) lies within x = -640..640 and y = -479..480, else 0.
// Callers (UiPanelNode_Draw, UiImageNode_DrawUnscaled, UiTextNode_Draw) branch past their following code when it returns 0.
s32 Ui_IsOnScreen(s16 x, s16 y) {
    s32 in_bounds = 1;

    if ((x < -640) || (x > 640)) {
        in_bounds = 0;
    } else if ((y < -479) || (y > 480)) {
        in_bounds = 0;
    }
    return in_bounds;
}

extern void func_8004EC5C(void);
extern RenderNode_8004ECD4 D_80097200[];
// Draws the children of arg0 at (arg1, arg2) plus each child's offset.
void UiNode_DrawChildren(void *arg0, s32 arg1, s32 arg2) {
    Node_8004ECD4 *head;
    Node_8004ECD4 *node;
    CallbackNode_8004ECD4 callback;
    Pair4EC00G pair;
    s16 *coords;
    head = ((Node_8004ECD4 *)arg0)->children;
    node = head;
    coords = (s16 *)pair.bytes;
    if (head != NULL) {
        do {
            UiNode_PushDrawOrigin(arg1, arg2);
            if (node->flags & 1) {
                callback = node->callback;
                if (callback != NULL) {
                    callback(1, node);
                }
                pair = ((Pair4EC00G *)D_80128128)[D_80128120];
                coords[0] += node->x;
                coords[1] += node->y;
                D_80097200[node->type](node, coords[0], coords[1]);
            }
            func_8004EC5C();
            node = node->next;
        } while (node != head);
    }
}

/*
 * Adds the x and y fields of the Node_8004ECD4 at arg0 to arg1 and arg2, then calls UiNode_DrawChildren with the sums.
 * Called by UiTree_Draw (same file).
 */
void func_8004EE04(u8 *arg0, s32 arg1, s32 arg2) {
    arg1 += ((Node_8004ECD4 *)arg0)->x;
    arg2 += ((Node_8004ECD4 *)arg0)->y;
    UiNode_DrawChildren(arg0, arg1, arg2);
}

/* Copies the three RGB bytes of `arg1` to `arg0`. UiPanelNode_Draw uses it for panel colors. */
void Color_CopyRGB(u8 *arg0, const u8 *arg1) {
    arg0[0] = arg1[0];
    arg0[1] = arg1[1];
    arg0[2] = arg1[2];
}

/* Packs the RGB bytes at `arg1` into an opaque RGBA5551 value at `arg0` (5 bits per channel, alpha bit set).
 * UiPanelNode_Draw uses it for the panel fill color. */
void Color_PackRGBA5551(u16 *arg0, u8 *arg1)
{
  u8 r = arg1[0];
  u8 g = arg1[1];
  u8 b = arg1[2];
  g = (g >> 3) & 0x1F;
  b = (b >> 3) & 0x1F;
  r = r >> 3;
  *arg0 = (((r << 11) | (g << 6)) | (b << 1)) | 1;
}

/*
 * Empty function. No caller found in code or data statically.
 */
void func_8004EE94(void) {
}

// Same layout as TextureRenderHeader in 4CC20.c: texture data begins after this eight-byte header.
//@src/4CC20.c

extern void Gfx_LoadTextureBlock(s32 image, s32 format, s32 size, u32 width, u32 height, s32 swapped, s32 palette, s32 cms,
                          s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);

// Draws the border of the width x height box at (x, y) from four corner textures. Each corner is drawn
// at its own size; the edges between corners are drawn with dsdx or dtdy 0, which repeats the
// corner texture's first column or row across the edge. The interior is not drawn.
// Draws nothing unless all four textures are non-NULL.
void Ui_DrawCornerTextureBorder(s32 x, s32 y, s32 width, s32 height, TextureRenderHeader *topLeft, TextureRenderHeader *topRight,
                   TextureRenderHeader *bottomLeft, TextureRenderHeader *bottomRight) {
    s32 right;
    s32 bottom;
    s16 first_corner_width;
    s16 first_corner_height;
    u8 *image;

    if ((topLeft != NULL) && (topRight != NULL) && (bottomLeft != NULL) && (bottomRight != NULL)) {
        image = Texture_GetData(topLeft);
        Gfx_LoadTextureBlock((s32)image, topLeft->format, topLeft->size, topLeft->width, topLeft->height, 1, 0, 2,
                      2, 0, 0, 0, 0);
        first_corner_width = topLeft->width;
        first_corner_height = topLeft->height;
        GfxRect_DrawTextured(x, y, first_corner_width, first_corner_height, 0, 0, 0x400, 0x400, 0);

        // Top edge, then the top-right corner.
        Gfx_LoadTextureBlock((s32)Texture_GetData(topRight), topRight->format, topRight->size, topRight->width, topRight->height, 1,
                      0, 2, 2, 0, 0, 0, 0);
        GfxRect_DrawTextured(topLeft->width + x, y, width - topLeft->width - topRight->width, topRight->height, 0, 0,
                             0, 0x400, 0);
        right = x + width;
        GfxRect_DrawTextured(right - topRight->width, y, topRight->width, topRight->height, 0, 0, 0x400, 0x400, 0);

        // Left edge, then the bottom-left corner.
        Gfx_LoadTextureBlock((s32)Texture_GetData(bottomLeft), bottomLeft->format, bottomLeft->size, bottomLeft->width,
                      bottomLeft->height, 1, 0, 2, 2, 0, 0, 0, 0);
        GfxRect_DrawTextured(x, topLeft->height + y, bottomLeft->width, height - topLeft->height - bottomLeft->height,
                             0, 0, 0x400, 0, 0);
        bottom = y + height;
        GfxRect_DrawTextured(x, bottom - bottomLeft->height, bottomLeft->width, bottomLeft->height, 0, 0, 0x400, 0x400,
                             0);

        // Bottom edge, right edge, then the bottom-right corner.
        Gfx_LoadTextureBlock((s32)Texture_GetData(bottomRight), bottomRight->format, bottomRight->size, bottomRight->width,
                      bottomRight->height, 1, 0, 2, 2, 0, 0, 0, 0);
        GfxRect_DrawTextured(bottomLeft->width + x, bottom - bottomLeft->height,
                             width - bottomLeft->width - bottomRight->width, bottomRight->height, 0, 0, 0, 0x400, 0);
        GfxRect_DrawTextured(right - bottomRight->width, topRight->height + y, bottomRight->width,
                             height - topRight->height - bottomRight->height, 0, 0, 0x400, 0, 0);
        GfxRect_DrawTextured(right - bottomRight->width, bottom - bottomRight->height, bottomRight->width,
                             bottomRight->height, 0, 0, 0x400, 0x400, 0);
    }
}


// Draws eight border pieces from one corner texture, mirrored across the box.
// The top row reverses T; the right column reverses S; edge interiors repeat one texel.
//@src/44E70.c
void Ui_DrawMirroredTextureBorder(s32 x, s32 y, s32 width, s32 height, TextureRenderHeader *texture) {
    s32 texture_s;
    s32 corner_width;
    s32 right;
    s32 vertical;

    if (texture != NULL) {
        Gfx_LoadTextureBlock((s32)Texture_GetData(texture), texture->format, texture->size,
                      texture->width, texture->height, 1, 0, 2, 2, 0, 0, 0, 0);
        vertical = (texture->height - 1) << 5;
        GfxRect_DrawTextured(x, y, texture->width, texture->height,
                             0, vertical, 1024, -1024, 0);
        corner_width = texture->width;
        texture_s = texture->width;
        texture_s = (texture_s - 1) << 5;
        vertical = (texture->height - 1) << 5;
        GfxRect_DrawTextured(corner_width + x, y, width - corner_width * 2, texture->height,
                             texture_s, vertical, 0, -1024, 0);
        corner_width = texture->width;
        texture_s = texture->width;
        right = x + width;
        texture_s = (texture_s - 1) << 5;
        vertical = (texture->height - 1) << 5;
        GfxRect_DrawTextured(right - corner_width, y, corner_width, texture->height,
                             texture_s, vertical, -1024, -1024, 0);
        // Left edge, followed by the bottom-left corner.
        GfxRect_DrawTextured(x, y + texture->height, texture->width, height - texture->height * 2,
                             0, 0, 1024, 0, 0);
        // Reuse the top-row texture coordinate for the bottom screen edge.
        vertical = y + height;
        GfxRect_DrawTextured(x, vertical - texture->height, texture->width, texture->height,
                             0, 0, 1024, 1024, 0);
        corner_width = texture->width;
        texture_s = texture->width;
        texture_s = (texture_s - 1) << 5;
        GfxRect_DrawTextured(corner_width + x, vertical - texture->height,
                             width - corner_width * 2, texture->height,
                             texture_s, 0, 0, 1024, 0);
        corner_width = texture->width;
        texture_s = texture->width;
        texture_s = (texture_s - 1) << 5;
        GfxRect_DrawTextured(right - corner_width, y + texture->height,
                             corner_width, height - texture->height * 2,
                             texture_s, 0, -1024, 0, 0);
        corner_width = texture->width;
        texture_s = texture->width;
        texture_s = (texture_s - 1) << 5;
        GfxRect_DrawTextured(right - corner_width, vertical - texture->height,
                             corner_width, texture->height,
                             texture_s, 0, -1024, 1024, 0);
    }
}

// Fills the panel interior, draws its texture border, then traverses child nodes.
void UiPanelNode_Draw(u8 *node, s32 x, s32 y) {
    s32 fill_value;
    u16 *key_fields;
    s32 same_keys;
    s32 fill_mode;
    s16 fill_y;
    s16 fill_x;
    UiPanelImageKey top_left;
    UiPanelImageKey top_right;
    UiPanelImageKey bottom_left;
    UiPanelImageKey bottom_right;
    u8 first_rgb[3];
    u8 second_rgb[3];
    u16 packed_fill;
    UiPanelTint tint;

    StageContext_GetCurrent();
    key_fields = (u16 *)&top_left;
    key_fields[0] = ((unk_func_8004F350 *)node)->unk_2C;
    key_fields[1] = ((unk_func_8004F350 *)node)->unk_2E;
    key_fields = (u16 *)&top_right;
    key_fields[0] = ((unk_func_8004F350 *)node)->unk_30;
    key_fields[1] = ((unk_func_8004F350 *)node)->unk_32;
    key_fields = (u16 *)&bottom_left;
    key_fields[0] = ((unk_func_8004F350 *)node)->unk_34;
    key_fields[1] = ((unk_func_8004F350 *)node)->unk_36;
    key_fields = (u16 *)&bottom_right;
    key_fields[0] = ((unk_func_8004F350 *)node)->unk_38;
    key_fields[1] = ((unk_func_8004F350 *)node)->unk_3A;
    same_keys = 0;
    if (top_left.packed == top_right.packed && top_left.packed == bottom_left.packed &&
        top_left.packed == bottom_right.packed) {
        same_keys = 1;
    }
    if (((unk_func_8004F350 *)node)->unk_3C.rgba[3] != 0xFF) {
        fill_mode = 0;
    } else {
        ((unk_func_8004F350 *)node)->unk_40.rgba[3] = 0xFF;
        if (((unk_func_8004F350 *)node)->unk_3C.packed != ((unk_func_8004F350 *)node)->unk_40.packed) {
            fill_mode = 1;
        } else {
            fill_mode = 2;
        }
    }
    fill_x = ((unk_func_8004F350 *)node)->unk_24 + x;
    fill_y = ((unk_func_8004F350 *)node)->unk_26 + y;
    if (((unk_func_8004F350 *)node)->unk_00.flags & 2) {
        if (Ui_IsOnScreen((s16)x, (s16)y) != 0 && ((unk_func_8004F350 *)node)->unk_28 > 0 && ((unk_func_8004F350 *)node)->unk_2A > 0) {
            switch (fill_mode) {
            case 0:
                gSPDisplayList(D_800D0510++, D_80094DB8);
                Gfx_FillRectRgba(fill_x, fill_y, ((unk_func_8004F350 *)node)->unk_28, ((unk_func_8004F350 *)node)->unk_2A,
                                 ((unk_func_8004F350 *)node)->unk_3C.rgba[0], ((unk_func_8004F350 *)node)->unk_3C.rgba[1],
                                 ((unk_func_8004F350 *)node)->unk_3C.rgba[2], ((unk_func_8004F350 *)node)->unk_3C.rgba[3]);
                tint = ((unk_func_8004F350 *)node)->unk_44;
                break;
            case 1:
                Color_CopyRGB(first_rgb, ((unk_func_8004F350 *)node)->unk_3C.rgba);
                Color_CopyRGB(second_rgb, ((unk_func_8004F350 *)node)->unk_40.rgba);
                Ui_DrawGradientQuad(fill_x, fill_y, ((unk_func_8004F350 *)node)->unk_28, ((unk_func_8004F350 *)node)->unk_2A, first_rgb, second_rgb);
                tint.packed = 0xFFFFFFFF;
                break;
            case 2:
                Color_PackRGBA5551(&packed_fill, ((unk_func_8004F350 *)node)->unk_3C.rgba);
                gSPDisplayList(D_800D0510++, D_80094DE0);
                {
                    Gfx *color_packet = D_800D0510++;
                    color_packet->words.w0 = _SHIFTL(G_SETFILLCOLOR, 24, 8);
                    fill_value = packed_fill;
                    color_packet->words.w1 = ((u32)fill_value << 16) | fill_value;
                }
                {
                    Gfx *fill_packet = D_800D0510++;
                    // The RDP rectangle ends at the inclusive lower-right pixel.
                    fill_packet->words.w0 =
                        (_SHIFTL(fill_x - (1 - ((unk_func_8004F350 *)node)->unk_28), 14, 10) | _SHIFTL(G_FILLRECT, 24, 8)) |
                        _SHIFTL(fill_y + ((unk_func_8004F350 *)node)->unk_2A - 1, 2, 10),
                    fill_packet->words.w1 = _SHIFTL(fill_x, 14, 10) | _SHIFTL(fill_y, 2, 10);
                }
                tint = ((unk_func_8004F350 *)node)->unk_44;
                break;
            }
            gSPDisplayList(D_800D0510++, D_80097218);
            gDPSetEnvColor(D_800D0510++, tint.channels.r, tint.channels.g, tint.channels.b, tint.channels.a);
            if (!same_keys) {
                Ui_DrawCornerTextureBorder(x, y, ((unk_func_8004F350 *)node)->unk_00.unk_0C, ((unk_func_8004F350 *)node)->unk_00.unk_0E,
                              (TextureRenderHeader *)ResourceManager_GetTexture(((unk_func_8004F350 *)node)->unk_2C, ((unk_func_8004F350 *)node)->unk_2E),
                              (TextureRenderHeader *)ResourceManager_GetTexture(((unk_func_8004F350 *)node)->unk_30, ((unk_func_8004F350 *)node)->unk_32),
                              (TextureRenderHeader *)ResourceManager_GetTexture(((unk_func_8004F350 *)node)->unk_34, ((unk_func_8004F350 *)node)->unk_36),
                              (TextureRenderHeader *)ResourceManager_GetTexture(((unk_func_8004F350 *)node)->unk_38, ((unk_func_8004F350 *)node)->unk_3A));
            } else {
                Ui_DrawMirroredTextureBorder(x, y, ((unk_func_8004F350 *)node)->unk_00.unk_0C, ((unk_func_8004F350 *)node)->unk_00.unk_0E,
                              (TextureRenderHeader *)ResourceManager_GetTexture(((unk_func_8004F350 *)node)->unk_34, ((unk_func_8004F350 *)node)->unk_36));
            }
        }
    }
    D_800971F4 = node;
    UiNode_DrawChildren(node, x, y);
    D_800971F4 = NULL;
}

// Selects the image combiner and render mode, then loads primary and environment colors.
void UiImageNode_SetRenderState(u8 *node) {
    s32 enabled;
    Color_RGBA8 *primary;
    Color_RGBA8 *environment;

    primary = &((unk_func_8004FC50 *)node)->unk_2C;
    environment = &((unk_func_8004FC50 *)node)->unk_30;
    enabled = 1;
    switch (((unk_func_8004FC50 *)node)->unk_28 & 0xF) {
    case 1:
        gSPDisplayList(D_800D0510++, D_80097250);
        gDPSetCombineMode(D_800D0510++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        break;
    case 2:
        gSPDisplayList(D_800D0510++, D_80097250);
        gDPSetCombineLERP(D_800D0510++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0,
                          PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, PRIMITIVE, 0);
        break;
    default:
        enabled = 0;
        break;
    }
    if (enabled) {
        switch (((unk_func_8004FC50 *)node)->unk_28 & 0xF0) {
        default:
            gDPSetRenderMode(D_800D0510++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
            break;
        case 0x10:
            gDPSetRenderMode(D_800D0510++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
            break;
        case 0x20:
            gDPSetRenderMode(D_800D0510++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);
            break;
        }
        gDPSetPrimColor(D_800D0510++, 0, 0, primary->r, primary->g, primary->b, primary->a);
        gDPSetEnvColor(D_800D0510++, environment->r, environment->g, environment->b, environment->a);
    }
}

// Resolves the animated image entry, clips it, and draws at its native dimensions.
// Palette lookup is enabled only for CI images and restored before the default display list.
//@src/4CC20.c
void UiImageNode_DrawUnscaled(u8 *node, s32 x, s32 y) {
    u16 flags;
    s32 image_address;
    s32 entry;
    Gfx *setup_packet;
    Gfx *restore_packet;
    Gfx *footer_packet;
    s32 animated_entry;
    unk_func_80050528 *animation;

    image_address = 0;
    entry = ((unk_func_8004FC50 *)node)->unk_26;
    flags = 0;
    if ((animation = ((unk_func_8004FC50 *)node)->unk_34) != NULL) {
        animated_entry = UiAnimationCursor_Step((u8 *)animation);
        if (animated_entry >= 0) {
            entry = animated_entry;
        } else if (animated_entry == -1) {
            entry = -1;
        }
    }
    if (entry >= 0) {
        image_address = ResourceManager_GetTexture(((unk_func_8004FC50 *)node)->unk_24, entry);
    }
    if (((unk_func_8004FC50 *)node)->unk_00.unk_01 & 1) {
        flags = 1;
    }
    if (((unk_func_8004FC50 *)node)->unk_00.unk_01 & 2) {
        flags |= 2;
    }
    if (((unk_func_8004FC50 *)node)->unk_00.unk_01 & 4) {
        flags |= 0x100;
    }
    if (image_address != 0 && Ui_IsOnScreen((s16)x, (s16)y) != 0) {
        UiImageNode_SetRenderState(node);
        if (((TextureRenderHeader *)image_address)->format == G_IM_FMT_CI) {
            setup_packet = D_800D0510++;
            gDPSetTextureLUT(setup_packet, G_TT_RGBA16);
        }
        Texture_DrawFlipped(x, y, image_address, 0, flags, 0);
        if (((TextureRenderHeader *)image_address)->format == G_IM_FMT_CI) {
            restore_packet = D_800D0510++;
            gDPSetTextureLUT(restore_packet, G_TT_NONE);
        }
        footer_packet = D_800D0510++;
        gSPDisplayList(footer_packet, D_80094F50);
    }
}

// Scales a row-major grid of 16-by-16 RGBA16 tiles to the node dimensions.
// Each tile occupies 512 bytes in the image returned by the current resource pack.
//@src/4CC20.c
void UiImageNode_DrawTiled(u8 *node, s32 x, s32 y) {
    s32 row;
    s32 column;
    s32 draw_x;
    f32 scale;
    f32 rounding;
    f32 vertical_scale;
    s32 image_address;
    s32 tile_width;
    s32 tile_height;
    s32 dsdx;
    f32 unrounded;

    tile_width = ((unk_func_8004FC50 *)node)->unk_2A * 16;
    tile_height = ((unk_func_8004FC50 *)node)->unk_2B * 16;
    if (tile_width > 0 && tile_height > 0) {
        scale = (f32)((unk_func_8004FC50 *)node)->unk_00.unk_0C / tile_width;
        vertical_scale = (f32)((unk_func_8004FC50 *)node)->unk_00.unk_0E / tile_height;
        image_address = ResourceManager_GetCachedTiledImage(((unk_func_8004FC50 *)node)->unk_26);
        rounding = (16.0f * scale) > 0.0f ? 0.5f : -0.5f;
        unrounded = (16.0f * scale);
        tile_width = (s32)(rounding + unrounded);
        rounding = (16.0f * vertical_scale) > 0.0f ? 0.5f : -0.5f;
        unrounded = (16.0f * vertical_scale);
        tile_height = (s32)(rounding + unrounded);
        rounding = (1024.0f / scale) > 0.0f ? 0.5f : -0.5f;
        unrounded = 1024.0f / scale;
        dsdx = (s32)(rounding + unrounded);
        // Carry the inverse vertical texture step through the drawing loop.
        scale = 1024.0f / vertical_scale;
        rounding = scale > 0.0f ? 0.5f : -0.5f;
        gSPDisplayList(D_800D0510++, D_80097278);
        for (row = 0; row < ((unk_func_8004FC50 *)node)->unk_2B; row++) {
            column = 0;
            if (((unk_func_8004FC50 *)node)->unk_2A > 0) {
                draw_x = x;
                do {
                    gDPLoadTextureBlock(D_800D0510++, image_address + (((unk_func_8004FC50 *)node)->unk_2A * row + column) * 512,
                                        G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 16, 0,
                                        G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    GfxRect_DrawTextured((s16)draw_x, (s16)(tile_height * row + y),
                                         (s16)tile_width, (s16)tile_height, 0, 0, (s16)dsdx,
                                         (s16)(s32)(rounding + scale), 0);
                    draw_x += tile_width;
                    column++;
                } while (column < ((unk_func_8004FC50 *)node)->unk_2A);
            }
        }
    }
}

/* Draws an image node, unscaled or tiled, when it is visible, then its children.
 * The node is held in D_800971F8 while it draws. */
void UiImageNode_Draw(u8 *arg0, s32 arg1, s32 arg2) {
    if (((unk_func_8004FC50 *)arg0)->unk_00.flags & 2) {
        if (((unk_func_8004FC50 *)arg0)->unk_29 == 0) {
            UiImageNode_DrawUnscaled(arg0, arg1, arg2);
        } else {
            UiImageNode_DrawTiled(arg0, arg1, arg2);
        }
    }
    D_800971F8 = (s32)arg0;
    UiNode_DrawChildren(arg0, arg1, arg2);
    D_800971F8 = 0;
}

// Loads and aligns resource text, applies font spacing and optional two-color rendering,
// then traverses child nodes through UiNode_DrawChildren.
//@src/47580.c
//@src/4CC20.c
void UiTextNode_Draw(u8 *node, s32 x, s32 y) {
    u16 *archive_key;
    UiPanelTint *secondary_color;
    UiPanelTint *primary_color;
    char buffer[512];
    u16 font_id;
    s32 two_colors;
    s32 draw_x;
    s32 alignment;
    const char *text;
    s32 text_width;

    archive_key = &((unk_func_800501F0 *)node)->unk_30;
    two_colors = 0;
    draw_x = x;
    if (((unk_func_800501F0 *)node)->unk_00.flags & 2) {
        text = Text_FormatString(buffer, 512, archive_key[0], ((unk_func_800501F0 *)node)->unk_32);
        font_id = ((unk_func_800501F0 *)node)->unk_24;
        if (font_id != 0 && text != NULL) {
            text_width = Font_MeasureTextExtent(font_id, 0, text);
            alignment = UiText_GetAlignment(((unk_func_800501F0 *)node)->unk_27);
            switch (alignment) {
                case 0:
                    draw_x = x - text_width / 2;
                    break;
                case 1:
                    draw_x = x - text_width;
                    break;
            }
            if (Ui_IsOnScreen((s16)draw_x, (s16)y) != 0) {
                Font_ResetDrawState();
                secondary_color = &((unk_func_800501F0 *)node)->unk_2C;
                Font_SetActive(((unk_func_800501F0 *)node)->unk_24, 0);
                Font_SetLineHeight(((unk_func_800501F0 *)node)->unk_26);
                primary_color = &((unk_func_800501F0 *)node)->unk_28;
                Font_SetEnvColor(primary_color->rgba[0], primary_color->rgba[1], primary_color->rgba[2], primary_color->rgba[3]);
                if (((unk_func_800501F0 *)node)->unk_28.packed != secondary_color->packed) {
                    two_colors = 1;
                    Font_EnableTwoCycleTexturing();
                    Font_SetPrimColor(secondary_color->rgba[0], secondary_color->rgba[1],
                                      secondary_color->rgba[2], secondary_color->rgba[3]);
                }
                Font_Printf(draw_x, y, text);
                if (two_colors) {
                    Font_DisableTwoCycleTexturing();
                }
                Font_EndDraw();
            }
        }
    }
    D_800971FC = node;
    UiNode_DrawChildren(node, x, y);
    D_800971FC = NULL;
}

// Draws the tree arg0 if it is active.
void UiTree_Draw(u8 *arg0) {
    if (arg0 != NULL && (((Node_8004ECD4 *)arg0)->flags & 1)) {
        D_80128120 = 0;
        ((unk_func_8004EC00 *)D_80128128)[0].unk_00 = 0;
        ((unk_func_8004EC00 *)D_80128128)[0].unk_02 = 0;
        D_800971F0 = (s32)arg0;
        if (((Node_8004ECD4 *)arg0)->callback != NULL) {
            ((Node_8004ECD4 *)arg0)->callback(1, arg0);
        }
        func_8004EE04(arg0, 0, 0);
        D_800971F0 = 0;
    }
}

void *func_80050428(arg0, arg1)
TreeNode_80050428 *arg0;
s32 arg1;
{
    TreeNode_80050428 *first;
    TreeNode_80050428 *node;
    void *result;
    result = NULL;
    first = arg0->children;
    if (arg1 == arg0->id) {
        result = arg0;
    } else {
        node = first;
        if (first != NULL) {
            do {
                result = func_80050428(node, arg1);
                if (result != NULL) break;
                node = node->next;
            } while (node != first);
        }
    }
    return result;
}

/* Returns the node in the tree whose four-character id (such as 'MSG0') equals
 * `id`, or NULL. */
void *UiTree_FindNode(TreeNode_80050428 *arg0, s32 arg1) {
    return func_80050428(arg0, arg1);
}

/* Writes the screen origin of the node being drawn, or (0, 0) when no tree is
 * being drawn. Node callbacks use it to draw at the node's position. */
void UiTree_GetDrawOrigin(s16 *arg0) {
    if (D_800971F0 != 0) {
        arg0[0] = ((unk_func_8004EC00 *)D_80128128)[D_80128120].unk_00;
        arg0[1] = ((unk_func_8004EC00 *)D_80128128)[D_80128120].unk_02;
        return;
    }
    arg0[0] = 0;
    arg0[1] = 0;
}

/* Returns the alignment from the low four bits of a text node's alignment byte. */
u8 UiText_GetAlignment(u8 arg0) {
    return arg0 & 0xF;
}

/*
 * Initializes the struct at arg0: unk_00 = 0, unk_04 = 1, unk_08 = NULL.
 * Called by UiImageNode_SetAnimationCursor (same file).
 */
void func_80050528(u8 *arg0) {
    ((unk_func_80050528 *)arg0)->unk_00 = 0;
    ((unk_func_80050528 *)arg0)->unk_04 = 1;
    ((unk_func_80050528 *)arg0)->unk_08 = NULL;
}

/* Resets an animation cursor and attaches it to an image node. */
void UiImageNode_SetAnimationCursor(void *arg0, u8 *arg1) {
    if (arg0 != NULL) {
        func_80050528(arg1);
        ((unk_func_8004FC50 *)arg0)->unk_34 = (unk_func_80050528 *)arg1;
    }
}

/* Starts the image node's animation cursor on `animation` from its first entry. */
void UiImageNode_PlayAnimation(u8 *arg0, s32 arg1) {
    if (arg0 != NULL) {
        unk_func_80050528 *value = ((unk_func_8004FC50 *)arg0)->unk_34;
        if (value != NULL) {
            value->unk_00 = -1;
            value->unk_02 = 0;
            value->unk_08 = (unk_func_800505AC *)arg1;
        }
    }
}

// Advances the entry index at duration boundaries and returns the next frame counter.
// The header stores flags, an entry count, and a 32-bit address of four-byte entries.
// UiAnimationCursor_Step stores the returned counter and reads the selected entry value.
s32 UiAnimationCursor_NextFrame(u8 *cursor) {
    unk_func_800505AC *animation_data;
    unk_func_800505AC_entry *entry;
    s16 next_frame;

    next_frame = ((unk_func_80050528 *)cursor)->unk_00 + 1;
    animation_data = ((unk_func_80050528 *)cursor)->unk_08;
    entry = &animation_data->unk_04[((unk_func_80050528 *)cursor)->unk_02];
    if (next_frame >= entry->unk_00) {
        if (animation_data->unk_00 & 1) {
            ((unk_func_80050528 *)cursor)->unk_02 = ((unk_func_80050528 *)cursor)->unk_02 + 1;
            next_frame = 0;
            if (((unk_func_80050528 *)cursor)->unk_02 >= ((unk_func_80050528 *)cursor)->unk_08->unk_02) {
                ((unk_func_80050528 *)cursor)->unk_02--;
                next_frame = ((unk_func_80050528 *)cursor)->unk_00;
            }
        } else {
            ((unk_func_80050528 *)cursor)->unk_02 = ((unk_func_80050528 *)cursor)->unk_02 + 1;
            next_frame = 0;
            if (((unk_func_80050528 *)cursor)->unk_02 >= animation_data->unk_02) {
                ((unk_func_80050528 *)cursor)->unk_02 = 0;
            }
        }
    }
    return next_frame;
}

// Updates an enabled cursor and returns its entry value, or -2 when no animation is active.
s32 UiAnimationCursor_Step(u8 *cursor) {
    s32 result = -2;

    if (((unk_func_80050528 *)cursor)->unk_04 & 1) {
        if (((unk_func_80050528 *)cursor)->unk_08 != NULL) {
            ((unk_func_80050528 *)cursor)->unk_00 = UiAnimationCursor_NextFrame(cursor);
            result = ((unk_func_80050528 *)cursor)->unk_08->unk_04[((unk_func_80050528 *)cursor)->unk_02].unk_02;
        }
    }
    return result;
}

/* Returns 1 when image node `arg0`'s animation cursor is on the last entry of its animation and on that entry's final frame, otherwise 0.
 * Area select (Maiko's face, AreaSelect_MaikoFaceAnimNodeCb) and the Transfer Pak error screen check it. */
s32 UiImageNode_IsAnimationOnLastFrame(u8 *arg0) {
    s32 result = 0;
    unk_func_80050528 *value;
    unk_func_800505AC *sub;
    value = ((unk_func_8004FC50 *)arg0)->unk_34;
    if (value != NULL) {
        sub = value->unk_08;
        if (sub != NULL) {
            if (value->unk_02 + 1 == sub->unk_02) {
                if (sub->unk_04[value->unk_02].unk_00 == *(s16 *)value + 1) result = 1;
            }
        }
    }
    return result;
}

extern void Sched_InitClientQueue();
extern void Sched_AddClient();
void GbTower_AudioThread(s32 arg0) {
    CallbackThread_80050700 callback = (CallbackThread_80050700)Util_ConvertAddrToVirtAddr(D_815097B0);
    __osSetFpcCsr(0x01000C01);
    Sched_InitClientQueue(D_801281B4, 0, 1);
    Sched_AddClient(D_801281B4);
loop:
    Sched_WaitClientQueue(D_801281B4);
    if (((unk_D_800CD020 *)D_800CD020)->unk_A38 >= 0x15) {
        goto loop;
    }
    callback(D_801281B4);
    goto loop;
}

void GbTower_EmuThread(s32 arg0) {
    CallbackThread_800507B8 callback1 = (CallbackThread_800507B8)Util_ConvertAddrToVirtAddr(D_81509440);
    CallbackThread_800507B8 callback2 = (CallbackThread_800507B8)Util_ConvertAddrToVirtAddr(D_81509674);
    __osSetFpcCsr(0x01000C01);
    Sched_InitClientQueue(D_801281B0, 0, 1);
    Sched_AddClient(D_801281B0);
    callback1(D_801281B0);
    osStartThread((OSThread *)D_801281B4);
loop:
    Sched_WaitClientQueue(D_801281B0);
    if (((unk_D_800CD020 *)D_800CD020)->unk_A38 >= 0x15) {
        goto loop;
    }
    callback2(D_801281B0);
    goto loop;
}


extern u8 *Icon_LoadForPokemon(u8 *, s32, u8 *);
extern void func_8004C398(void);
// Builds six 40-by-40 RGBA16 party-icon slots for the GB Tower state at +0x2204.
// Deck_ReadEntries supplies the party records; Icon_LoadForPokemon renders each icon.
//@src/615D0.c
//@src/4CC20.c
u8 *GbTower_LoadPartyIcons(void) {
    u8 *result;
    u8 *allocated;
    s32 port;
    u8 party[6][88];
    u8 *handle;
    s32 count;
    s32 i;
    u8 *cursor;

    allocated = (u8 *)main_pool_alloc(19200, 0);
    result = NULL;
    if (allocated != NULL) {
        port = GbSave_GetActivePort();
        _bzero(allocated, 19200);
        if (port != -1) {
            main_pool_push_state(0x6769636E);
            if (GbSave_LoadMainSaveBuffer(port) != 0) {
                handle = Deck_Open(32, port, 0, 0);
                count = Deck_ReadEntries(party[0], 6, handle);
                Deck_Close(handle);
                ResourceManager_Init(8);
                cursor = allocated;
                for (i = 0; i < count; i++) {
                    Icon_LoadForPokemon(cursor, 0, party[i]);
                    cursor += 3200;
                }
                func_8004C398();
                result = allocated;
            }
            main_pool_pop_state(0x6769636E);
        }
    }
    return result;
}

extern void Fragment_Load(s32, void *, void *);

// Same code as Pokemon Stadium's GbTower_Start (src/gb_tower_audio.c): allocates the
// emulator state (D_801281B0) and audio thread (D_801281B4), loads the fragment at
// 0x81500000, and starts both threads. GS takes both fonts from the archive returned
// by Font_OpenArchive, stores GbTower_LoadPartyIcons's result at 0x2204, and keeps the poll mask
// in D_801281B8.
void GbTower_Start(void *arg0) {
    s32 archive;

    main_pool_push_state(0x4742454D);
    D_801281B0 = main_pool_alloc(0x2210, 0);
    D_801281B4 = main_pool_alloc(0x21E0, 0);
    Fragment_Load((((u32)D_81500000 & 0x0FF00000) >> 20) - 0x10, D_15877A0, D_15B9B60);
    archive = Font_OpenArchive();
    ((unk_D_801281B0 *)D_801281B0)->unk_21FC = Font_GetFontAsset(archive, 1);
    ((unk_D_801281B0 *)D_801281B0)->unk_2200 = Font_GetFontAsset(archive, 2);
    ((unk_D_801281B0 *)D_801281B0)->unk_2204 = GbTower_LoadPartyIcons();
    ((unk_D_801281B0 *)D_801281B0)->unk_2208 = *(Copy8_80050994 *)arg0;
    osCreateMesgQueue(&((unk_D_801281B0 *)D_801281B0)->unk_21E4, ((unk_D_801281B0 *)D_801281B0)->unk_21E0, 1);
    osCreateThread((OSThread *)D_801281B4, 10, GbTower_AudioThread, NULL, (u8 *)D_801281B4 + 0x21E0, 17);
    osCreateThread((OSThread *)D_801281B0, 8, GbTower_EmuThread, NULL, (u8 *)D_801281B0 + 0x21E0, 15);
    D_801281B8 = GbTower_SetPollMask(0);
    osStartThread((OSThread *)D_801281B0);
}


void *GbTower_RecvExitMesg(void) {
    void *sp1C;

    osRecvMesg(&((unk_D_801281B0 *)D_801281B0)->unk_21E4, &sp1C, 1);
    return sp1C;
}

extern void Sched_RemoveClient();
/* Stops the GB Tower emulator: restores the caller's state and poll mask,
 * blanks the screen, destroys both threads and frees their memory.
 * pj64 (Dec 20 hunt on a382167): hit exiting GB Tower back to White City, called from Game_State04_GbTower+0x17C. */
void GbTower_Stop(void *arg0) {
    *(Copy8_80050994 *)arg0 = ((unk_D_801281B0 *)D_801281B0)->unk_2208;
    GbTower_SetPollMask(D_801281B8);
    osViBlack(1);
    Display_ApplyPendingVideoMode();
    Sched_RemoveClient(D_801281B0);
    Sched_RemoveClient(D_801281B4);
    osDestroyThread((OSThread *)D_801281B0);
    osDestroyThread((OSThread *)D_801281B4);
    main_pool_pop_state(0x4742454D);
}
