#include "global.h"
#include "geo.h"
#include "controller.h"
#include "fragment67.h"
#include "44E70.h"
#include "641E0.h"
#include "65820.h"
#include "78D0.h"
#include "audio_cue_dispatch.h"

void func_82902FE0(f32 *arg0, f32 *arg1, s16 arg2) {
    s32 index;

    index = (u16)arg2 >> 4;
    arg0[0] = arg1[0] * D_80088E50[index] + arg1[2] * D_80087E50[index];
    arg0[2] = -arg1[0] * D_80087E50[index] + arg1[2] * D_80088E50[index];
}

// Record of the D_82912DB8 table, one entry per model slot (stride 0x1C). Same
// layout as the Rec28_82912DB8 typedef already in the file.

extern void *Vec3f_SetComponentsDuplicate(void *, f32, f32, f32);
extern void func_82902FE0(f32 *, f32 *, s16);
extern void Camera_ComputeEyeFromAngles(void *, void *, f32, s16, s32);

// Publish the camera/floor state of the current stage into D_82919C38: the four
// scale/offset floats from D_82919CE0, the position from func_82902FE0 offset by
// the actor's 0x28/0x30 fields, then the per-slot record (D_82912DB8) height,
// rotation and scale, and finally hand the result to Camera_ComputeEyeFromAngles.

void func_82903058(u8 *arg0, s32 arg1) {
    f32 recordScale;
    f32 pos[3];
    // FAKE: never read or written. IDO reserves the slot for recordScale anyway,
    // so this pad only widens the frame to 0x40; without it every stack offset
    // shifts down by 8 and the diff scores 71.
    f32 pad28[2];

    *(f32 *)((u8 *)&D_82919C38 + 0x84) = *(f32 *)((u8 *)&D_82919CE0 + 0x20);
    *(f32 *)((u8 *)&D_82919C38 + 0x80) = *(f32 *)((u8 *)&D_82919CE0 + 0x1C);
    *(f32 *)((u8 *)&D_82919C38 + 0x7C) = *(f32 *)((u8 *)&D_82919CE0 + 0x0C);
    *(f32 *)((u8 *)&D_82919C38 + 0x74) = *(f32 *)((u8 *)&D_82919CE0 + 0x04);
    *(f32 *)((u8 *)&D_82919C38 + 0x44) = 0.0f;
    func_82902FE0(pos, D_82919CF0, -0x4000);
    pos[0] = *(f32 *)(arg0 + 0x28) + pos[0];
    pos[2] = *(f32 *)(arg0 + 0x30) + pos[2];
    Vec3f_SetComponentsDuplicate(&D_82919C94, pos[0], *(f32 *)((u8 *)&D_82919CE0 + 0x14), pos[2]);
    Vec3f_SetComponentsDuplicate(&D_82919C88, pos[0], *(f32 *)((u8 *)&D_82919CE0 + 0x14), pos[2]);
    Vec3f_SetComponentsDuplicate((u8 *)*(void **)((u8 *)&D_82919C38) + 0xB4, *(f32 *)((u8 *)&D_82919C38 + 0x5C), *(f32 *)((u8 *)&D_82919C38 + 0x60), *(f32 *)((u8 *)&D_82919C38 + 0x64));
    *(s16 *)((u8 *)&D_82919C38 + 0x90) = *(s16 *)((u8 *)&D_82912DB8[arg0[0x1070]] + 0x00);
    *(s16 *)&D_82919CCA = *(s16 *)(arg0 + 0x24) + *(s16 *)((u8 *)&D_82912DB8[arg0[0x1070]] + 0x02) * -1;
    *(f32 *)((u8 *)&D_82919C38 + 0x74) = *(f32 *)((u8 *)&D_82912DB8[arg0[0x1070]] + 0x04) * *(f32 *)((u8 *)&D_82919C38 + 0x74);
    recordScale = *(f32 *)((u8 *)&D_82912DB8[arg0[0x1070]] + 0x10);
    *(f32 *)((u8 *)*(void **)((u8 *)&D_82919C38) + 0x2C) = recordScale;
    *(f32 *)((u8 *)&D_82919C38 + 0x88) = recordScale;
    Camera_ComputeEyeFromAngles((u8 *)*(void **)((u8 *)&D_82919C38) + 0xB4, (u8 *)*(void **)((u8 *)&D_82919C38) + 0xA8, *(f32 *)((u8 *)&D_82919C38 + 0x74), *(s16 *)((u8 *)&D_82919C38 + 0x90), *(s16 *)((u8 *)&D_82919C38 + 0x92));
}

extern u8 D_49B780;
void Dma_ReadRomChunks(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3);
extern void func_829034D8();
extern void func_829035C4();
extern void func_8290367C();
extern u8 D_82919D48;
void Dma_ReadRomChunks(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3);
void func_829031F4(void *arg0) {
    u8 *temp_a1;

    temp_a1 = ((s32) (((*(s16 *)((u8 *)(arg0) + (0x106C))) * 0x30) - 0x30 + &D_22E0) & 0xFFFFFF) + &D_49B780;
    Dma_ReadRomChunks(&D_82919CE0, temp_a1, temp_a1 + 0x30, 0);
}

extern void PokeIcon_InitResourceArchives(void);
extern void ModelRenderer_AttachDisplayObject(s32);
extern s32 PokeIcon_AllocLoadContext(s32);
void func_8290325C(void *arg0) {
    PokeIcon_InitResourceArchives();
    ModelRenderer_AttachDisplayObject((s32)((u8 *)arg0 + 4));
    *(s32 *)arg0 = PokeIcon_AllocLoadContext(5);
}

/* mkdraft:func_82903298 begin */
extern void ModelRenderer_ClearDisplayObject(void *);
extern void SceneLoader_WaitModelLoad(s32);
extern void Model_InitDisplayObject(void *, s32, s32, s32);
extern void SceneObject_SetModelVariant(void *, s16, u16);
extern void ModelAnim_SetResourceAnimation(s32, void *, s32);
extern void Vec3s_SetComponents(void *, s16, s16, s16);
extern void *Vec3f_SetComponentsDuplicate(void *, f32, f32, f32);
// Four-byte color adjustment word Model_ComputeNicknameColorVariant writes through its first argument and
// SceneLoader_RequestModelLoad reads by value.
//@include/229E0.h
extern void Model_ComputeNicknameColorVariant(Func80041FA0State *, u8 *);
extern s32 SceneLoader_RequestModelLoad(s32, u16, Func80041FA0State, s32);
// Row of the table D_82919C14 points at, selected by the mode byte at arg0+0x1070; 0x58 bytes
// per row. D_82919C18 receives the address of the Pokemon record at row offset 8.

