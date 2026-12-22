#include "global.h"
#include "controller.h"
#include "fragment79.h"

extern void func_841203B4(u8 *, f32, f32);

void BattleAnim_ModelDispatch_093(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {

    D_841911E8 = func_8410B330(arg0);
    func_841203B4((u8 *) &arg0->unk_24.fovy, D_841911E8->unk_88, 0.05f);
    if (func_8411DC80(arg1->unk_61F,
            (s32 *)&D_8418393C, 8) == 0) {
        func_8410DFC4(arg0, arg1);
        func_8410E688(arg0, arg1);
    }
}

void BattleAnim_ModelDispatch_113(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    D_841911E8 = func_8410B330(arg0);
    if (D_841911E8 == D_841911E0) {
        func_8410AFD4();
        func_8411EF08(arg1);
    } else {
        func_8411EF20(arg1);
    }
    func_8410C934(arg0, arg1, D_841911E8->unk_98);
    D_841911E8->stages[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
}

void BattleAnim_ModelDispatch_141(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    if (D_841911E8 == D_841911E0) {
        func_8411EF08((u8 *)arg1);
    } else {
        func_8411EF20((u8 *)arg1);
    }
    func_8410C934(arg0, arg1, D_841911E8->unk_98);
    D_841911E8->stages[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
}

extern void Vec3f_CalculateDistanceAngles(void *, void *, f32 *, s16 *, s16 *);
void BattleAnim_UpdateCameraWave(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    f32 vertical;
    f32 distance;
    f32 offset;
    s16 angle;
    s16 elevation;
    D_841911E8 = func_8410B330(arg0);
    if (D_841911E8 != D_841911E4) {
        Vec3f_CalculateDistanceAngles((u8 *) &arg0->unk_60.eye, (u8 *) &arg0->unk_60.at, &distance, &elevation, &angle);
        D_841911E8->unk_96 += 14560;
        func_841203B4((u8 *) &D_841911E8->unk_8C, 0.0f, 0.16f);
        offset = D_841911E8->unk_8C * D_80088E50[(u16) D_841911E8->unk_96 >> 4];
        vertical = offset / 3.0f;
        arg0->unk_60.eye.y += vertical;
        arg0->unk_60.at.y += vertical;
        arg0->unk_60.eye.x += offset * D_80087E50[(u16)(angle + 16384) >> 4];
        arg0->unk_60.at.x += offset * D_80087E50[(u16)(angle + 16384) >> 4];
    }
}

extern void func_800371B4(u8 *, u8 *, f32, s16, s16);
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
void BattleAnim_UpdateCameraFromInput(S1_unk_D_86002F34_00C *arg0, u8 *arg1) {
    D_841911E8 = func_8410B330(arg0);
    arg0->unk_24.fovy = 45.0f;
    switch (D_84193DD0->command) {
    case 48: case 49: case 50: case 51: case 52: case 53:
        Vec3f_SetComponentsDuplicate(&(D_841911E8->camera)->unk_60.at.x, 0.0f, 40.0f, 0.0f);
        if (D_80087200->buttonsHeld & 0x400) D_841911E8->unk_74 -= 8;
        if (D_80087200->buttonsHeld & 0x800) D_841911E8->unk_74 += 8;
        D_8419120C->displayObject.unk_000.unk_01 |= 1;
        break;
    default:
        if (D_84193FA0->unk_90 != 0) {
            if (D_80087200->buttonsHeld & 4) D_841911E8->camera->unk_60.at.y -= 4;
            if (D_80087200->buttonsHeld & 8) D_841911E8->camera->unk_60.at.y += 4;
            if (D_80087200->buttonsHeld & 1) D_841911E8->camera->unk_60.at.x -= 4;
            if (D_80087200->buttonsHeld & 2) D_841911E8->camera->unk_60.at.x += 4;
            if (D_80087200->buttonsHeld & 0x400) D_841911E8->unk_74 -= 8;
            if (D_80087200->buttonsHeld & 0x800) D_841911E8->unk_74 += 8;
            break;
        }
    }
    if (D_80087200->stickXNorm != 0.0f) {
        D_841911E8->unk_92 += (s16)(D_80087200->stickXNorm * 8.0f);
    }
    if (D_80087200->stickYNorm != 0.0f) {
        D_841911E8->unk_90 += (s16)(D_80087200->stickYNorm * 8.0f);
    }
    func_800371B4((u8 *) &(D_841911E8->camera)->unk_60.at, (u8 *) &(D_841911E8->camera)->unk_60.eye,
        D_841911E8->unk_74, D_841911E8->unk_90, D_841911E8->unk_92);
}

void BattleAnim_ModelDispatch_009(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    s32 index;

    index = func_8411E1F8(arg1);
    if (((D_84193DD0->sides[index].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) == 0) {
        func_8410DFC4(arg0, (void *)arg1);
    }
    if (func_8411DC80((u16) D_841911E8->unk_98,
            (s32 *)&D_84183960, 0x10) != 0) {
        func_8410E688(arg0, (void *)arg1);
    } else {
        func_8410E7D0(arg0, (void *)arg1);
    }
    BattleAnim_UpdateCameraWave(arg0, arg1);
}

extern void func_84108940(u8 *, s32);
void BattleAnim_ModelDispatch_176(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84108940((u8 *) &arg0->unk_60.at, 0);
}

extern void func_8411EFE4(ActivePokemon *);
void BattleAnim_ModelDispatch_022(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120BB4(arg0, arg1);
    func_8411EFE4(arg1);
    func_8410C934(arg0, arg1, (D_841911E8->unk_98));
    (*(s32 *)((u8 *) &D_841911E8->stages[D_841911EC].update)) = (s32) D_84184148;
}

void BattleAnim_ModelDispatch_023(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    arg0->unk_24.fovy = 45.0f;
    BattleAnim_UpdateCameraHeightTarget(arg0, arg1);
}

void BattleAnim_ModelDispatch_015(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120BB4(arg0, arg1);
    func_8410C934(arg0, arg1, (D_841911E8->unk_98));
    func_8411EFE4(arg1);
    func_8411EF08((u8 *) arg1);
    (*(s32 *)((u8 *) &D_841911E8->stages[D_841911EC].update)) = (s32) D_84184148;
}
