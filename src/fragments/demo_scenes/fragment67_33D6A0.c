#include "global.h"
#include "controller.h"
#include "fragment67.h"
#include "3FBE0.h"
#include "3EA20.h"
#include "36300.h"
#include "39C70.h"
#include "6670.h"
#include "65820.h"
#include "3A00.h"
#include "44E70.h"
#include "7A50.h"
#include "25B20.h"
#include "3280.h"


s32 func_82900BA0(s32 arg0, void *arg1) {
    if (arg0 == 2) {
        (*(s16 *)((u8 *)(arg1) + (0x1C))) = (s16) (D_829188A8 + 0x2000);
        (*(s16 *)((u8 *)(arg1) + (0x1E))) = (s16) (D_829188AA - 0x2000);
    }
    return 0;
}


s32 func_82900BD0(s32 arg0, void *arg1) {
    if (arg0 == 2) {
        (*(s16 *)((u8 *)(arg1) + (0x1C))) = (s16) (-0x2000 - D_829188A8);
        (*(s16 *)((u8 *)(arg1) + (0x1E))) = (s16) (D_829188AA + 0x6000);
    }
    return 0;
}

extern void PokeIcon_InitResourceArchives(void);
extern s32 PokeIcon_AllocLoadContext(s32);
void func_82900C04(s32 arg0) {
    PokeIcon_InitResourceArchives();
    ModelRenderer_AttachDisplayObject((s32)((u8 *)(u32)arg0 + 4));
    *(s32 *)(u32)arg0 = PokeIcon_AllocLoadContext(5);
}


extern void func_80041FA0(s32, u16, Func80041FA0State);
extern void SceneLoader_WaitModelLoad(s32 arg0);
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void ModelAnim_SetResourceAnimation(s32, s32, s32);


void func_82900C40(s32 arg0) {
    Func82900C40Frame frame;

    frame.state.word = D_82911E34;
    frame.temp = (s32)((void *)arg0) + 4;
    ModelRenderer_ClearDisplayObject(frame.temp);
    func_80041FA0(*(s32 *)((void *)arg0),
                 *(u16 *)((u8 *)D_82911C60 + (D_82918858 * 0x14)), frame.state);
    SceneLoader_WaitModelLoad(*(s32 *)((void *)arg0));
    Model_InitDisplayObject(frame.temp, 0,
                  *(s16 *)((u8 *)D_82911C60 + (D_82918858 * 0x14)),
                  *(s32 *)((u8 *)*(s32 **)((u8 *)*(s32 **)((u8 *)*(void **)(void *)arg0 + 0x38) + 8)));
    *(u8 *)((u8 *)((void *)arg0) + 6) &= 0xFFBF;
    ModelAnim_SetResourceAnimation(*(s32 *)((void *)arg0), frame.temp, 0);
    Vec3f_SetComponentsDuplicate(
        (f32 *)((u8 *)((void *)arg0) + 0x28),
        0.0f, *(f32 *)((u8 *)&D_82911B94 + (D_82918858 * 0x1C)), 0.0f);
    Vec3s_SetComponents(
        (s16 *)((u8 *)((void *)arg0) + 0x22),
        0, *(s16 *)((u8 *)&D_82911B98 + (D_82918858 * 0x1C)), 0);
    *(u8 *)((u8 *)((void *)arg0) + 0x1A2) = 0;
    D_829188C8 = 0;
}

extern Fragment67CameraPreset D_82911B80[];
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_800371B4(void *, void *, f32, s16, s32);
void func_82900D78(void) {
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)D_829188A0 + 0xB4), D_82911B80[D_82918858].x, D_82911B80[D_82918858].y,
                                 D_82911B80[D_82918858].z);
    D_829188A8 = D_82911B80[D_82918858].pitch;
    D_829188AA = D_82911B80[D_82918858].yaw;
    D_829188AC = D_82911B80[D_82918858].dist;
    func_800371B4((u8 *)D_829188A0 + 0xB4, (u8 *)D_829188A0 + 0xA8, D_829188AC, D_829188A8, D_829188AA);
}