void func_82903298(void *arg0) {
    u8 *model;
    s32 variant;
    Func80041FA0State adjustment;

    model = (u8 *)arg0 + 4;
    D_82919C18 = ((unk_D_82919C14_000 *)D_82919C14)[*(u8 *)((u8 *)arg0 + 0x1070)].unk_08;
    *(u16 *)((u8 *)arg0 + 0x106C) = Pokemon_GetDisplaySpecies(D_82919C18);
    ModelRenderer_ClearDisplayObject(model);
    Model_ComputeNicknameColorVariant(&adjustment, D_82919C18);
    variant = Pokemon_IsShinyDvs(*(u16 *)(D_82919C18 + 0x16));
    SceneLoader_RequestModelLoad(*(s32 *)((u8 *)arg0 + 0), *(u16 *)((u8 *)arg0 + 0x106C), adjustment, variant);
    SceneLoader_WaitModelLoad(*(s32 *)((u8 *)arg0 + 0));
    Model_InitDisplayObject(model, 0, *(s16 *)((u8 *)arg0 + 0x106C),
                  **(s32 **)(*(u8 **)((u8 *)*(s32 *)((u8 *)arg0 + 0) + 0x38) + 8));
    SceneObject_SetModelVariant(model, *(s16 *)((u8 *)arg0 + 0x106C), *(u16 *)(D_82919C18 + 0x16));
    ModelAnim_SetResourceAnimation(*(s32 *)((u8 *)arg0 + 0), model, 0);
    Vec3s_SetComponents((u8 *)arg0 + 0x22, 0, -0x4000, 0);
    Vec3f_SetComponentsDuplicate((u8 *)arg0 + 0x28, 0.0f, 0.0f, 0.0f);
    func_829031F4(arg0);
    *(f32 *)((u8 *)arg0 + 0x2C) += D_82919CE8;
}
/* mkdraft:func_82903298 end */

void func_829033DC(f32 *arg0, f32 arg1, f32 arg2) {
    f32 temp_fv0;
    f64 temp_fv1;
    temp_fv0 = *arg0;
    *arg0 = ((arg1 - temp_fv0) * arg2) + temp_fv0;
    temp_fv1 = (f64)*(volatile f32 *)arg0;
    if ((temp_fv1 < D_82917438) && (-0.001 < temp_fv1)) {
        *arg0 = 0.0f;
    }
}

s32 main_pool_get_available();
s32 MainPool_AllocState(s32, s32);
extern void MainPool_FinalizeAllocation(s32);
void *BinArchive_GetFile(s32, s32);
extern void func_829061CC(s32, void *, s32 (*)(s32, s32));
extern void main_pool_push_state(s32);
void func_82903444(void) {
    s32 sp1C;
    s32 sp18;
    s32 temp_v0;

    main_pool_push_state(0x53544144);
    sp18 = (s32)BinArchive_GetFile(sBinArchive, D_82919D24);
    temp_v0 = MainPool_AllocState(main_pool_get_available(), 0);
    sp1C = temp_v0;
    func_829061CC(D_82919D24, (void *)temp_v0, (s32 (*)(s32, s32))sp18);
    MainPool_FinalizeAllocation(sp1C);
}

void func_829034B0(void *arg0) {
    (*(f32 *)((u8 *)(arg0) + (0x34))) = 20.0f;
    (*(f32 *)((u8 *)(arg0) + (0x38))) = 6400.0f;
    (*(f32 *)((u8 *)(arg0) + (0x2C))) = 45.0f;
}

void func_829034D8(void) {
    D_82919C38 = *(void **)((u8 *)D_82919DC4 + 0xC);
    func_829034B0(D_82919C38);
    func_82903058(D_82918990, 0);
}

extern void *Vec3f_SetComponentsDuplicate(void *, f32, f32, f32);
void func_8290351C(void) {
    Vec3f_SetComponentsDuplicate((u8 *)D_82919C38 + 0xB4, D_82912098, D_8291209C, D_829120A0);
    D_82919C38->unk_2C = 30.0f;
    D_82919D34 = 800.0f;
    D_82919D2E = 0;
    D_82919D30 = -0x4000;
    Camera_ComputeEyeFromAngles((u8 *)D_82919C38 + 0xB4, (u8 *)D_82919C38 + 0xA8, D_82919D34, D_82919D2E, D_82919D30);
}

extern void Model_InitDisplayObject(void *, s32, s32, s32);
extern void Vec3s_SetComponents(void *, s16, s16, s16);
void func_829035C4(u8 *arg0) {
    D_82919A08 = arg0 + 0x34C;
    ModelRenderer_AttachDisplayObject((s32)D_82919A08);
    Model_InitDisplayObject(D_82919A08, 0, -1, D_82919D1C);
    Vec3f_SetComponentsDuplicate((u8 *)D_82919A08 + 0x24, 0.0f, *(f32 *)((u8 *)D_82911FD4 + D_82919C10 * 0x14), 0.0f);
    Vec3s_SetComponents((u8 *)D_82919A08 + 0x1E, 0, -0x8000, 0);
    *((u8 *)D_82919A08 + 1) &= 0xFFFE;
    *(s16 *)((u8 *)&D_82919A08 + 0x38) = 0;
    *(f32 *)((u8 *)&D_82919A08 + 0x30) = 0.0f;
}

/* mkdraft:func_8290367C begin */

