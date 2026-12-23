#include "global.h"
#include "controller.h"
#include "fragment79.h"
#include "24610.h"
#include "641E0.h"
#include "36300.h"
#include "25080.h"
#include "4420.h"
#include "638E0.h"
#include "3280.h"
#include "3EA20.h"
#include "3FBE0.h"
#include "41B60.h"

void BattleAnim_ModelDispatch_093(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {

    D_841911E8 = func_8410B330(arg0);
    func_841203B4(&arg0->unk_24.fovy, D_841911E8->unk_88, 0.05f);
    if (func_8411DC80(arg1->unk_61F,
            D_8418393C, 8) == 0) {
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
    D_841911E8->stages[D_841911EC].update = D_84184148;
}

void BattleAnim_ModelDispatch_141(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    D_841911E8 = func_8410B330(arg0);
    if (D_841911E8 == D_841911E0) {
        func_8411EF08(arg1);
    } else {
        func_8411EF20(arg1);
    }
    func_8410C934(arg0, arg1, D_841911E8->unk_98);
    D_841911E8->stages[D_841911EC].update = D_84184148;
}

void BattleAnim_UpdateCameraWave(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    f32 vertical;
    f32 distance;
    f32 offset;
    s16 angle;
    s16 elevation;
    D_841911E8 = func_8410B330(arg0);
    if (D_841911E8 != D_841911E4) {
        Vec3f_CalculateDistanceAngles(&arg0->unk_60.eye, &arg0->unk_60.at, &distance, &elevation, &angle);
        D_841911E8->unk_96 += 14560;
        func_841203B4(&D_841911E8->unk_8C, 0.0f, 0.16f);
        offset = D_841911E8->unk_8C * D_80088E50[(u16) D_841911E8->unk_96 >> 4];
        vertical = offset / 3.0f;
        arg0->unk_60.eye.y += vertical;
        arg0->unk_60.at.y += vertical;
        arg0->unk_60.eye.x += offset * D_80087E50[(u16)(angle + 16384) >> 4];
        arg0->unk_60.at.x += offset * D_80087E50[(u16)(angle + 16384) >> 4];
    }
}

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
    Camera_ComputeEyeFromAngles(&(D_841911E8->camera)->unk_60.at, &(D_841911E8->camera)->unk_60.eye,
        D_841911E8->unk_74, D_841911E8->unk_90, D_841911E8->unk_92);
}

void BattleAnim_ModelDispatch_009(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    s32 index;

    index = func_8411E1F8(arg1);
    if (((D_84193DD0->sides[index].flags) & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) == 0) {
        func_8410DFC4(arg0, arg1);
    }
    if (func_8411DC80((u16) D_841911E8->unk_98,
            D_84183960, 0x10) != 0) {
        func_8410E688(arg0, arg1);
    } else {
        func_8410E7D0(arg0, arg1);
    }
    BattleAnim_UpdateCameraWave(arg0, arg1);
}

void BattleAnim_ModelDispatch_176(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84108940(&arg0->unk_60.at, 0);
}

void BattleAnim_ModelDispatch_022(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120BB4(arg0, arg1);
    func_8411EFE4(arg1);
    func_8410C934(arg0, arg1, (D_841911E8->unk_98));
    D_841911E8->stages[D_841911EC].update = D_84184148;
}

void BattleAnim_ModelDispatch_023(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    arg0->unk_24.fovy = 45.0f;
    BattleAnim_UpdateCameraHeightTarget(arg0, arg1);
}

void BattleAnim_ModelDispatch_015(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120BB4(arg0, arg1);
    func_8410C934(arg0, arg1, (D_841911E8->unk_98));
    func_8411EFE4(arg1);
    func_8411EF08(arg1);
    D_841911E8->stages[D_841911EC].update = D_84184148;
}

void BattleAnim_ModelDispatch_016(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    arg0->unk_24.fovy = 45.0f;
    func_8410D088(arg0, arg1);
    func_8410E878(arg0, arg1);
}

void BattleAnim_ModelDispatch_044(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    arg0->unk_24.fovy = 45.0f;
    func_8410E73C(arg0, arg1);
}

void BattleAnim_ModelDispatch_071(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_8410EA58(arg0, arg1, D_841911E8->unk_98);
    D_841911E8->stages[D_841911EC].update = D_84184148;
}

void func_8411123C(u8 *arg0, s32 arg1) {}

void func_84111248(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_841911E0->stages[i].update = D_84184144.update;
    }
}

void func_841112C8(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_841911E4->stages[i].update = D_84184144.update;
    }
}

void func_84111348(ActivePokemon *arg0, s32 arg1) {
    void (**temp_v0)(S1_unk_D_86002F34_00C *, s32);

    temp_v0 = D_8418414C[arg1];
    D_841911E0->stages[0].update = temp_v0[0];
    D_841911E0->stages[1].update = temp_v0[1];
    D_841911E0->stages[2].update = temp_v0[2];
    D_841911E0->stages[3].update = temp_v0[3];
    D_841911E0->stages[4].update = temp_v0[4];
    D_841911E0->stages[5].update = temp_v0[5];
    D_841911E0->stages[6].update = temp_v0[6];
    D_841911E0->stages[0].context = (s32) arg0;
    D_841911E0->stages[1].context = (s32) arg0;
    D_841911E0->stages[2].context = (s32) arg0;
    D_841911E0->stages[3].context = (s32) arg0;
    D_841911E0->stages[4].context = (s32) arg0;
    D_841911E0->stages[5].context = (s32) arg0;
    D_841911E0->stages[6].context = (s32) arg0;
}