void func_82900E54(void) {
    *(s16 *)(D_829188C0 + 0) = *(s16 *)(D_82911D70 + D_82918858 * 8 + 0);
    *(s16 *)(D_829188C0 + 2) = *(s16 *)(D_82911D70 + D_82918858 * 8 + 2);
    *(s16 *)(D_829188C0 + 4) = *(s16 *)(D_82911D70 + D_82918858 * 8 + 4);
    *(s16 *)(D_829188C0 + 6) = *(s16 *)(D_82911D70 + D_82918858 * 8 + 6);
}

void func_82900E98(void) {
    D_829188B0[0] = ((s16 *)((u8 *)D_82911D00 + D_82918858 * 14))[0];
    D_829188B0[1] = ((s16 *)((u8 *)D_82911D00 + D_82918858 * 14))[1];
    D_829188B0[2] = ((s16 *)((u8 *)D_82911D00 + D_82918858 * 14))[2];
    D_829188B0[3] = ((s16 *)((u8 *)D_82911D00 + D_82918858 * 14))[3];
    D_829188B0[4] = ((s16 *)((u8 *)D_82911D00 + D_82918858 * 14))[4];
    D_829188B0[5] = ((s16 *)((u8 *)D_82911D00 + D_82918858 * 14))[5];
    D_829188B0[6] = ((s16 *)((u8 *)D_82911D00 + D_82918858 * 14))[6];
}

extern void GeoCamera_SetViewport(void *, s16, s16, s16, s16);
extern void GeoCamera_SetPerspective(void *, s32, f32, f32);
extern void GeoCamera_SetEyeAtUp(void *, s32, s32, s32, f32, f32, f32, s32);
void func_82900EFC(void) {
    GeoCamera_SetViewport(
        D_829188A0,
        D_829188A0->unk_1C,
        D_829188A0->unk_1E,
        D_829188A0->unk_20,
        D_829188A0->unk_22);
    GeoCamera_SetPerspective(
        D_829188A0,
        D_829188A0->unk_2C,
        20.0f,
        6400.0f);
    GeoCamera_SetEyeAtUp(
        D_829188A0,
        D_829188A0->unk_A8,
        D_829188A0->unk_AC,
        D_829188A0->unk_B0,
        D_829188A0->unk_B4,
        D_829188A0->unk_B8,
        D_829188A0->unk_BC,
        0);
}

extern void func_82900EFC();
void func_82900F80(void) {
    (D_829188A0->unk_1C) = (s16) (*(s16 *)((u8 *)(D_829188C0) + (0)));
    (D_829188A0->unk_1E) = (s16) (*(s16 *)((u8 *)(D_829188C0) + (2)));
    (D_829188A0->unk_20) = (s16) (*(s16 *)((u8 *)(D_829188C0) + (4)));
    (D_829188A0->unk_22) = (s16) (*(s16 *)((u8 *)(D_829188C0) + (6)));
    func_82900EFC();
}

extern void func_82900D78();
extern void func_82900E98();
extern void func_8290299C(u8);
extern void func_82900C40(s32);
void func_82900FDC(void) {
    func_82900C40(D_8291889C);
    func_82900D78();
    func_82900E98();
    func_82900E54();
    func_82900F80();
    func_8290299C(D_82918859);
}

extern void func_8003F3BC(s32, s32);


void func_8290102C(void) {
    s32 frame;

    if (D_8291889C[0x1A2] != 0) {
        return;
    }
    if (D_829188C8 == 0) {
        frame = *(u16 *)(*(u8 **)(D_8291889C + 0x48) + 0xA);
        ModelAnim_SetFrame((s32)(D_8291889C + 4),
                           (s16)((D_82911C6A[D_82918858 * 0x14] / frame + 1) * frame - D_82911C6A[D_82918858 * 0x14]));
    }
    if (D_829188C8 == D_82911C60[D_82918858 * 0x14 + 0xA]) {
        ModelAnim_SetResourceAnimation(*(s32 *)D_8291889C, (s32)(D_8291889C + 4), D_82911C60[D_82918858 * 0x14 + 9]);
        ModelAnim_SetFrame((s32)(D_8291889C + 4), D_82911C6B[D_82918858 * 0x14]);
        func_8003F3BC((s32)(D_8291889C + 4), D_82911C68[D_82918858 * 0x14]);
        D_829188C8 = D_82911C6B[D_82918858 * 0x14];
        D_8291889C[0x1A2] = 1;
    } else {
        D_829188C8 = D_829188C8 + 1;
    }
}

