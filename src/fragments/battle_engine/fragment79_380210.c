#include "global.h"
#include "controller.h"
#include "fragment79.h"

extern void func_841203B4(u8 *, f32, f32);

void BattleAnim_ModelDispatch_093(u8 *arg0, void *arg1) {

    D_841911E8 = func_8410B330(arg0);
    func_841203B4(arg0 + 0x2C, ((BattleCameraController *)D_841911E8)->unk_88, 0.05f);
    if (func_8411DC80(((ActivePokemon *)arg1)->unk_61F,
            (s32 *)&D_8418393C, 8) == 0) {
        func_8410DFC4(arg0, arg1);
        func_8410E688(arg0, arg1);
    }
}

void BattleAnim_ModelDispatch_113(u8 *arg0, u8 *arg1) {
    D_841911E8 = func_8410B330(arg0);
    if (D_841911E8 == D_841911E0) {
        func_8410AFD4();
        func_8411EF08(arg1);
    } else {
        func_8411EF20(arg1);
    }
    func_8410C934(arg0, arg1, ((BattleCameraController *)D_841911E8)->unk_98);
    ((BattleCameraController *)D_841911E8)->stages[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
}

void BattleAnim_ModelDispatch_141(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    if (D_841911E8 == D_841911E0) {
        func_8411EF08((u8 *)arg1);
    } else {
        func_8411EF20((u8 *)arg1);
    }
    func_8410C934(arg0, arg1, ((BattleCameraController *)D_841911E8)->unk_98);
    ((BattleCameraController *)D_841911E8)->stages[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
}

extern void Vec3f_CalculateDistanceAngles(void *, void *, f32 *, s16 *, s16 *);
void BattleAnim_UpdateCameraWave(u8 *arg0, s32 arg1) {
    f32 vertical;
    f32 distance;
    f32 offset;
    s16 angle;
    s16 elevation;
    D_841911E8 = func_8410B330(arg0);
    if (D_841911E8 != D_841911E4) {
        Vec3f_CalculateDistanceAngles(arg0 + 168, arg0 + 180, &distance, &elevation, &angle);
        ((BattleCameraController *)D_841911E8)->unk_96 += 14560;
        func_841203B4(D_841911E8 + 140, 0.0f, 0.16f);
        offset = ((BattleCameraController *)D_841911E8)->unk_8C * D_80088E50[*(u16 *)(D_841911E8 + 150) >> 4];
        vertical = offset / 3.0f;
        *(f32 *)(arg0 + 172) += vertical;
        *(f32 *)(arg0 + 184) += vertical;
        *(f32 *)(arg0 + 168) += offset * D_80087E50[(u16)(angle + 16384) >> 4];
        *(f32 *)(arg0 + 180) += offset * D_80087E50[(u16)(angle + 16384) >> 4];
    }
}

extern void func_800371B4(u8 *, u8 *, f32, s16, s16);
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
void BattleAnim_UpdateCameraFromInput(u8 *arg0, u8 *arg1) {
    D_841911E8 = func_8410B330(arg0);
    *(f32 *)(arg0 + 44) = 45.0f;
    switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
    case 48: case 49: case 50: case 51: case 52: case 53:
        Vec3f_SetComponentsDuplicate((f32 *)(*(u8 **)D_841911E8 + 180), 0.0f, 40.0f, 0.0f);
        if (D_80087200->buttonsHeld & 0x400) ((BattleCameraController *)D_841911E8)->unk_74 -= 8;
        if (D_80087200->buttonsHeld & 0x800) ((BattleCameraController *)D_841911E8)->unk_74 += 8;
        D_8419120C->displayObject.unk_000.unk_01 |= 1;
        break;
    default:
        if (*(s16 *)(D_84193FA0 + 144) != 0) {
            if (D_80087200->buttonsHeld & 4) ((BattleCameraController *)D_841911E8)->camera->unk_60.at.y -= 4;
            if (D_80087200->buttonsHeld & 8) ((BattleCameraController *)D_841911E8)->camera->unk_60.at.y += 4;
            if (D_80087200->buttonsHeld & 1) ((BattleCameraController *)D_841911E8)->camera->unk_60.at.x -= 4;
            if (D_80087200->buttonsHeld & 2) ((BattleCameraController *)D_841911E8)->camera->unk_60.at.x += 4;
            if (D_80087200->buttonsHeld & 0x400) ((BattleCameraController *)D_841911E8)->unk_74 -= 8;
            if (D_80087200->buttonsHeld & 0x800) ((BattleCameraController *)D_841911E8)->unk_74 += 8;
            break;
        }
    }
    if (D_80087200->stickXNorm != 0.0f) {
        ((BattleCameraController *)D_841911E8)->unk_92 += (s16)(D_80087200->stickXNorm * 8.0f);
    }
    if (D_80087200->stickYNorm != 0.0f) {
        ((BattleCameraController *)D_841911E8)->unk_90 += (s16)(D_80087200->stickYNorm * 8.0f);
    }
    func_800371B4(*(u8 **)D_841911E8 + 180, *(u8 **)D_841911E8 + 168,
        ((BattleCameraController *)D_841911E8)->unk_74, ((BattleCameraController *)D_841911E8)->unk_90, ((BattleCameraController *)D_841911E8)->unk_92);
}

void BattleAnim_ModelDispatch_009(u8 *arg0, s32 arg1) {
    s32 index;

    index = func_8411E1F8(arg1);
    if (((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02) & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) == 0) {
        func_8410DFC4(arg0, (void *)arg1);
    }
    if (func_8411DC80(*(u16 *)((u8 *)(D_841911E8) + 0x98),
            (s32 *)&D_84183960, 0x10) != 0) {
        func_8410E688(arg0, (void *)arg1);
    } else {
        func_8410E7D0(arg0, (void *)arg1);
    }
    BattleAnim_UpdateCameraWave(arg0, arg1);
}

extern void func_84108940(u8 *, s32);
void BattleAnim_ModelDispatch_176(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84108940(arg0 + 0xB4, 0);
}

extern void func_8411EFE4(s32);
void BattleAnim_ModelDispatch_022(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120BB4(arg0, arg1);
    func_8411EFE4(arg1);
    func_8410C934(arg0, arg1, (*(s16 *)((u8 *)(D_841911E8) + (0x98))));
    (*(s32 *)((u8 *)((D_841911E8 + (D_841911EC * 8))) + (8))) = (s32) D_84184148;
}

void BattleAnim_ModelDispatch_023(u8 *arg0, u8 *arg1) {
    *(f32 *)(arg0 + 0x2C) = 45.0f;
    BattleAnim_UpdateCameraHeightTarget(arg0, arg1);
}

void BattleAnim_ModelDispatch_015(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120BB4(arg0, arg1);
    func_8410C934(arg0, arg1, (*(s16 *)((u8 *)(D_841911E8) + (0x98))));
    func_8411EFE4(arg1);
    func_8411EF08((u8 *) arg1);
    (*(s32 *)((u8 *)((D_841911E8 + (D_841911EC * 8))) + (8))) = (s32) D_84184148;
}