void func_8290367C(void) {
    unk_D_82919A88 *rec;
    s32 color;
    u8 *channel;
    u8 value;
    s32 row;

    // FAKE: false at run time. uopt walks its register pool in definition order, and
    // these four dead reads push value, rec, channel and row to the end of the walk in
    // that order, which is what gives the retail colors v0, v1, a0 and a1. Without the
    // block the score is 300.
    if (value == 0) {}
    if (rec == 0) {}
    if (channel == 0) {}
    color = D_829120A4;
    // FAKE: the four statements below share one source line on purpose. as1 orders the
    // hoisted preheader instructions by .loc line, and ugen already emits them in the
    // retail order; on separate lines as1 re-sorts them (score 125). One line keeps
    // ugen's order and scores 0.
    row = *(s8 *)((u8 *)D_82911FE0 + D_82919C10 * 0x14); rec = (unk_D_82919A88 *)D_82919A88; channel = (u8 *)&color; for (;;) {
        value = *channel;
        value = *channel;
        rec->unk_18 = 0;
        rec->unk_0C = -120.0f;
        rec->unk_14 = 0.0f;
        rec->unk_10 = 0.0f;
        rec->unk_00 = 0xFF;
        rec->unk_02 = 0xFF;
        rec->unk_04 = 0xFF;
        rec->unk_06 = 0;
        rec->unk_08 = 100;
        rec->unk_0A = 0xFF;
        rec[4].unk_18 = 0;
        rec[4].unk_0C = 570.0f;
        rec[4].unk_14 = 0.0f;
        rec[4].unk_10 = 0.0f;
        rec[4].unk_00 = 0xFF;
        rec[4].unk_02 = 0xFF;
        rec[4].unk_04 = 0xFF;
        rec[4].unk_06 = 0;
        rec[4].unk_08 = 100;
        rec[4].unk_0A = 0xFF;
        rec[8].unk_18 = 0;
        rec->unk_19 = value;
        rec[4].unk_19 = value;
        if (row < 0) {
            rec[8].unk_0C = 540.0f;
        } else {
            rec[8].unk_0C = -220.0f;
        }
        rec++;
        channel++;
        rec[7].unk_14 = 0.0f;
        rec[7].unk_10 = 0.0f;
        rec[7].unk_19 = value;
        rec[7].unk_00 = 0xFF;
        rec[7].unk_02 = 0xFF;
        rec[7].unk_04 = 0xFF;
        rec[7].unk_06 = 0;
        rec[7].unk_08 = 100;
        rec[7].unk_0A = 0xFF;
        if (rec == (unk_D_82919A88 *)D_82919AF8) break;
    }
    D_82919BF0 = 0;
}
/* mkdraft:func_8290367C end */

void func_8290379C(void *arg0) {
    func_829035C4(arg0);
    (*(s16 *)((u8 *)(arg0) + (0x1068))) = 0;
    (*(s8 *)((u8 *)(arg0) + (0x1072))) = 0;
    (*(s8 *)((u8 *)(arg0) + (0x1070))) = 0;
    (*(s16 *)((u8 *)(arg0) + (0x106C))) = -1;
    (*(s8 *)((u8 *)(&D_82919D48) + (0))) = 0;
    (*(f32 *)((u8 *)(&D_82919D48) + (4))) = 0.0f;
    (*(f32 *)((u8 *)(&D_82919D48) + (8))) = 0.0f;
    func_8290325C(arg0);
    func_82903298(arg0);
    func_8290367C();
    func_829034D8();
}

