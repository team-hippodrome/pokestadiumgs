#include "global.h"
#include "fragment23.h"
#include "44E70.h"
#include "4F800.h"
#include "78D0.h"
#include "7A50.h"
#include "4CC20.h"
#include "8470.h"
#include "47580.h"
#include "3280.h"
#include "3A00.h"
#include "4EE50.h"
#include "4420.h"

/* mkdraft:func_82A00020 begin */

void func_82A00020(void)
{
    struct unk_D_82A019C8
    {
        s16 unk_00;
        s16 unk_02;
        s16 unk_04;
        s16 unk_06;
        s16 unk_08;
        s16 unk_0A;
        u8 unk_0C[4];
    };

    struct unk_D_82A019C8 *node;
    s32 index;
    s16 angle;
    s16 *pa;
    s32 count;
    u8 *p90;
    u32 *pb;

    pa = &D_82A018A8;
    p90 = D_82A01990;
    pb = &D_82A018B0;

    for (node = (struct unk_D_82A019C8 *)sControllerNodes, angle = *pa, index = 0, count = 4; index != count; index++, node++)
    {
        s32 sin_index = ((u16)angle) >> 4;

        if (index != *(s32 *)p90)
        {
            node->unk_08 = 0;
            node->unk_00 += 0x400;
            node->unk_0A = (s16)(D_80087E50[((u16)node->unk_00) >> 4] * 10.0f);
        }
        else
        {
            node->unk_00 += 0x200;
            node->unk_08 = (s16)(D_80087E50[sin_index] * 10.0f);
            node->unk_0A = (s16)(D_80087E50[((u16)node->unk_00) >> 4] * 10.0f);
        }
    }

    (*pb)++;

    if (!(*pb % 60))
    {
        s16 rnd = (guRandom() % 513) + 512;

        angle = *pa, D_82A018AC = rnd;
    }

    angle += D_82A018AC;
    D_82A018A8 = angle;
}
/* mkdraft:func_82A00020 end */

s32 func_82A00178(s32 arg0, u8 *arg1) {
    if ((arg0 != 0) && (arg0 == 1) && (UiImageNode_IsAnimationOnLastFrame(arg1) != 0)) {
        UiImageNode_PlayAnimation(arg1, sEyeAnimations[guRandom() & 3]);
    }
    return 0;
}

extern void *Gfx_AllocDisplayList(s32);
extern Mtx D_80094890;