extern s32 ModelAnim_IsAnimationDone(s32);
extern void func_8003F3BC(s32, s32);

// D_8291889C points at a model record: word 0 is passed with the record's
// +4 animation state to ModelAnim_SetResourceAnimation, and byte 0x1A2 gates the update.
// Switch on D_82918858 (its table jtbl_829173E0 is in this object's .rodata).
void func_829011D0(void) {
    if (*(u8 *)((u8 *)D_8291889C + 0x1A2) != 0) {
        if (ModelAnim_IsAnimationDone(D_8291889C + 4) != 0) {
            ModelAnim_SetResourceAnimation(*(s32 *)D_8291889C, D_8291889C + 4, 0);
            ModelAnim_SetFrame(D_8291889C + 4, 0);
        }
        switch (D_82918858) {
            case 1:
                if (ModelAnim_IsEventTrackDone(D_8291889C + 4) != 0) {
                    func_8003F3BC(D_8291889C + 4, 0xFF);
                }
                break;
            case 2:
            case 3:
            case 5:
            case 7:
                if ((D_829188C8 % 50) == 0) {
                    func_8003F3BC(D_8291889C + 4, 0);
                    ModelAnim_SetEventFrame(D_8291889C + 4, 0);
                }
                break;
        }
        D_829188C8 += 1;
    }
}

/* mkdraft:func_829012E4 begin */
/* mkdraft:func_829012E4 begin */

// FAKE: falls off the end without returning a value. The m2c block below declares
// func_829012E4 as M2C_UNK (s32), but the original body stops after the six stores
// and the caller (func_82901C98) discards the result. The undefined return value
// is what keeps D_82918868's address in $v0 instead of $v1, which selects the
// target store order (0, 0x18, 8, 4, 0x20, 0x1C) and the delay-slot store at 0x1C.
// Writing `return (s32) D_82918868;` scores 66; wrapping the body in do/while (0)
// with that return scores 36.


s32 func_829012E4(void) {
    s16 x;
    s16 z;

    x = (s16) (D_829188B0[3] + D_829188B0[1] / 2);
    z = (s16) (D_829188B0[4] + D_829188B0[2] / 2);
    Vec3f_SetComponentsDuplicate(&D_829188D0, (f32) x, 0.0f, (f32) z);
    func_800371B4(&D_829188D0, D_829188E0, *(f32 *) (D_82918868 + 0x2C), *(s16 *) (D_82918868 + 0x24), *(s16 *) (D_82918868 + 0x26));
    *(f32 *) (D_82918868 + 0) = *(f32 *) (D_829188E0 + 0);
    *(f32 *) (D_82918868 + 0x18) = ((f32) x - *(f32 *) (D_829188E0 + 0)) * 2;
    *(f32 *) (D_82918868 + 8) = *(f32 *) (D_829188E0 + 8);
    *(f32 *) (D_82918868 + 4) = 0.0f;
    *(f32 *) (D_82918868 + 0x20) = ((f32) z - *(f32 *) (D_829188E0 + 8)) * 2;
    *(f32 *) (D_82918868 + 0x1C) = 0.0f;
}
/* mkdraft:func_829012E4 end */

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
extern void func_82900E98(void);
void func_829013F8(void) {
    D_829188A0 = *(void **)((u8 *)(u32)D_829188A4 + 0xC);
    D_829188A8 = 0;
    D_829188AA = 0;
    D_829188AC = 0x96;
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)D_829188A0 + 0xB4), 0.0f, 50.0f, 0.0f);
    Camera_ComputeEyeFromAngles((u8 *)D_829188A0 + 0xB4, (u8 *)D_829188A0 + 0xA8, (f32)D_829188AC, D_829188A8, (s32)D_829188AA);
    D_829188A0->unk_34 = 40.0f;
    D_829188A0->unk_38 = 6400.0f;
    *(f32 *)((u8 *)D_829188A0 + 0x2C) = 45.0f;
    func_82900D78();
    func_82900E98();
    func_82900E54();
    func_82900F80();
}