// Close to Pokemon Stadium's GalleryUI_DrawGradientQuad; GS takes the alpha as u8, does not
// clear G_FOG, and adds G_SHADING_SMOOTH to the geometry mode.
extern GfxImage *GfxImage_GetCurrent(void);
extern void *Gfx_AllocDisplayList(s32);
extern void Gfx_SetVertexAttributes(Vtx *, s16, s16, s16, s16, s16, u8, u8, u8, u8);
extern Mtx D_80094890;
void func_82903808(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    GfxImage *temp_s1 = GfxImage_GetCurrent();
    Vtx *temp_s2 = Gfx_AllocDisplayList(sizeof(Vtx) * 4);
    Mtx *sp84 = Gfx_AllocDisplayList(sizeof(Mtx) * 1);
    Vp *sp80 = Gfx_AllocDisplayList(sizeof(Vp) * 1);

    Gfx_SetViewportDimensions(sp80, temp_s1->width, temp_s1->height);

    gSPViewport(D_800D0510++, (u32)sp80 & 0x1FFFFFFF);

    guOrtho(sp84, 0.5f, temp_s1->width - 0.5f, temp_s1->height - 0.5f, 0.5f, -2.0f, 2.0f, 1.0f);

    Gfx_SetVertexAttributes(&temp_s2[0], arg0, arg1, -1, 0, 0, 0, 0, 0, arg4);
    Gfx_SetVertexAttributes(&temp_s2[1], arg0 + arg2, arg1, -1, 0, 0, 0, 0, 0, arg4);
    Gfx_SetVertexAttributes(&temp_s2[2], arg0, arg1 + arg3, -1, 0, 0, 0, 0, 0, arg4);
    Gfx_SetVertexAttributes(&temp_s2[3], arg0 + arg2, arg1 + arg3, -1, 0, 0, 0, 0, 0, arg4);

    gDPPipeSync(D_800D0510++);
    gDPSetCycleType(D_800D0510++, G_CYC_1CYCLE);
    gSPClearGeometryMode(D_800D0510++, G_ZBUFFER | G_LIGHTING);
    gSPSetGeometryMode(D_800D0510++, G_SHADE | G_SHADING_SMOOTH);
    gDPSetCombineMode(D_800D0510++, G_CC_SHADE, G_CC_SHADE);
    gDPSetRenderMode(D_800D0510++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gSPPerspNormalize(D_800D0510++, 0xFFFF);
    gSPMatrix(D_800D0510++, (u32)sp84 & 0x1FFFFFFF, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(D_800D0510++, (u32)&D_80094890 & 0x1FFFFFFF, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPVertex(D_800D0510++, (u32)temp_s2 & 0x1FFFFFFF, 4, 0);
    gSP2Triangles(D_800D0510++, 0, 2, 3, 0, 0, 3, 1, 0);
}

void func_82903BA4(void) {
    gSPDisplayList(D_800D0510++, D_80094DB8);
    gDPSetCombine(D_800D0510++, 0xFFFFFF, 0xFFFE793C);
    gDPSetRenderMode(D_800D0510++, 0x00504240, 0);
    Gfx_FillRectRgba(0, 0x1C, 0x140, 4, 0, 0, 0, 0);
    Gfx_FillRectRgba(0, 0xD0, 0x140, 4, 0, 0, 0, 0);
    gSPDisplayList(D_800D0510++, D_80094D90);
    Gfx_FillRectRgb(0, 0, 0x140, 0x1E, 0, 0, 0);
    Gfx_FillRectRgb(0, 0xD2, 0x140, 0x1E, 0, 0, 0);
}

extern s32 ResourceManager_GetTexture(s32, s32);
extern void func_829000F8(u8, u8, u8, u8);
extern void func_829001E4(u8, u8, u8, u8);
extern void Texture_Draw(s32, s32, void *, s32, s32);
void func_82903CDC(void *arg0) {
    if (((u8 *)arg0)[0x18] & 1) {
        D_82919D18 = (void *)ResourceManager_GetTexture(0x43, ((s32 *)D_82911FA0)[((u8 *)D_82911FDD)[D_82919C10 * 0x14]]);
        func_829000CC();
        func_829000F8((s32)((u8 *)arg0)[1], (s32)((u8 *)arg0)[3], (s32)((u8 *)arg0)[5], (s32)((u8 *)arg0)[0x19]);
        func_829001E4((s32)((u8 *)arg0)[7], (s32)((u8 *)arg0)[9], (s32)((u8 *)arg0)[0xB], (s32)((u8 *)arg0)[0x19]);
        Texture_Draw((s16)(s32)*(f32 *)((u8 *)arg0 + 0xC) - ((s32)*(u16 *)D_82919D18 / 2), 0x10, D_82919D18, 0, 0);
    }
}

extern s32 ResourceManager_GetTexture(s32, s32);
extern void func_829000F8(u8, u8, u8, u8);
extern void func_829001E4(u8, u8, u8, u8);
extern void Texture_Draw(s32, s32, void *, s32, s32);
void func_82903DC0(void *arg0) {
    u8 *base;
    if (((u8 *)arg0)[0x18] & 1) {
        base = (u8 *)D_82911FDF;
        D_82919D18 = (void *)ResourceManager_GetTexture(0x43, ((s32 *)D_82911FC0)[base[D_82919C10 * 0x14]]);
        func_829000CC();
        func_829000F8(0xFF, 0xFF, 0xFF, 0xFF);
        func_829001E4(0xFF, 0, 0, 0xFF);
        Texture_Draw(0x1A, 9, D_82919D18, 0, 0);
    }
}

extern s32 ResourceManager_GetTexture(s32, s32);
extern void Texture_Draw(s32, s32, void *, s32, s32);
extern void func_829000F8(u8, u8, u8, u8);
extern void func_829001E4(u8, u8, u8, u8);
void func_82903E70(void *arg0) {
    if (((u8 *)arg0)[0x18] & 1) {
        D_82919D18 = (void *)ResourceManager_GetTexture(0x43, ((s32 *)D_82911FB0)[((u8 *)D_82911FDE)[D_82919C10 * 0x14]]);
        func_829000CC();
        func_829000F8((s32)((u8 *)arg0)[1], (s32)((u8 *)arg0)[3], (s32)((u8 *)arg0)[5], (s32)((u8 *)arg0)[0x19]);
        func_829001E4((s32)((u8 *)arg0)[7], (s32)((u8 *)arg0)[9], (s32)((u8 *)arg0)[0xB], (s32)((u8 *)arg0)[0x19]);
        Texture_Draw((s16)(s32)*(f32 *)((u8 *)arg0 + 0xC) - ((s32)*(u16 *)D_82919D18 / 2), 0x2C, D_82919D18, 0, 0);
    }
}

extern s32 ResourceManager_GetTexture(s32, s32);
extern void Texture_Draw(s32, s32, void *, s32, s32);
extern void func_829000F8(u8, u8, u8, u8);
extern void func_829001E4(u8, u8, u8, u8);
void func_82903F54(void *arg0) {
    if (((u8 *)arg0)[0x18] & 1) {
        D_82919D18 = (void *)ResourceManager_GetTexture(0x43, 4);
        func_829000CC();
        func_829000F8((s32)((u8 *)arg0)[1], (s32)((u8 *)arg0)[3], (s32)((u8 *)arg0)[5], (s32)((u8 *)arg0)[0x19]);
        func_829001E4((s32)((u8 *)arg0)[7], (s32)((u8 *)arg0)[9], (s32)((u8 *)arg0)[0xB], (s32)((u8 *)arg0)[0x19]);
        if (*(u16 *)D_82919C14 == 2) {
            Texture_Draw((s16)(s32)*(f32 *)((u8 *)arg0 + 0xC) - ((s32)*(u16 *)D_82919D18 / 2), 0x9E, D_82919D18, 0, 0);
            return;
        }
        Texture_Draw((s16)(s32)*(f32 *)((u8 *)arg0 + 0xC) - ((s32)*(u16 *)D_82919D18 / 2), 0xAC, D_82919D18, 0, 0);
    }
}

extern void func_8004C594(s32, s32);
extern s32 Text_FormatString(void *, s32, s32, s32);
extern s32 Font_MeasureTextExtent(s32, s32, s32);
extern void func_82903808(s32, s32, s32, s32, u8);
extern void Font_ResetDrawState(void);
extern void Font_SetActive(s32, s32);
extern void Font_PrintfAligned(s32, s32, s32, void *, void *);
extern void Font_EndDraw(void);
void func_82904070(void) {
    s32 buffer[16];
    s32 value;
    if (*(u16 *)D_82919C14 == 2) {
        func_8004C594(3, D_82919D10);
        value = Font_MeasureTextExtent(1, 0, Text_FormatString(buffer, 0x40, 0x33, 0)) + 0xA;
        func_82903808(0xA0 - (value / 2), 0xD0, value, 0x10, 0x32);
        Font_ResetDrawState();
        Font_SetActive(1, 0);
        Font_MeasureTextExtent(1, 0, Text_FormatString(buffer, 0x40, 0x33, 0));
        Font_PrintfAligned(0xA0, 0xD3, 1, D_82917430, buffer);
        Font_EndDraw();
    }
}

void func_82904160(void) {
    u8 *end;
    u8 *p1;
    u8 *p2;
    u8 *p3;
    func_82906808();
    if (D_829199F8 == 10) { func_82904070(); }
    p1 = D_82919A88; p2 = D_82919AF8; p3 = D_82919B68; end = D_82919BD8;
    do {
        func_82903CDC(p1); func_82903E70(p2); func_82903F54(p3);
        p3 += 0x1C; p1 += 0x1C; p2 += 0x1C;
    } while (p3 != end);
    func_82903DC0(end);
}

extern void BgStage_DrawFrame(void);
extern void GeoRender_AdvanceFrameCounter(void);
extern void Geo_RenderRootNode(s32);
extern void func_82907274(s32);
extern void BgStage_AdvanceFrame(void);
void func_82904208(void) {
    BgStage_DrawFrame();
    func_829060BC();
    GeoRender_AdvanceFrameCounter();
    switch (D_829199F8) {
        case 0:
        case 1:
        case 2:
            Geo_RenderRootNode((s32)D_82919DC4);
            func_82907274(D_829199FC);
            func_82903BA4();
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            Geo_RenderRootNode((s32)D_82919DC4);
            func_82904160();
            break;
    }
    BgStage_AdvanceFrame();
}

void func_829042A4(f32 *arg0, f32 arg1, f32 arg2) {
    f32 temp_fv0;
    f64 temp_fv1;
    temp_fv0 = *arg0;
    *arg0 = ((arg1 - temp_fv0) * arg2) + temp_fv0;
    temp_fv1 = (f64)*(volatile f32 *)arg0;
    if ((temp_fv1 < 0.001) && (-0.001 < temp_fv1)) {
        *arg0 = 0.0f;
    }
}

/* mkdraft:func_8290430C begin */
void func_8290430C(u8 *arg0) {
    (*(s16 *)((u8 *)&D_82919C38 + 0x3C)) = D_82912DB8[arg0[0x1070]].rotationX;
    (*(s16 *)((u8 *)&D_82919C38 + 0x3E)) = (*(s16 *)((u8 *)arg0 + 0x24)) + D_82912DB8[arg0[0x1070]].rotationYOffset * -1;
    (*(f32 *)((u8 *)&D_82919C38 + 0x40)) = D_82912DB8[arg0[0x1070]].distanceScale * D_82919CE4;
    (*(f32 *)((u8 *)&D_82919C38 + 0x4C)) = D_82912DB8[arg0[0x1070]].zoomTarget;
    (*(f32 *)((u8 *)&D_82919C38 + 0x48)) = D_82912DB8[arg0[0x1070]].zoomStep;
}
/* mkdraft:func_8290430C end */

/* mkdraft:func_829043B4 begin */
extern void Vec3f_CalculateDistanceAngles(void *, void *, f32 *, s16 *, s16 *);
extern f32 Math_StepToF(f32, f32, f32, f32);

// Per-frame update of the D_82919C38 record. Captures 0xAC with a 6.0 floor into
// speed[0], writes Math_StepToF(0x44, 0x4C, 0x48, 0x48) back to 0x44, fills `eye`
// from the 0x3C/0x3E rotation, copies the pointee's 0xA8 vector into `position`,
// calls Vec3f_CalculateDistanceAngles to obtain the distance/rotation pair for eye vs position,
// then calls Camera_ComputeEyeFromAngles again with &position, pointee+0xA8 and the scale
// distance * 0x44 * 0.7f. The trailing blocks decay 0xAC 0.85 of the way back to
// 6.0 from the captured speed[0], the second one only while 6.0 < 0xAC <= 7.0.

void func_829043B4(u8 *arg0) {
    Vec3f eye;
    Vec3f position;
    f32 distance[1]; // FAKE: one-element array read as distance[0]; diff score 20 without it.
    s16 rotation[2];
    f32 speed[2];
    f32 padding[2]; // FAKE: unused, reserves retail's 0x68-byte frame; diff score 114 without it.

    func_8290430C(arg0);
    if (D_82919C38->unk_AC >= 6.0f) {
        speed[0] = D_82919C38->unk_AC;
    } else {
        speed[0] = 6.0f;
    }
    func_829042A4((f32 *)((u8 *)D_82919C38 + 0x2C), *(f32 *)((u8 *)&D_82919C38 + 0x88), 0.02f);
    *(f32 *)((u8 *)&D_82919C38 + 0x44) =
        Math_StepToF(*(f32 *)((u8 *)&D_82919C38 + 0x44), *(f32 *)((u8 *)&D_82919C38 + 0x4C),
                     *(f32 *)((u8 *)&D_82919C38 + 0x48), *(f32 *)((u8 *)&D_82919C38 + 0x48));
    Camera_ComputeEyeFromAngles(D_82919C88, &eye, *(f32 *)((u8 *)&D_82919C38 + 0x40),
                  *(s16 *)((u8 *)&D_82919C38 + 0x3C), *(s16 *)((u8 *)&D_82919C38 + 0x3E));
    Vec3f_SetComponentsDuplicate(&position, D_82919C38->unk_A8,
                                 D_82919C38->unk_AC, D_82919C38->unk_B0);
    Vec3f_CalculateDistanceAngles(&position, &eye, distance, &rotation[0], &rotation[1]);
    Camera_ComputeEyeFromAngles(&position, (u8 *)D_82919C38 + 0xA8,
                  *(f32 *)((u8 *)&D_82919C38 + 0x44) * distance[0] * 0.7f, rotation[0], rotation[1]);
    if (D_82919C38->unk_AC <= 6.0f) {
        D_82919C38->unk_AC = (speed[0] - 6.0f) * 0.85f + 6.0f;
    }
    if (D_82919C38->unk_AC <= 7.0f && D_82919C38->unk_AC > 6.0f) {
        D_82919C38->unk_AC = (speed[0] - 6.0f) * 0.85f + 6.0f;
    }
}
/* mkdraft:func_829043B4 end */

void func_82904554(void) {
}

s32 Intro_StepRotationOvershoot(S1_unk_D_86002F58_004_000* arg0, s16 arg1, s16 arg2) {
    if (arg1 > 0) {
        arg0->unk_01E.y -= arg1;
        if ((arg0->unk_01E.y < arg2) && ((arg2 - arg1) < arg0->unk_01E.y)) {
            return 1;
        }
    } else {
        arg0->unk_01E.y -= arg1;
        if ((arg2 < arg0->unk_01E.y) && (arg0->unk_01E.y < (arg2 - arg1))) {
            return 1;
        }
    }
    return 0;
}

s32 func_829045E4(void *arg0, s16 arg1, s16 arg2) {
    s16 current;
    s16 after;
    s32 delta;
    s32 quotient;
    current = *(s16 *)((u8 *)arg0 + 0x20);
    delta = current - arg2;
    quotient = delta / 182;
    if ((quotient >= -0x168) && (quotient < -0x149)) {
        arg1 = (s16)((s16)(delta + 0x10000) / 4);
    }
    *(s16 *)((u8 *)arg0 + 0x20) = current - arg1;
    if (arg1 > 0) {
        after = *(s16 *)((u8 *)arg0 + 0x20);
        if ((arg2 >= after) && (after >= (arg2 - arg1))) {
            *(s16 *)((u8 *)arg0 + 0x20) = arg2;
            return 1;
        }
    } else {
        after = *(s16 *)((u8 *)arg0 + 0x20);
        if ((after >= arg2) && ((arg2 - arg1) >= after)) {
            *(s16 *)((u8 *)arg0 + 0x20) = arg2;
            return 1;
        }
    }
    return 0;
}

extern f32 Math_StepToF(f32, f32, f32, f32);
void func_829046A8(void) {
    unk_D_82919A08 *ptr;

    if (*(s16 *)((u8 *)&D_82919A08 + 0x38) < 4) {
        if (Intro_StepRotationOvershoot((S1_unk_D_86002F58_004_000 *)D_82919A08, 2548, 0x7FFF) != 0) {
            (*(s16 *)((u8 *)&D_82919A08 + 0x38)) += 1;
        }
    } else {
        func_829045E4(D_82919A08, 2002, 0x7FFF);
    }
    ptr = D_82919A08;
    if (ptr->unk_28 <= 10.0f) {
        f32 step = 0.2f;

        *(f32 *)((u8 *)&D_82919A08 + 0x30) = Math_StepToF(*(f32 *)((u8 *)&D_82919A08 + 0x30), 3.0f, step, step);
        ptr = D_82919A08;
    } else {
        *(f32 *)((u8 *)&D_82919A08 + 0x30) = 7.0f;
    }
    D_82919A08->unk_28 = Math_StepToF(ptr->unk_28, 0.0f, *(f32 *)((u8 *)&D_82919A08 + 0x30), *(f32 *)((u8 *)&D_82919A08 + 0x30));
}

void func_82904794(void) {
    func_829033DC((f32 *)((u8 *)D_82919C38 + 0xB8),
                  D_82919A08->unk_28 + *(f32 *)((u8 *)D_82911FD0 + D_82919C10 * 20), 0.45f);
    if (D_82919C38->unk_B8 > 450.0f) {
        D_82919C38->unk_B8 = 450.0f;
    }
}

void func_82904824(void *arg0) {
    ((u8 *)arg0)[5] &= 0xFFFE;
    D_82919A08->unk_01 |= 1;
    func_829046A8();
    func_82904794();
    if (D_82919A08->unk_28 == 0.0f) {
        *(s16 *)((u8 *)arg0 + 0x1068) = 8;
        Audio_PlayCue(0x7B);
    }
}

/* mkdraft:func_829048A0 begin */
#include "global.h"
#include "36220.h"

extern Vec4 D_829120A8;

void func_829048A0(void *arg0) {
    u8 *p;
    Vec4 sp28;
    s8 unk10;
    u8 unk0C;
    f32 v;
    s32 i;

    if (1) {
        sp28 = D_829120A8;
    }
    if (1) {
        p = (u8 *)D_82911FD0 + D_82919C10 * 20;
    }
    unk10 = *(s8 *)(p + 0x10);
    unk0C = *(u8 *)(p + 0x0C);    for (i = 0; i < 4; i++) {

        p = &D_82919A88[i * 0x1C];
        v = sp28.unk_00[i];

        *(f32 *)(p + 0x14) += v;
        *(u8 *)(p + 0x18) |= 1;
        *(f32 *)(p + 0x10) = v;
        *(f32 *)(p + 0x0C) += *(f32 *)(p + 0x14);
        if (*(f32 *)(p + 0x0C) >= 160.0) {
            *(f32 *)(p + 0x0C) = 160.0f;
        }

        *(f32 *)(p + 0x80) = -v;
        *(f32 *)(p + 0x84) += -v;
        *(u8 *)(p + 0x88) |= unk0C;
        *(f32 *)(p + 0x7C) += *(f32 *)(p + 0x84);
        if (*(f32 *)(p + 0x7C) <= 160.0) {
            *(f32 *)(p + 0x7C) = 160.0f;
        }

        *(f32 *)(p + 0xF0) = (f32)unk10 * v;
        *(f32 *)(p + 0xF4) += (f32)unk10 * v;
        *(u8 *)(p + 0xF8) |= 1;
        *(f32 *)(p + 0xEC) += *(f32 *)(p + 0xF4);
        if (unk10 < 0) {
            if (*(f32 *)(p + 0xEC) <= 160.0) {
                *(f32 *)(p + 0xEC) = 160.0f;
            }
        } else {
            if (*(f32 *)(p + 0xEC) >= 160.0) {
                if (1) {} // FAKE: empty block; see func_829048A0.report.md (a-pool walk order)
                *(f32 *)(p + 0xEC) = 160.0f;
            }
        }
    }

    if (*(f32 *)(D_82919A88 + 0x60) == 160.0f && *(f32 *)(D_82919A88 + 0xD0) == 160.0f &&
        *(f32 *)(D_82919A88 + 0x140) == 160.0f) {
        if (D_82919C14->unk_06 != 0) {
            D_82919A88[0x168] |= 1;
        }
        *(s16 *)((u8 *)arg0 + 0x1068) = 9;
        Audio_PlayCue(0x7C);
    }
}
/* mkdraft:func_829048A0 end */

extern s32 Math_StepToS32(s32 current, s32 target, s32 inc, s32 dec);

// Steps the six halfwords at arg1 toward arg2-arg7 by up to step each call; once all six
// arrive, toggles bit 1 of the byte at arg0 + 0x18. func_82904D78 passes the same record for
// arg0 and arg1.
void func_82904AC8(u8 *arg0, u16 *arg1, u16 arg2, u16 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7,
                   s16 step) {
    arg1[0] = Math_StepToS32(arg1[0], arg2, step, step);
    arg1[1] = Math_StepToS32(arg1[1], arg3, step, step);
    arg1[2] = Math_StepToS32(arg1[2], arg4, step, step);
    arg1[3] = Math_StepToS32(arg1[3], arg5, step, step);
    arg1[4] = Math_StepToS32(arg1[4], arg6, step, step);
    arg1[5] = Math_StepToS32(arg1[5], arg7, step, step);
    if (arg1[0] == arg2 && arg1[1] == arg3 && arg1[2] == arg4 && arg1[3] == arg5 && arg1[4] == arg6 &&
        arg1[5] == arg7) {
        if (arg0[0x18] & 2) {
            arg0[0x18] &= ~2;
        } else {
            arg0[0x18] |= 2;
        }
    }
}

/* mkdraft:func_82904C28 begin */
extern void func_82904AC8(u8 *, u16 *, u16, u16, u16, u16, u16, u16, s16);
// The three 0x70-byte blocks at D_82919A88, D_82919AF8 and D_82919B68 each hold four
// 0x1C-byte state records; byte 0x18 of a record carries its flag. Starting at record 1
// (D_82919AA4), this clears bit 0 of records 1..3 in every block and leaves record 0
// alone: the 0x88 and 0xF8 offsets are records 5 and 9 of the flattened 0x1C stride.
// func_82904AC8 re-toggles the flag of a block's record 0, which the final test reads.

void func_82904C28(void *arg0) {
    s32 i;

    for (i = 0; i != 3; i += 1) {
        D_82919AA4[i * 0x1C + 0x18] &= ~1;
        D_82919AA4[i * 0x1C + 0x88] &= ~1;
        D_82919AA4[i * 0x1C + 0xF8] &= ~1;
    }
    func_82904AC8(D_82919A88, (u16 *)D_82919A88, 0xFF, 0xFF, 0xFF, 0, 0xC8, 0xFF, 0x14);
    func_82904AC8(D_82919AF8, (u16 *)D_82919AF8, 0xFF, 0xFF, 0xFF, 0, 0xC8, 0xFF, 0x14);
    func_82904AC8(D_82919B68, (u16 *)D_82919B68, 0xFF, 0xFF, 0xFF, 0xFF, 0xC8, 0, 0x14);
    if ((D_82919A88[0x18] & 2) && (D_82919A88[0x88] & 2) && (D_82919A88[0xF8] & 2)) {
        *(s16 *)((u8 *)arg0 + 0x1068) = 10;
    }
}
/* mkdraft:func_82904C28 end */

extern void func_82904AC8(u8 *, u16 *, u16, u16, u16, u16, u16, u16, s16);
void func_82904D78(s32 arg0) {
    func_82904AC8(D_82919A88, (u16 *)D_82919A88, 0xFF, 0xFF, 0xFF, 0, 0x64, 0xFF, 0x14);
    func_82904AC8(D_82919AF8, (u16 *)D_82919AF8, 0xFF, 0xFF, 0xFF, 0, 0x64, 0xFF, 0x14);
    if (!(D_82919B80 & 2)) {
        func_82904AC8(D_82919B68, (u16 *)D_82919B68, 0xFF, 0xFF, 0xFF, 0xFF, 0xC8, 0, 0x14);
        return;
    }
    func_82904AC8(D_82919B68, (u16 *)D_82919B68, 0xFF, 0xFF, 0xFF, 0, 0x64, 0xFF, 0x14);
}

extern void StageContext_SetClearColor(s32);
extern void StageFade_StartFromTransparent(s32);
void func_82904E9C(u8 *arg0) {
    s16 limit;
    s32 hit;

    limit = 0x50;
    if (arg0[0x1070] == 5) {
        limit = 0x78;
    }
    hit = limit == arg0[0x1072];
    arg0[0x1072]++;
    if (hit) {
        *(s16 *)(arg0 + 0x1068) = 1;
        arg0[0x1072] = 0xE;
        if (arg0[0x1070] == 5) {
            StageContext_SetClearColor(0xFFFF);
        } else {
            StageContext_SetClearColor(1);
        }
        StageFade_StartFromTransparent(0xC);
    }
    if (arg0[0x1072] >= limit / 3) {
        func_82907188();
    }
    func_829043B4(arg0);
}

extern void StageFade_StartFromOpaque(s32);
extern u8 D_82919D48;
void func_82904F78(u8 *arg0) {
    s32 active;

    if (arg0[0x1072] != 0) {
        func_829043B4(arg0);
    }
    active = arg0[0x1072] != 0;
    arg0[0x1072]--;
    if (!active) {
        arg0[0x1070]++;
        if (arg0[0x1070] == 6) {
            StageContext_SetClearColor(0xFFFF);
        } else {
            StageContext_SetClearColor(1);
        }
        if (arg0[0x1070] == 6) {
            arg0[0x1072] = 12;
            *(s16 *)(arg0 + 0x1068) = 7;
            func_82906680((u8 *)D_82919A08 + 0x24);
            func_8290351C();
        } else {
            *(s8 *)&D_82919D48 = 0;
            *(f32 *)((u8 *)&D_82919D48 + 4) = 0.0f;
            *(f32 *)((u8 *)&D_82919D48 + 8) = 0.0f;
            func_82903298(arg0);
            func_82903058(arg0, 0);
            arg0[0x1072] = 12;
            *(s16 *)(arg0 + 0x1068) = 2;
        }
        StageFade_StartFromOpaque(12);
    }
}

void func_82905078(u8 *arg0) {
    s32 active;

    if (arg0[0x1070] < 6) {
        func_829043B4(arg0);
    }
    active = arg0[0x1072]-- != 0;
    if (active == 0) {
        arg0[0x1072] = 0;
        *(s16 *)(arg0 + 0x1068) = 0;
    }
}

void func_829050C8(void *arg0) {
    switch (*(u16 *)((u8 *)arg0 + 0x1068)) {
        case 0:
            func_82904E9C(arg0);
            break;
        case 1:
            func_82904F78(arg0);
            break;
        case 2:
            func_82905078(arg0);
            break;
        case 7:
            func_82904824(arg0);
            func_82906748((u8 *)D_82919A08 + 0x24);
            break;
        case 8:
            func_829048A0(arg0);
            func_82906748((u8 *)D_82919A08 + 0x24);
            break;
        case 9:
            func_82904C28(arg0);
            func_82906748((u8 *)D_82919A08 + 0x24);
            break;
        case 10:
            func_82904D78((s32)arg0);
            func_82906748((u8 *)D_82919A08 + 0x24);
            break;
    }
}

/* mkdraft:func_829051AC begin */
extern void StageContext_SetClearColor(s32);
extern void StageFade_StartFromOpaque(s32);
extern void Save_GetRoundProgress(void *, s32);
extern void Save_SetRoundProgress(void *, s32);
extern void Save_CommitTypedRecord(s32, s32);
extern void Save_FlushDirtyBanks(void);
extern void Audio_PlayMusic(s32);

void func_829051AC(void) {

    StageContext_SetClearColor(1);
    StageFade_StartFromOpaque(0x10);
    if (D_82919C14->unk_06 != 0) {
        Save_GetRoundProgress(&D_82919C20, 1);
    } else {
        Save_GetRoundProgress(&D_82919C20, 0);
    }
    switch (*(u16 *)D_82919C14) {
        case 0:
            D_82919C20[6] |= 0xF;
            break;
        case 3:
            D_82919C20[9] |= 0xF;
            break;
        case 1:
            if (D_82919C14->unk_02 == 1) {
                D_82919C20[7] |= 1;
            }
            if (D_82919C14->unk_02 == 2) {
                D_82919C20[7] |= 2;
            }
            if (D_82919C14->unk_02 == 3) {
                D_82919C20[7] |= 4;
            }
            if (D_82919C14->unk_02 == 4) {
                D_82919C20[7] |= 8;
            }
            break;
        case 2:
            if (D_82919C14->unk_02 == 1) {
                D_82919C20[8] |= 1;
            }
            if (D_82919C14->unk_02 == 2) {
                D_82919C20[8] |= 2;
            }
            if (D_82919C14->unk_02 == 3) {
                D_82919C20[8] |= 4;
            }
            if (D_82919C14->unk_02 == 4) {
                D_82919C20[8] |= 8;
            }
            if (D_82919C14->unk_02 == 1) {
                D_82919D10 = D_82919C20[0x10];
                D_82919C20[0x10] = 0;
            }
            if (D_82919C14->unk_02 == 2) {
                D_82919D10 = D_82919C20[0x11];
                D_82919C20[0x11] = 0;
            }
            if (D_82919C14->unk_02 == 3) {
                D_82919D10 = D_82919C20[0x12];
                D_82919C20[0x12] = 0;
            }
            if (D_82919C14->unk_02 == 4) {
                D_82919D10 = D_82919C20[0x13];
                D_82919C20[0x13] = 0;
            }
            break;
    }
    if (D_82919C14->unk_06 != 0) {
        Save_SetRoundProgress(&D_82919C20, 1);
    } else {
        Save_SetRoundProgress(&D_82919C20, 0);
    }
    Save_CommitTypedRecord(0x14, 0);
    Save_FlushDirtyBanks();
    Audio_PlayMusic(0x46);
}
/* mkdraft:func_829051AC end */

void func_829053F8(void) {
    s32 var_s0;
    var_s0 = 1;
    do {
        Game_ReadInputs();
        func_829050C8(D_82918990);
        if ((D_80087200->buttonsPressed & 0xD000) && (*(s16 *)((u8 *)D_82918990 + 0x1068) == 0xA)) {
            var_s0 = 0;
        }
        func_82904208();
    } while (var_s0 != 0);
}

extern void StageFade_StartFromTransparent(s32);
extern void Audio_FadeOutMusic(s32);
void func_82905488(void) {
    s32 i;

    StageFade_StartFromTransparent(0x20);
    Audio_FadeOutMusic(0x20);
    for (i = 0; i < 0x20; i++) {
        Game_ReadInputs();
        func_829050C8(&D_82918990);
        func_82904208();
    }
}

/* mkdraft:func_829054F8 begin */
extern s32 ModelLibrary_Load(s32);
extern s32 ModelLibrary_BuildFirstModel(s32, s32);
extern s32 Save_EnsureBankLoaded(s32);
extern void ModelRenderer_InitDisplayRoots(void);

void func_829054F8(void) {
    s32 sp1C;
    s32 temp_v0;

    if (*(u16 *)D_82919C14 == 0) {
        D_82919C10 = 0;
    }
    if (*(u16 *)D_82919C14 == 3) {
        D_82919C10 = 1;
    }
    if (*(u16 *)D_82919C14 == 1) {
        if (D_82919C14->unk_02 == 1) {
            D_82919C10 = 2;
        }
        if (D_82919C14->unk_02 == 2) {
            D_82919C10 = 3;
        }
        if (D_82919C14->unk_02 == 3) {
            D_82919C10 = 4;
        }
        if (D_82919C14->unk_02 == 4) {
            D_82919C10 = 5;
        }
    }
    if (*(u16 *)D_82919C14 == 2) {
        if (D_82919C14->unk_02 == 1) {
            D_82919C10 = 6;
        }
        if (D_82919C14->unk_02 == 2) {
            D_82919C10 = 7;
        }
        if (D_82919C14->unk_02 == 3) {
            D_82919C10 = 8;
        }
        if (D_82919C14->unk_02 == 4) {
            D_82919C10 = 9;
        }
    }
    ModelLibrary_Load(*(s32 *)((u8 *)D_82911FD8 + (D_82919C10 * 0x14)));
    D_82919D24 = D_82919C14->unk_04;
    temp_v0 = MainPool_AllocState(main_pool_get_available(), 0);
    sp1C = temp_v0;
    D_82919D1C = ModelLibrary_BuildFirstModel(temp_v0, *(s32 *)((u8 *)D_82911FD8 + (D_82919C10 * 0x14)));
    MainPool_FinalizeAllocation(sp1C);
    func_82903444();
    ModelRenderer_InitDisplayRoots();
    func_8290379C(&D_82918990);
    Save_EnsureBankLoaded(3);
}
/* mkdraft:func_829054F8 end */

extern s32 StageContext_Allocate(s32, s32, s32, s32, s32, s32);
extern void StageContext_Activate(s32);
extern void StageContext_Deactivate(void);
extern void Font_Init(s32, s32);
extern s32 BinArchive_Open(s32, s32, s32, s32);
extern void ResourceManager_Init(s32);
extern void ResourceManager_LoadTextureFile(s32);
extern void func_8004C4B0(s32);
extern void Asset_LoadToSegment(s32, u8 *, u8 *, s32);
extern void func_80047610(void);
extern void func_8004C398(void);
extern void main_pool_pop_state(s32);
extern u8 D_1000000[];
extern u8 D_446E30[];
extern u8 D_447D00[];
s32 func_829056A4(void *arg0, void *arg1) {
    s32 sp24;
    main_pool_push_state(0x434150);
    Gfx_InitDisplayListBuffers(0x18000, 0);
    sp24 = StageContext_Allocate(0, 1, 3, 1, 2, 1);
    Font_Init(0x13, 0);
    sBinArchive = BinArchive_Open(RomTable_GetArchiveAddress(0x10), 0, 1, 1);
    D_82919C14 = (void *)arg1;
    ResourceManager_Init(0x23);
    ResourceManager_LoadTextureFile(0x43);
    ResourceManager_LoadTextureFile(0x93);
    func_8004C4B0(0x33);
    Asset_LoadToSegment(((u32)&D_1000000 & 0x0F000000) >> 24, &D_446E30, &D_447D00, 0);
    func_829054F8();
    StageContext_Activate(sp24);
    func_829051AC();
    func_829053F8();
    func_82905488();
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x434150);
    return 0;
}
