#include "global.h"
#include "controller.h"
#include "fragment5.h"
#include "65820.h"
#include "78D0.h"
#include "44E70.h"
#include "3280.h"
#include "4420.h"
#include "47580.h"
#include "4CC20.h"
#include "8470.h"
extern void _bzero(void *ptr, s32 size);


void func_83200020(void) {
}

extern void func_81600F0C(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void WidgetResources_DrawRecords(s32, s32, s32);
void func_83200028(void *arg0, void *arg1, void *arg2) {
    func_81600F0C(*(void **)((u8 *)arg1 + 0x38), 0, 0, 0x280, 0x1E0);
    WidgetResources_DrawRecords((s32)arg0, (s32)arg1, (s32)arg2);
}


/* mkdraft:func_83200078 begin */
extern void *Gfx_AllocDisplayList(s32 arg0);
extern s32 Texture_GetWidth(void *arg0);
extern s32 Texture_GetHeight(void *arg0);
extern void func_81801810(u8 *arg0, s32 arg1, s32 arg2);
extern void func_8180189C(u8 *arg0, void *arg1, f32 arg2);


void func_83200078(void *arg0, s32 arg1, s32 arg2, f32 arg3, s32 arg4) {
    Vtx *vertices;
    s32 i;
    s32 height;
    s32 width;
    s16 corners[4][2];

    vertices = Gfx_AllocDisplayList(sizeof(Vtx) * 4);
    height = Texture_GetHeight(arg0);
    width = Texture_GetWidth(arg0);
    func_81801810((u8 *)&corners[0], (s32)(-width * 0.5), -height);
    func_81801810((u8 *)&corners[1], (s32)(width * 0.5), -height);
    func_81801810((u8 *)&corners[2], (s32)(-width * 0.5), 0);
    func_81801810((u8 *)&corners[3], (s32)(width * 0.5), 0);

    for (i = 0; i < 4; i++) {
        func_8180189C((u8 *)&corners[i], &corners[i], arg3);
        corners[i][0] += arg1;
        corners[i][1] += arg2;
    }

    Gfx_SetVertexAttributes(&vertices[0], corners[0][0], corners[0][1], -1, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    Gfx_SetVertexAttributes(&vertices[1], corners[1][0], corners[1][1], -1, width << 5, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    Gfx_SetVertexAttributes(&vertices[2], corners[2][0], corners[2][1], -1, 0, height << 5, 0xFF, 0xFF, 0xFF, 0xFF);
    Gfx_SetVertexAttributes(&vertices[3], corners[3][0], corners[3][1], -1, width << 5, height << 5, 0xFF, 0xFF,
                            0xFF, 0xFF);

    gDPPipeSync(D_800D0510++);
    gSPTexture(D_800D0510++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    Texture_LoadBlock(arg0);
    gDPSetCycleType(D_800D0510++, G_CYC_1CYCLE);
    if (arg4 != 0) {
        gDPSetPrimColor(D_800D0510++, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gDPSetEnvColor(D_800D0510++, 0x0F, 0x17, 0x64, 0x00);
    } else {
        gDPSetPrimColor(D_800D0510++, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        gDPSetEnvColor(D_800D0510++, 0x00, 0x00, 0x00, 0x00);
    }
    gSPClearGeometryMode(D_800D0510++, G_ZBUFFER | G_LIGHTING);
    gDPSetCombineMode(D_800D0510++, G_CC_BLENDPEDECALA, G_CC_BLENDPEDECALA);
    gDPSetRenderMode(D_800D0510++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gSPVertex(D_800D0510++, (u32)vertices & 0x1FFFFFFF, 4, 0);
    gSP2Triangles(D_800D0510++, 0, 2, 3, 0, 0, 3, 1, 0);
}
/* mkdraft:func_83200078 end */

/* mkdraft:func_83200484 begin */
extern void WidgetResources_DrawRecords(s32 arg0, s32 arg1, s32 arg2);
extern u8 *WidgetTexture_GetDescriptor(void *arg0);
extern void func_818055E0(void *arg0, void *arg1);
extern WidgetTextureRefList D_83200CF8;


void func_83200484(void *arg0, u8 *arg1, void *arg2) {
    WidgetTextureRefList refs = D_83200CF8;
    s32 pad[2]; // FAKE: unused; allocates the 0x50-byte frame with refs at sp+0x44 as in the target. Score without it: 54.

    func_818055E0(arg0, arg1);
    func_83200078(WidgetTexture_GetDescriptor(&refs.refs[0]), *(s16 *)((u8 *)arg2 + 0) + 0x48, *(s16 *)((u8 *)arg2 + 2) + 0x34, ((((f32)*(u8 *)(arg1 + 0x43) / 60.0f) + (f32)*(u8 *)(arg1 + 0x42)) / 12.0f) * D_83200DA4, 1);
    func_83200078(WidgetTexture_GetDescriptor(&refs.refs[1]), *(s16 *)((u8 *)arg2 + 0) + 0x48, *(s16 *)((u8 *)arg2 + 2) + 0x34, ((((f32)*(u8 *)(arg1 + 0x44) / 60.0f) + (f32)*(u8 *)(arg1 + 0x43)) / 60.0f) * D_83200DA8, 1);
    func_83200078(WidgetTexture_GetDescriptor(&refs.refs[2]), *(s16 *)((u8 *)arg2 + 0) + 0x48, *(s16 *)((u8 *)arg2 + 2) + 0x34, ((f32)*(u8 *)(arg1 + 0x44) / 60.0f) * D_83200DAC, 0);
    WidgetResources_DrawRecords((s32)arg0, (s32)arg1, (s32)arg2);
    Font_ResetDrawState();
    Font_SetActive(4, 0);
    gDPSetCombine(D_800D0510++, 0xFC30FE61, 0x55FEF379);
    gDPSetPrimColor(D_800D0510++, 0xFF, 0xFF, 0x6E, 0x6E, 0x6E, 0xFF);
    gDPSetEnvColor(D_800D0510++, 0xBE, 0xBE, 0xD2, 0);
    Font_PrintfAligned(*(s16 *)((u8 *)arg2 + 0) + 0x49, *(s16 *)((u8 *)arg2 + 2) + 0x6F, 1, Text_GetString(0x3D, (*(u16 *)(arg1 + 0x40) % 7) + 0xB));
    Font_EndDraw();
}
/* mkdraft:func_83200484 end */

extern void WidgetState_Initialize(void *arg0, s32 arg1, s32 arg2, void *arg3, s32 arg4);
extern void WidgetTree_OpenMessagePanel_fragment4(void *arg0);
void func_83200744(Frag5Resource *arg0, s32 arg1) {
    _bzero(arg0, 0x48);
    WidgetState_Initialize(arg0, 0, 2, D_83200D38, arg1);
    WidgetTree_OpenMessagePanel_fragment4(arg0);
    arg0->active = 1;
    arg0->resource0 = ResourceManager_LoadImage(0x18);
    arg0->resource1 = ResourceManager_LoadImage(0x2D);
    arg0->value = 0;
    arg0->width = 9;
    arg0->height = 0x1E;
    arg0->flags = 0;
}

extern void WidgetState_Update(u8 *);
extern s32 func_81804A20(u8 *);
extern void Audio_FadeOutMusic(s32);
s32 func_832007D4(s32 arg0) {
    Game_ReadInputs();
    switch (arg0) {
    case 0:
        StageFade_StartFromOpaque(5);
        break;
    case 1:
        if (StageContext_GetFadeMode() == 0) {
            return 2;
        }
        break;
    case 2:
        WidgetState_Update(D_83200DB0);
        if (((func_81804A20(D_83200DB0) != 0) &&
             ((D_80087200->buttonsPressed & 0x1000) != 0)) ||
            ((D_83200DB0[0x1D] == 0) &&
             (D_83200DB0[0x1C] == 0) &&
             (D_83200DB0[0x1E] == 0))) {
            arg0 = 4;
            Audio_FadeOutMusic(5);
            StageFade_StartFromTransparent(5);
        }
        break;
    case 3:
        if (StageContext_GetFadeMode() == 1) {
            return 4;
        }
        break;
    default:
        break;
    }
    return arg0;
}

extern void func_818017A8(void);
extern void WidgetDefinitions_Draw(void *);
void func_832008F0(s32 arg0) {
    BgStage_DrawFrame();
    func_818017A8();
    WidgetDefinitions_Draw(D_83200DB0);
    BgStage_AdvanceFrame();
}

void func_8320092C(s32 arg0, s32 arg1) {
    s32 state = 0;
    while (state != 4) {
        state = func_832007D4(state);
        func_832008F0(state);
    }
}

extern void func_8004C4B0(s32);
extern void func_81801794(void);
extern u8 D_1000000[];
extern u8 D_446E30[];
extern u8 D_447D00[];
void func_8320097C(s32 arg0, s32 arg1) {
    s32 sp24;

    Asset_LoadToSegment((s32) ((u32) ((s32) D_1000000 & 0x0F000000) >> 0x18), &D_446E30, D_447D00, 0);
    D_83200DF8 = 0;
    Gfx_InitDisplayListBuffers(0x10000, 0);
    sp24 = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    ResourceManager_Init(0x10F);
    func_8004C4B0(0x3D);
    func_8004C4B0(0x3C);
    ResourceManager_LoadTextureFile(0x151);
    Font_Init(0x1C, 0);
    func_83200744((Frag5Resource *) D_83200DB0, D_83200DF8);
    func_8004C54C(0x15, (s32) &D_83200D88);
    func_8004C54C(0x46, (s32) &D_83200D90);
    StageContext_Activate(sp24);
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(1);
    func_81801794();
}

extern void func_80047610(void);
extern void func_8004C398(void);
void func_83200A84(s32 arg0, s32 arg1) {
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
}

s32 fragment5_main(s32 arg0, s32 arg1) {
    main_pool_push_state(0x57445052);
    func_8320097C(arg0, arg1);
    func_8320092C(arg0, arg1);
    func_83200A84(arg0, arg1);
    main_pool_pop_state(0x57445052);
    return 0;
}