void func_841113F8(ActivePokemon *arg0, s32 arg1) {
    void (**temp_v0)(S1_unk_D_86002F34_00C *, s32);

    temp_v0 = D_8418414C[arg1];
    D_841911E4->stages[0].update = temp_v0[0];
    D_841911E4->stages[1].update = temp_v0[1];
    D_841911E4->stages[2].update = temp_v0[2];
    D_841911E4->stages[3].update = temp_v0[3];
    D_841911E4->stages[4].update = temp_v0[4];
    D_841911E4->stages[5].update = temp_v0[5];
    D_841911E4->stages[6].update = temp_v0[6];
    D_841911E4->stages[0].context = (s32) arg0;
    D_841911E4->stages[1].context = (s32) arg0;
    D_841911E4->stages[2].context = (s32) arg0;
    D_841911E4->stages[3].context = (s32) arg0;
    D_841911E4->stages[4].context = (s32) arg0;
    D_841911E4->stages[5].context = (s32) arg0;
    D_841911E4->stages[6].context = arg0;
}

extern s32 Audio_FadeOutPlayer1Slow(void);
extern void func_841089D8(s32);
extern void Audio_PlayVoiceCue(s32, s16, s16, s32, s32);
extern Vec3f D_841839C0;
extern Vec3f D_841839CC;
void BattleAnim_UpdateAudioProjections(S1_unk_D_86002F34_00C *arg0, u8 *arg1) {
    Vec3f origin = D_841839C0;
    Vec3f reference = D_841839CC;
    f32 distance;
    s16 angle;
    s16 pitch;
    f32 reference_distance;
    s16 reference_angle;
    s16 reference_pitch;
    Vec3f_CalculateDistanceAngles(&D_84191208->displayObject.unk_024, &arg0->unk_60.eye, &distance, &angle, &pitch);
    Audio_SetSoundPosition(0, (f32)pitch, (s32)distance);
    if (D_84193DD0->command == 34 || D_84193DD0->command == 101) {
        if (D_841910E1 & 16) {
            Vec3f_CalculateDistanceAngles(&D_8419120C->displayObject.unk_024, arg1 + 168, &distance, &angle, &pitch);
        } else {
            Vec3f_CalculateDistanceAngles(&D_8419120C->displayObject.unk_024, &arg0->unk_60.eye, &distance, &angle, &pitch);
        }
    } else {
        Vec3f_CalculateDistanceAngles(&D_8419120C->displayObject.unk_024, &arg0->unk_60.eye, &distance, &angle, &pitch);
    }
    Audio_SetSoundPosition(1, (f32)pitch, (s32)distance);
    if (D_841910E1 & 16) {
        Vec3f_CalculateDistanceAngles(arg1 + 180, (arg1 + 168), &distance, &angle, &pitch);
        Vec3f_CalculateDistanceAngles(&origin, &reference, &reference_distance, &reference_angle, &reference_pitch);
        pitch = reference_pitch - pitch;
        Vec3f_CalculateDistanceAngles((arg1 + 168), &reference, &distance, &reference_angle, &reference_pitch);
        Audio_SetSoundPosition(2, (f32)pitch, (s32)distance);
    } else {
        Vec3f_CalculateDistanceAngles(&arg0->unk_60.at, &arg0->unk_60.eye, &distance, &angle, &pitch);
        Vec3f_CalculateDistanceAngles(&origin, &reference, &reference_distance, &reference_angle, &reference_pitch);
        pitch = reference_pitch - pitch;
        Vec3f_CalculateDistanceAngles(&arg0->unk_60.eye, &reference, &distance, &reference_angle, &reference_pitch);
        Audio_SetSoundPosition(2, (f32)pitch, (s32)distance);
    }
}

void BattleAnim_RunCameraStageCallbacks(S1_unk_D_86002F34_00C *arg0, u8 *arg1) {
    for (D_841911EC = 0; D_841911EC < 7; D_841911EC++) {
        D_841911E0->stages[D_841911EC].update(arg0, D_841911E0->stages[D_841911EC].context);
    }
    for (D_841911EC = 0; D_841911EC < 7; D_841911EC++) {
        D_841911E4->stages[D_841911EC].update(arg1, D_841911E4->stages[D_841911EC].context);
    }
    BattleAnim_UpdateAudioProjections(arg0, arg1);
}

s32 func_84111868(s32 arg0, S1_unk_D_86002F34_00C *arg1, u8 *arg2) {

    switch (arg0) {
    case 0:
        func_8410B27C(arg1, arg2);
        break;
    case 1:
    case 2:
        BattleAnim_RunCameraStageCallbacks(arg1, arg2);
        break;
    case 3:
        func_8410B2DC(arg1, arg2);
        break;
    }
    return 0;
}

extern void _bzero(BattleMonRuntime *, s32);