// Draws a textured band from (x0, y0) to (x1, y1) in an orthographic screen projection: a quad
// whose top edge spans x0 - 3 .. x0 + 4 at row y0 and bottom edge x1 - 3 .. x1 + 4 at row y1
// (texture s 0..224, t 2048..0), white vertices, decal RGBA combine and translucent surface
// mode, textured with the image ResourceManager_GetTexture(14, 1) returns. The projection setup and vertex
// order follow func_88100C80's gradient quad.
//@src/fragments/30/fragment30_16D4F0.c
// Old-style definition: func_82A005D8 passes y0 as an unconverted int (no sign extension of
// y + 8), and the callee reads the halfword back from its home slot.
void func_82A001DC(x0, y0, x1, y1)
    s32 x0;
    s16 y0;
    s32 x1;
    s16 y1;
{
    s32 temp; // FAKE: holds the screen dimensions pointer, then y0; diff score 28 without it (separate locals).
    Vtx *vertices;
    Mtx *matrix;
    s32 viewport; // FAKE: Vp * reused for y1; diff score 8 without it (a separate y1 local).

    temp = GfxImage_GetCurrent();
    vertices = Gfx_AllocDisplayList(sizeof(Vtx) * 4);
    matrix = Gfx_AllocDisplayList(sizeof(Mtx) * 1);
    viewport = (s32)Gfx_AllocDisplayList(sizeof(Vp) * 1);

    Gfx_SetViewportDimensions((Vp *)viewport, ((s16 *)temp)[2], ((s16 *)temp)[3]);

    gSPViewport(D_800D0510++, (u32)viewport & 0x1FFFFFFF);

    guOrtho(matrix, 0.5f, (u16)((s16 *)temp)[2] - 0.5f, (u16)((s16 *)temp)[3] - 0.5f, 0.5f, -2.0f, 2.0f,
            1.0f);
    temp = y0;
    Gfx_SetVertexAttributes(&vertices[0], x0 - 3, temp, -1, 0, 2048, 0xFF, 0xFF, 0xFF, 0xFF);
    viewport = y1;
    Gfx_SetVertexAttributes(&vertices[1], x1 - 3, viewport, -1, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    Gfx_SetVertexAttributes(&vertices[2], x0 + 4, temp, -1, 224, 2048, 0xFF, 0xFF, 0xFF, 0xFF);
    Gfx_SetVertexAttributes(&vertices[3], x1 + 4, viewport, -1, 224, 0, 0xFF, 0xFF, 0xFF, 0xFF);

    gDPPipeSync(D_800D0510++);
    gDPSetCycleType(D_800D0510++, G_CYC_1CYCLE);
    gSPClearGeometryMode(D_800D0510++, G_ZBUFFER | G_LIGHTING);
    gDPSetCombineMode(D_800D0510++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(D_800D0510++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gSPTexture(D_800D0510++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gSPPerspNormalize(D_800D0510++, 0xFFFF);
    gSPMatrix(D_800D0510++, (u32)matrix & 0x1FFFFFFF, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(D_800D0510++, (u32)&D_80094890 & 0x1FFFFFFF, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    Texture_LoadBlock((u8 *)ResourceManager_GetTexture(14, 1));
    gSPVertex(D_800D0510++, (u32)vertices & 0x1FFFFFFF, 4, 0);
    gSP2Triangles(D_800D0510++, 0, 2, 3, 0, 0, 3, 1, 0);
}

// One 0x10-byte record per D_82A01990 slot in sControllerNodes.

// Widget callback for slot arg1+0x20. Mode 0 saves the widget position into the slot's
// sControllerNodes record (angle = slot << 14). Mode 1 moves the widget to the record position plus
// its offset when the slot's D_82A01A0A byte is set, draws a band from it to the slot's
// D_82A01990 point, and for the selected slot (D_82A01990 word 0) centers the 0x74 image on
// it in D_82A01998/D_82A0199A; otherwise it clears flag 0x2 at arg1+2.
s32 func_82A005D8(s32 arg0, u8 *arg1) {
    s32 pad0; // FAKE: with pad below, gives the 0x40 frame and slot spill at sp+0x38.
    s32 slot = *(s32 *)(arg1 + 0x20);
    s32 pad[3]; // FAKE
    Node_82A005D8 *node;
    u16 *widgetImage;
    u16 *cursorImage;
    s32 offset;

    node = &((Node_82A005D8 *)sControllerNodes)[slot];
    switch (arg0) {
        case 0:
            node->angle = slot << 14;
            node->x = *(s16 *)(arg1 + 8);
            node->y = *(s16 *)(arg1 + 0xA);
            break;
        case 1:
            if (D_82A01A0A[slot * 4] != 0) {
                *(s16 *)(arg1 + 8) = node->x + node->dx;
                *(s16 *)(arg1 + 0xA) = node->y + node->dy;
                offset = (slot >= 2) ? 0x24 : 0x42;
                func_82A001DC(*(s16 *)(arg1 + 8) + offset, *(s16 *)(arg1 + 0xA) + 8,
                              *(s16 *)(D_82A01990 + slot * 4 + 0xC), *(s16 *)(D_82A01990 + slot * 4 + 0xE));
                if (slot == *(s32 *)D_82A01990) {
                    widgetImage = (u16 *)ResourceManager_GetTexture(*(u16 *)(arg1 + 0x24), *(u16 *)(arg1 + 0x26));
                    cursorImage = (u16 *)ResourceManager_GetTexture(0x74, 0);
                    D_82A01998 = *(s16 *)(arg1 + 8) + widgetImage[0] / 2 - (cursorImage[0] * 2) / 2;
                    D_82A0199A = *(s16 *)(arg1 + 0xA) + widgetImage[1] / 2 - cursorImage[1] / 2;
                }
            } else {
                *(u16 *)(arg1 + 2) &= 0xFFFD;
            }
            break;
    }
    return 0;
}

s32 func_82A00784(s32 arg0, u8 *arg1) { if (arg0 == 0) { (*(u16 *)((u8 *)arg1 + 2)) &= 0xFFFD; } return 0; }

s32 func_82A007A0(s32 arg0, u8 *arg1) {
    void *entry;
    s32 idx;
    s32 i;
    u8 *p;

    idx = *(s32 *)(arg1 + 0x20);
    switch (arg0) {
    case 0:
        break;
    case 1:
        p = D_82A01990;
        if (D_82A01A0A[idx * 4] != 0) {
            entry = p + idx * 4;
            UiTree_GetDrawOrigin((s16 *)((u8 *)entry + 0xC));
            *(s16 *)((u8 *)entry + 0xC) += *(s16 *)(arg1 + 8) + 9;
            *(s16 *)((u8 *)entry + 0xE) += *(s16 *)(arg1 + 0xA) + 14;
        } else {
            *(u16 *)(arg1 + 2) &= ~2;
        }
        break;
    }
    return 0;
}

s32 func_82A0083C(s32 arg0, void *arg1) {
    s32 index;
    u8 *entry;
    index = *(s32 *)((u8 *)arg1 + 0x20);
    switch (arg0) {
    case 0:
        break;
    case 1:
        if (D_82A01A0A[index * 4] != 0) {
            entry = sControllerNodes + index * 0x10;
            *(s16 *)((u8 *)arg1 + 8) = *(s16 *)(entry + 8) + *(s16 *)(entry + 4);
        } else {
            *(u16 *)((u8 *)arg1 + 2) &= 0xFFFD;
        }
        break;
    }
    return 0;
}

// Widget callback. Mode 0 saves the position at +0x8 and stores
// Font_GetHeight(+0x24) + D_82A018B4 at +0x26. Mode 1 sets flag 2 while
// D_82A01994 is positive: it formats the text for +0x30 and D_82A01994 - 1, then
// restores x and offsets y by half of (+0x26 * text width - D_82A018B4).
// Otherwise it clears flag 2.
s32 func_82A0089C(s32 arg0, u8 *arg1) {
    /* Saved text position at 0x82A01A24 (pinned .data in datamig_bss.ld). */
    static Vec2s sTextOrigin = { 0 };
    u32 width;
    s32 diff;
    s32 pad0;
    u8 buffer[0x200];
    s32 pad1;

    switch (arg0) {
        case 0:
            sTextOrigin.x = *(s16 *)(arg1 + 8);
            sTextOrigin.y = *(s16 *)(arg1 + 0xA);
            *(s8 *)(arg1 + 0x26) = Font_GetHeight(*(u16 *)(arg1 + 0x24)) + D_82A018B4;
            break;
        case 1:
            if (D_82A01994 > 0) {
                *(u16 *)(arg1 + 2) |= 2;
                // FAKE: D_82A01994 read through D_82A01990 so IDO reloads its address.
                *(u16 *)(arg1 + 0x32) = *(s32 *)(D_82A01990 + 4) - 1;
                Text_FormatString(buffer, 0x200, *(u16 *)(arg1 + 0x30), *(u16 *)(arg1 + 0x32));
                width = Text_CountLines(buffer);
                diff = *(s8 *)(arg1 + 0x26) * width - D_82A018B4;
                *(s16 *)(arg1 + 8) = sTextOrigin.x;
                *(s16 *)(arg1 + 0xA) = sTextOrigin.y - diff / 2;
            } else {
                *(u16 *)(arg1 + 2) &= ~2;
            }
            break;
    }
    return 0;
}

s32 func_82A009A0(s32 arg0) {
    s32 var_v1;

    var_v1 = US_JP(5, 2);
    switch (arg0) {
        case 1:
            var_v1 = US_JP(11, 5);
            break;
        case 2:
            var_v1 = US_JP(7, 3);
            break;
        case 3:
            var_v1 = US_JP(1, 0);
            break;
        case 4:
            var_v1 = US_JP(15, 7);
            break;
        case 5:
            var_v1 = US_JP(9, 4);
            break;
        case 6:
            var_v1 = US_JP(13, 6);
            break;
        case 7:
            var_v1 = US_JP(3, 1);
            break;
    }

    return var_v1;
}

#ifndef VERSION_JP
s32 func_82A00A04(s32 arg0, s32 arg1) {
    s32 var_v1;

    var_v1 = 4;
    switch (arg0) {
        case 1:
            var_v1 = 10;
            break;
        case 2:
            var_v1 = 6;
            break;
        case 3:
            var_v1 = 0;
            break;
        case 4:
            var_v1 = 14;
            break;
        case 5:
            var_v1 = 8;
            break;
        case 6:
            var_v1 = 12;
            break;
        case 7:
            var_v1 = 2;
            break;
    }

    if (arg1 != 0) {
        var_v1 = func_82A009A0(arg0);
    }

    return var_v1;
}
#endif

s32 func_82A00A90(void *arg0) {
    s32 var_v1;

    var_v1 = 1;
    if (((*(u8 *)((u8 *)(arg0) + (1))) == 0) && ((*(u8 *)((u8 *)(arg0) + (0))) != 2)) {
        var_v1 = 0;
    }
    return var_v1;
}

/* mkdraft:func_82A00ABC begin */

s32 func_82A00ABC(s32 arg0, u8 *arg1) {
    s32 var_a1;
    s32 index;
    s16 dx;
    s16 dy;
    u8 *entry;

    index = *(s32 *)(arg1 + 0x20);
#ifndef VERSION_JP
    if (index < 2) {
        var_a1 = 1;
    } else {
        var_a1 = 0;
    }
#endif
    switch (arg0) {
        case 0:
#ifdef VERSION_JP
            *(s16 *)(arg1 + 0x26) = func_82A009A0(*(&D_82A01A09 + index * 4));
#else
            *(s16 *)(arg1 + 0x26) = func_82A00A04(*(&D_82A01A09 + index * 4), var_a1);
#endif
            entry = sControllerNodes + index * 0x10;
            // FAKE: dead test that splits the case-0 block; IDO then schedules the
            // case-1 index*4 shift into the beq delay slot. Diff score 160 without it.
            if (!entry) {
            }
            *(s16 *)(entry + 0xC) = *(s16 *)(arg1 + 8);
            *(s16 *)(entry + 0xE) = *(s16 *)(arg1 + 0xA);
            break;
        case 1:
            if (func_82A00A90(&D_82A01A08 + index * 4) != 0) {
                *(u16 *)(arg1 + 2) |= 2;
                entry = sControllerNodes + index * 0x10;
                dx = *(s16 *)(entry + 0xC) - *(s16 *)(entry + 4);
                dy = *(s16 *)(entry + 0xE) - *(s16 *)(entry + 6);
                *(s16 *)(arg1 + 8) = *(s16 *)(entry + 8) + *(s16 *)(entry + 4) + dx;
                *(s16 *)(arg1 + 0xA) = *(s16 *)(entry + 0xA) + *(s16 *)(entry + 6) + dy;
            } else {
                *(u16 *)(arg1 + 2) &= 0xFFFD;
            }
            break;
    }
    return 0;
}
/* mkdraft:func_82A00ABC end */

s32 func_800060E8();
s8 func_8005D8CC(s32);
s8 func_8005D92C(s32);

void func_82A00BF4(void)
{
  s32 temp_s3;
  s32 temp_t8;
  s32 var_s0;
  s8 *temp_s2;
  s8 *var_s1;
  s8 temp_v0;
  temp_s3 = func_800060E8() & 0xFF;
  var_s1 = &D_82A01A08;
  var_s0 = 0;
  do
  {
    temp_s2 = var_s1;
    *((s8 *) (((u8 *) var_s1) + 0)) = func_8005D8CC(var_s0);
    temp_v0 = func_8005D92C(var_s0);
    temp_t8 = 1 << var_s0;
    temp_t8 = (temp_s3 & temp_t8) & 0xFFFFFFFFFFFFFFFFu;
    var_s0 += 1;
    var_s1 += 4;
    *((s8 *) (((u8 *) temp_s2) + 1)) = temp_v0;
    *((s8 *) (((u8 *) temp_s2) + 2)) = (s8) (temp_t8 != 0);
  }
  while (var_s0 != 4);
}
extern s32 UiScript_Load(s32);
extern void UiScript_LoadResources(s32, s32 *);
extern void UiNode_SetCallback(void *, void *, s32);

// Loads the three scene models and binds their node callbacks. The setup state is a
// static of this function at 0x82A01990 (pinned in datamig_bss.ld); the other
// functions in this file reach the same words through D_82A01990..D_82A019C0.
void func_82A00C84(s32 arg0, s32 arg1) {
    s32 size;
    void *pool;
    void *node;
    s32 i;
    static Unk82A01990 sState;

    func_82A00BF4();
    sState.sel = arg0;
    sState.count = arg1;
    sState.cursorX = -1;
    sState.cursorY = -1;
    if ((sState.modelA = UiScript_Load(0x24)) != 0) {
        UiScript_LoadResources(sState.modelA, 0);
    }
    if ((sState.modelB = UiScript_Load(0xD)) != 0) {
        UiScript_LoadResources(sState.modelB, 0);
    }
    if ((sState.modelC = UiScript_Load(0x14)) != 0) {
        UiScript_LoadResources(sState.modelC, 0);
    }
    size = main_pool_get_available();
    pool = MainPool_AllocState(size, 0);
    sState.sceneA = UiScript_Build(pool, sState.modelA);
    sState.sceneB = UiScript_Build(pool, sState.modelB);
    sState.sceneC = UiScript_Build(pool, sState.modelC);
    MainPool_FinalizeAllocation(pool);
    UiNode_SetCallback(UiTree_FindNode(sState.sceneA, 0x4D534730), func_82A0089C, 0); // 'MSG0'
    node = UiTree_FindNode(sState.sceneB, 0x45594553); // 'EYES'
    UiNode_SetCallback(node, func_82A00178, 0);
    UiImageNode_SetAnimationCursor(node, D_82A01A18);
    UiImageNode_PlayAnimation((u8 *)node, sEyeAnimations[0]);
    for (i = 0; i < 4; i++) {
        UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x504C4731 + i), func_82A007A0, i); // 'PLG1'
        UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x434E5431 + i), func_82A005D8, i); // 'CNT1'
        UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x53445731 + i), func_82A0083C, i); // 'SDW1'
        UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x47425531 + i), func_82A00ABC, i); // 'GBU1'
    }
    UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x57494E30), func_82A00784, 0); // 'WIN0'
    UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x4D534730), func_82A00784, 0); // 'MSG0'
    UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x57494E31), func_82A00784, 0); // 'WIN1'
    UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x4D534731), func_82A00784, 0); // 'MSG1'
    UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x4142544E), func_82A00784, 0); // 'ABTN'
    for (i = 0; i < 4; i++) {
        UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x47424431 + i), func_82A00784, 0); // 'GBD1'
        UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x4E414D30 + i), func_82A00784, 0); // 'NAM0'
        UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x49443030 + i), func_82A00784, 0); // 'ID00'
        UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x45525230 + i), func_82A00784, 0); // 'ERR0'
        UiNode_SetCallback(UiTree_FindNode(sState.sceneC, 0x57415030 + i), func_82A00784, 0); // 'WAP0'
    }
}