void func_829014F4(void) {
    D_82918868[0x32] = 0;
    D_82918868[0x30] = 0;
    D_82918868[0x31] = 3;
}

extern void func_82900C04(s32);
void func_82901510(u8 *arg0) {
    D_829188EC = 1;
    func_829014F4();
    func_82900C04(D_8291889C);
    func_82900C40(D_8291889C);
}

extern s32 ResourceManager_GetTexture(s32, s32);
extern void func_829000F8(u8, u8, u8, u8);
extern void func_82900AFC(s16, s16, u16, u16, s32);
extern void func_82900254(s16, s16, u16, u16, s16, s16, s16, s16);
void func_82901554(s16 arg0, s16 arg1, u16 arg2, u16 arg3) {
    s32 var_v0;

    var_v0 = ResourceManager_GetTexture(344, 0);
    func_829000A0();
    gDPSetCombineLERP(D_800D0510++, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0,
                     0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0);
    func_829000F8(0, 0, 0, 255);
    func_82900AFC(arg0, arg1, arg2, arg3, var_v0);
    func_82900254(arg0, arg1, arg2, arg3, D_829188B0[3], D_829188B0[4], D_829188B0[1], D_829188B0[2]);
}

void func_82901628(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    gSPDisplayList(D_800D0510++, D_80094D90);
    Gfx_FillRectRgb(arg0, arg1, arg2, arg3, 0, 0, 0);
}
void func_82901628_padding(void) {}

/* mkdraft:func_829016B0 begin */
extern void func_82901554(s16, s16, u16, u16);
extern void func_82901628(s16, s16, s16, s16);

// Draws the transition strips for the mode in D_82918868[0x31] once the fade state
// machine in D_82918868[0x32] is running: mode 0 covers the whole screen through
// func_82901554, modes 1 and 2 draw the two inset strips through func_82901628, and
// mode 3 draws nothing. D_82918868[0x30] suppresses drawing for the whole frame.


void func_829016B0(void) {
    if (D_82918868[0x30] != 0) {
        return;
    }
    if (D_82918868[0x31] != 0 && D_82918868[0x32] == 3) {
        return;
    }
    if (D_82918868[0x32] == 0) {
        return;
    }
    switch (D_82918868[0x31]) {
    case 0:
        func_82901554((u16)*(f32 *)(D_82918868 + 0x0), (u16)*(f32 *)(D_82918868 + 0x8),
                      (u16)*(f32 *)(D_82918868 + 0x18), (u16)*(f32 *)(D_82918868 + 0x20));
        return;
    case 1:
        func_82901628(D_829188B0[3], D_829188B0[4],
                      (s16)((s32)*(f32 *)(D_82918868 + 0x4)) - D_829188B0[5], D_829188B0[2]);
        func_82901628((s16)*(f32 *)(D_82918868 + 0x10), D_829188B0[4],
                      (s16)(D_829188B0[6] - (s16)*(f32 *)(D_82918868 + 0x10)), D_829188B0[2]);
        return;
    case 2:
        func_82901628(D_829188B0[3], D_829188B0[4], D_829188B0[1],
                      (s16)((s32)*(f32 *)(D_82918868 + 0x4)) - D_829188B0[5]);
        func_82901628(D_829188B0[3], (s16)*(f32 *)(D_82918868 + 0x10), D_829188B0[1],
                      (s16)(D_829188B0[6] - (s16)*(f32 *)(D_82918868 + 0x10)));
        return;
    case 3:
        return;
    }
}
/* mkdraft:func_829016B0 end */

extern void func_82902EC0(u8, s16, s16, s16, s32);
void func_82901A6C(void) {
    if (D_82918868[0x31] != 3 && D_82918868[0x32] != 0 && D_82918868[0x32] != 6) {
        func_82902EC0(D_82918859, D_829188B0[3], D_829188B0[4], D_829188B0[1], D_829188B0[2]);
        Geo_RenderRootNode(D_829188A4);
    }
}

