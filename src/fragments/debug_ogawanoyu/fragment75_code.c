#include "global.h"
#include "geo.h"
#include "fragment75.h"
#include "47580.h"
#include "8470.h"
#include "4CC20.h"
#include "3280.h"
#include "3FBE0.h"
#include "3A00.h"
#include "78D0.h"
#include "95C0.h"
#include "7A50.h"
#include "6DEC0.h"
#include "39C70.h"
#include "3EA20.h"
#include "65820.h"
#include "4420.h"
#include "geo.h"
#include "controller.h"

extern S1_unk_D_86002F58_004_000 D_8FA01D40[];


extern s32 Texture_GetWidth(u8 *);
extern s32 Texture_GetHeight(u8 *);
extern void Gfx_LoadMultiBlock(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_8FA00020(s16 x, s16 y, s16 w, s16 h) {
    static s16 D_8FA0208A;
    static s16 D_8FA0208C;
    static s16 D_8FA0208E;
    static s16 D_8FA02090;
    u8 *tex = (u8 *)D_8FA02028;
    u8 *img;
    s16 width;
    s16 height;
    s16 size;
    s16 fmt;

    img = Texture_GetData(tex);
    width = Texture_GetWidth(tex);
    height = Texture_GetHeight(tex);
    size = Texture_GetSize(tex);
    fmt = Texture_GetFormat(tex);

    gSPDisplayList(D_800D0510++, D_8FA01A38);
    gDPSetPrimColor(D_800D0510++, 0, 0x37, 0, 0, 0xFF, 0xFF);
    gDPSetEnvColor(D_800D0510++, 0, 0xFF, 0xFF, 0xFF);
    D_8FA0208A += 3;
    D_8FA0208C -= 1;
    D_8FA0208E -= 3;
    D_8FA02090 += 1;
    // The (s16)(u16) casts make IDO load each value once for both calls, as retail does.
    Gfx_LoadMultiBlock(img, 0, 0, fmt, (s16)(u16)size, (s16)(u16)width, (s16)(u16)height, 1, 0, 0, 0, 5, 5, 0xE, 0);
    Gfx_LoadMultiBlock(img, 0x100, 1, 4, (s16)(u16)size, (s16)(u16)width, (s16)(u16)height, 1, 0, 0, 0, 5, 5, 0xF, 0);
    gDPSetTileSize(D_800D0510++, 0, D_8FA0208A, D_8FA0208C, D_8FA0208A + width - 1, D_8FA0208C + height - 1);
    gDPSetTileSize(D_800D0510++, 1, D_8FA0208E, D_8FA02090, D_8FA0208E + width - 1, D_8FA02090 + height - 1);
    gSPTextureRectangle(D_800D0510++, x << 2, y << 2, (x + w) << 2, (y + h) << 2, 0, 0, 0, 0x200, 0x400);
}

/* mkdraft:func_8FA00380 begin */
u8 Save_GetAcademySectionClearFlag(s32);
u8 func_80054794();
s32 func_800547F4(u8);


void func_8FA00380(void) {
    u8 sp27;
    u8 sp26;
    u8 sp25;
    u8 sp24;
    u8 sp23;
    u8 sp22;
    u8 sp21;
    u8 sp20;
    u8 sp1F;
    u8 temp_v0;

    sp27 = Save_GetAcademySectionClearFlag(0);
    sp26 = Save_GetAcademySectionClearFlag(1);
    sp25 = Save_GetAcademySectionClearFlag(2);
    sp24 = Save_GetAcademySectionClearFlag(3);
    sp23 = Save_GetAcademySectionClearFlag(4);
    sp22 = Save_GetAcademySectionClearFlag(5);
    sp21 = Save_GetAcademySectionClearFlag(6);
    sp20 = Save_GetAcademySectionClearFlag(7);
    sp1F = Save_GetAcademySectionClearFlag(8);
    temp_v0 = func_80054794();
    D_8FA01990 = temp_v0;
    if ((sp24 == 1) && (sp27 == 1) && (sp21 == 1)) {
        D_8FA01990 |= 1;
    } else {
        D_8FA01990 &= 0xFE;
    }
    if ((sp23 == 1) && (sp26 == 1) && (sp20 == 1)) {
        D_8FA01990 |= 2;
    } else {
        D_8FA01990 &= 0xFD;
    }
    if ((sp22 == 1) && (sp25 == 1) && (sp1F == 1)) {
        D_8FA01990 |= 4;
    } else {
        D_8FA01990 &= 0xFB;
    }
    func_800547F4(D_8FA01990);
}
/* mkdraft:func_8FA00380 end */

extern void Vec3f_CalculateDistanceAngles(S1_Vec3f *, S1_Vec3f *, s32 *, s16 *, s16 *);
s32 func_8FA004CC(s32 arg0, SceneDirectionalLight *arg1) {
    s16 pad;
    s32 sp28;
    s16 sp26;
    s16 sp24;
    if (arg0 == 2) {
        Vec3f_CalculateDistanceAngles(&D_80094908->unk_60.at, &D_80094908->unk_60.eye, &sp28, &sp26, &sp24);
        arg1->pitch = (s16)(sp26 + DEG_TO_BINANG(45));
        arg1->yaw = (s16)(sp24 - DEG_TO_BINANG(45));
    }
    return 0;
}

s32 func_8FA00534(s32 arg0, SceneDirectionalLight *arg1) {
    s16 pad;
    s32 sp28;
    s16 sp26;
    s16 sp24;
    if (arg0 == 2) {
        Vec3f_CalculateDistanceAngles(&D_80094908->unk_60.at, &D_80094908->unk_60.eye, &sp28, &sp26, &sp24);
        arg1->pitch = (s16)(-DEG_TO_BINANG(45) - sp26);
        arg1->yaw = (s16)(sp24 + DEG_TO_BINANG(135));
    }
    return 0;
}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void Camera_ComputeEyeFromAngles(f32 *, s32 *, f32, s16, s32);
extern void GeoCamera_SetEyeAtUp(s32, s32, s32, s32, f32, f32, f32, s32);
extern void GeoCamera_SetPerspective(void *, f32, f32, f32);
void func_8FA005A0(f32 arg0, void *arg1) {
    f32 position[3];
    s32 output[3];

    Vec3f_SetComponentsDuplicate(position, 0.0f, 250.0f / arg0, 0.0f);
    Camera_ComputeEyeFromAngles(position, output, 1650.0f / arg0, *(s16 *)((u8 *)arg1 + 0), *(s16 *)((u8 *)arg1 + 2));
    GeoCamera_SetEyeAtUp(*(s32 *)((u8 *)(u32)D_8FA01D38 + 0xC), output[0], output[1], output[2], position[0], position[1], position[2], 0);
    GeoCamera_SetPerspective((void *)(u32)*(s32 *)((u8 *)(u32)D_8FA01D38 + 0xC), 30.0f, 100.0f / arg0, 12800.0f / arg0);
}

void func_8FA00694_padding(void) {}

extern u8* Icon_LoadForPokemon(u8*, s32, u8*);
extern s32 D_8FA01950[], D_8FA01958[];
void func_8FA0069C(void) {
    s32* asset;
    s32 offset;
    D_8FA020A0 = (u8*)main_pool_alloc(0x1900, 0);
    /* Keep this loop and its initialization on one physical line: IDO's
     * source-line scheduling otherwise delays the end-table address load. */
    asset = D_8FA01950; offset = 0; do { Icon_LoadForPokemon(offset + D_8FA020A0, *asset, 0); asset++; offset += 0xC80; } while (asset != D_8FA01958); }

void func_8FA0071C(void) {
}

extern s32 func_80054410(s32);
extern void func_8FA010B0(s16, s16, u8);
extern void func_8FA01110(s16);
extern s32 process_geo_layout(s32, void *);
extern void func_8FA005A0(f32, void *);
extern void PokeIcon_InitResourceArchives(void);
extern s32 PokeIcon_AllocLoadContext(s32);
extern void func_80041FA0(s32, u16, F75Arg4);
extern void SceneLoader_WaitModelLoad(s32);
extern void ModelAnim_SetResourceAnimation(s32, s32, s32);
extern void func_8003F3BC(s32, s32);
extern F75Arg4 D_8FA02040;
extern f32 D_8FA02044[1];
extern Vec3s D_8FA02048;
extern s32 D_8FA01950[];
void func_8FA00724(void) {
    s32 alloc;
    s32 i;

    alloc = MainPool_AllocState(main_pool_get_available(), 0);
    D_8FA02024 = 0;
    for (i = 0; i < 3; i++) {
        D_8FA02050[i] = 0;
    }
    for (i = 0; i < 7; i++) {
        D_8FA02050[0] |= (func_80054410(i) & 1) << i;
    }
    for (i = 0; i < 5; i++) {
        D_8FA02050[1] |= (func_80054410(i + 7) & 1) << i;
    }
    for (i = 0; i < 4; i++) {
        D_8FA02050[2] |= (func_80054410(i + 12) & 1) << i;
    }
    D_8FA02020[0] = 0;
    D_8FA02021[0] = 0;
    D_8FA02022[0] = 0;
    for (i = 0; i < 20; i++) {
        func_8FA010B0(0, i, 0);
        func_8FA010B0(1, i, 0);
        func_8FA010B0(2, i, 0);
    }
    for (i = 0; i < 3; i++) {
        func_8FA01110(i);
    }
    func_8FA00380();
    D_8FA01D38 = process_geo_layout(alloc, D_8FA01994);
    MainPool_FinalizeAllocation(alloc);
    D_8FA0202C = 4;
    D_8FA02030 = 0;
    // Reading both globals back (instead of `= 4`) adds the two ugen temp
    // allocations retail has before the D_800948DC copy.
    D_8FA02034 = D_8FA0202C + D_8FA02030;
    D_8FA02040.w = 0;
    D_8FA02044[0] = 5.0f;
    D_8FA02048 = D_800948DC;
    func_8FA005A0(D_8FA02044[0], &D_8FA02048);
    ModelRenderer_InitDisplayRoots();
    PokeIcon_InitResourceArchives();
    for (i = 0; i < 2; i++) {
        D_8FA02010 = (s32)&D_8FA01D40[i];
        D_8FA02034 = D_8FA01950[i];
        ModelRenderer_AttachDisplayObject((void *)D_8FA02010);
        *(f32 *)(D_8FA02010 + 0x24) = (i - 1) * 50.0f;
        *(f32 *)(D_8FA02010 + 0x28) = 0.0f;
        *(f32 *)(D_8FA02010 + 0x2C) = 0.0f;
        D_8FA02014 = D_8FA01D30[i] = PokeIcon_AllocLoadContext(1);
        func_80041FA0(D_8FA02014, D_8FA02034, D_8FA02040);
        SceneLoader_WaitModelLoad(D_8FA02014);
        D_8FA02038 = 0;
        // Reading D_8FA02038 back raises its uopt priority so its address gets s3.
        D_8FA0203C = D_8FA02038;
        ModelRenderer_ClearDisplayObject(D_8FA02010);
        Model_InitDisplayObject(D_8FA02010, 0, D_8FA02034, **(s32 **)(*(s32 *)(D_8FA02014 + 0x38) + 8));
        ModelAnim_SetResourceAnimation(D_8FA02014, D_8FA02010, D_8FA02038);
        func_8003F3BC(D_8FA02010, 0);
    }
    func_8FA0069C();
    func_8FA00380();
    Font_ClearItemGroups(D_8FA02058, 2);
    Font_SetItemGroups(D_8FA02058, 2);
}


void func_8FA00AC0(void) {
}

extern s32 func_80054410(s32);
extern u8 Save_GetAcademySectionClearFlag(s32);
extern u8 Save_GetAcademyItemFlags(void);
void func_8FA00AC8(void) {
    s32 pad; // FAKE
    u8 b5C[16];
    u8 b4C[16]; // FAKE size
    s32 i;

    D_8FA02014 = D_8FA01D30[0];
    Font_ResetDrawState();
    Font_SetActive(2, 0);
    Font_SetEnvColor(255, 255, 255, 255);
    // "モデル %dK" in EUC-JP (asm-processor no longer runs on this file to convert it).
    Font_Printf(30, 190, "\xA5\xE2\xA5\xC7\xA5\xEB %dK", (u32)(*(s32 *)(D_8FA02014 + 0x2C) + 0x3FF) >> 10);
    // "アニメ %dK" in EUC-JP.
    Font_Printf(30, 210, "\xA5\xA2\xA5\xCB\xA5\xE1 %dK", (u32)(*(s32 *)(D_8FA02014 + 0x34) + 0x3FF) >> 10);
    {
        u8 *p;
        for (i = 0, p = b5C; i < 16; i++) {
            *p = func_80054410(i);
            p++;
        }
        for (i = 0, p = b4C; i < 9; i++) {
            *p = Save_GetAcademySectionClearFlag(i);
            p++;
        }
    }
    HAL_Printf(D_8FA01988 + 10, D_8FA0198C, "Item flag = 0x%02X", Save_GetAcademyItemFlags());
    HAL_Printf(D_8FA01988 + 10, D_8FA0198C + 10, "Battle 1 = %02X %02X %02X %02X %02X %02X %02X", b5C[0], b5C[1], b5C[2], b5C[3], b5C[4], b5C[5], b5C[6]);
    HAL_Printf(D_8FA01988 + 10, D_8FA0198C + 20, "Battle 2 = %02X %02X %02X %02X %02X", b5C[7], b5C[8], b5C[9], b5C[10], b5C[11]);
    HAL_Printf(D_8FA01988 + 10, D_8FA0198C + 30, "Battle 3 = %02X %02X %02X %02X", b5C[12], b5C[13], b5C[14], b5C[15]);
    HAL_Printf(D_8FA01988 + 10, D_8FA0198C + 40, "Battle Class 0x%02X, 0x%02X, 0x%02X", b4C[0], b4C[1], b4C[2]);
    HAL_Printf(D_8FA01988 + 10, D_8FA0198C + 50, "Kentei Class 0x%02X, 0x%02X, 0x%02X", b4C[3], b4C[4], b4C[5]);
    HAL_Printf(D_8FA01988 + 10, D_8FA0198C + 60, "Ohanashi 0x%02X, 0x%02X, 0x%02X", D_8FA02020[0], D_8FA02021[0], D_8FA02022[0]);
    HAL_Printf(D_8FA01988 + 10, D_8FA0198C + 70, "MEDAL 0x%02X", D_8FA01990);
    HAL_Printf(D_8FA01988, D_8FA0198C + D_8FA01984 * 10, ">");
    Font_EndDraw();
}

// Not referenced by code or data (debug format strings); they follow func_8FA00AC8's strings in .rodata.
const char D_8FA01BCC[] = "ogCheckFlashFaceIconAll_debug  class = %d \n";
const char D_8FA01BF8[] = "UNI_EFFWK_TYPE %d\n";
const char D_8FA01C0C[] = "ZANZOU_WK_TYPE     %d  *  %d = %d\n";
const char D_8FA01C30[] = "STAR_WK_TYPE       %d  *  %d = %d\n";
const char D_8FA01C54[] = "KIRAKIRA_WK_TYPE   %d  *  %d = %d\n";
const char D_8FA01C78[] = "BEAM_WIRE_WK_TYPE            %d\n";
const char D_8FA01C9C[] = "KIRAKIRA_KARTEN_TAPE_WK_TYPE\t%d\n";
const char D_8FA01CC0[] = "TAPE_WK_TYPE\t%d * %d = %d\n";
const char D_8FA01CDC[] = "--- Ogawa No Yu   GameProc() start ---\n";


extern void BgStage_DrawFrame(void);
extern void func_8003C6B8(s32);
extern void func_8FA00020(s16, s16, s16, s16);
extern void func_8FA00AC8(void);

extern s32 D_8FA01D30[];
extern s32 D_8FA01D38;
extern s32 D_8FA02010;
extern s32 D_8FA02014;
extern s32 D_8FA02024;
extern s32 D_8FA02038;



void func_8FA00E2C(void) {
    u8 *anim;
    s32 *entry;
    s32 *end;

    entry = D_8FA01D30; // FAKE: dead store, re-initialised after the three calls. Without it IDO
                        // gives entry s1 and anim s0 instead of entry s0 and anim s1 (score 70).
    BgStage_DrawFrame();
    GfxImage_FillCurrent(&D_800D0510, 0x5295);
    FrameCounter_Update();
    anim = D_8FA01D40; entry = D_8FA01D30; end = &D_8FA01D38; do {
        D_8FA02014 = *entry;
        D_8FA02010 = (s32)anim;
        if ((D_8FA02038 >= 2) && (ModelAnim_IsFinished(anim) != 0)) {
            D_8FA02038 = 0;
            if (D_8FA02038 == 0) { } // FAKE: empty block. Needed together with the one below to
                                     // color the three globals s2/s3/s4 (score 40 without this).
            ModelAnim_SetResourceAnimation(D_8FA02014, D_8FA02010, 0);
        }
        if (D_8FA02010 == 0) { } // FAKE: empty block (score 60 without it; without both, 60).
        entry++;
        anim += 0x168;
    } while (entry != end);
    GeoRender_AdvanceFrameCounter();
    func_8003C6B8(D_8FA01D38);
    func_8FA00020(0xC8, 0x8C, 0x40, 0x40);
    func_8FA00AC8();
    BgStage_AdvanceFrame();
    D_8FA02024 += 1;
}

/* mkdraft:func_8FA00F4C begin */

extern void func_8FA005A0(f32, void *);


void func_8FA00F4C(void)
{
  u8 *context = D_80087200;
  unsigned int new_var2;
  f32 stick;
  // FAKE: a named zero keeps the stick comparisons in `c.eq.s $f2,$f0` operand
  // order ($f2 holds the zero constant); with an inline 0.0f literal the diff
  // score is 20.
  f32 zero = 0.0f;
  if ((*((u16 *) (context + 6))) & 4)
  {
    D_8FA02044[0] -= 0.1f;
    if (D_8FA02044[0] < 0.1f)
    {
      D_8FA02044[0] = 0.1f;
    }
  }
  if ((*((u16 *) (context + 6))) & 8)
  {
    D_8FA02044[0] += 0.1f;
    if (D_8FA02044[0] > 100.0f)
    {
      D_8FA02044[0] = 100.0f;
    }
  }
  stick = *((f32 *) (context + 0x18));
  if (zero != stick)
  {
    // FAKE: the (short) cast truncates the scaled stick value with
    // trunc.w.s/mfc1 before the s16 store; without both casts the diff score
    // is 70.
    new_var2 = (s32) ((short) (stick * 32.0f));
    D_8FA02048.y -= new_var2;
  }
  stick = *((f32 *) (context + 0x1C));
  if (zero != stick)
  {
    D_8FA02048.x += (s32) ((short) (stick * 32.0f));
    if (D_8FA02048.x >= 0x3F01)
    {
      D_8FA02048.x = 0x3F00;
    }
    if (D_8FA02048.x < (-0x3F00))
    {
      D_8FA02048.x = -0x3F00;
    }
  }
  func_8FA005A0(D_8FA02044[0], &D_8FA02048);
}
/* mkdraft:func_8FA00F4C end */

u8 Save_GetAcademyEntry(s32);
extern void func_800542E4(s16, s32);
void func_8FA010B0(s16 arg0, s16 arg1, u8 arg2) {
    s32 temp_a0;
    s32 temp_v1;
    s32 var_a1;

    temp_v1 = (1 << arg0) & 0xFF;
    temp_a0 = Save_GetAcademyEntry(arg1) & ~temp_v1;
    var_a1 = temp_a0 & 0xFF;
    if (arg2 != 0) {
        var_a1 = (temp_a0 | temp_v1) & 0xFF;
    }
    func_800542E4(arg1, var_a1);
}

/* mkdraft:func_8FA01110 begin */
extern u8 Save_GetAcademyEntry(s32);
extern s32 Save_SetAcademySectionClearFlag(s32, u8);

// Store 1 in saved-block byte 6 + arg0 when bit arg0 of every progress byte
// returned by Save_GetAcademyEntry(i) is set, otherwise store 0. Mode 0 covers 20
// progress bytes; modes 1 and 2 cover 11.
//!bug: an arg0 outside 0..2 uses the uninitialized count.
//@src/517E0.c


void func_8FA01110(s16 arg0) {
    s32 i;
    u8 all;
    s16 count;

    switch (arg0) {
    case 0: count = 20; break;
    case 1: count = 11; break;
    case 2: count = 11; break;
    }
    all = 1;
    for (i = 0; i < count; i++) {
        all &= (u8)((Save_GetAcademyEntry(i) >> arg0) & 1);
    }
    if (all == 1) {
        switch (arg0) {
        case 0: Save_SetAcademySectionClearFlag(6, 1); break;
        case 1: Save_SetAcademySectionClearFlag(7, 1); break;
        case 2: Save_SetAcademySectionClearFlag(8, 1); break;
        }
    } else {
        switch (arg0) {
        case 0: Save_SetAcademySectionClearFlag(6, 0); break;
        case 1: Save_SetAcademySectionClearFlag(7, 0); break;
        case 2: Save_SetAcademySectionClearFlag(8, 0); break;
        }
    }
}
/* mkdraft:func_8FA01110 end */

/* mkdraft:func_8FA0125C begin */
extern u8 Save_GetAcademyItemFlags(void);
extern s32 Save_SetAcademyItemFlags(u8 arg0);
extern s32 func_80054488(s32 arg0, u8 arg1);
extern u8 Save_GetAcademySectionClearFlag(s32 arg0);
extern s32 Save_SetAcademySectionClearFlag(s32 arg0, u8 arg1);
extern void func_8FA01110(s16 arg0);



s32 func_8FA0125C(void) {
    s32 i;
    s32 pressed = 0;
    // FAKE: unreferenced byte of local storage; it reserves 0x27(sp), which puts the only
    // stored u8 flag (flag3) at 0x24(sp) as in the target. With the three flags alone,
    // flag3 lands at 0x25(sp). diff score 2 without it.
    u8 unused;
    u8 flag1;
    u8 flag2;
    u8 flag3;
    u8 *input = D_80087200;

    if ((*(u16 *)(input + 8) & 0x4000) != 0) {
        pressed = 1;
    }

    if ((*(u16 *)(input + 12) & 0x800) != 0) {
        if (D_8FA01984 > 0) {
            D_8FA01984 -= 1;
        }
    }

    if ((*(u16 *)(input + 12) & 0x400) != 0) {
        if (D_8FA01984 < 6) {
            D_8FA01984 += 1;
        }
    }

    if ((*(u16 *)(input + 8) & 0x8000) != 0) {
        switch (D_8FA01984) {
        case 0:
            if (!Save_GetAcademyItemFlags()) {
                Save_SetAcademyItemFlags(0xFF);
            } else {
                Save_SetAcademyItemFlags(0);
            }
            break;
        case 1:
            D_8FA02050[0] = (D_8FA02050[0] << 1) | 1;
            if (D_8FA02050[0] == 0xFF) {
                D_8FA02050[0] = 0;
            }
            for (i = 0; i < 7; i++) {
                func_80054488(i, (D_8FA02050[0] >> i) & 1);
            }
            if (D_8FA02050[0] == 0x7F) {
                Save_SetAcademySectionClearFlag(0, 1);
            } else {
                Save_SetAcademySectionClearFlag(0, 0);
            }
            func_8FA00380();
            break;
        case 2:
            D_8FA02050[1] = (D_8FA02050[1] << 1) | 1;
            if (D_8FA02050[1] == 0x3F) {
                D_8FA02050[1] = 0;
            }
            for (i = 0; i < 5; i++) {
                func_80054488(i + 7, (D_8FA02050[1] >> i) & 1);
            }
            if (D_8FA02050[1] == 0x1F) {
                Save_SetAcademySectionClearFlag(1, 1);
            } else {
                Save_SetAcademySectionClearFlag(1, 0);
            }
            func_8FA00380();
            break;
        case 3:
            D_8FA02050[2] = (D_8FA02050[2] << 1) | 1;
            if (D_8FA02050[2] == 0x1F) {
                D_8FA02050[2] = 0;
            }
            for (i = 0; i < 4; i++) {
                func_80054488(i + 12, (D_8FA02050[2] >> i) & 1);
            }
            if (D_8FA02050[2] == 0xF) {
                Save_SetAcademySectionClearFlag(2, 1);
            } else {
                Save_SetAcademySectionClearFlag(2, 0);
            }
            func_8FA00380();
            break;
        case 4:
            break;
        case 5:
            flag1 = Save_GetAcademySectionClearFlag(3);
            flag2 = Save_GetAcademySectionClearFlag(4);
            flag3 = Save_GetAcademySectionClearFlag(5);
            if (flag1 == 0 && flag2 == 0 && flag3 == 0) {
                flag1 = 1;
            } else if (flag1 == 1 && flag2 == 0 && flag3 == 0) {
                flag2 = 1;
            } else if (flag1 == 1 && flag2 == 1 && flag3 == 0) {
                flag3 = 1;
            } else {
                flag1 = 0;
                flag2 = 0;
                flag3 = 0;
            }
            Save_SetAcademySectionClearFlag(3, flag1);
            Save_SetAcademySectionClearFlag(4, flag2);
            Save_SetAcademySectionClearFlag(5, flag3);
            func_8FA00380();
            break;
        case 6:
            if (D_8FA02020[0] == 0 && D_8FA02021[0] == 0 && D_8FA02022[0] == 0) {
                D_8FA02020[0] = 1;
            } else if (D_8FA02020[0] == 1 && D_8FA02021[0] == 0 && D_8FA02022[0] == 0) {
                D_8FA02021[0] = 1;
            } else if (D_8FA02020[0] == 1 && D_8FA02021[0] == 1 && D_8FA02022[0] == 0) {
                D_8FA02022[0] = 1;
            } else {
                D_8FA02020[0] = 0;
                D_8FA02021[0] = 0;
                D_8FA02022[0] = 0;
            }
            for (i = 0; i < 20; i++) {
                func_8FA010B0(0, i, D_8FA02020[0]);
                func_8FA010B0(1, i, D_8FA02021[0]);
                func_8FA010B0(2, i, D_8FA02022[0]);
            }
            for (i = 0; i < 3; i++) {
                func_8FA01110(i);
            }
            func_8FA00380();
            break;
        }
    }
    return pressed;
}
/* mkdraft:func_8FA0125C end */


// Same code as fragment63's func_87E0132C; in state 1 GS advances to state 2 and
// starts StageFade_StartFromTransparent(5) when func_8FA0125C returns 1.
//@src/fragments/63/fragment63_303990.c
s32 func_8FA01718(s32 arg0) {
    // FAKE: volatile keeps sp1C in its stack slot like the original, where no call takes its
    // address; diff score 1939 without it.
    volatile s32 sp1C;

    sp1C = arg0;
    switch (arg0) {                                 /* irregular */
    case 0:
        if (StageContext_GetFadeMode() == 0) {
            sp1C = 1;
        }
        break;
    case 1:
        if (func_8FA0125C() == 1) {
            sp1C = 2;
            StageFade_StartFromTransparent(5);
        }
        break;
    case 2:
        if (StageContext_GetFadeMode() == 1) {
            sp1C = 3;
        }
        break;
    }
    return sp1C;
}

// Empty function at 0x8FA017B0, inside the asm file of func_8FA01718.
void func_8FA017B0(void) {
}

extern void func_8FA00F4C(void);
extern s32 func_8FA01718(s32);
extern s32 Save_EnsureBankLoaded(s32);
extern s32 Save_FlushBank(s32);
extern u8 D_1000000[],D_446E30[],D_447D00[];
extern void Save_CommitTypedRecord(s32,s32);
extern void func_80047610(void);
void func_8FA017B8(void) {
    s32 state = 0;
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(5);
    do {
        Game_ReadInputs();
        if (state == 1) {
            func_8FA00F4C();
        }
        func_8FA00E2C();
        state = func_8FA01718(state);
    } while (state != 3);
}

s32 fragment75_main(s32 arg0, s32 arg1) {
    s32 configuration;
    main_pool_push_state(0x4D444C56);
    Save_EnsureBankLoaded(3);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    configuration = StageContext_Allocate(0, 1, 3, 1, 3, 1);
    ResourceManager_Init(9);
    ResourceManager_LoadTextureFile(0x99);
    D_8FA02028 = ResourceManager_GetTexture(0x99, 2);
    Font_Init(3, 0);
    Asset_LoadToSegment(((u32)D_1000000 & 0x0F000000) >> 24, D_446E30, D_447D00, 0);
    func_8FA00724();
    StageContext_Activate(configuration);
    func_8FA017B8();
    StageContext_Deactivate();
    Save_CommitTypedRecord(0x13, 0);
    Save_FlushBank(3);
    func_80047610();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x4D444C56);
    return 0;
}