extern void Gfx_LoadTextureBlock(u8 *, u8, u8, u16, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_80044270(s16, s16, s16, s16, s32, s32, s32, s32, s32);

// Same code as fragment24's func_82B07C88 with resource 115 and display list
// D_82A018B8; GS sets no render mode or environment color.
//@src/fragments/24/fragment24_150C10.c
void func_82A01098(void) {
    s32 y;
    s32 row_y;
    u8 *texture;
    s32 offset;
    s32 row;

    texture = (u8 *)ResourceManager_GetTexture(115, 0);
    gSPDisplayList(D_800D0510++, D_82A018B8);
    row = 0;
    row_y = 0;
    do {
        Gfx_LoadTextureBlock((*(u16 *)texture << 5) * row + Texture_GetData(texture), texture[4], texture[5],
                      *(u16 *)texture, 32, 1, 0, 0, 2, 7, 0, 0, 0);
        offset = 0;
        y = row_y;
        do {
            if (y < 480) {
                func_80044270(0, y, 640, 32, 0, 0, 1024, 1024, 0);
            }
            offset += 128;
            y += 128;
        } while (offset != 512);
        row++;
        row_y += 32;
    } while (row != 4);
}

void func_82A011E4(s32 arg0, s16 arg1, s32 arg2) {
#define PASTE(x, y) x##y
#define func_82A011E4(a, b, c, d) func_82A011E4(PASTE(P_, a), PASTE(Q_, b), c)
#define P_s16 s32
#define P_D_82A01998 D_82A01998
#define Q_s16 s16
#define Q_D_82A0199A D_82A0199A

    u8 *resource;
    u8 *from;
    u8 *to;
    s32 elapsed;
    s32 time;
    s32 duration;
    u8 *red;
    u8 *green;
    u8 *blue;
    u8 *alpha;

    resource = (u8 *)ResourceManager_GetTexture(0x74, 0);
    alpha = (u8 *)&D_82A01900;
    if (resource != NULL) {
        if (arg2 != 0) {
            Texture_LoadBlock(resource);
            (*(u32 *)alpha)++;
        }
        elapsed = *(u32 *)alpha % 45;
        if (elapsed < 30) {
            time = elapsed;
            duration = 30;
            from = D_82A01904;
            to = D_82A0190C;
        } else {
            time = elapsed - 30;
            duration = 15;
            from = D_82A0190C;
            to = D_82A01904;
        }
        elapsed = arg1;
        red = (u8 *)(from[0] + ((to[0] - from[0]) * time) / duration);
        green = (u8 *)(from[1] + ((to[1] - from[1]) * time) / duration);
        blue = (u8 *)(from[2] + ((to[2] - from[2]) * time) / duration);
        gDPSetPrimColor(D_800D0510++, 0, 0, (s32)red, (s32)green, (s32)blue, 255);
        red = (u8 *)(from[4] + ((to[4] - from[4]) * time) / duration);
        green = (u8 *)(from[5] + ((to[5] - from[5]) * time) / duration);
        blue = (u8 *)(from[6] + ((to[6] - from[6]) * time) / duration);
        alpha = (u8 *)(from[7] + ((to[7] - from[7]) * time) / duration);
        gDPSetEnvColor(D_800D0510++, (s32)red, (s32)green, (s32)blue, (s32)alpha);
        GfxRect_DrawTextured(arg0, elapsed, *(s16 *)(resource + 0), *(s16 *)(resource + 2), 0, 0, 1024, 1024, 0);
        GfxRect_DrawTextured((s16)(*(u16 *)(resource + 0) + arg0), elapsed, *(u16 *)(resource + 0),
                             *(s16 *)(resource + 2), (*(u16 *)(resource + 0) - 1) << 5, 0, -1024, 1024, 0);
    }
}

extern void func_82A011E4(s16, s16, s32, Gfx **);
void func_82A015C0(void) {
    BgStage_DrawFrame();
    func_82A01098();
    UiTree_Draw(D_82A019C0);
    UiTree_Draw(D_82A019B8);
    UiTree_Draw(D_82A019BC);
    gSPDisplayList(D_800D0510++, D_80094E38);
    func_82A011E4(D_82A01998, D_82A0199A, 1, &D_800D0510);
    BgStage_AdvanceFrame();
}

s32 func_82A01654(s32 arg0) {
    s32 var_v1;
    s32 sp1C;
    var_v1 = arg0;
    switch (arg0) {
    case 0:
        sp1C = var_v1;
        if (StageContext_GetFadeMode() == 0) {
            var_v1 = 1;
        }
        break;
    case 1:
        break;
    case 2:
        sp1C = var_v1;
        if (StageContext_GetFadeMode() == 1) {
            var_v1 = 3;
        }
        break;
    }
    return var_v1;
}

s32 func_82A01654(s32);

void func_82A016C4(void) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(5);
    do {
        func_82A00020();
        func_82A015C0();
        temp_v0 = func_82A01654(var_s0);
        var_s0 = temp_v0;
    } while (temp_v0 != 3);
}

extern u8 D_446E30;
extern u8 D_1000000[];
extern u8 D_447D00[];
void func_80047610(void);
void func_8004C398(void);
void Gfx_FreeDisplayListBuffers(void);
s32 fragment23_main(s32 arg0, s32 arg1) {
    s32 sp24;

    main_pool_push_state(0x4641544C);
    Gfx_InitDisplayListBuffers(0x18000, 0);
    sp24 = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    ResourceManager_Init(0x103);
    ResourceManager_LoadTextureFile(0x73);
    ResourceManager_LoadTextureFile(0x74);
    ResourceManager_LoadTextureFile(0xE);
    Font_Init(0x1C, 0);
    Asset_LoadToSegment((s32) ((u32) ((s32) D_1000000 & 0x0F000000) >> 0x18), &D_446E30, D_447D00, 0);
    func_82A00C84(arg0, arg1);
    StageContext_Activate(sp24);
    func_82A016C4();
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x4641544C);
    return 0;
}