#ifndef VERSION_JP
/* mkdraft:func_82901AE0 begin */
extern void *Text_GetString(s32 arg0, s32 arg1);
extern s32 Font_MeasureTextExtent(s32 font, s32 flags, const char *format, ...);
extern void Font_ResetDrawState(void);
extern void Font_SetActive(s32 a0, s32 a1);
extern void Font_EndDraw(void);
extern void Font_Printf(s32 arg0, s32 arg1, const char *arg2, ...);


void func_82901AE0(void) {
    const char *text;
    s32 saved_width;
    s32 pos;
    s32 next_pos;
    s32 *scroll = &D_82911E38;
    s32 width;

    if (func_800061EC() == 0) {
        text = Text_GetString(22, 0);
        width = Font_MeasureTextExtent(16, 0, text);
        pos = *scroll;
        saved_width = width;
        Font_ResetDrawState();
        Font_SetActive(16, 0);
        Font_Printf(pos, 400, text);
        pos = pos + saved_width;
        Font_Printf(pos + 120, 400, text);
        Font_EndDraw();
        next_pos = (*scroll -= 2);
        if (-saved_width >= next_pos) {
            *scroll = *scroll + saved_width + 120;
        }
    }
}
/* mkdraft:func_82901AE0 end */
#endif

extern void BgStage_DrawFrame(void);
extern void GfxImage_FillRectangle(void *, s32, s32, s32, s32, s32);
extern void BgStage_AdvanceFrame(void);
void func_82901BA8(void) {
    BgStage_DrawFrame();
    if (D_82918868[0x31] == 3 || D_82918868[0x32] == 0 || D_82918868[0x32] == 6) {
        GfxImage_FillCurrent(&D_800D0510, 1);
    } else {
        GfxImage_FillRectangle(&D_800D0510, D_829188B0[3], D_829188B0[4], D_829188B0[1], D_829188B0[2], 1);
    }
#ifndef VERSION_JP
    if ((func_800061EC() & 1) == 0) {
        GfxImage_FillRectangle(&D_800D0510, 0, 0x190, 0x280, 0x1C, 1);
    }
#endif
    GeoRender_AdvanceFrameCounter();
    func_82901A6C();
    func_829016B0();
#ifndef VERSION_JP
    func_82901AE0();
#endif
    BgStage_AdvanceFrame();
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

M2C_UNK func_829012E4();                            /* extern */

void func_82901C98(void) {
    switch (M2C_FIELD(D_82918868, u8 *, 0x32)) {    /* irregular */
    case 1:
        M2C_FIELD(D_82918868, s16 *, 0x24) = 0;
        M2C_FIELD(D_82918868, s16 *, 0x26) = -0x6000;
        M2C_FIELD(D_82918868, u8 *, 0x32) = 2U;
        M2C_FIELD(D_82918868, f32 *, 0x2C) = 0.0f;
        break;
    case 2:
        M2C_FIELD(D_82918868, f32 *, 0x2C) = Math_StepToF(M2C_FIELD(D_82918868, f32 *, 0x2C), 220.0f, 55.0f, 55.0f);
        if (M2C_FIELD(D_82918868, f32 *, 0x2C) == 220.0f) {
            M2C_FIELD(D_82918868, u8 *, 0x32) = 3U;
        }
        break;
    case 4:
        M2C_FIELD(D_82918868, s16 *, 0x24) = 0;
        M2C_FIELD(D_82918868, s16 *, 0x26) = -0x6000;
        M2C_FIELD(D_82918868, u8 *, 0x32) = 5U;
        M2C_FIELD(D_82918868, f32 *, 0x2C) = 220.0f;
        break;
    case 5:
        M2C_FIELD(D_82918868, f32 *, 0x2C) = Math_StepToF(M2C_FIELD(D_82918868, f32 *, 0x2C), 0.0f, 55.0f, 55.0f);
        if (M2C_FIELD(D_82918868, f32 *, 0x2C) == 0.0f) {
            M2C_FIELD(D_82918868, u8 *, 0x32) = 6U;
        }
        break;
    }
    func_829012E4();
}

void func_82901DD4(void) {
    f32 temp_fv0;
    f32 target;
    f32 step;

    switch (*(u8 *)(D_82918868 + 0x32)) {
    case 1:
        temp_fv0 = (f32)D_829188B0[0];
        *(f32 *)(D_82918868 + 4) = temp_fv0;
        *(u8 *)(D_82918868 + 0x32) = 2;
        *(f32 *)(D_82918868 + 0x10) = temp_fv0;
        return;
    case 2:
        target = (f32)D_829188B0[5];
        step = (f32)((s32)(D_829188B0[0] - D_829188B0[5]) / 4);
        *(f32 *)(D_82918868 + 4) = Math_StepToF(*(f32 *)(D_82918868 + 4), target, step, step);
        target = (f32)D_829188B0[6];
        step = (f32)((s32)(D_829188B0[0] - D_829188B0[5]) / 4);
        *(f32 *)(D_82918868 + 0x10) = Math_StepToF(*(f32 *)(D_82918868 + 0x10), target, step, step);
        if (*(f32 *)(D_82918868 + 4) == (f32)D_829188B0[5]) {
            *(u8 *)(D_82918868 + 0x32) = 3;
            do { } while (0);
            return;
        }
        return;
    case 4:
        *(f32 *)(D_82918868 + 4) = (f32)D_829188B0[5];
        *(f32 *)(D_82918868 + 0x10) = (f32)D_829188B0[6];
        *(u8 *)(D_82918868 + 0x32) = 5;
        return;
    case 5:
        target = (f32)(D_829188B0[0] + 5);
        step = (f32)((s32)(D_829188B0[0] - D_829188B0[5]) / 4);
        *(f32 *)(D_82918868 + 4) = Math_StepToF(*(f32 *)(D_82918868 + 4), target, step, step);
        target = (f32)(D_829188B0[0] - 5);
        step = (f32)((s32)(D_829188B0[0] - D_829188B0[5]) / 4);
        *(f32 *)(D_82918868 + 0x10) = Math_StepToF(*(f32 *)(D_82918868 + 0x10), target, step, step);
        if (*(f32 *)(D_82918868 + 4) == (f32)(D_829188B0[0] + 5)) {
            *(u8 *)(D_82918868 + 0x32) = 6;
        }
        break;
    }
}

void func_82902024(void) {
    f32 temp_fv0;
    f32 target;
    f32 step_first;
    f32 step;

    switch (*(u8 *)(D_82918868 + 0x32)) {
    case 1:
        temp_fv0 = (f32)D_829188B0[0];
        *(f32 *)(D_82918868 + 4) = temp_fv0;
        *(u8 *)(D_82918868 + 0x32) = 2;
        *(f32 *)(D_82918868 + 0x10) = temp_fv0;
        return;
    case 2:
        target = (f32)D_829188B0[5];
        step_first = (f32)((s32)(D_829188B0[0] - D_829188B0[5]) / 4);
        *(f32 *)(D_82918868 + 4) = Math_StepToF(*(f32 *)(D_82918868 + 4), target, step_first, step_first);
        target = (f32)D_829188B0[6];
        step = (f32)((s32)(D_829188B0[6] - D_829188B0[0]) / 4);
        *(f32 *)(D_82918868 + 0x10) = Math_StepToF(*(f32 *)(D_82918868 + 0x10), target, step, step);
        if (*(f32 *)(D_82918868 + 4) == (f32)D_829188B0[5]) {
            *(u8 *)(D_82918868 + 0x32) = 3;
            do { } while (0);
            return;
        }
        return;
    case 4:
        *(f32 *)(D_82918868 + 4) = (f32)D_829188B0[5];
        *(f32 *)(D_82918868 + 0x10) = (f32)D_829188B0[6];
        *(u8 *)(D_82918868 + 0x32) = 5;
        return;
    case 5:
        target = (f32)D_829188B0[0];
        step_first = (f32)((s32)(D_829188B0[0] - D_829188B0[5]) / 4);
        *(f32 *)(D_82918868 + 4) = Math_StepToF(*(f32 *)(D_82918868 + 4), target, step_first, step_first);
        target = (f32)D_829188B0[0];
        step = (f32)((s32)(D_829188B0[6] - D_829188B0[0]) / 4);
        *(f32 *)(D_82918868 + 0x10) = Math_StepToF(*(f32 *)(D_82918868 + 0x10), target, step, step);
        if (*(f32 *)(D_82918868 + 4) == (f32)D_829188B0[0]) {
            *(u8 *)(D_82918868 + 0x32) = 6;
        }
        break;
    }
}

void func_82902260(void) {
}

void func_82902268(void) {
    switch (D_82918899) {
    case 0:
        func_82901C98();
        return;
    case 1:
        func_82901DD4();
        return;
    case 2:
        func_82902024();
        return;
    case 3:
        func_82902260();
        return;
    }
}

/* mkdraft:func_829022E8 begin */
extern void Audio_ApplyCommandPreset(s32);


void func_829022E8(s32 arg0) {
    typedef struct { u8 bytes[0x14]; } Record;

    switch (*(u16 *)(D_829177F0 + 0x106A)) {
    case 0:
        D_82918868[0x31] = ((u8 *)&((Record *)D_82911C60)[(u8)arg0])[0xD];
        D_82918868[0x32] = ((u8 *)&((Record *)D_82911C60)[(u8)arg0])[0xE];
        *(u16 *)(D_829177F0 + 0x106A) = 1;
        func_8290102C();
        Audio_ApplyCommandPreset(*(s32 *)((u8 *)&((Record *)D_82911C60)[(u8)arg0] + 4));
        break;
    case 1:
        func_8290102C();
        if (D_82918868[0x32] == ((Record *)D_82911C60)[(u8)arg0].bytes[0xF]) {
            *(u16 *)(D_829177F0 + 0x106A) = 2;
        }
        break;
    case 2:
        func_8290102C();
        func_829011D0();
        if (((Record *)D_82911C60)[*(s16 *)(D_829177F0 + 0x1068)].bytes[0xC] ==
            D_829188C8) {
            if (*(s16 *)(D_829177F0 + 0x1068) == 7) {
                D_829188EC = 0;
                *(u16 *)(D_829177F0 + 0x106A) = 5;
            } else {
                *(u16 *)(D_829177F0 + 0x106A) = 3;
                D_82918868[0x32] = ((Record *)D_82911C60)[(u8)arg0].bytes[0x10];
            }
        }
        break;
    case 3: {
        func_829011D0();
        if (D_82918868[0x32] == ((u8 *)&((Record *)D_82911C60)[(u8)arg0])[0x11]) {
            Audio_StopCommandPreset(*(s32 *)((u8 *)&((Record *)D_82911C60)[(u8)arg0] + 4));
            if (D_829188EC == 0) {
                *(u16 *)(D_829177F0 + 0x106A) = 5;
            } else {
                *(u16 *)(D_829177F0 + 0x106A) = 4;
                *(s16 *)(D_829177F0 + 0x1068) += 1;
                if (*(s16 *)(D_829177F0 + 0x1068) == 8) {
                    D_829188EC = 0;
                    *(u16 *)(D_829177F0 + 0x106A) = 5;
                }
                *(u16 *)(D_829177F0 + 0x106A) = 4;
                *(u8 *)(D_829177F0 + 0x1072) = 0;
            }
        }
        break;
    }
    case 4:
        if (*(u8 *)(D_829177F0 + 0x1072) == 2) {
            func_82900FDC();
        }
        if ((*(u8 *)(D_829177F0 + 0x1072))++ == 8) {
            *(u16 *)(D_829177F0 + 0x106A) = 0;
            *(u8 *)(D_829177F0 + 0x1072) = 0;
        }
        break;
    }
}
/* mkdraft:func_829022E8 end */


void func_82902554(void) {
    switch (D_82918858) {
        case 0:
            func_829022E8(0);
            break;
        case 1:
            func_829022E8(1);
            break;
        case 2:
            func_829022E8(2);
            break;
        case 3:
            func_829022E8(3);
            break;
        case 4:
            func_829022E8(4);
            break;
        case 5:
            func_829022E8(5);
            break;
        case 6:
            func_829022E8(6);
            break;
        case 7:
            func_829022E8(7);
            break;
    }
}

void func_8290260C(void) {
    func_82902554();
    func_82902268();
}

void func_82902634(void) {
}

extern void StageFade_StartFromOpaque(s32);
extern void StageContext_SetClearColor(s32);
extern void func_82901BA8();
void func_8290263C(void) {
    s32 var_s0;

    StageContext_SetClearColor(1);
    StageFade_StartFromOpaque(0x10);
    var_s0 = 0;
    do {
        Game_ReadInputs();
        func_82901BA8();
        var_s0 += 1;
    } while (var_s0 != 0x10);
}

extern void func_82901BA8(void);
void func_82902694(void) {
    if (D_829188EC != 0) {
        do {
            Game_ReadInputs();
            func_8290260C();
            func_82902634();
            if ((D_80087200->buttonsPressed & 0xD000) != 0) {
                D_829188EC = 0;
            }
            func_82901BA8();
        } while (D_829188EC != 0);
    }
}

void func_82902714(void) {
    s32 var_s0;

    StageContext_SetClearColor(1);
    StageFade_StartFromTransparent(0xA);
    var_s0 = 0;
    do {
        func_8290260C();
        func_82902634();
        func_82901BA8();
        var_s0 += 1;
    } while (var_s0 != 0xA);
    Audio_FadeOutAll(1);
}

/* mkdraft:func_8290277C begin */
extern s32 process_geo_layout(u8 *, void *);

s32 func_8290277C(void) {
    u8 *state;

    state = MainPool_AllocState(main_pool_get_available(), 0);
    D_829188A4 = process_geo_layout(state, D_82911DB0);
    MainPool_FinalizeAllocation(state);
    ModelRenderer_InitDisplayRoots();
    (*(s16 *)(D_829177F0 + 0x1068)) = 0;
    (*(s16 *)(D_829177F0 + 0x106A)) = 0;
    D_8291889C = (s32)D_829177F0;
    func_829013F8();
    func_82901510(D_82918868 - 0x1078);
    func_8290299C(D_82918859);
}
/* mkdraft:func_8290277C end */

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

M2C_UNK Asset_LoadToSegment(u32, M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK Gfx_FreeDisplayListBuffers();               /* extern */
M2C_UNK Gfx_InitDisplayListBuffers(M2C_UNK, M2C_UNK); /* extern */
s32 StageContext_Allocate(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK StageContext_Activate(s32);                         /* extern */
M2C_UNK StageContext_Deactivate();                            /* extern */
M2C_UNK Font_Init(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK ResourceManager_Init(M2C_UNK);                     /* extern */
M2C_UNK func_8004C398();                            /* extern */
M2C_UNK func_8004C4B0(M2C_UNK);                     /* extern */
M2C_UNK ResourceManager_LoadTextureFile(M2C_UNK);                     /* extern */
M2C_UNK func_8290277C();                            /* extern */
M2C_UNK func_82902920();                            /* extern */
M2C_UNK main_pool_pop_state(M2C_UNK);               /* extern */
M2C_UNK main_pool_push_state(M2C_UNK);              /* extern */
extern M2C_UNK D_1000000;
extern M2C_UNK D_446E30;
extern M2C_UNK D_447D00;

s32 func_82902808(s32 arg0, M2C_UNK arg1) {
    s32 sp24;

    main_pool_push_state(0x4F50454E);
    Gfx_InitDisplayListBuffers(0x14000, 0);
    sp24 = StageContext_Allocate(1, 0, 2, 1, 2, 1);
    ResourceManager_Init(US_JP(3, 1));
#ifndef VERSION_JP
    func_8004C4B0(US_JP(0x16, 0x158));
#endif
    ResourceManager_LoadTextureFile(0x158);
    func_82902920();
#ifndef VERSION_JP
    Font_Init(0x10, 0);
#endif
    Asset_LoadToSegment((u32) ((s32) &D_1000000 & 0x0F000000) >> 0x18, &D_446E30, &D_447D00, 0);
    func_8290277C();
    StageContext_Activate(sp24);
    func_8290263C();
    func_82902694();
    func_82902714();
    StageContext_Deactivate();
    Gfx_FreeDisplayListBuffers();
    func_8004C398();
    main_pool_pop_state(0x4F50454E);
    return 0;
}
