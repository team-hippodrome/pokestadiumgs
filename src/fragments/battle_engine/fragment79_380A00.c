#include "global.h"
#include "fragment79.h"
#include "24610.h"
#include "641E0.h"
#include "36300.h"
#include "25080.h"
#include "4420.h"
#include "638E0.h"
#include "3280.h"

extern void func_841112C8(void);
extern void func_84111248();
extern s32 func_8411DC80(u16, s32 *, s32);
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void Vec3f_CalculateDistanceAngles(void *, void *, f32 *, s16 *, s16 *);
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
extern void func_84120BB4(u8 *, s32);
extern void func_8410B884(u8 *, void *, u8 *, s16);
extern void func_8411FEE8(s32);
extern void func_8410C934(u8 *arg0, s32 arg1, s32 arg2);
extern void func_8410E73C();
extern void func_8410B420(u8 *, void *, s32);
extern void func_8410EA58(u8 *, void *, s32);
extern void func_8411EF20(u8 *);
extern void func_8411EF08(u8 *arg0);
extern void func_8411EFE4(s32);
extern void func_8410B104(void);
extern void func_8410B578(f32 arg0);
extern void func_8410E878(u8 *arg0, s32 arg1);

extern void func_8410D088(u8 *, s32);
extern void func_8410E878(u8 *, s32);
void BattleAnim_ModelDispatch_016(u8 *arg0, s32 arg1) {
    *(f32 *)(arg0 + 0x2C) = 45.0f;
    func_8410D088(arg0, arg1);
    func_8410E878(arg0, arg1);
}

extern void func_8410E73C(u8 *, void *);
void BattleAnim_ModelDispatch_044(u8 *arg0, void *arg1) {
    *(f32 *)(arg0 + 0x2C) = 45.0f;
    func_8410E73C(arg0, arg1);
}

extern void func_8410B420(u8 *, void *, s32);
extern void func_8410EA58(u8 *, void *, s32);
void BattleAnim_ModelDispatch_071(u8 *arg0, void *arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_8410EA58(arg0, arg1, ((BattleCameraController *)D_841911E8)->unk_98);
    ((BattleCameraController *)D_841911E8)->stages[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
}

void func_8411123C(u8 *arg0, s32 arg1) {}

void func_84111248(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        *(s32 *)(D_841911E0 + (i * 8) + 8) = *(s32 *)((u8 *)&D_84184144 + 4);
    }
}

void func_841112C8(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        *(s32 *)(D_841911E4 + (i * 8) + 8) = *(s32 *)((u8 *)&D_84184144 + 4);
    }
}

void func_84111348(s32 arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (arg1 * 0x1C) + &D_8418414C;
    (*(s32 *)((u8 *)(D_841911E0) + (8))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0)));
    (*(s32 *)((u8 *)(D_841911E0) + (0x10))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (4)));
    (*(s32 *)((u8 *)(D_841911E0) + (0x18))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (8)));
    (*(s32 *)((u8 *)(D_841911E0) + (0x20))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0xC)));
    (*(s32 *)((u8 *)(D_841911E0) + (0x28))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0x10)));
    (*(s32 *)((u8 *)(D_841911E0) + (0x30))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0x14)));
    (*(s32 *)((u8 *)(D_841911E0) + (0x38))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0x18)));
    (*(s32 *)((u8 *)(D_841911E0) + (4))) = arg0;
    (*(s32 *)((u8 *)(D_841911E0) + (0xC))) = arg0;
    (*(s32 *)((u8 *)(D_841911E0) + (0x14))) = arg0;
    (*(s32 *)((u8 *)(D_841911E0) + (0x1C))) = arg0;
    (*(s32 *)((u8 *)(D_841911E0) + (0x24))) = arg0;
    (*(s32 *)((u8 *)(D_841911E0) + (0x2C))) = arg0;
    (*(s32 *)((u8 *)(D_841911E0) + (0x34))) = arg0;
}

void func_841113F8(s32 arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (arg1 * 0x1C) + &D_8418414C;
    (*(s32 *)((u8 *)(D_841911E4) + (8))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0)));
    (*(s32 *)((u8 *)(D_841911E4) + (0x10))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (4)));
    (*(s32 *)((u8 *)(D_841911E4) + (0x18))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (8)));
    (*(s32 *)((u8 *)(D_841911E4) + (0x20))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0xC)));
    (*(s32 *)((u8 *)(D_841911E4) + (0x28))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0x10)));
    (*(s32 *)((u8 *)(D_841911E4) + (0x30))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0x14)));
    (*(s32 *)((u8 *)(D_841911E4) + (0x38))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0x18)));
    (*(s32 *)((u8 *)(D_841911E4) + (4))) = arg0;
    (*(s32 *)((u8 *)(D_841911E4) + (0xC))) = arg0;
    (*(s32 *)((u8 *)(D_841911E4) + (0x14))) = arg0;
    (*(s32 *)((u8 *)(D_841911E4) + (0x1C))) = arg0;
    (*(s32 *)((u8 *)(D_841911E4) + (0x24))) = arg0;
    (*(s32 *)((u8 *)(D_841911E4) + (0x2C))) = arg0;
    (*(s32 *)((u8 *)(D_841911E4) + (0x34))) = arg0;
}

extern Vec3f D_841839C0;
extern Vec3f D_841839CC;
extern void Vec3f_CalculateDistanceAngles(void *, void *, f32 *, s16 *, s16 *);
void BattleAnim_UpdateAudioProjections(u8 *arg0, u8 *arg1) {
    Vec3f origin = D_841839C0;
    Vec3f reference = D_841839CC;
    f32 distance;
    s16 angle;
    s16 pitch;
    f32 reference_distance;
    s16 reference_angle;
    s16 reference_pitch;
    Vec3f_CalculateDistanceAngles((u8 *)D_84191208 + 36, (arg0 + 168), &distance, &angle, &pitch);
    Audio_SetSoundPosition(0, (f32)pitch, (s32)distance);
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 34 || ((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 101) {
        if (D_841910E1 & 16) {
            Vec3f_CalculateDistanceAngles((u8 *)D_8419120C + 36, arg1 + 168, &distance, &angle, &pitch);
        } else {
            Vec3f_CalculateDistanceAngles((u8 *)D_8419120C + 36, (arg0 + 168), &distance, &angle, &pitch);
        }
    } else {
        Vec3f_CalculateDistanceAngles((u8 *)D_8419120C + 36, (arg0 + 168), &distance, &angle, &pitch);
    }
    Audio_SetSoundPosition(1, (f32)pitch, (s32)distance);
    if (D_841910E1 & 16) {
        Vec3f_CalculateDistanceAngles(arg1 + 180, (arg1 + 168), &distance, &angle, &pitch);
        Vec3f_CalculateDistanceAngles(&origin, &reference, &reference_distance, &reference_angle, &reference_pitch);
        pitch = reference_pitch - pitch;
        Vec3f_CalculateDistanceAngles((arg1 + 168), &reference, &distance, &reference_angle, &reference_pitch);
        Audio_SetSoundPosition(2, (f32)pitch, (s32)distance);
    } else {
        Vec3f_CalculateDistanceAngles(arg0 + 180, (arg0 + 168), &distance, &angle, &pitch);
        Vec3f_CalculateDistanceAngles(&origin, &reference, &reference_distance, &reference_angle, &reference_pitch);
        pitch = reference_pitch - pitch;
        Vec3f_CalculateDistanceAngles((arg0 + 168), &reference, &distance, &reference_angle, &reference_pitch);
        Audio_SetSoundPosition(2, (f32)pitch, (s32)distance);
    }
}

void BattleAnim_RunCameraStageCallbacks(u8 *arg0, u8 *arg1) {
    for (D_841911EC = 0; D_841911EC < 7; D_841911EC++) {
        ((BattleCameraStage *)(D_841911E0 + 4))[D_841911EC].update(arg0, ((BattleCameraStage *)(D_841911E0 + 4))[D_841911EC].context);
    }
    for (D_841911EC = 0; D_841911EC < 7; D_841911EC++) {
        ((BattleCameraStage *)(D_841911E4 + 4))[D_841911EC].update(arg1, ((BattleCameraStage *)(D_841911E4 + 4))[D_841911EC].context);
    }
    BattleAnim_UpdateAudioProjections(arg0, arg1);
}

s32 func_84111868(s32 arg0, u8 *arg1, u8 *arg2) {
    extern void func_8410B27C(u8 *, u8 *);
    extern void BattleAnim_RunCameraStageCallbacks(u8 *, u8 *);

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

extern s32 sBattleTeams[];
extern void _bzero(void *, s32);
void BattleAnim_AllocateSideObjects(void) {
    D_84191200[0] = main_pool_alloc(2040, 0);
    D_84191200[1] = main_pool_alloc(2040, 0);
    _bzero(D_84191200[0], 2040);
    _bzero(D_84191200[1], 2040);
    D_84191208 = (u8 *)D_84191200[0];
    D_8419120C = (u8 *)D_84191200[1];
    D_84191208->unk_66C = (s32)sBattleActiveMons[0];
    D_8419120C->unk_66C = (s32)sBattleActiveMons[1];
    D_84191208->unk_670 = sBattleTeams[0];
    D_84191208->unk_674 = (s32)sBattleActivePartyMons[0];
    D_8419120C->unk_670 = sBattleTeams[1];
    D_8419120C->unk_674 = (s32)sBattleActivePartyMons[1];
    D_84193FA0 = main_pool_alloc(148, 0);
}

void BattleAnim_SelectCameraPreset(u8 *arg0, u16 arg1) {
    s32 selector = arg1;
    switch (selector) {
    case 40: *(u16 *)(arg0 + 152) = D_84183BDC[Math_NextLcg() % 6]; break;
    case 41: *(u16 *)(arg0 + 152) = D_84183BE8[Math_NextLcg() % 4]; break;
    case 42: *(u16 *)(arg0 + 152) = D_84183BF0[Math_NextLcg() % 6]; break;
    case 43: *(u16 *)(arg0 + 152) = D_84183BFC[Math_NextLcg() % 4]; break;
    case 44: *(u16 *)(arg0 + 152) = D_84183C04[Math_NextLcg() % 3]; break;
    case 45: *(u16 *)(arg0 + 152) = D_84183C0C[Math_NextLcg() % 3]; break;
    case 46: *(u16 *)(arg0 + 152) = D_84183C14[Math_NextLcg() % 3]; break;
    case 47: *(u16 *)(arg0 + 152) = D_84183C1C[Math_NextLcg() % 3]; break;
    case 48: *(u16 *)(arg0 + 152) = D_84183C24[Math_NextLcg() % 3]; break;
    case 49: *(u16 *)(arg0 + 152) = D_84183C2C[Math_NextLcg() % 4]; break;
    case 50: *(u16 *)(arg0 + 152) = D_84183C34[Math_NextLcg() % 3]; break;
    default: *(u16 *)(arg0 + 152) = selector; break;
    }
}

extern void func_841206D0(u8 *);
void func_84111BEC(u8 *arg0) {
    *(u16 *)(arg0 + 0x7E8) = 0;
    func_8411FEE8(0);
    func_841206D0(arg0);
}

extern void func_841089D8(s32);
void func_84111C1C(void) {
    func_841089D8(1);
}
void func_84111C1C_padding(void) {}

extern s32 Audio_FadeOutPlayer1Slow(void);
void func_84111C44(void) {
    (void)func_841089D8(1);
    (void)Audio_FadeOutPlayer1Slow();
}

void func_84111C6C(void) {
    func_841089D8(0);
}

extern s32 func_8411DC80(u16, s32 *, s32);

s32 func_84111C8C(u8 *arg0) {
    u8 *result;
    u8 *v0;

    v0 = *(u8 **)(arg0 + 0xC);
    result = ((u8 *(*)(s32, s32)) *(u8 **)(v0 + 0x2C))(0, 0);
    if ((*(u8 *)(result + 5) - 1 < 0) || (func_8411DC80(*(u16 *)(arg0 + 0x1A), (s32 *)D_84183A28, 0x12) != 0)) {
        return 1;
    }
    return 0;
}

extern s32 func_8411DC80(u16, s32 *, s32);

s32 func_84111CF8(u8 *arg0) {
    u8 *result;
    u8 *v0;

    v0 = *(u8 **)(arg0 + 0xC);
    result = ((u8 *(*)(s32, s32)) *(u8 **)(v0 + 0x2C))(0, 0);
    if ((*(u8 *)(result + 5) - 1 < 0) || (func_8411DC80(*(u16 *)(arg0 + 0x1A), (s32 *)D_84183A3C, 0x12) != 0)) {
        return 1;
    }
    return 0;
}

void func_84111D64(u8 *arg0, s32 arg1) {
    extern void ModelAnim_SetResourceAnimation(s32, s32, s32);
    if (((ActivePokemon *)arg0)->unk_658 == 0xFC) {
        ModelAnim_SetResourceAnimation(D_84190518, (s32)arg0, arg1);
    } else {
        ModelAnim_SetResourceAnimation(((ActivePokemon *)arg0)->unk_5C0, (s32)arg0, arg1);
    }
}

extern void Audio_PlayVoiceCue(s32, s16, s16, s32, s32);
void func_84111DB4(u8 *arg0, s32 arg1) {
    if ((*(f32 *)((u8 *)(arg0) + (0x28))) == 0.0f) {
        Audio_PlayVoiceCue(func_8411E1F8((s32) arg0) & 0xFF, (*(s16 *)((u8 *)(arg0) + (0x1A))), (*(s16 *)((u8 *)(arg0) + (0x40))), 0, arg1);
    } else {
        Audio_PlayVoiceCue(func_8411E1F8((s32) arg0) & 0xFF, (*(s16 *)((u8 *)(arg0) + (0x1A))), (*(s16 *)((u8 *)(arg0) + (0x40))), 1, arg1);
    }
    ModelAnim_SetFrame(arg0, (s16) arg1);
}

extern s32 ModelAnim_SetEventTrack(void *arg0, s32 arg1);
void func_84111E50(u8 *arg0, s32 arg1) {
    if ((*(u16 *)(arg0 + 0x56) & 1) == 0) {
        ModelAnim_SetEventTrack(arg0, arg1);
    }
}

extern void ModelAnim_SetEventFrame(void *, s16);
s32 func_84111CF8();

void func_84111E80(void *arg0, s32 arg1) {
    if (!((*(u16 *)((u8 *)(arg0) + (0x56))) & 1) && (func_84111CF8(arg0) == 0)) {
        ModelAnim_SetEventFrame(arg0, arg1);
    }
}

extern s32 func_84111C8C(u8 *);
extern s32 func_84111CF8(u8 *);
extern s32 func_8003F3BC(void *, s32);
extern s32 ModelAnim_IsEventTrackDone();
void BattleAnim_ClearFinishedEventTrack(u8 *arg0) {
    u16 flags;
    if ((*(u16 *)(arg0 + 86) & 1) != 0) return;
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 == 32) return;
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 & 7) != 0) return;
    if (func_84111C8C(arg0) != 0) return;
    if (func_84111CF8(arg0) != 0) return;
    flags = ((ActivePokemon *)arg0)->unk_7F4;
    if ((flags & 2) == 0 && (flags & 1) == 0 &&
        *(s32 *)(arg0 + 88) != 0 && ModelAnim_IsEventTrackDone(arg0) != 0) {
        func_8003F3BC(arg0, -1);
    }
}

s32 ModelAnim_IsEventTrackDone();
s32 func_84111FA4(void *arg0) {
    if ((*(s32 *)((u8 *)(arg0) + (0x58))) == 0) {
        return 1;
    }
    if (ModelAnim_IsEventTrackDone() != 0) {
        return 1;
    }
    return 0;
}

extern s32 func_8003EF60(void);
void func_84111FEC(void) {
    (void)func_8003EF60();
}

extern void func_84111D64(u8 *, s32);
void func_8411200C(u8 *arg0) {
    s16 temp = *(s16 *)(arg0 + 0x1A);
    if (temp == 0x64) {
        func_84111D64(arg0, 7);
    } else if (temp == 0x6E) {
        func_84111D64(arg0, 7);
    } else if (temp == 0xA9) {
        func_84111D64(arg0, 7);
    } else {
        func_84111D64(arg0, *(u8 *)((u8 *)(u32)*(u32 *)(arg0 + 0x2D4) + 0x13D8));
    }
    func_84111DB4(arg0, 0);
}

void func_841120A4(u8 *arg0) {}

extern void func_84111D64(u8 *, s32);
void func_841120AC(u8 *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    temp_v0 = arg1 * 0x14;
    func_84111D64(arg0, *(u8 *)(*(u8 **)(arg0 + 0x2D4) + temp_v0));
    func_84111E50(arg0, *(s8 *)(*(u8 **)(arg0 + 0x2D4) + temp_v0 + 1));
    func_84111DB4(arg0, (*(u16 *)(*(u8 **)(arg0 + 0x44) + 0xA) *
        ((arg2 / *(u16 *)(*(u8 **)(arg0 + 0x44) + 0xA)) + 1)) - arg2);
}

extern void func_84111D64(u8 *, s32);
void func_84112158(s32 arg0, s32 arg1) {
    func_84111D64((u8 *)arg0, *(u8 *)((u8 *)(u32) * (u32 *)(arg0 + 0x2D4) + arg1 * 0x14));
    func_84111E50((u8 *)arg0, *(s8 *)((u8 *)(u32) * (u32 *)(arg0 + 0x2D4) + arg1 * 0x14 + 1));
    func_84111DB4((u8 *)arg0, 0);
    func_84111E80((void *)arg0, 0);
}

void BattleAnim_SetAnimationAndFrame(u8 *arg0, s32 animation, s32 event, s32 frame) {
    func_84111D64(arg0, animation);
    func_84111E50(arg0, event);
    func_84111DB4(arg0, frame);
    func_84111E80(arg0, frame);
}

/* mkdraft:func_84112218 begin */
void func_84112218(u8 *arg0, s32 arg1, s32 arg2) {
    func_84111D64(arg0, *(u8 *)((u8 *)(u32)*(u32 *)(arg0 + 0x2D4) + arg1 * 0x14));
    func_84111E50(arg0, *(u8 *)((u8 *)(u32)*(u32 *)(arg0 + 0x2D4) + arg1 * 0x14 + 1));
    func_84111DB4(arg0, arg2);
    func_84111E80(arg0, arg2);
}
/* mkdraft:func_84112218 end */

void func_84112290(u8 *arg0) {
    ModelAnim_ResumeEventTrack(arg0);
    *(u8 *)(arg0 + 2) = *(u8 *)(arg0 + 2) | 0x20;
    ModelAnim_SetEventTrack(arg0, -1);
    ModelAnim_SetEventFrame(arg0, 0);
}

extern s32 func_84111C8C(u8 *);
extern void func_84112158(s32, s32);
void func_841122D4(u8 *arg0) {
    if (func_84111C8C(arg0) != 0) {
        func_84112158(arg0, 0x105);
    } else {
        ((ActivePokemon *)arg0)->unk_7F4 |= 1;
        func_84111E50(arg0, *(u8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x1465));
    }
}

/* mkdraft:func_84112324 begin */
void func_84112324(u8 *arg0) {
    if (func_84111C8C(arg0) != 0) {
        func_84111D64(arg0, *(u8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x1464));
        if (((ActivePokemon *)arg0)->displayObject.modelId == 0x6E) {
            func_84111E50(arg0, *(s8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x1465));
            if (*(s8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x1465) >= 0) {
                func_84111E80(arg0, *(u16 *)(*(u8 **)(arg0 + 0x58) + 0xA) - 1);
            }
        }
        if (ModelAnim_IsFinished(arg0) != 0) {
            func_84111DB4(arg0, 0);
        }
    } else {
        ((ActivePokemon *)arg0)->unk_7F4 |= 1;
        func_84111D64(arg0, *(u8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x1464));
        func_84111E50(arg0, *(s8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x1465));
        if (*(s8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x1465) >= 0) {
            func_84111E80(arg0, *(u16 *)(*(u8 **)(arg0 + 0x58) + 0xA) - 1);
        }
    }
}
/* mkdraft:func_84112324 end */

s32 func_84112418(u8 *arg0) {
    if (func_84111C8C(arg0)) {
        if (ModelAnim_IsFinished(arg0) != 0) {
            func_84111DB4(arg0, 0);
        }
        return 0;
    }
    return 0;
}

extern void func_84111D64(u8 *, s32);
extern void func_84111FEC(void);
extern s32 func_8411DC80(u16, s32 *, s32);
#ifdef CC_CHECK
#define CALL_84111FEC(x) ((void (*)(u8 *))func_84111FEC)(x)
#else
#define CALL_84111FEC(x) func_84111FEC(x)
#endif

void func_84112464(u8 *arg0) {
#ifndef CC_CHECK
    extern void func_84111FEC();
#endif
    u8 *self = arg0;
    if (*(s16 *)(self + 0x1A) == 0xFC) {
        func_84111D64(self, (*(u8 **)(self + 0x2D4))[0x139C]);
        func_84111DB4(self, 0);
        self[2] &= 0xFFDF;
        CALL_84111FEC((u8 *)arg0);
        *(u16 *)(self + 0x7F4) |= 2;
        return;
    }
    func_84111D64(self, (*(u8 **)(self + 0x2D4))[0x13D8]);
    func_84111E50(self, (*(u8 **)(self + 0x2D4))[0x13D9]);
    if (func_8411DC80(*(u16 *)(self + 0x1A), D_84183A50, 10) != 0) {
        func_84111DB4(self, 0);
        func_84111E80(self, 0);
    } else {
        func_84111DB4(self, 6);
        func_84111E80(self, 6);
    }
    self[2] &= 0xFFDF;
    CALL_84111FEC((u8 *)arg0);
    *(u16 *)(self + 0x7F4) |= 2;
}

#undef CALL_84111FEC

void func_84112564(s32 arg0) {
    D_84193DD0[1] |= 1;
}

void func_84112580(s32 arg0) {
    D_84193DD0[1] |= 4;
}

void func_8411259C(void) {
}

void func_841125A4(s32 arg0) {
    s32 i;

    for (i = 0; i < 7; i++) {
        ((s32 *)(arg0 + 0x5C8))[i] = D_84183D50;
    }
}

// Sets an actor's seven presentation callbacks to set arg1 of D_84183D54. Set 2 is "<user> used <move>!" on the user's
// actor (the move's animation follows: set 4 attacks, BattleAnim_BeginMoveAnimation; set 9 stat changes, ...).
void func_841125F4(void *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (arg1 * 0x1C) + &D_84183D54;
    (*(s32 *)((u8 *)(arg0) + (0x5C8))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0)));
    (*(s32 *)((u8 *)(arg0) + (0x5CC))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (4)));
    (*(s32 *)((u8 *)(arg0) + (0x5D0))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (8)));
    (*(s32 *)((u8 *)(arg0) + (0x5D4))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0xC)));
    (*(s32 *)((u8 *)(arg0) + (0x5D8))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0x10)));
    (*(s32 *)((u8 *)(arg0) + (0x5DC))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0x14)));
    (*(s32 *)((u8 *)(arg0) + (0x5E0))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0x18)));
}

void BattleAnim_RunObjectCallbacks(u8 *arg0) {
    for (D_841911F4 = 0; D_841911F4 < 7; D_841911F4++) {
        ((void (**)(u8 *))(arg0 + 1480))[D_841911F4](arg0);
    }
    (((ActivePokemon *)arg0)->unk_7E8)++;
}

extern s32 func_8411E164();
extern void func_841125A4(s32);
extern void func_84112158(s32, s32);
void func_841126C8(s32 arg0) {
    func_841125A4(func_8411E164(arg0));
    func_84112158(func_8411E164(arg0), 0xFB);
}

void func_84112704(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(void **)((u8 *)(arg0) + (0x664)));
    (*(f32 *)((u8 *)(arg0) + (0x644))) = (f32) (*(f32 *)((u8 *)(temp_v0) + (0x20)));
    (*(f32 *)((u8 *)(arg0) + (0x640))) = (f32) (*(f32 *)((u8 *)(temp_v0) + (0x1C)));
    (*(f32 *)((u8 *)(arg0) + (0x654))) = (f32) (*(f32 *)((u8 *)(temp_v0) + (0xC)));
    (*(f32 *)((u8 *)(arg0) + (0x64C))) = (f32) (*(f32 *)((u8 *)(temp_v0) + (4)));
    (*(f32 *)((u8 *)(arg0) + (0x650))) = (f32) (*(f32 *)((u8 *)(temp_v0) + (8)));
    (*(f32 *)((u8 *)(arg0) + (0x654))) = (f32) (*(f32 *)((u8 *)(temp_v0) + (0xC)));
    (*(f32 *)((u8 *)(arg0) + (0x634))) = (f32) (*(f32 *)((u8 *)(temp_v0) + (0x10)));
    (*(f32 *)((u8 *)(arg0) + (0x638))) = (f32) (*(f32 *)((u8 *)(temp_v0) + (0x14)));
    (*(f32 *)((u8 *)(arg0) + (0x63C))) = (f32) (*(f32 *)((u8 *)(temp_v0) + (0x18)));
    (*(f32 *)((u8 *)(arg0) + (0x648))) = (f32) (*(f32 *)((u8 *)(temp_v0) + (0x14)));
}

extern u8 *D_841910DC;
void BattleAnim_LoadModelResource(u8 *arg0) {
    u8 *start;
    u8 *end;
    s32 *entry;
    entry = ((s32 (*)[4])D_841910DC)[((ActivePokemon *)arg0)->unk_658];
    start = (u8 *)(entry[0] + *(s32 *)(D_841910DC + 4));
    end = start + entry[1];
    Dma_ReadRomChunks(D_84191210 + func_8411E1F8((s32)arg0) * 5600, start, end, 0);
    ((ActivePokemon *)arg0)->unk_2D4 = (unk_D_84191210 *)(D_84191210 + func_8411E1F8((s32)arg0) * 5600);
}

void func_8411281C(u8 *arg0) {
    BattleAnim_LoadModelResource(arg0);
}

/* mkdraft:func_8411283C begin */
extern void ModelRenderer_AttachDisplayObject(void *);
extern void ModelRenderer_ClearDisplayObject(u8 *);
extern void Model_InitDisplayObject(u8 *, s32, s16, s32);
extern void func_8003F9AC(u8 *, s16, u16);
extern void func_8003F2C4(s32, s32, s32);

void func_8411283C(u8 *arg0) {
    s32 index;
    s32 i;
    u8 *elem;

    for (i = 0; i < 2; i++) {
        elem = arg0 + 0x2D8 + i * 0x170;
        ModelRenderer_AttachDisplayObject(elem);
        ModelRenderer_ClearDisplayObject(elem);
        Model_InitDisplayObject(elem, 0, ((ActivePokemon *)arg0)->unk_658, **(s32 **)(*(s32 *)(((ActivePokemon *)arg0)->unk_5C0 + 0x38) + 8));
        index = func_8411E1F8((s32)arg0);
        func_8003F9AC(arg0, ((ActivePokemon *)arg0)->displayObject.modelId, ((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_04);
        func_8003F2C4(((ActivePokemon *)arg0)->unk_5C0, (s32)elem, 0);
        *(u8 *)(elem + 2) &= ~0x40;
        *(u8 *)(elem + 1) &= ~1;
    }
}
/* mkdraft:func_8411283C end */

extern void ModelRenderer_AttachDisplayObject(void *);
extern s32 func_8003F3BC(void *, s32);
extern void Model_InitDisplayObject(u8 *, s32, s16, s32);
extern void ModelRenderer_ClearDisplayObject(u8 *);
extern void ModelAnim_SetResourceAnimation(s32, s32, s32);
extern void SceneObject_SetModelVariant(u8 *, s16, u16);
void func_8411293C(u8 *arg0, u8 *arg1, s16 arg2) {
    s32 index;
    ModelRenderer_AttachDisplayObject(arg1);
    ModelRenderer_ClearDisplayObject(arg1);
    Model_InitDisplayObject(arg1, arg2, ((ActivePokemon *)arg0)->unk_658, **(s32 **)(*(s32 *)(((ActivePokemon *)arg0)->unk_5C0 + 0x38) + 8));
    index = func_8411E1F8((s32)arg0);
    SceneObject_SetModelVariant(arg1, *(s16 *)(arg1 + 0x1A), ((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_04);
    ModelAnim_SetResourceAnimation(*(void **)(arg0 + 0x5C0), arg1, *(u8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x139C));
    func_8003F3BC(arg1, *(u8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x139D));
}

void func_841129E8(u8 *arg0, s16 arg1, s32 arg2) {
    extern void Model_InitDisplayObject(u8 *, s32, s16, s32);
    extern void SceneObject_SetModelVariant(u8 *, s16, u16);
    s32 index;

    Model_InitDisplayObject(arg0, 0, arg1, arg2);
    index = func_8411E1F8((s32)arg0);
    SceneObject_SetModelVariant(arg0, arg1,
        ((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_04);
}

/* mkdraft:func_84112A40 begin */
extern void ModelRenderer_ClearDisplayObject(u8 *);
extern void Model_InitDisplayObject(u8 *, s32, s16, s32);
extern void func_8003F9AC(u8 *, s16, u16);
extern void func_8003F2C4(s32, s32, s32);

void func_84112A40(u8 *arg0) {
    s32 index;
    s32 i;
    u8 *elem;

    for (i = 0; i < 2; i++) {
        elem = arg0 + 0x2D8 + i * 0x170;
        ModelRenderer_ClearDisplayObject(elem);
        Model_InitDisplayObject(elem, 0, ((ActivePokemon *)arg0)->unk_658, **(s32 **)(*(s32 *)(((ActivePokemon *)arg0)->unk_5C0 + 0x38) + 8));
        index = func_8411E1F8((s32)arg0);
        func_8003F9AC(elem, ((ActivePokemon *)arg0)->displayObject.modelId, ((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_04);
        ModelAnim_SetFrame(elem, 0);
        func_8003F2C4(((ActivePokemon *)arg0)->unk_5C0, (s32)elem, 0);
        *(u8 *)(elem + 2) &= ~0x40;
        *(u8 *)(elem + 1) &= ~1;
    }
}
/* mkdraft:func_84112A40 end */

void func_84112B44(u8 *arg0) {
    BattleAnim_LoadModelResource(arg0);
}

extern void ModelRenderer_ClearDisplayObject(u8 *);
extern void func_84108E00(u8 *, s32);
extern void func_84112158(s32 arg0, s32 arg1);
void BattleAnim_LoadSpecialModel(u8 *arg0) {
    if ((((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][1] & 4) != 0) {
        if (((ActivePokemon *)arg0)->unk_658 == 50 || ((ActivePokemon *)arg0)->unk_658 == 51) {
            return;
        }
    }
    if (((ActivePokemon *)arg0)->unk_658 != 252) {
        ((ActivePokemon *)arg0)->unk_658 = 252;
        func_84112B44(arg0);
        func_84113014(arg0);
        ModelRenderer_ClearDisplayObject(arg0);
        func_841129E8(arg0, 252, **(s32 **)(*(u8 **)((u8 *)D_84190518 + 56) + 8));
        func_84112158((s32)arg0, 251);
        func_84112704(arg0);
        func_841242C0();
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 == 0x20) {
            func_84108E00(arg0, 1);
        }
        if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 & 7) != 0) {
            func_84108E00(arg0, 2);
        }
        ((ActivePokemon *)arg0)->unk_7EA = 0;
    }
}

extern void func_84108F88(u8 *, s32);
extern void ModelRenderer_ClearDisplayObject(u8 *);
extern void func_84112158(s32 arg0, s32 arg1);
extern void func_8411EFE4(s32);
void BattleAnim_RefreshSpeciesModel(u8 *arg0) {
    if (*(s16 *)(arg0 + 1628) == *(s16 *)((u8 *)arg0 + 0x658)) return;
    *(s16 *)((u8 *)arg0 + 0x658) = *(s16 *)(arg0 + 1628);
    func_84112B44(arg0);
    func_84113014(arg0);
    ModelRenderer_ClearDisplayObject(arg0);
    func_841129E8(arg0, *(s16 *)((u8 *)arg0 + 0x658), **(s32 **)(*(u8 **)(*(u8 **)(arg0 + 1472) + 56) + 8));
    if (*(s16 *)((u8 *)arg0 + 0x658) == 50 || *(s16 *)((u8 *)arg0 + 0x658) == 51) arg0[2] &= ~0x40;
    func_84112158((s32)arg0, 251);
    func_84112704(arg0);
    func_841242C0();
    func_8411EFE4((s32)arg0);
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 == 32) func_84108F88(arg0, 1);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 & 7) != 0) func_84108F88(arg0, 2);
    *(s16 *)((u8 *)arg0 + 0x7ea) = 0;
    *(s16 *)(arg0 + 2036) = 0;
}

extern void BattleAnim_RefreshSpeciesModel();
void func_84112DB8(void) {
    if ((*(u16 *)((u8 *)(D_84193DD0) + (0x12))) & BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE) {
        BattleAnim_LoadSpecialModel(D_84191208);
    } else {
        BattleAnim_RefreshSpeciesModel(D_84191208);
    }
    if ((*(u16 *)((u8 *)(D_84193DD0) + (0x22))) & BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE) {
        BattleAnim_LoadSpecialModel(D_8419120C);
        return;
    }
    BattleAnim_RefreshSpeciesModel(D_8419120C);
}

extern void BattleAnim_RefreshSpeciesModel();
void func_84112E40(s32 arg0) {
    extern s32 func_8411F750(s32);
    s32 index;

    index = func_8411F750(*(u8 *)(u32)D_84193DD0);
    index = func_8411E1F8(index);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE) != 0) {
        BattleAnim_LoadSpecialModel(arg0);
        return;
    }
    BattleAnim_RefreshSpeciesModel(arg0);
}


void func_84112EAC(void *arg0) {
    if ((*(s16 *)((u8 *)(arg0) + (0x1A))) == 0xFC) {
        BattleAnim_RefreshSpeciesModel(arg0);
    }
}

extern void ModelRenderer_ClearDisplayObject(u8 *);
extern void func_8411F558(u8 *, s32);
extern void func_84112158(s32 arg0, s32 arg1);
extern void func_8411EFE4(s32);
void func_84112EDC(u8 *arg0) {
    ((ActivePokemon *)arg0)->unk_658 = *(s16 *)(arg0 + 0x65C);
    func_84112B44(arg0);
    func_84113014(arg0);
    ModelRenderer_ClearDisplayObject(arg0);
    func_841129E8(arg0, ((ActivePokemon *)arg0)->unk_658, *(s32 *)(*(s32 *)(*(s32 *)(((ActivePokemon *)arg0)->unk_5C0 + 0x38) + 8)));
    if (((ActivePokemon *)arg0)->unk_658 == 0x32 || ((ActivePokemon *)arg0)->unk_658 == 0x33) {
        *(u8 *)(arg0 + 2) &= 0xFFBF;
    }
    func_84112158((s32)arg0, 0xFB);
    func_84112704(arg0);
    func_841242C0();
    func_8411EFE4((s32)arg0);
    if ((s32)D_84191208 == (s32)arg0) {
        func_8411F558(*(u8 **)(D_84193F88 + 0x168), (s32)arg0);
    } else {
        func_8411F558(*(u8 **)(D_84193F8C + 0x168), (s32)arg0);
    }
    func_84112A40(arg0);
    ((ActivePokemon *)arg0)->unk_7EA = 0;
    *(s16 *)(arg0 + 0x7F4) = 0;
}

extern s32 SceneLoader_RequestModelLoad(u8 *, u16, Func80041FA0State, s32);
void func_84112FD0(u8 *arg0, u16 arg1, Func80041FA0State arg2, s32 arg3) {
    SceneLoader_RequestModelLoad(arg0, arg1, arg2, arg3);
}

void func_84112FFC(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x678) = arg1;
}

void func_84113004(u8 *arg0, s32 arg1) {
    ((ActivePokemon *)arg0)->unk_664 = arg1;
}

void func_8411300C(u8 *arg0, s32 arg1) {
    ((ActivePokemon *)arg0)->unk_668 = arg1;
}

// Zero-valued absolute symbol in linker_scripts/us/pokegs.ld; the base built from
// it assembles to `lui $t8, 0; addiu $t8, $t8, 0`.
extern u8 _gp;
extern u8 D_49B780[];
extern void func_84112FFC(u8 *, s32);
extern void func_84113004(u8 *, s32);
extern void func_8411300C(u8 *, s32);


void func_84113014(u8 *arg0) {
    u8 *p1;
    s32 size1;
    u8 *p2;
    s32 size2;
    u8 *p3;
    s32 size3;
    u8 *p4;
    s32 size4;

    // p1..p4 are D_49B780 plus the low 24 bits of a table row's address.
    size1 = 0x30;
    p1 = (u8 *)((s32)&D_49B780 + (((s32)((((ActivePokemon *)arg0)->unk_658 * size1 - size1) + &D_22E0)) & 0xFFFFFF));
    size2 = 0x20;
    p2 = (u8 *)((s32)&D_49B780 + (((s32)((((ActivePokemon *)arg0)->unk_658 * size2 - size2) + &D_5730)) & 0xFFFFFF));
    size3 = 0x20;
    p3 = (u8 *)((s32)&D_49B780 + (((s32)((((ActivePokemon *)arg0)->unk_658 * size3 - size3) + &_gp)) & 0xFFFFFF));
    size4 = 0x50;
    p4 = (u8 *)((s32)&D_49B780 + (((s32)((((ActivePokemon *)arg0)->unk_658 * size4 - size4) + &D_8970)) & 0xFFFFFF));
    if ((s32)arg0 == (s32)D_84191208) {
        Dma_ReadRomChunks(D_84193ED8 + func_8411E1F8((s32)arg0) * 0x50, p4, p4 + size4, 0);
        Dma_ReadRomChunks(D_84193DF8 + func_8411E1F8((s32)arg0) * 0x20, p3, p3 + size3, 0);
        Dma_ReadRomChunks(D_84193E38 + func_8411E1F8((s32)arg0) * 0x30, p1, p1 + size1, 0);
        if (((ActivePokemon *)arg0)->unk_658 != 0xFC) {
            Dma_ReadRomChunks(D_84193E98 + func_8411E1F8((s32)arg0) * 0x20, p2, p2 + size2, 0);
        }
    } else {
        Dma_ReadRomChunks(D_84193ED8 + func_8411E1F8((s32)arg0) * 0x50, p4, p4 + size4, 0);
        Dma_ReadRomChunks(D_84193DF8 + func_8411E1F8((s32)arg0) * 0x20, p3, p3 + size3, 0);
        Dma_ReadRomChunks(D_84193E38 + func_8411E1F8((s32)arg0) * 0x30, p1, p1 + size1, 0);
        if (((ActivePokemon *)arg0)->unk_658 != 0xFC) {
            Dma_ReadRomChunks(D_84193E98 + func_8411E1F8((s32)arg0) * 0x20, p2, p2 + size2, 0);
            *(f32 *)(D_84193E98 + func_8411E1F8((s32)arg0) * 0x20 + 8) *= -1.0f;
            *(s16 *)(D_84193E98 + func_8411E1F8((s32)arg0) * 0x20 + 2) *= -1;
            if (*(s16 *)(D_84193EAA + func_8411E1F8((s32)arg0) * 0x20) != 0x200) {
                p2 = (u8 *)((((s32)((*(s16 *)(D_84193EAA + func_8411E1F8((s32)arg0) * 0x20) * 0x20 - 0x40) + &D_5730)) & 0xFFFFFF) + (s32)&D_49B780);
                Dma_ReadRomChunks(D_84193E98 + func_8411E1F8((s32)arg0) * 0x20, p2, p2 + size2, 0);
            }
        }
    }
    *(s32 *)(arg0 + 0x67C) = (s32)D_84193ED8 + func_8411E1F8((s32)arg0) * 0x50;
    func_84112FFC(arg0, (s32)D_84193DF8 + func_8411E1F8((s32)arg0) * 0x20);
    func_84113004(arg0, (s32)D_84193E38 + func_8411E1F8((s32)arg0) * 0x30);
    if (((ActivePokemon *)arg0)->unk_658 != 0xFC) {
        func_8411300C(arg0, (s32)D_84193E98 + func_8411E1F8((s32)arg0) * 0x20);
    }
}

s32 func_841133EC(s32 arg0) {
    return D_84193DDC & 0xD0;
}

extern s32 SceneLoader_PollResourceListRequest(u8 *);
s32 func_84113400(s32 arg0) {
    SceneLoader_PollResourceListRequest(D_84193DD8);
    return D_84193DDC & 0xC0;
}

extern void func_8410373C(u8 *);

s32 func_84113430(s32 arg0) {
    if (func_84113400(arg0) == 0) {
        func_8410373C(D_84193DD8);
        return 1;
    }
    return 0;
}

extern void func_84103640(u8 *, s32);
void func_8411346C(s32 arg0) {
    func_8411FEE8(0xFFFF);
    func_84103640(D_84193DD8, 0);
}

extern void func_84103694(s32, s16);
void func_841134A0(u8 *arg0) {
    func_8411FEE8(0xFFFF);
    func_84103694((s32)D_84193DD8, arg0[0x618]);
}

void func_841134D8(u8 *arg0) {
    func_8411FEE8(0xFFFF);
    if (arg0[0x618] != 0xF8) {
        if (Move_GetEffect(D_84193DD0[8]) != 0x4D &&
            Move_GetEffect(D_84193DD0[8]) != 0x1D) {
            return;
        }
    }
    func_84111C44();
    func_84103694((s32)D_84193DD8, arg0[0x618]);
}

void func_84113560(s32 arg0) {
    func_84103694((s32)D_84193DD8, (s16)arg0);
}

extern u8 D_84190520[];
extern u8 D_49B780[];
void BattleAnim_LoadCameraTrackResource(u8 arg0) {
    u8 *rom;
    if (D_841910D8 == 20 && arg0 == 0) arg0 = 1;
    if (D_841910D8 == 25 && arg0 == 3) arg0 = 1;
    D_841911F9 = arg0;
    rom = D_49B780 + (D_84183A90[D_841911F9] & 0xFFFFFF);
    Dma_ReadRomChunks(D_84190520, rom, rom + D_841851D4[D_841911F9][0], 0);
}

extern u8 D_49B780[];
extern u8 D_8418455C[];
void BattleAnim_LoadSpeciesCameraPreset(u8 *arg0) {
    u8 *rom;
    unk_func_84113658 *destination;
    unk_func_84113658 record;
    rom = D_49B780 + (((u32)D_E0A0 + (*(s16 *)(arg0 + 26) - 1) * 16) & 0xFFFFFF);
    Dma_ReadRomChunks((u8 *)&record, rom, rom + 16, 0);
    destination = (unk_func_84113658 *)(D_8418455C + 1092);
    destination->unk_00 = record.unk_00;
    destination->unk_02 = record.unk_02;
    destination->unk_04 = record.unk_04;
    destination->unk_08 = record.unk_08;
    destination->unk_0A = record.unk_0A;
    destination->unk_0C = record.unk_0C;
}

void func_841136E8(u8 *arg0) {
    s32 index;
    if ((((ActivePokemon *)arg0)->unk_7F4 & 0x10) != 0) {
        index = func_8411E1F8((s32)arg0);
        if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) == 0) { ((ActivePokemon *)arg0)->unk_7F4 &= 0xFFEF; func_84108AF8(arg0); }
    }
    if ((((ActivePokemon *)arg0)->unk_7F4 & 0x20) != 0) {
        index = func_8411E1F8((s32)arg0);
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_00 != 0x20) { ((ActivePokemon *)arg0)->unk_7F4 &= 0xFFDF; func_84108AF8(arg0); }
    }
    if ((((ActivePokemon *)arg0)->unk_7F4 & 0x40) != 0) {
        index = func_8411E1F8((s32)arg0);
        if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_00 & 7) == 0) { ((ActivePokemon *)arg0)->unk_7F4 &= 0xFFBF; func_84108AF8(arg0); }
    }
}

void func_841137F0(u8 *arg0) {}

extern void func_84111D64(u8 *, s32);
void func_841137F8(u8 *arg0) {
    if ((((ActivePokemon *)arg0)->unk_7E8 % 0xC8) == 0) {
        func_84111E50(arg0, ((u8 *)((ActivePokemon *)arg0)->unk_2D4)[0x139D]);
        func_84111E80(arg0, 0);
    }
    if (ModelAnim_IsFinished(arg0) != 0) {
        if (*(s16 *)(arg0 + 0x40) != ((u8 *)((ActivePokemon *)arg0)->unk_2D4)[0x139C]) {
            func_84111D64(arg0, ((u8 *)((ActivePokemon *)arg0)->unk_2D4)[0x139C]);
        } else {
            func_84111DB4(arg0, 0);
        }
    }
}

extern void func_84111D64(u8 *, s32);
void func_8411388C(u8 *arg0) {
    if ((((ActivePokemon *)arg0)->unk_7E8 % 0xC8) == 0) {
        func_84111E50(arg0, ((u8 *)((ActivePokemon *)arg0)->unk_2D4)[0x1479]);
        func_84111E80(arg0, 0);
    }
    if (ModelAnim_IsFinished(arg0) != 0 || *(s16 *)(arg0 + 0x40) != ((u8 *)((ActivePokemon *)arg0)->unk_2D4)[0x1478]) {
        func_84111D64(arg0, ((u8 *)((ActivePokemon *)arg0)->unk_2D4)[0x1478]);
        func_84111DB4(arg0, 0);
    }
}

extern void func_84112218(u8 *, s32, s32);
void func_84113920(u8 *arg0) {
    s32 index;

    index = func_8411E1F8((s32)arg0);
    if (((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02) & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
        if (*(s16 *)(arg0 + 0x1A) == 0x32) {
            func_84112218(arg0, 0x102, 0x28);
            return;
        }
    }
    index = func_8411E1F8((s32)arg0);
    if (((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02) & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
        if (*(s16 *)(arg0 + 0x1A) == 0x33) {
            func_84112218(arg0, 0x102, 0x30);
        }
    }
}

extern void func_84112218(u8 *, s32, s32);
extern void func_8411EE74();
s32 func_841139D0(u8 *arg0) {
    s32 result;
    s32 index;
    result = 0;
    index = func_8411E1F8((s32)arg0);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0) {
        func_8411388C(arg0);
        result = 1;
        goto done;
    }
    index = func_8411E1F8((s32)arg0);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0 && *(s16 *)(arg0 + 0x1A) != 0x32 &&
        *(s16 *)(arg0 + 0x1A) != 0x33) {
        func_8411EE74(arg0);
        result = 1;
        goto done;
    }
    index = func_8411E1F8((s32)arg0);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0 && *(s16 *)(arg0 + 0x1A) == 0x32) {
        func_84112218(arg0, 0x102, 0x28);
        result = 1;
        goto done;
    }
    index = func_8411E1F8((s32)arg0);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0 && *(s16 *)(arg0 + 0x1A) == 0x33) {
        func_84112218(arg0, 0x102, 0x30);
        result = 1;
        goto done;
    }
    index = func_8411E1F8((s32)arg0);
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_00 == 0x20) {
        func_84112464(arg0);
        result = 1;
        goto done;
    }
    index = func_8411E1F8((s32)arg0);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_00 & 7) != 0) {
        func_84112324(arg0);
        result = 1;
        goto done;
    }
    index = func_8411E1F8((s32)arg0);
    if (*(u16 *)((u8 *)D_84193DD0 + (index << 4) + 0x0E) == 0) {
        func_8411EE74(arg0);
        result = 1;
    }
done:
    return result;
}

void BattleAnim_Dispatch_001(u8 *arg0) {
    if ((func_841139D0(arg0) == 0) && ((*(s16 *)((u8 *)(arg0) + (0x40))) != 0)) {
        func_84112158((s32) arg0, 0xFB);
    }
    func_841136E8(arg0);
    (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
}

extern void func_84112158(s32, s32);
void BattleAnim_Dispatch_190(u8 *arg0) {
    s32 index;

    if ((func_841139D0(arg0) == 0) && (*(s16 *)(arg0 + 0x40) != 0)) {
        func_84112158((s32)arg0, 0xFB);
    }
    func_841136E8(arg0);
    index = func_8411E1F8((s32)arg0);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_MINIMIZED) != 0) {
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0x30),
            0.8000000119f, 0.8000000119f, 0.8000000119f);
    }
    *(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + 0x5C8) = (s32)D_84183D50;
}

void BattleAnim_Dispatch_002(u8 *arg0) {
    if (func_841139D0(arg0) == 0) {
        func_841137F8(arg0);
    }
}

void func_84113D38(u8 *arg0) {
    if ((func_841139D0(arg0) == 0) && ((*(s16 *)((u8 *)(arg0) + (0x40))) != 0)) {
        func_84112158((s32) arg0, 0xFB);
    }
    func_841136E8(arg0);
}

extern void func_84113560(s32);
void BattleAnim_Dispatch_218(u8 *arg0) {
    s32 index;
    if (D_841911FA == 0) {
        func_84111C1C();
    }
    if (D_841911FA == 0) {
        index = func_8411E1F8((s32)arg0);
        if (((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02) & BATTLE_SNAPSHOT_SIDE_FLAG_RAIN) != 0) {
            func_84113560(0x11C);
        } else {
            index = func_8411E1F8((s32)arg0);
            if (((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02) & BATTLE_SNAPSHOT_SIDE_FLAG_SUN) != 0) {
                func_84113560(0x11E);
            } else {
                index = func_8411E1F8((s32)arg0);
                if (((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02) & BATTLE_SNAPSHOT_SIDE_FLAG_SANDSTORM) != 0)
                    func_84113560(0x11D);
            }
        }
    }
    *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
}

extern void func_84113658(u8 *);
extern s32 func_8411F750(s32);
extern void Announcer_CommentOnTimeUp(void);
extern void func_8410890C(s32, s32);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_841125F4(void *arg0, s32 arg1);
extern s32 func_8411E164();
extern void func_8411FEE8(s32);
void BattleAnim_ConfigureGuardedCategoryCamera(u8 *arg0) {
    u8 blocked = 0;
    if (func_84113430((s32)arg0) == 0) return;
    if (D_841911FA == 0) {
        if ((((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][1] & 16) != 0) func_8410890C(284, (s32)arg0);
        else if ((((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][1] & 32) != 0) func_8410890C(286, (s32)arg0);
        else if ((((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][1] & 64) != 0) func_8410890C(285, (s32)arg0);
    }
    D_841911FA = 1;
    switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
    case 104:
        Announcer_CommentOnTimeUp();
        func_8411FEE8(150);
        func_84111348((s32)arg0, 4);
        func_841125F4((void *)D_8419120C, 0);
        func_841125F4((void *)D_84191208, 0);
        break;
    case 105:
        func_8411FEE8(150);
        Announcer_CommentOnBattleEnd();
        func_84111348((s32)arg0, 4);
        func_841125F4((void *)D_8419120C, 0);
        func_841125F4((void *)D_84191208, 0);
        break;
    case 92:
        func_8411FEE8(300);
        func_84111348((s32)arg0, 4);
        func_841125F4((void *)D_8419120C, 0);
        func_841125F4((void *)D_84191208, 0);
        break;
    case 93:
        func_8411FEE8(300);
        func_841125F4((void *)D_8419120C, 0);
        func_841125F4((void *)D_84191208, 0);
        func_84111348((s32)arg0, 8);
        break;
    case 94:
        func_8411FEE8(300);
        func_841125F4((void *)D_8419120C, 0);
        func_841125F4((void *)D_84191208, 0);
        func_84111348((s32)arg0, 9);
        break;
    case 95:
        if (func_8411F82C(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F7E0(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F8C4(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (blocked == 0) {
            func_8411FEE8(45);
            ((BattleCameraController *)D_841911E0)->unk_98 = D_84183C44[Math_NextLcg() % 7U];
            if (((BattleCameraController *)D_841911E0)->unk_98 == 5) {
                func_841125F4((void *)func_8411E164((s32)arg0), 0);
                func_84111348((s32)arg0, 12);
                if (func_8411F82C(func_8411E1F8((s32)arg0)) != 0 || func_8411F878(func_8411E1F8((s32)arg0)) != 0) func_841125F4(arg0, 0);
                else func_841125F4(arg0, 1);
            } else {
                func_84111348((s32)arg0, 0);
                if (func_8411F82C(func_8411E1F8((s32)arg0)) != 0 || func_8411F878(func_8411E1F8((s32)arg0)) != 0) func_841125F4(arg0, 0);
                else func_841125F4(arg0, 1);
            }
        }
        break;
    case 96:
        if (func_8411F794(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F7E0(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F8C4(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (blocked == 0) {
            func_8411FEE8(61);
            ((BattleCameraController *)D_841911E0)->unk_98 = D_84183C54[Math_NextLcg() % 6U];
            func_84111348((s32)arg0, 0);
            func_841125F4(arg0, 0);
        }
        break;
    case 97:
        if (func_8411F794(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F7E0(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F8C4(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F82C(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (blocked == 0) {
            func_8411FEE8(61);
            func_84111348((s32)arg0, 7);
            func_841125F4(arg0, 0);
        }
        break;
    case 98:
        if (func_8411F794(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F7E0(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F8C4(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F878(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F82C(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (blocked == 0) {
            func_8411FEE8(100);
            func_84111348(func_8411F750(func_8411E1F8((s32)arg0)), 14);
            func_841125F4((void *)func_8411E164((s32)arg0), 0);
            *(s32 *)(arg0 + 1480 + D_841911F4 * 4) = D_84183D50;
        }
        break;
    case 100:
        func_8411FEE8(80);
        func_84111348((s32)arg0, 28);
        func_841125F4((void *)D_8419120C, 0);
        func_841125F4((void *)D_84191208, 0);
        break;
    case 99:
        if (func_8411F794(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F7E0(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F8C4(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F878(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (func_8411F82C(func_8411E1F8((s32)arg0)) != 0) blocked = 1;
        if (blocked == 0) {
            func_84113658(arg0);
            func_8411FEE8(50);
            ((BattleCameraController *)D_841911E0)->unk_98 = 39;
            func_84111348((s32)arg0, 12);
            func_841125F4((void *)func_8411E164((s32)arg0), 0);
            func_841125F4(arg0, 0);
        }
        break;
    }
    if (blocked != 0) *(s32 *)(arg0 + 1480 + D_841911F4 * 4) = D_84183D50;
}

void func_84114600(void *arg0) {
    extern void func_84108728(u8, void *, s32);
    extern void Audio_PlayMoveSound(int, s16, s32, ...);
    s32 result;

    result = func_8411E164(arg0);
    func_84108728(((ActivePokemon *)arg0)->unk_618, arg0, result);
    if ((D_84193DD0[9] & 7) == 1) {
        Audio_PlayMoveSound(((ActivePokemon *)arg0)->unk_618,
            ((ActivePokemon *)arg0)->unk_658, 2, arg0);
        return;
    }
    Audio_PlayMoveSound(((ActivePokemon *)arg0)->unk_618,
        ((ActivePokemon *)arg0)->unk_658, 0, arg0);
}

extern void Audio_PlayMoveSound(int, s16, s32, ...);
void func_84114678(void *arg0) {
    if (((*(u8 *)((u8 *)(D_84193DD0) + (9))) & 7) == 1) {
        Audio_PlayMoveSound((*(u8 *)((u8 *)(arg0) + (0x618))), (*(s16 *)((u8 *)(arg0) + (0x658))), 2, arg0);
        return;
    }
    Audio_PlayMoveSound((*(u8 *)((u8 *)(arg0) + (0x618))), (*(s16 *)((u8 *)(arg0) + (0x658))), 0, arg0);
}

extern s32 func_8411E164(s32);
void BattleAnim_ApplyAnimationRecord(u8 *arg0, s32 index) {
    u8 *entry;

    entry = (u8 *)((ActivePokemon *)arg0)->unk_2D4 + index * 20;
    arg0[1558] = entry[0];
    arg0[1559] = entry[1];
    arg0[1561] = entry[11];
    arg0[1562] = entry[10];
    arg0[1563] = entry[6];
    arg0[1568] = entry[9];
    arg0[1564] = entry[2];
    arg0[1565] = entry[3];
    ((ActivePokemon *)arg0)->unk_628 = entry[12];
    ((ActivePokemon *)arg0)->unk_62A = entry[13];
    ((ActivePokemon *)arg0)->unk_62C = entry[14];
    arg0[1633] = entry[15];
    *(s16 *)((u8 *)func_8411E164((s32)arg0) + 1576) = (*(u8 **)((u8 *)func_8411E164((s32)arg0) + 724))[index * 20 + 16];
    *(s16 *)((u8 *)func_8411E164((s32)arg0) + 1578) = (*(u8 **)((u8 *)func_8411E164((s32)arg0) + 724))[index * 20 + 17];
    *(s16 *)((u8 *)func_8411E164((s32)arg0) + 1580) = (*(u8 **)((u8 *)func_8411E164((s32)arg0) + 724))[index * 20 + 18];
    *(u8 *)((u8 *)func_8411E164((s32)arg0) + 1633) = (*(u8 **)((u8 *)func_8411E164((s32)arg0) + 724))[index * 20 + 19];
}

extern void BattleAnim_SelectCameraPreset(u8 *, u16);
extern void BattleAnim_ApplyAnimationRecord(u8 *, s32);
extern s32 func_8411DC80(u16, s32 *, s32);
void func_84114804(u8 *arg0) {
    u8 id;
    if ((((ActivePokemon *)arg0)->unk_7EC & 1) == 0) {
        BattleAnim_SelectCameraPreset(D_841911E0, *(u16 *)(D_841849B6 + (arg0[0x618] * 8)));
        id = arg0[0x618];
        if (id == 0x39) { arg0[0x61F] = 10; }
        else if (id == 0x42) { arg0[0x61F] = 4; }
        else if (id == 0x45) { arg0[0x61F] = 8; }
        else if (id == 0x60) { arg0[0x61F] = 13; }
        else if (id == 0x61) { arg0[0x61F] = 6; }
        else if (id == 0x68) { arg0[0x61F] = 7; }
        else if (id == 0x6E && func_8411DC80(*(u16 *)(arg0 + 0x1A), D_841839EC, 6) == 0) {
            arg0[0x61F] = 12;
        }
        else if (arg0[0x618] == 0x7F) { arg0[0x61F] = 14; }
        else if (arg0[0x618] == 0xB9) { arg0[0x61F] = 25; }
        else if (arg0[0x618] == 0xE5) { arg0[0x61F] = 19; }
        else if (arg0[0x618] == 0x6B) { arg0[0x61F] = 9; }
        else if (arg0[0x618] == 0xBB) { arg0[0x61F] = 26; }
        else if (arg0[0x618] == 0xC2) { arg0[0x61F] = 24; }
        else { arg0[0x61F] = 0xFF; }
        BattleAnim_ApplyAnimationRecord(arg0, arg0[0x618] - 1);
    }
}

f32 func_8410EB50();
void BattleAnim_Dispatch_015(u8 *arg0) {
    (*(u8 *)((u8 *)(arg0) + (0x618))) = (u8) (*(u8 *)((u8 *)(D_84193DD0) + (8)));
    func_84111C44();
    func_841134A0(arg0);
    (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 5;
    (*(s16 *)((u8 *)(arg0) + (0x7E8))) = 0;
    (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
}

extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84112E40(s32 arg0);
extern void func_8411FEE8(s32);
void func_84114A04(u8 *a) {
    s32 i;
    if (!func_84113430((s32)a))
        return;
    if (a[0x618] == 164)
        func_84112E40((s32)a);
    else
        func_84112EAC(a);
    func_84114804(a);
    func_841126C8((s32)a);
    if (((BattleCameraController *)D_841911E0)->unk_98 != 33) {
        if (a[0x618] == 19) {
            ((BattleCameraController *)D_841911E0)->unk_98 = 14;
            func_84111348((s32)a, 5);
        } else if (a[0x618] == 57)
            func_84111348((s32)a, 13);
        else if (a[0x618] == 127)
            func_84111348((s32)a, 3);
        else if (a[0x618] == 229)
            func_84111348((s32)a, 17);
        else
            func_84111348((s32)a, 0);
    }
    if (a[0x618] == 19)
        *(u16 *)(a + 2036) |= 8;
    *(s16 *)(a + 2024) = 0;
    if (*(s8 *)(a + 1561) < 0) {
        *(s16 *)(a + 2024) = *(s8 *)(a + 1561);
        func_841120AC(a, 251, -*(s16 *)(a + 2024));
    }
    a[2038] = 0;
    a[1562] = a[1562] - a[1563];
    a[1561] = *(s8 *)(a + 1561) - a[1563];
    func_8411FEE8(600);
    if (a[0x618] == 156)
        func_841120AC(a, 251, a[1561]);
    else if (a[0x618] == 173) {
        i = func_8411E1F8((s32)a);
        if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[i].unk_00 & 7) != 0)
            func_84112324(a);
    }
    *(s32 *)(a + D_841911F4 * 4 + 1480) = D_84183D50;
}

extern void Announcer_HandleMoveEvent(s32, u8, s16, s32);
extern void Model_SetEnvMapMode();
extern void func_8410890C(s32, s32);
extern void func_84108A10(u8 *);
extern void func_84108E00(u8 *, s32);
extern void func_8410B578(f32 arg0);
extern void func_84111D64(u8 *arg0, s32 arg1);
extern void func_84112158(s32 arg0, s32 arg1);
extern void func_84112564(s32 arg0);
extern s32 func_8411DC80(u16, s32 *, s32);
extern void func_84123F60(u8 *, s32);
extern void func_84124104(u8 *, s32);
void BattleAnim_UpdateMoveTimeline(u8 *arg0) {
    if (*(s16 *)((u8 *)arg0 + 0x7e8) == 0) {
        Announcer_HandleMoveEvent((u8)func_8411E1F8((s32)arg0), arg0[1560], *(s16 *)((u8 *)arg0 + 0x1a), 0);
        func_84111D64(arg0, *(s8 *)((u8 *)arg0 + 0x616));
        func_84111E50(arg0, *(s8 *)((u8 *)arg0 + 0x617));
        func_84111E80(arg0, arg0[1563]);
        func_84111DB4(arg0, arg0[1563]);
        if (arg0[1560] == 185) func_84123F60(arg0, arg0[1567]);
        if (arg0[1560] == 173 && (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 & 7) != 0) func_84112324(arg0);
    }
    if (*(s16 *)((u8 *)arg0 + 0x7e8) == arg0[1568] && (D_84193DD0[9] & 8) != 0) {
        Audio_PlayBattleSfx(15, 0, 0);
        func_8410890C(252, (s32)arg0);
    }
    if (*(s8 *)((u8 *)arg0 + 0x619) + 1 == *(s16 *)((u8 *)arg0 + 0x7e8) && ((BattleCameraController *)D_841911E0)->unk_98 == 4) ((BattleCameraController *)D_841911E0)->unk_88 = 60.0f;
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 & 7) != 0 && *(s8 *)((u8 *)arg0 + 0x619) + 1 == *(s16 *)((u8 *)arg0 + 0x7e8) && arg0[1560] != 156) func_84108E00(arg0, 2);
    if (*(s8 *)((u8 *)arg0 + 0x619) == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        if (arg0[1560] == 226 && (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 & 7) != 0) {
            func_84112290(arg0);
            func_84108A10(arg0);
        }
        if (arg0[1560] != 185 && arg0[1560] != 187) func_84123F60(arg0, arg0[1567]);
        func_8410B578(0.0f);
        if (arg0[1560] == 89 || arg0[1560] == 90) func_8410B578(45.0f);
        if (arg0[1560] == 222 || arg0[1560] == 175 || arg0[1560] == 218 || arg0[1560] == 216) func_8410B578(55.0f);
        if (arg0[1560] == 106) Model_SetEnvMapMode(arg0, 1);
        if (func_8411DC80(arg0[1560], D_841839E0, 10) != 0) arg0[2] |= 2;
        if (arg0[1560] == 110) {
            if (func_8411DC80(*(u16 *)(arg0 + 26), D_841839EC, 6) == 0) func_84114600(arg0);
            else func_84114678(arg0);
        } else if (arg0[1560] == 122) {
            if (func_8411DC80(*(u16 *)(arg0 + 26), D_841839F4, 14) == 0) func_84114600(arg0);
            else func_84114678(arg0);
        } else if (arg0[1560] == 205) {
            if (func_8411DC80(*(u16 *)(arg0 + 26), D_84183A04, 6) == 0) func_84114600(arg0);
            else func_84114678(arg0);
        } else if (arg0[1560] == 174) {
            if ((D_84193DD0[9] & 128) != 0) func_84114600(arg0);
        } else func_84114600(arg0);
    }
    if (*(s8 *)((u8 *)arg0 + 0x619) + 15 == *(s16 *)((u8 *)arg0 + 0x7e8) && arg0[1560] == 243) Model_SetEnvMapMode(arg0, 2);
    if (*(s8 *)((u8 *)arg0 + 0x619) + 1 == *(s16 *)((u8 *)arg0 + 0x7e8) && (arg0[1560] == 232 || arg0[1560] == 231 || arg0[1560] == 211)) Model_SetEnvMapMode(arg0, 2);
    if (func_8411DC80(arg0[1560], D_84183A18, 14) == 0) {
        if ((s32)arg0[1562] - 30 >= *(s8 *)((u8 *)arg0 + 0x619)) {
            if (*(s8 *)((u8 *)arg0 + 0x619) == *(s16 *)((u8 *)arg0 + 0x7e8)) func_84112564((s32)arg0);
        } else {
            if (*(s16 *)((u8 *)arg0 + 0x7e8) == 0) func_84112564((s32)arg0);
        }
    } else {
        if (arg0[1560] == 153 || arg0[1560] == 120) {
            if (arg0[1562] < *(s8 *)((u8 *)arg0 + 0x619) + 30) {
                if (*(s8 *)((u8 *)arg0 + 0x619) == *(s16 *)((u8 *)arg0 + 0x7e8)) func_84112564((s32)arg0);
            } else {
                if (*(s8 *)((u8 *)arg0 + 0x619) + 30 == *(s16 *)((u8 *)arg0 + 0x7e8)) func_84112564((s32)arg0);
            }
        }
        if (arg0[1560] == 135) {
            if (arg0[1562] < *(s8 *)((u8 *)arg0 + 0x619) + 70) {
                if (*(s8 *)((u8 *)arg0 + 0x619) == *(s16 *)((u8 *)arg0 + 0x7e8)) func_84112564((s32)arg0);
            } else {
                if (*(s8 *)((u8 *)arg0 + 0x619) + 70 == *(s16 *)((u8 *)arg0 + 0x7e8)) func_84112564((s32)arg0);
            }
        }
        if (arg0[1560] == 208) {
            if (arg0[1562] < *(s8 *)((u8 *)arg0 + 0x619) + 54) {
                if (*(s8 *)((u8 *)arg0 + 0x619) == *(s16 *)((u8 *)arg0 + 0x7e8)) func_84112564((s32)arg0);
            } else {
                if (*(s8 *)((u8 *)arg0 + 0x619) + 54 == *(s16 *)((u8 *)arg0 + 0x7e8)) func_84112564((s32)arg0);
            }
        }
        if (arg0[1560] == 234 || arg0[1560] == 235 || arg0[1560] == 236) {
            if (arg0[1562] < *(s8 *)((u8 *)arg0 + 0x619) + 95) {
                if (*(s8 *)((u8 *)arg0 + 0x619) == *(s16 *)((u8 *)arg0 + 0x7e8)) func_84112564((s32)arg0);
            } else {
                if (*(s8 *)((u8 *)arg0 + 0x619) + 95 == *(s16 *)((u8 *)arg0 + 0x7e8)) func_84112564((s32)arg0);
            }
        }
    }
    if (arg0[1562] == 0) {
        if (ModelAnim_IsFinished(arg0) != 0) {
            *(u16 *)((u8 *)arg0 + 0x7f4) &= 0xFFF7;
            *(u16 *)((u8 *)arg0 + 0x7f4) &= 0xFFFE;
            *(s8 *)((u8 *)arg0 + 0x7f6) = 4;
            func_84111BEC(arg0);
            if (arg0[1560] == 185 || arg0[1560] == 104) arg0[29] = 255;
        }
    } else {
        if (arg0[1560] == 173 && (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 & 7) != 0) func_84112418(arg0);
        else {
            if (ModelAnim_IsFinished(arg0) != 0) func_84112158((s32)arg0, 251);
        }
        if (arg0[1562] == *(s16 *)((u8 *)arg0 + 0x7e8)) {
            *(u16 *)((u8 *)arg0 + 0x7f4) &= 0xFFF7;
            *(u16 *)((u8 *)arg0 + 0x7f4) &= 0xFFFE;
            *(s8 *)((u8 *)arg0 + 0x7f6) = 4;
            func_84111BEC(arg0);
            if (arg0[1560] == 185 || arg0[1560] == 104) arg0[29] = 255;
        }
    }
    if (arg0[1560] == 185) {
        if (*(s16 *)((u8 *)arg0 + 0x7e8) > 0) func_84124104(arg0, arg0[1567]);
    } else if (arg0[1560] == 187) {
        if (*(s8 *)((u8 *)arg0 + 0x619) + 51 == *(s16 *)((u8 *)arg0 + 0x7e8)) func_84123F60(arg0, arg0[1567]);
        if (*(s16 *)((u8 *)arg0 + 0x7e8) >= *(s8 *)((u8 *)arg0 + 0x619) + 51) func_84124104(arg0, arg0[1567]);
    } else {
        if (*(s16 *)((u8 *)arg0 + 0x7e8) >= *(s8 *)((u8 *)arg0 + 0x619)) func_84124104(arg0, arg0[1567]);
    }
}

extern void func_84108728(u8, void *, s32);
extern void func_8410890C(s32, s32);
extern void func_84112564(s32 arg0);
extern void func_84112580(s32 arg0);
extern s32 func_8411E164();
void BattleAnim_UpdateTimedFinishPhase(s32 object) {
    u8 *arg0 = (u8 *)object;
    if (arg0[1561] == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        func_84112564((s32)arg0);
        func_84112580((s32)arg0);
        if (((BattleCameraController *)D_841911E0)->unk_98 == 4) ((BattleCameraController *)D_841911E0)->unk_88 = 60.0f;
        func_84108728(arg0[1560], arg0, func_8411E164((s32)arg0));
        Audio_PlayBattleSfx(12, *(s16 *)((u8 *)arg0 + 0x1a), 0);
        func_841122D4(arg0);
        func_8410890C(256, (s32)arg0);
        *(u16 *)((u8 *)arg0 + 0x7f4) |= 0x40;
    }
    func_84112418(arg0);
    if (arg0[1562] == 0) {
        if (ModelAnim_IsFinished(arg0) != 0) {
            *(u16 *)((u8 *)arg0 + 0x7f4) &= ~1;
            arg0[2038] = 4;
            func_84111BEC(arg0);
        }
    } else {
        if (arg0[1562] == *(s16 *)((u8 *)arg0 + 0x7e8)) {
            *(u16 *)((u8 *)arg0 + 0x7f4) &= ~1;
            arg0[2038] = 4;
            func_84111BEC(arg0);
        }
    }
}

extern void BattleAnim_UpdateTimedFinishPhase(s32);
void BattleAnim_Dispatch_017(s32 arg0) {
    if ((func_841133EC(arg0) == 0) && ((*(s8 *)((u8 *)(arg0) + (0x7F6))) == 0)) {
        if ((*(u8 *)((u8 *)(arg0) + (0x618))) == 0x9C) {
            BattleAnim_UpdateTimedFinishPhase(arg0);
            return;
        }
        BattleAnim_UpdateMoveTimeline(arg0);
    }
}

void BattleAnim_Dispatch_043(u8 *arg0) {
    (*(s8 *)((u8 *)(arg0) + (0x618))) = 0x13;
    func_84111C44();
    func_841134A0(arg0);
    (*(s16 *)((u8 *)(arg0) + (0x7E8))) = 0;
    (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 5;
    (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
}

extern void BattleAnim_ApplyAnimationRecord(u8 *, s32);
void func_841155B0(u8 *arg0) {
    if ((((ActivePokemon *)arg0)->unk_7EC & 1) == 0) {
        arg0[0x61F] = 3;
        BattleAnim_ApplyAnimationRecord(arg0, 0x100);
    }
}

extern void Announcer_HandleMoveEvent(s32, u8, s16, s32);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84111D64(u8 *, s32);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_044(u8 *arg0) {
    if (func_84113430((s32)arg0) == 0) return;
    func_84112EAC((void *)arg0);
    func_841155B0(arg0);
    func_841126C8((s32)arg0);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    func_8411FEE8(0x258);
    if (((BattleCameraController *)D_841911E0)->unk_98 != 0x21) {
        ((BattleCameraController *)D_841911E0)->unk_98 = 0;
        func_84111348((s32)arg0, 3);
    }
    func_84111E50(arg0, ((ActivePokemon *)arg0)->unk_617);
    func_84111D64(arg0, ((ActivePokemon *)arg0)->unk_616);
    func_84111E80((void *)arg0, 0);
    func_84111DB4(arg0, 0);
    Announcer_HandleMoveEvent(func_8411E1F8((s32)arg0) & 0xFF, 0x13, ((ActivePokemon *)arg0)->displayObject.modelId, 4);
    *(u8 *)(arg0 + 0x7F6) = 0;
    *(s32 *)(arg0 + D_841911F4 * 4 + 0x5C8) = D_84183D50;
}

extern void func_841088CC();
extern void func_84123F60(u8 *, s32);
extern void func_84124104(u8 *, s32);
extern void Audio_PlayMoveSound(int, s16, s32, ...);
extern void func_84112158(s32 arg0, s32 arg1);
extern void func_84112564(s32 arg0);
extern s32 func_8411E164();
extern void func_841206D0(u8 *);
void BattleAnim_UpdateAscentPhase(s32 arg0) {
    u8 *a = (u8 *)arg0;
    s32 trigger;
    s32 elapsed;
    if (ModelAnim_IsFinished(a) != 0) func_84112158(arg0, 262);
    trigger = a[1561];
    elapsed = *(s16 *)(a + 2024);
    if (trigger == elapsed) {
        func_84112564(arg0);
        func_841088CC(a[1560], a, func_8411E164(arg0));
        Audio_PlayMoveSound(D_84193DD0[8], *(s16 *)(a + 1624), 4);
        func_84123F60(a, a[1567]);
    }
    trigger = a[1561];
    elapsed = *(s16 *)(a + 2024);
    if (elapsed >= trigger) func_84124104(a, a[1567]);
    if (*(f32 *)(a + 40) - *(f32 *)(a + 1616) >= 200.0f) {
        func_84112564(arg0);
        *(f32 *)(a + 40) = *(f32 *)(a + 1616) + 200.0f;
        func_841206D0(a);
        *(s16 *)(a + 2024) = 0;
        a[2038] = 1;
        func_84112158(arg0, 262);
    }
}

extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84112158(s32, s32);
extern void func_8411FEE8(s32);
void func_841157D8(s32 arg0) {
    s16 var_v0;

    var_v0 = *(s16 *)((u8 *)(u32)arg0 + 0x7E8);
    if (var_v0 == 1) {
        ((BattleCameraController *)D_841911E0)->unk_98 = 8;
        func_84111348(arg0, 0xF);
        var_v0 = *(s16 *)((u8 *)(u32)arg0 + 0x7E8);
    }
    if (var_v0 == 0x1E) {
        func_8411FEE8(0);
    }
    if (ModelAnim_IsFinished(arg0) != 0) {
        func_84112158(arg0, 0x106);
    }
}

extern void BattleAnim_UpdateAscentPhase(s32);
extern void func_841157D8(s32);
void BattleAnim_Dispatch_045(s32 arg0) {
    s8 temp_v0;

    if (func_841133EC(arg0) == 0) {
        if ((*(u8 *)((u8 *)(arg0) + (0x618))) == 0x13) {
            func_841139D0(func_8411E164(arg0));
        }
        temp_v0 = (*(s8 *)((u8 *)(arg0) + (0x7F6)));
        switch (temp_v0) {                          /* irregular */
        case 0:
            BattleAnim_UpdateAscentPhase(arg0);
            return;
        case 1:
            func_841157D8(arg0);
            break;
        }
    }
}

void BattleAnim_Dispatch_050(u8 *arg0) {
    (*(s8 *)((u8 *)(arg0) + (0x618))) = 0x5B;
    func_84111C44();
    func_841134A0(arg0);
    func_8411FEE8(0x258);
    (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 5;
    (*(s16 *)((u8 *)(arg0) + (0x7E8))) = 0;
    (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
}

void func_84115940(u8 *arg0) {
    if (!((*(u16 *)((u8 *)(arg0) + (0x7EC))) & 1)) {
        (*(s16 *)((u8 *)(D_841911E0) + (0x98))) = 0x10;
        (*(s8 *)((u8 *)(arg0) + (0x61F))) = 5;
        BattleAnim_ApplyAnimationRecord(arg0, 0x102);
    }
}

extern f32 func_8411E1B4(u8 *);
extern void func_84111D64(u8 *arg0, s32 arg1);
extern void func_8411EE74();
void func_84115988(u8 *arg0) {
    if (ModelAnim_IsFinished(arg0)) {
        func_84111E50(arg0, *(s8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x139D));
        func_84111D64(arg0, *(u8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x139C));
    }
    if (((ActivePokemon *)arg0)->displayObject.unk_024.y <= -func_8411E1B4(arg0) * 3.0f) {
        arg0[2] &= ~2;
        func_8411EE74(arg0);
        arg0[0x7F6] = 3;
        ((ActivePokemon *)arg0)->unk_7E8 = 0;
    }
}

void func_84115A24(void *arg0)
{
  if (ModelAnim_IsFinished() != 0)
  {
    *((u8 *) (((u8 *) arg0) + 2)) = (u8) ((*((u8 *) (((u8 *) arg0) + 2))) & 0xFFFD);
    *((s8 *) (((u8 *) arg0) + 0x7F6)) = 3;
    *((s16 *) (((u8 *) arg0) + 0x7E8)) = 0;
  }
  if (arg0)
  {
  }
}

extern void Announcer_HandleMoveEvent(s32, u8, s16, s32);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_051(u8 *arg0) {
    if (func_84113430((s32)arg0) == 0) return;
    func_84112EAC((void *)arg0);
    func_84115940(arg0);
    func_841126C8((s32)arg0);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    func_8411FEE8(0x258);
    *(u8 *)(arg0 + 0x7F6) = 0;
    if (((BattleCameraController *)D_841911E0)->unk_98 != 0x21) {
        ((BattleCameraController *)D_841911E0)->unk_98 = 0;
        func_84111348((s32)arg0, 0);
    }
    func_84112218(arg0, 0xFB, *(u16 *)(*(s32 *)(arg0 + 0x44) + 0xA) - 0xF);
    Announcer_HandleMoveEvent(func_8411E1F8((s32)arg0) & 0xFF, 0x5B, ((ActivePokemon *)arg0)->displayObject.modelId, 4);
    *(s32 *)(arg0 + D_841911F4 * 4 + 0x5C8) = D_84183D50;
}

extern s32 func_8411E140(s32);
extern void Audio_PlayMoveSound(int, s16, s32, ...);
extern void func_841088CC();
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84111D64(u8 *arg0, s32 arg1);
extern void func_84112564(s32 arg0);
extern s32 func_841133EC(s32 arg0);
extern void func_84115A24(void *arg0);
extern s32 func_8411E164();
extern void func_84123F60(u8 *, s32);
extern void func_84124104(u8 *, s32);
void BattleAnim_UpdateBurrowTransition(u8 *arg0) {
    if (func_841133EC((s32)arg0) != 0) return;
    switch (((ActivePokemon *)arg0)->unk_7F6) {
    case 0:
        if (((ActivePokemon *)arg0)->unk_7E8 == 25) arg0[2038] = 1;
        break;
    case 1:
        if (!(((ActivePokemon *)arg0)->displayObject.modelId == 50 || ((ActivePokemon *)arg0)->displayObject.modelId == 51)) {
            func_84123F60(arg0, arg0[1567]);
            func_841088CC(arg0[1560], arg0, func_8411E164((s32)arg0));
        }
        if (((BattleCameraController *)D_841911E0)->unk_98 != 33) {
            ((BattleCameraController *)D_841911E0)->unk_98 = 16;
            func_84111348((s32)arg0, 2);
        }
        func_84111E50(arg0, ((ActivePokemon *)arg0)->unk_617);
        func_84111D64(arg0, ((ActivePokemon *)arg0)->unk_616);
        func_84111E80(arg0, 0);
        func_84111DB4(arg0, 0);
        func_84112564((s32)arg0);
        Audio_PlayMoveSound(arg0[1560], ((ActivePokemon *)arg0)->unk_658, 4);
        arg0[2038] = 2;
        ((ActivePokemon *)arg0)->unk_7F4 |= 16;
        break;
    case 2:
        if (!(((ActivePokemon *)arg0)->displayObject.modelId == 50 || ((ActivePokemon *)arg0)->displayObject.modelId == 51)) func_84124104(arg0, arg0[1567]);
        if ((((ActivePokemon *)arg0)->displayObject.modelId == 50 || ((ActivePokemon *)arg0)->displayObject.modelId == 51)) func_84115A24(arg0);
        else func_84115988(arg0);
        break;
    case 3:
        if (((ActivePokemon *)arg0)->unk_7E8 == 30) {
            func_84111BEC(arg0);
            ((ActivePokemon *)arg0)->displayObject.unk_01E.y = func_8411E140((s32)arg0);
        }
        break;
    }
}

void BattleAnim_Dispatch_106(u8 *arg0) {
    (*(s16 *)((u8 *)(arg0) + (0x7E8))) = 0;
    (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 5;
    (*(s8 *)((u8 *)(arg0) + (0x618))) = 0x5B;
    func_84111C44();
    func_841134A0(arg0);
    (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
}

void func_84115D4C(u8 *arg0) {
    if ((((ActivePokemon *)arg0)->unk_7EC & 1) == 0) {
        s32 index = (s32)arg0[0x618] - 1;
        ((BattleCameraController *)D_841911E0)->unk_98 = 14;
        ((ActivePokemon *)arg0)->unk_61F = 255;
        BattleAnim_ApplyAnimationRecord(arg0, index);
    }
}

extern void func_84108A10(u8 *);
void func_84115D98(u8 *arg0) {
    s16 temp_v0;

    temp_v0 = (*(s16 *)((u8 *)(arg0) + (0x1A)));
    if ((temp_v0 == 0x32) || (temp_v0 == 0x33)) {
        if (ModelAnim_IsFinished(arg0) != 0) {
            func_84108A10(arg0);
            func_84111BEC(arg0);
            (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 1;
        }
    } else if ((*(s16 *)((u8 *)(arg0) + (0x7E8))) == 0x19) {
        func_84108A10(arg0);
        func_84111BEC(arg0);
        (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 1;
    }
}

extern void Announcer_HandleMoveEvent(s32, u8, s16, s32);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84111D64(u8 *, s32);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_107(u8 *arg0) {
    if (func_84113430((s32)arg0) == 0) {
        return;
    }
    func_84115D4C(arg0);
    func_841126C8((s32)arg0);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    func_8411FEE8(0x258);
    if (((BattleCameraController *)D_841911E0)->unk_98 != 0x21) {
        func_84111348((s32)arg0, 6);
    }
    func_84111E50(arg0, arg0[0x617]);
    func_84111D64(arg0, ((ActivePokemon *)arg0)->unk_616);
    func_84111DB4(arg0, arg0[0x61B]);
    func_84111E80(arg0, 0);
    Announcer_HandleMoveEvent(func_8411E1F8((s32)arg0) & 0xFF, 0x5B, ((ActivePokemon *)arg0)->displayObject.modelId, 0);
    arg0[0x7F6] = 0;
    *(s32 *)(arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
}

extern void Audio_PlayMoveSound(int, s16, s32, ...);
extern void func_84108728(u8, void *, s32);
void BattleAnim_Dispatch_108(u8 *arg0) {
    s32 result;
    if (func_841133EC((s32)arg0) != 0) return;
    if (((ActivePokemon *)arg0)->unk_7F6 != 0) return;
    if (((ActivePokemon *)arg0)->unk_7E8 == 2) {
        if ((((ActivePokemon *)arg0)->displayObject.modelId != 0x32) && (((ActivePokemon *)arg0)->displayObject.modelId != 0x33)) {
            result = func_8411E164((s32)arg0);
            func_84108728(((ActivePokemon *)arg0)->unk_618, arg0, result);
        }
        Audio_PlayMoveSound(((ActivePokemon *)arg0)->unk_618, ((ActivePokemon *)arg0)->unk_658, 0);
        func_84112564((s32)arg0);
        ((ActivePokemon *)arg0)->unk_7F4 &= 0xFFEF;
    }
    func_84115D98(arg0);
}

void BattleAnim_Dispatch_057(u8 *arg0) {
    *((u8 *) (((u8 *) arg0) + 0x618)) = (u8) (*((u8 *) (((u8 *) D_84193DD0) + 8)));
    *((s16 *) (((u8 *) arg0) + 0x7E8)) = 0;
    *((s8 *) (((u8 *) arg0) + 0x7F6)) = 5;
    func_84111C44();
    func_841134A0(arg0);
    *((s32 *) (((u8 *) (arg0 + (D_841911F4 * 4))) + 0x5C8)) = (s32) D_84183D50;
}


/* mkdraft:func_84116010 begin */


void func_84116010(u8 *arg0) {
    s32 index;

    if ((((ActivePokemon *)arg0)->unk_7EC & 1) == 0) {
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 0x16) {
            index = 0xFF;
        }
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 0x17) {
            index = 0x101;
        }
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 0x18) {
            index = 0x103;
        }
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 0x19) {
            index = 0x104;
        }
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 0x16) {
            BattleAnim_SelectCameraPreset(D_841911E0, D_84185196);
        }
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 0x17) {
            BattleAnim_SelectCameraPreset(D_841911E0, D_8418519E);
        }
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 0x18) {
            BattleAnim_SelectCameraPreset(D_841911E0, D_841851A6);
        }
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 0x19) {
            BattleAnim_SelectCameraPreset(D_841911E0, D_841851AE);
        }
        ((ActivePokemon *)arg0)->unk_61F = 0xFF;
        BattleAnim_ApplyAnimationRecord(arg0, index);
    }
}
/* mkdraft:func_84116010 end */

extern void Announcer_HandleMoveEvent(s32, u8, s16, s32);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84111D64(u8 *, s32);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_058(u8 *arg0) {
    if (func_84113430((s32)arg0) == 0) return;
    func_84112EAC((void *)arg0);
    func_841126C8((s32)arg0);
    func_84116010(arg0);
    if (((BattleCameraController *)D_841911E0)->unk_98 != 0x21) func_84111348((s32)arg0, 0);
    func_84111E50(arg0, ((ActivePokemon *)arg0)->unk_617);
    func_84111D64(arg0, ((ActivePokemon *)arg0)->unk_616);
    func_84111DB4(arg0, ((ActivePokemon *)arg0)->unk_61B);
    func_84111E80((void *)arg0, 0);
    if (((ActivePokemon *)arg0)->unk_61A == 0) {
        ((ActivePokemon *)arg0)->unk_7E8 = ((ActivePokemon *)arg0)->unk_61B - 1;
        func_8411FEE8(0x258);
    } else {
        ((ActivePokemon *)arg0)->unk_7E8 = ((ActivePokemon *)arg0)->unk_61B;
        func_8411FEE8(0x258);
    }
    Announcer_HandleMoveEvent(func_8411E1F8((s32)arg0) & 0xFF, ((ActivePokemon *)arg0)->unk_618, ((ActivePokemon *)arg0)->displayObject.modelId, 4);
    *(u8 *)(arg0 + 0x7F6) = 0;
    *(s32 *)(arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
}

extern void func_841088CC();
extern void Model_SetEnvMapMode();
extern void Audio_PlayMoveSound(int, s16, s32, ...);
extern void func_8410B578(f32 arg0);
extern void func_84112158(s32 arg0, s32 arg1);
extern void func_84112564(s32 arg0);
extern s32 func_8411E164();
extern void func_8411FEE8(s32);
extern void func_841206D0(u8 *);
void func_84116248(s32 arg0) {
    u8 *a = (u8 *)arg0;
    if (a[0x619] == *(s16 *)(a + 0x7E8)) {
        func_84112564(arg0);
        func_841088CC(a[0x618], a, func_8411E164(arg0));
        if (((BattleCameraController *)D_841911E0)->unk_98 == 4) {
            ((BattleCameraController *)D_841911E0)->unk_88 = 60.0f;
        }
        func_8410B578(0.0f);
        if (D_84193DD0[8] == 0x59) {
            func_8410B578(45.0f);
        }
        if (D_84193DD0[8] == 0x6A) {
            Model_SetEnvMapMode(a, 1);
        }
        Audio_PlayMoveSound(a[0x618], *(s16 *)(a + 0x658), 4);
    }
    if (a[0x61A] == 0) {
        if (ModelAnim_IsFinished(a)) {
            func_8411FEE8(0);
            func_841206D0(a);
            *(s16 *)(a + 0x7E8) = 0;
            a[0x7F6] = 1;
        }
    } else {
        if (ModelAnim_IsFinished(a)) {
            func_84112158(arg0, 0xFB);
        }
        if (a[0x61A] == *(s16 *)(a + 0x7E8)) {
            func_8411FEE8(0);
            func_841206D0(a);
            *(s16 *)(a + 0x7E8) = 0;
            a[0x7F6] = 1;
        }
    }
}

extern void func_84112158(s32, s32);
void BattleAnim_Dispatch_059(s32 arg0) {
    extern void func_84116248(s32);

    if (func_841133EC(arg0) == 0) {
        s8 temp_v0 = ((ActivePokemon *)arg0)->unk_7F6;
        switch (temp_v0) {
        case 0:
            func_84116248(arg0);
            return;
        case 1:
            if (ModelAnim_IsFinished(arg0) != 0) {
                func_84112158(arg0, 0xFB);
            }
            break;
        }
    }
}

void func_84116410(u8 *arg0) {
    if ((((ActivePokemon *)arg0)->unk_7EC & 1) == 0) {
        s32 index = arg0[0x618] - 1;
        arg0[0x616] = *(u8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + (index * 0x14));
        BattleAnim_ApplyAnimationRecord(arg0, index);
    }
}

extern void func_84108A10(u8 *);
extern void func_8411FEE8(s32);
void func_84116460(u8 *arg0) {
    f64 reservation;
    u8 index;
    s32 value;

    arg0[0x618] = D_84193DD0[8];
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    arg0[0x7F6] = 0;
    func_8411FEE8(0x258);
    ((ActivePokemon *)arg0)->unk_65C = *(u16 *)(((u8 (*)[0x10])D_84193DD0)[func_8411E1F8(arg0)] + 0xC);
    index = func_8411E1F8(arg0);
    value = Pokemon_IsShinyDvs(*(u16 *)(((u8 (*)[0x10])D_84193DD0)[func_8411E1F8(arg0)] + 0x14));
    func_84112FD0(*(u8 **)(arg0 + 0x5C0), ((ActivePokemon *)arg0)->unk_65C, *(Func80041FA0State *)(((u8 (*)[0x10])D_84193DD0)[index] + 0x18), value);
    func_84108A10(arg0);
    func_841126C8((s32)arg0);
    *(s32 *)(arg0 + D_841911F4 * 4 + 0x5C8) = D_84183D50;
}

extern void BattleAnim_SelectCameraPreset(u8 *, u16);
extern s32 SceneLoader_PollModelLoad(s32);
extern void func_84111348(s32 arg0, s32 arg1);
void BattleAnim_Dispatch_156(u8 *arg0) {
    func_841139D0(func_8411E164((s32)arg0));
    if (SceneLoader_PollModelLoad(((ActivePokemon *)arg0)->unk_5C0) != 0) {
        func_841126C8((s32)arg0);
        func_84111C44();
        func_84112EAC(arg0);
        func_84112EDC(arg0);
        func_84116410(arg0);
        *(u8 *)(arg0 + 0x7F6) = 1;
        ((ActivePokemon *)arg0)->unk_7E8 = 0;
        BattleAnim_SelectCameraPreset(D_841911E0,
            *(u16 *)((u8 *)D_841849B6 + (((ActivePokemon *)arg0)->unk_618 << 3)));
        func_84111348((s32)arg0, 0);
        *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
    }
}

extern void Announcer_HandleMoveEvent(s32, u8, s16, s32);
extern void func_84111D64(u8 *, s32);
extern void func_84112564(s32);
extern void func_8411FEE8(s32);
void func_84116604(u8 *arg0) {
    if (func_84113430((s32)arg0) != 0) {
        func_84111E50(arg0, ((ActivePokemon *)arg0)->unk_617);
        func_84111D64(arg0, ((ActivePokemon *)arg0)->unk_616);
        func_84111E80(arg0, ((ActivePokemon *)arg0)->unk_61B);
        func_84111DB4(arg0, ((ActivePokemon *)arg0)->unk_61B);
        if (((ActivePokemon *)arg0)->unk_61A == 0) {
            ((ActivePokemon *)arg0)->unk_7E8 = ((ActivePokemon *)arg0)->unk_61B - 1;
            func_8411FEE8(0x258);
        } else {
            ((ActivePokemon *)arg0)->unk_7E8 = ((ActivePokemon *)arg0)->unk_61B;
            func_8411FEE8(0x258);
        }
        func_84112564((s32)arg0);
        *(u8 *)(arg0 + 0x7F6) = 3;
        Announcer_HandleMoveEvent(func_8411E1F8((s32)arg0) & 0xFF, ((ActivePokemon *)arg0)->unk_618, ((ActivePokemon *)arg0)->displayObject.modelId, 0);
    }
}

extern void Audio_PlayMoveSound(int, s16, s32, ...);
extern void func_84108728(u8, void *, s32);
extern void func_8410B578(f32 arg0);
extern void func_84112158(s32 arg0, s32 arg1);
extern s32 func_8411E164();
extern void func_8411FEE8(s32);
extern void func_841206D0(u8 *);
void func_841166C4(u8 *arg0) {
    if (*(u8 *)(arg0 + 0x619) == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        u8 *state = D_841911E0;
        if (*(s16 *)(state + 0x98) == 4) *(f32 *)(state + 0x88) = 60.0f;
        func_8410B578(0.0f);
        if ((D_84193DD0[9] & 7) == 1) Audio_PlayMoveSound(arg0[0x618], *(s16 *)((u8 *)arg0 + 0x658), 2);
        else Audio_PlayMoveSound(arg0[0x618], *(s16 *)((u8 *)arg0 + 0x658), 0);
        func_84108728(arg0[0x618], arg0, func_8411E164(arg0));
    }
    if (arg0[0x61A] == 0) {
        if (ModelAnim_IsFinished(arg0) != 0) {
            func_841206D0(arg0);
            *(s16 *)((u8 *)arg0 + 0x7e8) = 0;
            arg0[0x7F6] = 4;
            func_8411FEE8(0);
        }
    } else {
        if (ModelAnim_IsFinished(arg0) != 0) func_84112158(arg0, 0xFB);
        if (arg0[0x61A] == *(s16 *)((u8 *)arg0 + 0x7e8)) {
            func_841206D0(arg0);
            *(s16 *)((u8 *)arg0 + 0x7e8) = 0;
            arg0[0x7F6] = 4;
            func_8411FEE8(0);
        }
    }
}

extern void BattleAnim_SetAnimationAndFrame(u8 *, s32, s32, s32);
void func_84116808(u8 *arg0) {
    switch (((ActivePokemon *)arg0)->unk_7F6) {
        case 1:
            arg0[0x618] = D_84193DD0[8];
            ((ActivePokemon *)arg0)->unk_7EA = 0;
            arg0[0x7F6] = 2;
            break;
        case 2:
            func_84116604(arg0);
            break;
        case 3:
            func_841166C4(arg0);
            break;
        case 4:
            BattleAnim_SetAnimationAndFrame(arg0, ((ActivePokemon *)arg0)->unk_616, ((ActivePokemon *)arg0)->unk_617, arg0[0x61A]);
            break;
    }
}

void func_841168A0(u8 *arg0) {
    s32 sp1C;

    if ((((ActivePokemon *)arg0)->unk_7EC & 1) == 0) {
        sp1C = ((ActivePokemon *)arg0)->unk_618 - 1;
        *(u16 *)(D_841911E0 + 0x98) =
            *(u16 *)((u8 *)&D_84183BDC +
                ((Math_NextLcg() % 6) * 2));
        ((ActivePokemon *)arg0)->unk_61F = 0xFF;
        BattleAnim_ApplyAnimationRecord(arg0, sp1C);
    }
}

void BattleAnim_Dispatch_113(u8 *arg0) {
    (*(s16 *)((u8 *)(arg0) + (0x7E8))) = 0;
    (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 5;
    (*(s8 *)((u8 *)(arg0) + (0x618))) = 1;
    func_841136E8(arg0);
    func_84111C44();
    func_841134A0(arg0);
    (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
}

extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84111D64(u8 *, s32);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_114(u8 *arg0) {
    if (func_84113430((s32)arg0) != 0) {
        func_84112EAC(arg0);
        *(u8 *)(arg0 + 0x7F6) = 0;
        func_841168A0(arg0);
        func_841126C8((s32)arg0);
        func_84111348((s32)arg0, 0);
        func_84111E50(arg0, ((ActivePokemon *)arg0)->unk_617);
        func_84111D64(arg0, ((ActivePokemon *)arg0)->unk_616);
        func_84111E80(arg0, 0);
        func_84111DB4(arg0, ((ActivePokemon *)arg0)->unk_61B);
        ((ActivePokemon *)arg0)->unk_7E8 = ((ActivePokemon *)arg0)->unk_61B;
        func_8411FEE8(0x258);
        func_84112564((s32)arg0);
        *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
    }
}

extern void func_8411FEE8(s32);
extern void func_841206D0(u8 *);
void func_84116A3C(u8 *arg0) {
    if (arg0[0x61A] == 0) {
        if (ModelAnim_IsFinished((void *)arg0)) {
            func_8411FEE8(0);
            func_841206D0(arg0);
            *(s16 *)((u8 *)arg0 + 0x7e8) = 0;
            arg0[0x7F6] = 1;
        }
    } else if (arg0[0x61A] == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        func_841206D0(arg0);
        *(s16 *)((u8 *)arg0 + 0x7e8) = 0;
        arg0[0x7F6] = 1;
        func_8411FEE8(0);
    }
}

s32 func_841133EC(s32 arg0);
s32 func_841133EC(s32);

void func_84116AC4(void *arg0)
{
  if ((func_841133EC(arg0) == 0) && ((*((s8 *) (((u8 *) arg0) + 0x7F6))) == 0))
  {
    if ((*((u8 *) (((u8 *) arg0) + 0x619))) == (*((s16 *) (((u8 *) arg0) + 0x7E8))))
    {
      func_84108728(*((u8 *) (((u8 *) arg0) - -0x618)), arg0, func_8411E164(arg0));
      Audio_PlayMoveSound(0x12C, *((s16 *) (((u8 *) arg0) + 0x658)), 0);
    }
    func_84116A3C(arg0);
  }
}

extern s32 func_8411E164();
extern s32 func_8411E164();
extern s32 func_8411E164(s32 arg0);
extern s32 func_8411E164();
extern s32 func_8411E164(s32 arg0);
extern s32 func_8411E164(s32 arg0);
extern void Audio_PlayMoveSound(int, s16, s32, ...);
extern void func_84108728(u8, void *, s32);
extern s32 func_8411E164();
extern void func_84108728(u8, void *, s32);
extern s32 func_8411E164();
extern s32 func_8411E164(s32 arg0);

extern void func_8411FEE8(s32);
void func_84116B40(u8 *arg0, s16 arg1) {
    arg0[0x61A] = arg1;
    if (D_84193DD0[9] & 0x10) {
        if (arg0[0x61A] - arg0[0x620] < 40) {
            arg0[0x61A] += 40 - (arg0[0x61A] - arg0[0x620]);
        }
    }
    if (((ActivePokemon *)arg0)->unk_619 <= 0) {
        ((ActivePokemon *)arg0)->unk_7E8 = ((ActivePokemon *)arg0)->unk_619 - 1;
    }
    func_8411FEE8(0x258);
    D_841911F8 = 0;
}

void BattleAnim_ConfigureAnimationCamera(u8 *arg0) {
    if (*(u16 *)((u8 *)arg0 + 0x7ec) & 1) return;
    arg0[1561] = (arg0[1560] * 20 + (*(u8 **)((u8 *)arg0 + 0x2d4)))[-13];
    arg0[1562] = (arg0[1560] * 20 + (*(u8 **)((u8 *)arg0 + 0x2d4)))[-10];
    arg0[1568] = (arg0[1560] * 20 + (*(u8 **)((u8 *)arg0 + 0x2d4)))[-12];
    arg0[1564] = (*(u8 **)((u8 *)arg0 + 0x2d4))[5082];
    arg0[1565] = (*(u8 **)((u8 *)arg0 + 0x2d4))[5083];
    *(s16 *)((u8 *)arg0 + 0x628) = (arg0[1560] * 20 + (*(u8 **)((u8 *)arg0 + 0x2d4)))[-4];
    *(s16 *)((u8 *)arg0 + 0x62a) = (arg0[1560] * 20 + (*(u8 **)((u8 *)arg0 + 0x2d4)))[-3];
    *(s16 *)((u8 *)arg0 + 0x62c) = (arg0[1560] * 20 + (*(u8 **)((u8 *)arg0 + 0x2d4)))[-2];
    arg0[1633] = (arg0[1560] * 20 + (*(u8 **)((u8 *)arg0 + 0x2d4)))[-1];
    if (arg0[1560] == 23 || arg0[1560] == 34) arg0[1567] = 15;
    else if (arg0[1560] == 205) arg0[1567] = 18;
    else if (func_8411DC80(arg0[1560], D_84183A0C, 10) != 0) arg0[1567] = 16;
    else if (arg0[1560] == 18 || arg0[1560] == 46) arg0[1567] = 21;
    else arg0[1567] = 255;
    switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
    case 16: case 20: case 75: BattleAnim_SelectCameraPreset(D_841911E0, 40); break;
    case 17: ((BattleCameraController *)D_841911E0)->unk_98 = D_84183BDC[Math_NextLcg() % 6]; break;
    case 13: BattleAnim_SelectCameraPreset(D_841911E0, *(u16 *)(D_841849BA + arg0[1560] * 8)); break;
    case 15: BattleAnim_SelectCameraPreset(D_841911E0, *(u16 *)(D_841849BA + arg0[1560] * 8)); break;
    case 21: ((BattleCameraController *)D_841911E0)->unk_98 = 3; break;
    case 14: case 59: BattleAnim_SelectCameraPreset(D_841911E0, *(u16 *)(D_841849BA + arg0[1560] * 8)); break;
    case 18: ((BattleCameraController *)D_841911E0)->unk_98 = 3; break;
    case 11: BattleAnim_SelectCameraPreset(D_841911E0, *(u16 *)(D_841849BA + arg0[1560] * 8)); break;
    case 12: BattleAnim_SelectCameraPreset(D_841911E0, *(u16 *)(D_841849BA + arg0[1560] * 8)); break;
    case 19: ((BattleCameraController *)D_841911E0)->unk_98 = 22; break;
    default: BattleAnim_SelectCameraPreset(D_841911E0, *(u16 *)(D_841849BA + arg0[1560] * 8)); break;
    }
}

extern void func_84116B40(u8 *, s16);
extern void func_84112158(s32 arg0, s32 arg1);
void func_84116EB4(u8 *arg0) {
    s16 height;
    s32 timer;
    if (((ActivePokemon *)arg0)->unk_619 <= 0)
        timer = ((ActivePokemon *)arg0)->unk_619 - 1;
    func_84112158(arg0, 0xFE);
    height = *(s16 *)(*(u8 **)(arg0 + 0x44) + 0xA);
    if (timer < 0)
        func_841120AC(arg0, 0xFB, -timer);
    else
        func_841120AC(arg0, 0xFB, ((ActivePokemon *)arg0)->unk_7E8);
    if (height < 0x50)
        height = 0x50;
    if ((D_84193DD0[9] & 7) == 2 || (D_84193DD0[9] & 7) == 5)
        height = (s16)0x3C;
    func_84116B40(arg0, height);
}

void BattleAnim_BeginMoveAnimation(u8 *arg0) {
    func_8411FEE8(300);
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 16 || ((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 20 || ((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 75) {
        arg0[1560] = 1;
    } else {
        arg0[1560] = D_84193DD0[8];
    }
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 != 18 && ((unk_D_84193DD0 *)D_84193DD0)->unk_04 != 19 && ((unk_D_84193DD0 *)D_84193DD0)->unk_04 != 17) {
        if (D_84193DD0[8] == 18 || D_84193DD0[8] == 46) {
            func_84108A10(arg0);
        }
    }
    func_84111C6C();
    if (((ActivePokemon *)arg0)->unk_7EC & 1) {
        func_841134A0(arg0);
    } else {
        func_841134D8(arg0);
    }
    if (func_8411DC80(arg0[1560], D_841839E0, 10) != 0) {
        arg0[2] |= 2;
    }
    *(s32 *)(arg0 + D_841911F4 * 4 + 1480) = D_84183D50;
}

extern void func_84116BC0(u8 *);
extern void Audio_PlayMoveSound(int, s16, s32, ...);
extern void Announcer_HandleMoveEvent(s32, u8, s16, s32);
extern void func_841087B8(s32 arg0, s32 arg1, s32 arg2);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84112158(s32 arg0, s32 arg1);
extern void func_84112E40(s32 arg0);
extern void func_84116B40(u8 *arg0, s16 arg1);
extern s32 func_8411E164();
void BattleAnim_InitializeCategoryAction(u8 *arg0) {
    s16 duration;
    if (func_84113430((s32)arg0) == 0) return;
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 != 16 && ((unk_D_84193DD0 *)D_84193DD0)->unk_04 != 20 && ((unk_D_84193DD0 *)D_84193DD0)->unk_04 != 75) func_84112E40((s32)arg0);
    func_84112158(func_8411E164((s32)arg0), 251);
    func_84116BC0(arg0);
    ((ActivePokemon *)arg0)->unk_7F6 = 0;
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
    case 17:
        func_84112158((s32)arg0, 251);
        func_841139D0(arg0);
        func_84116B40(arg0, 60);
        func_841087B8(arg0[1560], func_8411E164((s32)arg0), arg0);
        Audio_PlayMoveSound(arg0[1560], ((ActivePokemon *)arg0)->unk_658, 5);
        break;
    case 13: case 15: case 21:
        func_84112158((s32)arg0, 254);
        func_84112464(arg0);
        func_84116B40(arg0, 60);
        break;
    case 14: case 59:
        func_84112158((s32)arg0, 254);
        duration = *(u16 *)(*(u8 **)(arg0 + 68) + 10);
        if ((((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][1] & 4) != 0) func_841139D0(arg0);
        else func_84112158((s32)arg0, 251);
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 59) func_84116B40(arg0, 60);
        else func_84116B40(arg0, duration);
        break;
    case 18:
        func_84112464(arg0);
        func_84116B40(arg0, 60);
        func_841087B8(arg0[1560], func_8411E164((s32)arg0), arg0);
        Audio_PlayMoveSound(arg0[1560], ((ActivePokemon *)arg0)->unk_658, 5);
        break;
    case 12:
        func_84112158((s32)arg0, 254);
        duration = *(u16 *)(*(u8 **)(arg0 + 68) + 10);
        func_84112158((s32)arg0, 251);
        func_84116B40(arg0, duration);
        break;
    case 19:
        func_84112324(arg0);
        func_84116B40(arg0, 60);
        func_841087B8(arg0[1560], func_8411E164((s32)arg0), arg0);
        Audio_PlayMoveSound(arg0[1560], ((ActivePokemon *)arg0)->unk_658, 5);
        break;
    case 11:
        func_84112158((s32)arg0, 254);
        func_84112158((s32)arg0, 251);
        func_84112324(arg0);
        func_84116B40(arg0, 60);
        break;
    case 10:
        if ((((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][1] & 2) != 0) {
            func_841139D0(arg0);
            func_84116B40(arg0, 60);
        } else if ((((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][1] & 4) != 0) {
            func_841139D0(arg0);
            func_84116B40(arg0, 60);
        } else func_84116EB4(arg0);
        break;
    case 75:
    default:
        func_84116EB4(arg0);
        func_84116B40(arg0, 70);
        break;
    }
    func_841126C8((s32)arg0);
    if (((BattleCameraController *)D_841911E0)->unk_98 != 33) func_84111348((s32)arg0, 1);
    if (Move_GetEffect(D_84193DD0[8]) == 77 || Move_GetEffect(D_84193DD0[8]) == 29 || D_84193DD0[8] == 251 || D_84193DD0[8] == 167) {
        if (D_84193DD0[11] != D_84193DD0[10]) {
            if (D_84193DD0[11] != D_84193DD0[10]) arg0[1562] = 40;
        }
    }
    if (arg0[1560] == 217 || arg0[1560] == 168) {
        if ((D_84193DD0[9] & 64) != 0 || (D_84193DD0[9] & 32) != 0) Announcer_HandleMoveEvent((u8)func_8411E1F8((s32)arg0), arg0[1560], ((ActivePokemon *)arg0)->displayObject.modelId, 11);
        else Announcer_HandleMoveEvent((u8)func_8411E1F8((s32)arg0), arg0[1560], ((ActivePokemon *)arg0)->displayObject.modelId, 1);
    } else if ((D_84193DD0[9] & 7) == 1) Announcer_HandleMoveEvent((u8)func_8411E1F8((s32)arg0), arg0[1560], ((ActivePokemon *)arg0)->displayObject.modelId, 2);
    else Announcer_HandleMoveEvent((u8)func_8411E1F8((s32)arg0), arg0[1560], ((ActivePokemon *)arg0)->displayObject.modelId, 1);
    *(s32 *)(arg0 + 1480 + D_841911F4 * 4) = D_84183D50;
    func_84113920(arg0);
}

void func_841175D4(s32 arg0) {
    extern f32 BattleHud_GetDisplayedHp(s32);
    s32 temp_v0;

    if ((BattleHud_GetDisplayedHp(func_8411E1F8(arg0) & 0xFF) == 0.0f) &&
        (D_841911F8 == 0)) {
        temp_v0 = *(s16 *)((u8 *)(u32)arg0 + 0x7E8) + 0x32;
        if (temp_v0 < (s32)*(u8 *)((u8 *)(u32)arg0 + 0x61A)) {
            *(u8 *)((u8 *)(u32)arg0 + 0x61A) = (u8)temp_v0;
        }
        D_841911F8 = 1;
    }
}

void func_84117648(u8 *arg0) {
    s32 state;
    func_841175D4((s32)arg0);
    state = ((ActivePokemon *)arg0)->unk_61A;
    if (state == 0xF) {
        if (((ActivePokemon *)arg0)->unk_7E8 == state) {
            func_84111BEC(arg0);
            ((ActivePokemon *)arg0)->unk_7E8 = 0x12C;
            arg0[0x7F6] = 1;
        }
    } else if (((ActivePokemon *)arg0)->unk_7E8 == state) {
        ((ActivePokemon *)arg0)->unk_7F4 &= 0xFFFE;
        ((ActivePokemon *)arg0)->unk_7F4 &= 0xFFFD;
        func_84111BEC(arg0);
        ((ActivePokemon *)arg0)->unk_7E8 = 0x12C;
        arg0[0x7F6] = 1;
    }
}

extern void func_8410890C(s32, s32);
void func_841176E0(void *arg0) {
    if (((*(s16 *)((u8 *)(arg0) + (0x7E8))) == (*(u8 *)((u8 *)(arg0) + (0x619)))) && ((*(u8 *)((u8 *)(D_84193DD0) + (9))) & 0x10)) {
        Audio_PlayBattleSfx(0x10, 0, 0);
        func_8410890C(0xFD, (s32) arg0);
    }
}

extern void func_84111348(s32 arg0, s32 arg1);
void BattleAnim_UpdateMoveFramesAndCamera(u8 *arg0) {
    if (arg0[1560] == 199) arg0[1562] = 120;
    if (arg0[1560] == 205) arg0[1562] = 90;
    if (arg0[1560] == 18) arg0[1562] = 50;
    if (arg0[1560] == 46) arg0[1562] = 50;
    if (arg0[1560] == 180) arg0[1562] = 120;
    if (arg0[1560] == 193) {
        arg0[1562] = 80;
        arg0[1561] = 0;
        if (((ActivePokemon *)arg0)->unk_7E8 % 12 == 0) {
            if (((ActivePokemon *)arg0)->unk_7E8 < 37) {
                ((BattleCameraController *)D_841911E0)->unk_98 = D_84183C6C[((ActivePokemon *)arg0)->unk_7E8 / 12];
                func_84111348((s32)arg0, 1);
            }
        }
    }
}

extern void func_8410B578(f32 arg0);
void func_84117880(u8 *arg0) {
    if ((s8)arg0[0x619] + 1 != *(s16 *)((u8 *)arg0 + 0x7e8)) return;
    if ((D_84193DD0[9] & 7) == 2) func_8410B578(10.0f);
    if ((D_84193DD0[9] & 7) == 0) func_8410B578(15.0f);
    if ((D_84193DD0[9] & 7) == 3) func_8410B578(20.0f);
    if ((D_84193DD0[9] & 7) == 4) func_8410B578(25.0f);
}

void func_84117948(s32 arg0) {
    s32 temp_v0;

    if ((*(u16 *)((u8 *)(D_84193DD0) + (4))) == 0xE) {
        func_84112158(arg0, 0xFE);
        return;
    }
    temp_v0 = (*(u8 *)((u8 *)(D_84193DD0) + (9))) & 7;
    if ((temp_v0 != 6) && ((*(u8 *)((u8 *)(arg0) + (0x618))) != 0xD4) && (temp_v0 != 2) && (temp_v0 != 5)) {
        func_84112158(arg0, 0xFE);
    }
}

void func_841179C4(u8 *arg0) {
    extern void func_84111D64(u8 *, s32);
    s32 temp_v0;

    temp_v0 = D_84193DD0[9] & 7;
    if ((temp_v0 != 6) && (temp_v0 != 2) && (temp_v0 != 5)) {
        func_84111D64(arg0,
            *(u8 *)((u8 *)(u32)*(u32 *)(arg0 + 0x2D4) + 0x13D8));
        func_84111DB4(arg0, 0);
    }
}

extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84120BB4(u8 *, s32);
void func_84117A24(u8 *arg0) {

    if (((*(s8 *)((u8 *)arg0 + 0x619) + 2) == *(s16 *)((u8 *)arg0 + 0x7e8)) &&
        (*(u8 *)((u8 *)arg0 + 0x618) == 0xC7)) {
        func_84120BB4(*(u8 **)D_841911E0, (s32)arg0);
        func_8410C934(*(u8 **)D_841911E0, (s32)arg0,
            ((BattleCameraController *)D_841911E0)->unk_98);
        func_84111348((s32)arg0, 0x19);
    }
}

extern void Audio_PlayMoveSound(int, s16, s32, ...);
void BattleAnim_DispatchActionFeedback(u8 *arg0) {
    s32 selection;
    selection = arg0[1560];
    if (arg0[1560] == 48) {
        if ((D_84193DD0[9] & 7) != 5) {
            Audio_PlayBattleSfx(8, 0, 0);
        }
        Audio_PlayMoveSound(arg0[1560], ((ActivePokemon *)arg0)->unk_658, 1);
    } else if (selection == 217 || selection == 168) {
        if ((D_84193DD0[9] & 0x40) != 0 || (D_84193DD0[9] & 0x20) != 0) {
            Audio_PlayMoveSound(arg0[1560], ((ActivePokemon *)arg0)->unk_658, 11);
        } else {
            Audio_PlayMoveSound(arg0[1560], ((ActivePokemon *)arg0)->unk_658, 1);
        }
    } else {
        Audio_PlayMoveSound(arg0[1560], ((ActivePokemon *)arg0)->unk_658, 1);
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 != 32 &&
            (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 & 7) == 0) {
            if ((D_84193DD0[9] & 7) == 3 || (D_84193DD0[9] & 7) == 4) Audio_PlayCry(((ActivePokemon *)arg0)->displayObject.modelId, 6);
            else Audio_PlayCry(((ActivePokemon *)arg0)->displayObject.modelId, 5);
        }
    }
}

void func_84117C18(void *arg0)
{
  u8 temp_v0;
  if ((*((u8 *) (((u8 *) arg0) + 0x618))) == 0xD9)
  {
    if (((*((s8 *) (((u8 *) arg0) + 0x619))) + 0x39) == (*((s16 *) (((u8 *) arg0) + 0x7E8))))
    {
      func_84112564((s32) arg0);
    }
  }
  else
    if ((*((u8 *) (((u8 *) arg0) + 0x618))) == 0xCD)
  {
    if (((*((s8 *) (((u8 *) arg0) + 0x619))) + 0x13) == (*((s16 *) (((u8 *) arg0) + 0x7E8))))
    {
      func_84112564((s32) arg0);
    }
  }
  else
    if ((*((s8 *) (((u8 *) arg0) + 0x619))) == (*((s16 *) (((u8 *) arg0) + 0x7E8))))
  {
    func_84112564((s32) arg0);
  }
}

s32 func_84117CAC(void *arg0) {
    if (((*(s8 *)((u8 *)(arg0) + (0x619))) == (*(s16 *)((u8 *)(arg0) + (0x7E8)))) && (((*(u8 *)((u8 *)(D_84193DD0) + (9))) & 7) != 6)) {
        return 1;
    }
    return 0;
}

extern void func_841087B8(s32 arg0, s32 arg1, s32 arg2);
extern void func_84112580(s32 arg0);
extern void func_84117C18(void *arg0);
extern s32 func_8411DC80(u16, s32 *, s32);
extern s32 func_8411E164();
extern void func_8411FEE8(s32);
extern void func_841206D0(u8 *);
extern void func_84123F60(u8 *, s32);
void func_84117CEC(u8 *arg0) {
    BattleAnim_UpdateMoveFramesAndCamera(arg0);
    func_841139D0(arg0);
    if (func_84117CAC(arg0)) {
        if (func_8411DC80(arg0[0x618], D_84183A0C, 10) == 0) {
            func_841087B8(arg0[0x618], func_8411E164((s32)arg0), (s32)arg0);
        }
        func_84123F60(arg0, arg0[0x61F]);
        BattleAnim_DispatchActionFeedback(arg0);
    }
    func_84117880(arg0);
    func_84117C18(arg0);
    func_84117A24(arg0);
    if (*(s8 *)((u8 *)arg0 + 0x619) + 10 == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        func_84112580((s32)arg0);
    }
    if (arg0[0x61A] == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        func_841206D0(arg0);
        func_8411FEE8(0);
    }
}

extern void func_841087B8(s32 arg0, s32 arg1, s32 arg2);
extern void func_84112158(s32 arg0, s32 arg1);
extern void func_84112580(s32 arg0);
extern void func_84117C18(void *arg0);
extern s32 func_8411E164();
extern void func_8411FEE8(s32);
extern void func_841206D0(u8 *);
void func_84117DC4(u8 *arg0) {
    BattleAnim_UpdateMoveFramesAndCamera(arg0);
    if (ModelAnim_IsFinished((void *)arg0)) {
        func_84112158((s32)arg0, 0x106);
    }
    if (func_84117CAC(arg0)) {
        func_841087B8(arg0[0x618], func_8411E164((s32)arg0), (s32)arg0);
        func_84123F60(arg0, arg0[0x61F]);
        BattleAnim_DispatchActionFeedback(arg0);
    }
    func_84117880(arg0);
    func_84117C18(arg0);
    func_84117A24(arg0);
    if (*(s8 *)((u8 *)arg0 + 0x619) + 10 == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        func_84112580((s32)arg0);
    }
    if (arg0[0x61A] == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        func_841206D0(arg0);
        func_8411FEE8(0);
    }
}

extern void func_841087B8(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_84111C8C(u8 *);
extern void func_84111D64(u8 *arg0, s32 arg1);
extern void func_84112218(u8 *, s32, s32);
extern void func_84112580(s32 arg0);
extern void func_84117C18(void *arg0);
extern s32 func_8411E164();
extern void func_84124104(u8 *, s32);
void BattleAnim_UpdateTimedMoveEvents(u8 *arg0) {
    BattleAnim_UpdateMoveFramesAndCamera(arg0);
    if (*(s16 *)((u8 *)arg0 + 0x7e8) == 0) {
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 11) {
            if (func_84111C8C(arg0) != 0) {
                if (*(s16 *)((u8 *)arg0 + 0x1a) == 252) {
                    if ((D_84193DD0[9] & 7) != 2) func_841179C4(arg0);
                } else {
                    if ((D_84193DD0[9] & 7) != 2) func_8411200C(arg0);
                }
            } else {
                func_84112324(arg0);
                func_841179C4(arg0);
            }
        } else {
            func_84117948((s32)arg0);
        }
    }
    func_841176E0(arg0);
    if (func_84117CAC(arg0) != 0) {
        func_841087B8(arg0[1560], func_8411E164((s32)arg0), (s32)arg0);
        func_84123F60(arg0, arg0[1567]);
        switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
        case 16: Audio_PlayBattleSfx(17, 0, 0); break;
        case 20: Audio_PlayBattleSfx(18, 0, 0); break;
        default: BattleAnim_DispatchActionFeedback(arg0); break;
        }
    }
    func_84117C18(arg0);
    func_84117A24(arg0);
    func_84117880(arg0);
    if (*(s16 *)((u8 *)arg0 + 0x7e8) >= *(s8 *)((u8 *)arg0 + 0x619) + 20 && arg0[1560] == 205) {
        if (*(s16 *)((u8 *)arg0 + 0x658) == 16 || *(s16 *)((u8 *)arg0 + 0x658) == 17 || *(s16 *)((u8 *)arg0 + 0x658) == 18) {
            func_84112218(arg0, 254, 1);
        } else if (*(s16 *)((u8 *)arg0 + 0x1a) == 101) {
            func_84111D64(arg0, 8);
        } else {
            func_84112218(arg0, 251, 1);
        }
    }
    if (*(s16 *)((u8 *)arg0 + 0x7e8) >= *(s8 *)((u8 *)arg0 + 0x619)) {
        func_84124104(arg0, arg0[1567]);
    }
    if (*(s8 *)((u8 *)arg0 + 0x619) + 10 == *(s16 *)((u8 *)arg0 + 0x7e8)) func_84112580((s32)arg0);
    if (ModelAnim_IsFinished(arg0) != 0) {
        func_84111D64(arg0, (*(u8 **)((u8 *)arg0 + 0x2d4))[5020]);
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 11) func_84112324(arg0);
    }
    func_84117648(arg0);
}

extern void func_841087B8(s32 arg0, s32 arg1, s32 arg2);
extern void func_8410890C(s32, s32);
extern void func_84108E00(u8 *, s32);
extern void func_84112158(s32 arg0, s32 arg1);
extern s32 func_8411DC80(u16, s32 *, s32);
extern s32 func_8411E164(s32 arg0);
void func_84118138(u8 *arg0) {
    BattleAnim_UpdateMoveFramesAndCamera(arg0);
    if (*(s16 *)((u8 *)arg0 + 0x7e8) == 0) {
        func_84112158((s32)arg0, 0xFE);
    }
    if (func_84117CAC(arg0) != 0) {
        func_841087B8(arg0[0x618], func_8411E164((s32)arg0), (s32)arg0);
        BattleAnim_DispatchActionFeedback(arg0);
        Audio_PlayBattleSfx(9, 0, 0);
        *(u16 *)((u8 *)arg0 + 0x7f4) |= 0x20;
    }
    func_84117880(arg0);
    func_84117C18(arg0);
    func_841176E0(arg0);
    if (*(s8 *)((u8 *)arg0 + 0x619) + 10 == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        func_84112580((s32)arg0);
    }
    if (func_8411DC80(*(u16 *)(arg0 + 0x1A), D_84183A50, 10)) {
        if ((*(s32 *)(arg0 + 0x48) >> 16) == 0) func_84112464(arg0);
    } else if ((*(s32 *)(arg0 + 0x48) >> 16) == 6) func_84112464(arg0);
    if (*(s16 *)((u8 *)arg0 + 0x7e8) == 8) func_8410890C(0xFE, (s32)arg0);
    if (*(s16 *)((u8 *)arg0 + 0x7e8) == 9) {
        s32 i = func_8411E1F8((s32)arg0);
        if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[i].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) ||
            ((i = func_8411E1F8((s32)arg0)), (((unk_D_84193DD0 *)D_84193DD0)->unk_10[i].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND))) func_84108E00(arg0, 1);
    }
    func_841139D0(arg0);
    func_84117648(arg0);
}

extern void func_8410890C(s32, s32);
extern void func_84108E00(u8 *, s32);
extern void func_84112158(s32 arg0, s32 arg1);
extern s32 func_8411DC80(u16, s32 *, s32);
void func_841182E0(u8 *a) {
    s32 i;
    if (*(s16 *)(a + 0x7E8) == 0)
        func_84112158((s32)a, 0xFE);
    if (func_84117CAC(a)) {
        BattleAnim_DispatchActionFeedback(a);
        Audio_PlayBattleSfx(9, 0, 0);
        *(u16 *)(a + 0x7F4) |= 0x20;
    }
    func_84117C18(a);
    if (*(s8 *)(a + 0x619) + 10 == *(s16 *)(a + 0x7E8))
        func_84112580((s32)a);
    if (func_8411DC80(*(u16 *)(a + 0x1A), D_84183A50, 10)) {
        if ((*(s32 *)(a + 0x48) >> 16) == 0)
            func_84112464(a);
    } else if ((*(s32 *)(a + 0x48) >> 16) == 6)
        func_84112464(a);
    if (*(s16 *)(a + 0x7E8) == 8)
        func_8410890C(0xFE, (s32)a);
    if (*(s16 *)(a + 0x7E8) == 9) {
        i = func_8411E1F8((s32)a);
        if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[i].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) ||
            (i = func_8411E1F8((s32)a), (((unk_D_84193DD0 *)D_84193DD0)->unk_10[i].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND)))
            func_84108E00(a, 1);
    }
    func_841139D0(a);
    func_84117648(a);
}

extern void func_84124104(u8 *, s32);
extern void func_841087B8(s32 arg0, s32 arg1, s32 arg2);
extern void func_84112580(s32 arg0);
extern void func_84117C18(void *arg0);
extern s32 func_8411E164();
void func_8411845C(u8 *arg0) {
    BattleAnim_UpdateMoveFramesAndCamera(arg0);
    if (func_84117CAC(arg0)) {
        func_84117880(arg0);
        func_841087B8(arg0[0x618], func_8411E164((s32)arg0), (s32)arg0);
        BattleAnim_DispatchActionFeedback(arg0);
        if (arg0[0x618] != 0xCD) {
            func_84123F60(arg0, arg0[0x61F]);
        }
    }
    func_84117880(arg0);
    func_84117A24(arg0);
    func_84117C18(arg0);
    if ((arg0[0x618] != 0xCD) && (*(s16 *)((u8 *)arg0 + 0x7e8) >= *(s8 *)((u8 *)arg0 + 0x619))) {
        func_84124104(arg0, arg0[0x61F]);
    }
    if (*(s8 *)((u8 *)arg0 + 0x619) + 10 == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        func_84112580((s32)arg0);
    }
    func_841176E0(arg0);
    func_84117648(arg0);
}

extern void func_841087B8(s32, s32, s32);
extern void func_84108A10(u8 *);
extern void func_84111D64(u8 *, s32);
extern s32 func_8411E164(s32 arg0);
void func_8411854C(u8 *arg0) {
    if (func_84117CAC(arg0) != 0) {
        func_841087B8(arg0[0x618], func_8411E164((s32)arg0), (s32)arg0);
        BattleAnim_DispatchActionFeedback(arg0);
        *(u16 *)((u8 *)arg0 + 0x7f4) &= 0xFFFD;
        ModelAnim_ResumeEventTrack(arg0);
        arg0[2] |= 0x20;
        func_84108A10(arg0);
        *(u16 *)((u8 *)arg0 + 0x7f4) &= 0xFFDF;
    }
    func_84117880(arg0);
    func_84117C18(arg0);
    func_841176E0(arg0);
    if (ModelAnim_IsFinished(arg0) != 0) {
        func_84111D64(arg0, (*(u8 **)((u8 *)arg0 + 0x2d4))[0x139C]);
    }
    if (*(s8 *)((u8 *)arg0 + 0x619) + 10 == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        func_84112580((s32)arg0);
    }
    func_84117648(arg0);
}

extern void func_841087B8(s32 arg0, s32 arg1, s32 arg2);
extern void func_8410890C(s32, s32);
extern void func_84112158(s32 arg0, s32 arg1);
extern s32 func_8411E164(s32 arg0);
void func_8411862C(u8 *arg0) {
    BattleAnim_UpdateMoveFramesAndCamera(arg0);
    if (func_84117CAC(arg0) != 0) {
        func_841087B8(arg0[0x618], func_8411E164((s32)arg0), (s32)arg0);
        func_84112158((s32)arg0, 0x105);
        func_8410890C(0x100, (s32)arg0);
        Audio_PlayBattleSfx(0xC, *(s16 *)((u8 *)arg0 + 0x1a), 0);
        BattleAnim_DispatchActionFeedback(arg0);
        *(u16 *)((u8 *)arg0 + 0x7f4) |= 0x40;
    }
    func_84117880(arg0);
    func_84117C18(arg0);
    func_84112418(arg0);
    func_841176E0(arg0);
    if (*(s8 *)((u8 *)arg0 + 0x619) + 10 == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        func_84112580((s32)arg0);
    }
    func_84113920(arg0);
    func_84117648(arg0);
}

void func_84118704(u8 *arg0) {
    extern void func_84117648(u8 *);

    if (((ActivePokemon *)arg0)->unk_7E8 == 0) {
        func_84112564((s32)arg0);
        func_841139D0(arg0);
    }
    func_841139D0(arg0);
    func_84117648(arg0);
}


void func_84118754(u8 *arg0) {
    if ((*(s16 *)((u8 *)(arg0) + (0x7E8))) == 0) {
        func_84112564((s32) arg0);
        func_841139D0(arg0);
    }
    func_84117648(arg0);
}

void func_84118794(u8 *arg0) {
    if ((*(s16 *)((u8 *)(arg0) + (0x7E8))) == 0) {
        func_84112564((s32) arg0);
        func_841139D0(arg0);
    }
    func_84112418(arg0);
    func_84117648(arg0);
}

extern s32 func_841133EC(s32 arg0);
void BattleAnim_DispatchAnimationStart(u8 *arg0) {
    if (func_841133EC((s32)arg0) == 0 && ((ActivePokemon *)arg0)->unk_7F6 == 0) {
        switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
        case 17: func_84118704(arg0); break;
        case 13: func_8411845C(arg0); break;
        case 14: func_84118138(arg0); break;
        case 18: func_84118754(arg0); break;
        case 12: func_8411862C(arg0); break;
        case 19: func_84118794(arg0); break;
        case 15:
        case 21: func_8411854C(arg0); break;
        case 59: func_841182E0(arg0); break;
        case 10:
            if (((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][1] & 4) {
                func_84117CEC(arg0);
            } else if (((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][1] & 2) {
                func_84117DC4(arg0);
            } else {
                BattleAnim_UpdateTimedMoveEvents(arg0);
            }
            break;
        case 75:
        default: BattleAnim_UpdateTimedMoveEvents(arg0); break;
        }
    }
}

extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_064(s32 arg0) {
    extern void func_8410B104(void);
    func_8410B104();
    func_84111C44();
    func_8411FEE8(0x50);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    *(u8 *)((u8 *)arg0 + 0x7F6) = 1;
    *(s32 *)((u8 *)(arg0 + (D_841911F4 * 4)) + 0x5C8) = D_84183D50;
}

extern void func_84103694(s32, s16);
extern void func_84113560(s32 arg0);
extern void func_8411FEE8(s32);
void BattleAnim_DispatchCategoryRecord(u8 *arg0) {
    func_8411FEE8(80);
    if (((ActivePokemon *)arg0)->unk_7E8 < 2) return;
    ((ActivePokemon *)arg0)->unk_7F6 = 2;
    switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
        case 65: func_84113560(252); break;
        case 78: func_84113560(272); break;
        case 79: func_84113560(273); break;
        case 66: func_84113560(253); break;
        case 76: func_84113560(255); break;
        case 6: func_84113560(264); break;
        case 70: func_84113560(267); break;
        case 64: func_84113560(266); break;
        case 67: func_84113560(265); break;
        case 73: func_84113560(271); break;
        case 87: func_84113560(296); break;
        case 74: func_84113560(269); break;
        case 77: func_84113560(270); break;
        case 80: func_84113560(280); break;
        case 81: func_84113560(279); break;
        case 82: func_84113560(277); break;
        case 83: func_84113560(278); break;
        case 84: func_84113560(276); break;
        case 85: func_84113560(291); break;
        case 72: func_84113560(293); break;
        case 86: func_84113560(295); break;
        case 88: func_84113560(297); break;
        case 89: func_84103694((s32)D_84193DD8, 195); break;
    }
    *(s32 *)(arg0 + 1480 + D_841911F4 * 4) = D_84183D50;
}

extern void BattleAnim_SelectCameraPreset(u8 *arg0, u16 arg1);
extern void Announcer_HandleMoveEvent(s32, u8, s16, s32);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_8411FEE8(s32);
void BattleAnim_RefreshCategoryCamera(u8 *arg0) {
    s16 previous;
    u8 *camera;
    if (((ActivePokemon *)arg0)->unk_7F6 == 1) return;
    if (func_84113430((s32)arg0) == 0) return;
    func_84112EAC(arg0);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    func_8411FEE8(80);
    func_841126C8((s32)arg0);
    func_84111C1C();
    switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
    case 6:
    case 60:
    case 61:
    case 73:
    case 85:
    case 87:
    case 88:
    case 89:
        ((BattleCameraController *)D_841911E0)->unk_98 = 0;
        func_84113D38(arg0);
        break;
    case 79:
        if (D_84193DD0[8] == 174) Announcer_HandleMoveEvent((u8)func_8411E1F8((s32)arg0), D_84193DD0[8], ((ActivePokemon *)arg0)->displayObject.modelId, 1);
        /* fall through */
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 72:
    case 74:
    case 76:
    case 77:
    case 78:
    case 80:
    case 81:
    case 82:
    case 83:
    case 84:
    case 86:
        func_84113D38(arg0);
        camera = D_841911E0;
        previous = *(s16 *)(camera + 152);
        do {
            BattleAnim_SelectCameraPreset(camera, 40);
            camera = D_841911E0;
        } while (previous == *(s16 *)(camera + 152));
        break;
    case 71:
    case 75:
    default:
        break;
    }
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 == 32) func_84112464(arg0);
    else if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 & 7) != 0) func_84112324(arg0);
    func_84111348((s32)arg0, 0);
    *(s32 *)(arg0 + D_841911F4 * 4 + 1480) = D_84183D50;
}

extern void func_84124104(u8 *, s32);
extern void func_84123F60(u8 *, s32);
extern void func_84108728(u8, void *, s32);
extern void func_8410890C(s32, s32);
extern void func_84112564(s32 arg0);
extern void func_84112580(s32 arg0);
extern s32 func_841133EC(s32 arg0);
extern s32 func_8411E164();
extern void func_8411FEE8(s32);
extern void func_841206D0(u8 *);
void BattleAnim_UpdateCategoryActionTimeline(u8 *arg0) {
    if (((ActivePokemon *)arg0)->unk_7F6 == 1) return;
    if (func_841133EC((s32)arg0) != 0) return;
    if (((ActivePokemon *)arg0)->unk_7E8 == 2) {
        func_84112564((s32)arg0);
        func_84112580((s32)arg0);
        switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
        case 69:
            if ((((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][1] & 4) == 0) {
                func_8410890C(261, (s32)arg0);
                Audio_PlayBattleSfx(30, 0, 0);
                func_84123F60(arg0, 16);
            }
            break;
        case 72:
            func_8410890C(293, (s32)arg0);
            Audio_PlayBattleSfx(21, 0, 0);
            break;
        case 60:
        case 61:
        case 68:
            func_8410890C(257, (s32)arg0);
            Audio_PlayBattleSfx(11, 0, 0);
            break;
        case 62:
            func_8410890C(258, (s32)arg0);
            Audio_PlayBattleSfx(13, 0, 0);
            break;
        case 63:
            func_8410890C(259, (s32)arg0);
            Audio_PlayBattleSfx(14, 0, 0);
            break;
        case 65:
            Audio_PlayBattleSfx(15, 0, 0);
            func_8410890C(252, (s32)arg0);
            break;
        case 78:
            Audio_PlayBattleSfx(31, 0, 0);
            func_8410890C(272, (s32)arg0);
            break;
        case 66:
            Audio_PlayBattleSfx(16, 0, 0);
            func_8410890C(253, (s32)arg0);
            break;
        case 76:
            func_8410890C(255, (s32)arg0);
            Audio_PlayBattleSfx(34, 0, 0);
            break;
        case 6:
            func_8410890C(264, (s32)arg0);
            Audio_PlayBattleSfx(24, 0, 0);
            break;
        case 70:
            func_8410890C(267, (s32)arg0);
            Audio_PlayBattleSfx(22, 0, 0);
            break;
        case 64:
            func_8410890C(266, (s32)arg0);
            Audio_PlayBattleSfx(20, 0, 0);
            break;
        case 67:
            func_8410890C(265, (s32)arg0);
            Audio_PlayBattleSfx(19, 0, 0);
            break;
        case 73:
            Audio_PlayBattleSfx(25, 0, 0);
            func_8410890C(271, (s32)arg0);
            break;
        case 74:
            func_8410890C(269, (s32)arg0);
            Audio_PlayBattleSfx(29, 0, 0);
            break;
        case 87:
            Audio_PlayBattleSfx(46, 0, 0);
            func_8410890C(296, (s32)arg0);
            break;
        case 77:
            func_8410890C(270, (s32)arg0);
            Audio_PlayBattleSfx(29, 0, 0);
            break;
        case 79:
            Audio_PlayBattleSfx(15, 0, 0);
            func_8410890C(273, (s32)arg0);
            break;
        case 80:
            func_8410890C(280, (s32)arg0);
            Audio_PlayBattleSfx(35, 0, 0);
            break;
        case 81:
            func_8410890C(279, (s32)arg0);
            Audio_PlayBattleSfx(33, 0, 0);
            break;
        case 82:
            func_8410890C(277, (s32)arg0);
            Audio_PlayBattleSfx(33, 0, 0);
            break;
        case 83:
            func_8410890C(278, (s32)arg0);
            Audio_PlayBattleSfx(33, 0, 0);
            break;
        case 84:
            func_8410890C(276, (s32)arg0);
            Audio_PlayBattleSfx(33, 0, 0);
            break;
        case 85:
            func_8410890C(291, (s32)arg0);
            Audio_PlayBattleSfx(37, 0, 0);
            break;
        case 86:
            func_8410890C(269, (s32)arg0);
            Audio_PlayBattleSfx(295, 0, 0);
            break;
        case 88:
            func_8410890C(297, (s32)arg0);
            Audio_PlayBattleSfx(36, 0, 0);
            break;
        case 89:
            func_84108728(195, arg0, func_8411E164((s32)arg0));
            Audio_PlayBattleSfx(47, 0, 0);
            break;
        }
    }
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 69 && ((ActivePokemon *)arg0)->unk_7E8 >= 2) func_84124104(arg0, 16);
    func_84113D38(arg0);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 & 7) != 0) func_84112418(arg0);
    if (((ActivePokemon *)arg0)->unk_7E8 == 71) {
        func_84111C1C();
        ((ActivePokemon *)arg0)->unk_7F4 &= 0xFFFE;
        ((ActivePokemon *)arg0)->unk_7F4 &= 0xFFFD;
        func_841206D0(arg0);
        func_8411FEE8(0);
        *(s32 *)(arg0 + 1480 + D_841911F4 * 4) = D_84183D50;
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 69) Audio_StopBattleSfx(30, 0);
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 80) Audio_StopBattleSfx(35, 0);
    }
}

extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_197(s32 arg0) {
    func_84111C44();
    func_8411FEE8(0x50);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    *(u8 *)((u8 *)arg0 + 0x7F6) = 1;
    *(s32 *)((u8 *)(arg0 + (D_841911F4 * 4)) + 0x5C8) = D_84183D50;
}

extern void func_84103694(s32, s16);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84113560(s32 arg0);
extern void func_8411FEE8(s32);
void BattleAnim_DispatchDelayedCategory(u8 *arg0) {
    if (((ActivePokemon *)arg0)->unk_7E8 < 2) return;
    arg0[2038] = 2;
    func_8411FEE8(80);
    switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
    case 49: func_84113560(262); break;
    case 52: func_84113560(289); break;
    case 50: func_84113560(263); break;
    case 53: func_84113560(287); break;
    case 54: func_84113560(268); break;
    case 48: func_84103694((s32)D_84193DD8, 275); break;
    case 51: func_84113560(288); break;
    }
    switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
        func_84113D38((u8 *)D_84191208);
        func_84113D38((u8 *)D_8419120C);
        if (((BattleCameraController *)D_841911E0)->unk_98 != 33) {
            func_84111348((s32)arg0, 29);
        }
        break;
    }
    *(s32 *)(arg0 + D_841911F4 * 4 + 1480) = D_84183D50;
}

extern void func_84111348(s32 arg0, s32 arg1);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_199(u8 *arg0) {
    if (((ActivePokemon *)arg0)->unk_7F6 != 1) {
        if (func_84113430((s32)arg0) != 0) {
            ((ActivePokemon *)arg0)->unk_7E8 = 0;
            func_8411FEE8(0x64);
            if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 0x36) {
                func_84112EAC(arg0);
                func_84113D38(arg0);
                ((BattleCameraController *)D_841911E0)->unk_98 = 0;
                func_84111348((s32)arg0, 0);
                func_84123F60(arg0, 0x17);
            }
            *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
        }
    }
}

/* mkdraft:func_84119630 begin */
extern s32 func_841133EC(s32);
extern void func_84112564(s32);
extern void func_84112580(s32);
extern void func_8410890C(s32, s32);
extern void func_84124104(u8 *, s32);
extern void func_841206D0(u8 *);
extern void func_8411FEE8(s32);

void func_84119630(u8 *arg0) {
    if (((ActivePokemon *)arg0)->unk_7F6 == 1) {
        return;
    }
    if (func_841133EC((s32)arg0) != 0) {
        return;
    }
    if (((ActivePokemon *)arg0)->unk_7E8 == 2) {
        func_84112564((s32)arg0);
        func_84112580((s32)arg0);
        switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
            case 0x31:
                func_8410890C(0x106, (s32)arg0);
                Audio_PlayBattleSfx(0x1A, 0, 0);
                break;
            case 0x34:
                func_8410890C(0x121, (s32)arg0);
                Audio_PlayBattleSfx(0x1A, 0, 0);
                break;
            case 0x32:
                func_8410890C(0x107, (s32)arg0);
                Audio_PlayBattleSfx(0x1B, 0, 0);
                break;
            case 0x35:
                func_8410890C(0x11F, (s32)arg0);
                Audio_PlayBattleSfx(0x29, 0, 0);
                break;
            case 0x30:
                func_8410890C(0x113, (s32)arg0);
                Audio_PlayBattleSfx(0x1C, 0, 0);
                break;
            case 0x33:
                func_8410890C(0x120, (s32)arg0);
                Audio_PlayBattleSfx(0x2A, 0, 0);
                break;
            case 0x36:
                Audio_PlayBattleSfx(0x17, 0, 0);
                func_8410890C(0x10C, (s32)arg0);
                break;
        }
    }
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 0x36) {
        func_84124104(arg0, 0x17);
    }
    switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35:
            BattleAnim_Dispatch_002((u8 *)D_84191208);
            BattleAnim_Dispatch_002((u8 *)D_8419120C);
            break;
        case 0x36:
            BattleAnim_Dispatch_002(arg0);
            break;
    }
    if (((ActivePokemon *)arg0)->unk_7E8 == 0x33) {
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 0x36) {
            func_84111C1C();
        }
        ((ActivePokemon *)arg0)->unk_7F4 &= ~1;
        ((ActivePokemon *)arg0)->unk_7F4 &= ~2;
        func_841206D0(arg0);
        func_8411FEE8(0);
        switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
            case 0x31:
            case 0x34:
                Audio_StopBattleSfx(0x1A, 0);
                break;
            case 0x32:
            case 0x35:
                Audio_StopBattleSfx(0x1B, 0);
                break;
            case 0x30:
            case 0x33:
                Audio_StopBattleSfx(0x1C, 0);
                break;
        }
        *(s32 *)(arg0 + 0x5C8 + D_841911F4 * 4) = D_84183D50;
    }
}
/* mkdraft:func_84119630 end */

#ifdef CC_CHECK
#define CALL_FUNC_84111C8C(x) ((s32 (*)(u8 *))func_84111C8C)(x)
#else
#define CALL_FUNC_84111C8C(x) func_84111C8C(x)
#endif
void func_84119908(u8 *arg0) {
#ifndef CC_CHECK
    extern s32 func_84111C8C();
#endif
    struct {
        u8 *saved;
        s32 unused;
    } local;
    u8 *table;
    s32 index;

    table = *(u8 **)(arg0 + 0xC);
    local.saved = (*(u8 *(**)(s32, s32))(table + 0x2C))(0, 0);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    arg0[0x7F6] = 0;
    func_84111C44();
    func_841126C8((s32)arg0);
    func_8411FEE8(0x258);
    index = func_8411E1F8(arg0);

    if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) {
        func_841139D0(arg0);
        ((BattleCameraController *)D_841911E0)->unk_98 = 0;
        func_84111348((s32)arg0, 0);
        func_84108CE8(arg0);
        ((ActivePokemon *)arg0)->unk_7F4 &= ~1;
        ModelAnim_ResumeEventTrack(arg0);
        ((ActivePokemon *)arg0)->unk_7F4 &= ~0x40;
        arg0[0x7F6] = 4;
        func_84112564((s32)arg0);
        func_84112580((s32)arg0);
    } else {
        func_84111348((s32)arg0, 7);
        func_84112158((s32)arg0, 0xFB);
        if (CALL_FUNC_84111C8C(arg0)) {
            func_841120AC(arg0, 0x105, 0x14);
        } else {
            func_84111E50(arg0, ((u8 *)((ActivePokemon *)arg0)->unk_2D4)[0x152D]);
            if (*(s8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x152D) < 0 || local.saved[5] <= 0) {
                func_841120AC(arg0, 0x105, 0x14);
            } else {
                func_841120AC(arg0, 0xFB, *(u16 *)(*(u8 **)(arg0 + 0x58) + 0xA) + 0x36);
            }
        }
        func_84112324(arg0);
    }
    *(s32 *)(arg0 + 0x5C8 + D_841911F4 * 4) = D_84183D50;
}
#undef CALL_FUNC_84111C8C

extern void func_84111D64(u8 *arg0, s32 arg1);
extern void func_84112564(s32 arg0);
extern void func_84112580(s32 arg0);
extern s32 func_84111C8C(u8 *);
void BattleAnim_UpdateModelEventSequence(u8 *arg0) {
    switch (((ActivePokemon *)arg0)->unk_7F6) {
    case 0:
        if (((ActivePokemon *)arg0)->unk_7E8 == 20) {
            ((ActivePokemon *)arg0)->unk_7F4 &= ~1;
            ModelAnim_ResumeEventTrack(arg0);
            ((ActivePokemon *)arg0)->unk_7F4 &= ~0x40;
            func_84108CE8(arg0);
            if (func_84111C8C(arg0)) {
                func_84111D64(arg0, ((u8 *)((ActivePokemon *)arg0)->unk_2D4)[5420]);
                func_84111DB4(arg0, 0);
                arg0[2038] = 1;
            } else {
                func_84111E50(arg0, ((u8 *)((ActivePokemon *)arg0)->unk_2D4)[5421]);
                func_84111E80(arg0, 0);
                arg0[2038] = 1;
            }
        }
        break;
    case 1:
        if (func_84111C8C(arg0)) {
            if (ModelAnim_IsFinished(arg0)) {
                func_84111D64(arg0, ((u8 *)((ActivePokemon *)arg0)->unk_2D4)[5020]);
                func_84111DB4(arg0, 0);
                ((ActivePokemon *)arg0)->unk_7E8 = 0;
                arg0[2038] = 2;
                func_84112564((s32)arg0);
                func_84112580((s32)arg0);
            }
        } else {
            if (func_84111FA4(arg0)) {
                func_84111E50(arg0, ((u8 *)((ActivePokemon *)arg0)->unk_2D4)[5021]);
                func_84111E80(arg0, 0);
                ((ActivePokemon *)arg0)->unk_7E8 = 0;
                arg0[2038] = 2;
                func_84112564((s32)arg0);
                func_84112580((s32)arg0);
            }
        }
        break;
    case 2:
        if (((ActivePokemon *)arg0)->unk_7E8 == 30) {
            func_84111BEC(arg0);
            arg0[2038] = 3;
        }
        break;
    case 4:
        func_841139D0(arg0);
        if (((ActivePokemon *)arg0)->unk_7E8 == 60) {
            func_84111BEC(arg0);
            arg0[2038] = 5;
        }
        break;
    }
}

extern void func_8410B104();
void BattleAnim_Dispatch_120(s32 arg0) {
    func_8411FEE8(0x3E);
    func_84111C44();
    func_8410B104();
    (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
}

extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84112158(s32 arg0, s32 arg1);
extern void func_84112564(s32 arg0);
extern void func_84112580(s32 arg0);
extern void func_84112E40(s32 arg0);
extern void func_8411FEE8(s32);
void BattleAnim_InitializeCategorySequence(u8 *arg0) {
    if (func_84113430((s32)arg0) == 0) return;
    func_841126C8((s32)arg0);
    func_84112E40((s32)arg0);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    func_8411FEE8(62);
    arg0[1562] = 60;
    ((BattleCameraController *)D_841911E0)->unk_98 = 0;
    func_84111348((s32)arg0, 0);
    arg0[1567] = 255;
    switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
    case 44:
        arg0[2038] = 0;
        if (((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][1] & 4) {
            func_841139D0(arg0);
        } else {
            func_84112464(arg0);
        }
        break;
    case 2:
        arg0[2038] = 0;
        func_84112464(arg0);
        break;
    case 3:
    case 5:
        func_84113D38(arg0);
        break;
    case 4:
        func_84112324(arg0);
        break;
    case 7:
        func_84112158((s32)arg0, 251);
        if (((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][1] & 2) {
            ((BattleCameraController *)D_841911E0)->unk_98 = 37;
        } else {
            ((BattleCameraController *)D_841911E0)->unk_98 = 36;
        }
        arg0[1562] = 35;
        func_8411FEE8(37);
        func_84113D38(arg0);
        break;
    case 8:
        arg0[1562] = 35;
        ((BattleCameraController *)D_841911E0)->unk_98 = 36;
        func_84112324(arg0);
        func_8411FEE8(37);
        break;
    case 9:
        ((BattleCameraController *)D_841911E0)->unk_98 = 38;
        arg0[1562] = 35;
        func_84112464(arg0);
        func_8411FEE8(37);
        break;
    }
    func_84112564((s32)arg0);
    func_84112580((s32)arg0);
    *(s32 *)(arg0 + D_841911F4 * 4 + 1480) = D_84183D50;
}

/* mkdraft:func_84119F24 begin */
void func_84119F24(u8 *arg0) {
    s16 val;
    s32 index;

    if (func_841133EC((s32)arg0) != 0) {
        return;
    }
    switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
        case 0x2C:
            index = func_8411E1F8(arg0);
            if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) {
                func_841139D0(arg0);
                *(u16 *)((u8 *)arg0 + 0x7f4) &= ~2;
                func_84112290(arg0);
                func_84108CE8(arg0);
                *(u16 *)((u8 *)arg0 + 0x7f4) &= ~0x20;
            } else {
                switch (*(s8 *)((u8 *)arg0 + 0x7f6)) {
                    case 0:
                        if (*(s16 *)((u8 *)arg0 + 0x7e8) == 0x23) {
                            arg0[0x7F6] = 1;
                            *(u16 *)((u8 *)arg0 + 0x7f4) &= ~2;
                            ModelAnim_ResumeEventTrack(arg0);
                            arg0[2] |= 0x20;
                            func_84108CE8(arg0);
                            *(u16 *)((u8 *)arg0 + 0x7f4) &= ~0x20;
                        }
                        break;
                    case 1:
                        val = (*(s32 *)(arg0 + 0x48) >> 16) - 1;
                        if (val < 0) {
                            arg0[0x7F6] = 2;
                            func_84112158((s32)arg0, 0xFB);
                        }
                        func_84111E80(arg0, val);
                        func_84111DB4(arg0, val);
                        break;
                }
            }
            break;
        case 3:
        case 5:
            BattleAnim_Dispatch_002(arg0);
            break;
        case 7:
            if (*(s16 *)((u8 *)arg0 + 0x7e8) >= 0x23) {
                func_8411EF08((u8 *)func_8411E164(arg0));
            }
            BattleAnim_Dispatch_002(arg0);
            break;
        case 4:
        case 8:
            func_84112418(arg0);
            break;
    }
    if (arg0[0x61A] == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        func_84111BEC(arg0);
        *(u16 *)((u8 *)arg0 + 0x7f4) &= ~1;
        *(u16 *)((u8 *)arg0 + 0x7f4) &= ~2;
        *(s32 *)(arg0 + 0x5C8 + D_841911F4 * 4) = D_84183D50;
    }
}
/* mkdraft:func_84119F24 end */

extern void func_84112E40(s32);
void BattleAnim_Dispatch_141(s32 arg0) {
    func_8411FEE8(0x1F);
    func_84112E40(arg0);
    (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
}

extern void func_84111348(s32 arg0, s32 arg1);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_142(u8 *arg0) {
    s32 index;

    if (func_84113430((s32)arg0) != 0) {
        func_841126C8((s32)arg0);
        ((ActivePokemon *)arg0)->unk_7E8 = 0;
        func_8411FEE8(0x1F);
        index = func_8411E1F8((s32)arg0);
        if (((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02) & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0) {
            ((BattleCameraController *)D_841911E0)->unk_98 = 0x24;
        } else {
            ((BattleCameraController *)D_841911E0)->unk_98 = 0;
        }
        func_84111348((s32)arg0, 0);
        func_84113D38(arg0);
        *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
    }
}

extern void func_8410890C(s32, s32);
void BattleAnim_Dispatch_143(s32 arg0) {
    if (func_841133EC(arg0) != 0) return;

    BattleAnim_Dispatch_002((u8 *)arg0);
    if (*(s16 *)((u8 *)(u8 *)arg0 + 0x7E8) == 2) {
        func_84112564(arg0);
        func_8410890C(0x104, arg0);
        Audio_PlayBattleSfx(8, 0, 0);
    }
    if (*(s16 *)((u8 *)(u8 *)arg0 + 0x7E8) == 0x1E) {
        *(u16 *)((u8 *)(u8 *)arg0 + 0x7F4) &= 0xFFFE;
        *(u16 *)((u8 *)(u8 *)arg0 + 0x7F4) &= 0xFFFD;
        func_841206D0((u8 *)arg0);
        *(s16 *)((u8 *)(u8 *)arg0 + 0x7E8) = 0;
        *(s32 *)((u8 *)(u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
    }
}

void func_8411A310(u8 *arg0) {
    u8 *temp_v0;
    u8 *temp_v1;
    s32 temp_a3;
    temp_v0 = *(u8 **)(arg0 + 0xC);
    temp_v1 = ((u8 * (*)(s32, s32))*(void **)(temp_v0 + 0x2C))(0, 0);
    if (((ActivePokemon *)arg0)->unk_7E8 >= arg0[0x61A]) {
        func_84111E50(arg0, *(s8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x13C5));
        if (*(s8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x13C5) >= 0) {
            if (temp_v1[5] > 0) {
                temp_a3 = *(u16 *)(*(u8 **)(arg0 + 0x58) + 0xA) - 1;
                if (temp_a3 < arg0[0x61A]) {
                    func_84111E80(arg0, temp_a3);
                } else {
                    func_84111E80(arg0, arg0[0x61A]);
                }
            }
        }
    }
}

void func_8411A3D4(void *arg0) {
    extern u8 D_84183C74;
    void *temp_v1;

    if ((((ActivePokemon *)arg0)->unk_7EC & 1) == 0) {
        *(u16 *)(D_841911E0 + 0x98) =
            *(u16 *)((u8 *)&D_84183C74 +
                ((Math_NextLcg() % 3) * 2));
        temp_v1 = *(void **)((u8 *)arg0 + 0x2D4);
        *(u8 *)((u8 *)arg0 + 0x619) = *(u8 *)((u8 *)temp_v1 + 0x13CF);
        ((ActivePokemon *)arg0)->unk_61A = *(u8 *)((u8 *)temp_v1 + 0x13CE);
        ((ActivePokemon *)arg0)->unk_620 = *(u8 *)((u8 *)temp_v1 + 0x13CD);
    }
}

extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_036(u8 *arg0) {
    extern void func_84108A10(u8 *);

    func_8411FEE8(0x258);
    func_84111C44();
    func_84108A10(arg0);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    *(u8 *)(arg0 + 0x7F6) = 3;
    *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
}

extern void func_84113560(s32);
extern s32 func_8411DC80(u16, s32 *, s32);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_037(u8 *arg0) {
    if (((ActivePokemon *)arg0)->unk_7E8 >= 2) {
        *(u8 *)(arg0 + 0x7F6) = 5;
        func_8411FEE8(0x258);
        if (func_8411DC80(*(u16 *)(arg0 + 0x1A), (s32 *)&D_84183A5C, 0x32)) {
            func_84113560(0x11A);
            ((ActivePokemon *)arg0)->unk_7E8 = 0;
        } else {
            func_84113560(0x11A);
            ((ActivePokemon *)arg0)->unk_7E8 = 0;
        }
        *(s32 *)(arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
    }
}

extern void func_84108A10(u8 *);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84112158(s32 arg0, s32 arg1);
extern void func_84112564(s32 arg0);
extern void func_8411FEE8(s32);
void func_8411A544(u8 *arg0) {
    if (((ActivePokemon *)arg0)->unk_7F6 == 3) return;
    if (func_84113430((s32)arg0) == 0) return;
    func_841126C8((s32)arg0);
    *(s16 *)(arg0 + 0x7F4) = 0;
    func_84112290(arg0);
    func_84108A10(arg0);
    Audio_PlayCry(((ActivePokemon *)arg0)->unk_658, 1);
    func_8411A3D4(arg0);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    func_8411FEE8(0x258);
    if (((BattleCameraController *)D_841911E0)->unk_98 != 0x21) func_84111348((s32)arg0, 0xB);
    ((ActivePokemon *)arg0)->unk_7EA = 0;
    func_84112158((s32)arg0, 0xFD);
    *(u8 *)(arg0 + 0x7F6) = 0;
    func_84112564((s32)arg0);
    *(s32 *)(arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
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

s32 func_8411E244(u8 *, M2C_UNK);                   /* extern */

void func_8411A620(u8 *arg0) {
    if ((M2C_FIELD(arg0, s8 *, 0x7F6) != 3) && (func_841133EC((s32) arg0) == 0)) {
        if (M2C_FIELD(arg0, s8 *, 0x7F6) == 0) {
            if (M2C_FIELD(arg0, u8 *, 0x619) == M2C_FIELD(arg0, s16 *, 0x7E8)) {
                if (func_8411E244(arg0, 0x119) != 0xFF) {
                    func_8410890C(0x119, (s32) arg0);
                    Audio_PlayBattleSfx(7, (s32) M2C_FIELD(arg0, s16 *, 0x1A), 0);
                }
                func_84112580((s32) arg0);
            }
            if (M2C_FIELD(arg0, u8 *, 0x61A) == M2C_FIELD(arg0, s16 *, 0x7E8)) {
                Audio_PlayBattleSfx(6, 0, 0);
                func_8410890C(0x11A, (s32) arg0);
                func_8411FEE8(0);
                M2C_FIELD(arg0, s8 *, 0x7F6) = 2;
            }
        }
        if ((M2C_FIELD(arg0, u16 *, 0x7EC) & 1) && ((M2C_FIELD(arg0, u8 *, 0x61A) + 0x19) == M2C_FIELD(arg0, s16 *, 0x7E8))) {
            func_8411EE74(arg0);
        }
        func_8411A310(arg0);
    }
}

void BattleAnim_Dispatch_225(s32 arg0) {
    func_8411FEE8(0x50);
    (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
}

extern void func_8411EE74();
void BattleAnim_Dispatch_226(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = ((unk_D_84193DD0 *)D_84193DD0)->unk_06;
    if (temp_v0 == 0x4D) {
        func_84112580((s32) arg0);
        func_84112564((s32) arg0);
        temp_v0 = ((unk_D_84193DD0 *)D_84193DD0)->unk_06;
    }
    if (temp_v0 == 0x37) {
        func_8411EE74(arg0);
    }
    func_8411A310(arg0);
}

extern void func_8411FEE8(s32);
void BattleAnim_ResetPackedModelState(u8 *arg0) {
    s32 variant;
    struct {
        u16 format_input;
        u8 side;
    } model;
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    arg0[2038] = 0;
    func_8411FEE8(300);
    model.side = func_8411E1F8((s32)arg0);
    model.format_input = ((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][2];
    variant = Pokemon_IsShinyDvs(model.format_input);
    func_84112FD0(*(u8 **)(arg0 + 1472), ((ActivePokemon *)arg0)->unk_65C,
        *(Func80041FA0State *)(((u8 (*)[16])(D_84193DD0 + 16))[model.side] + 8), variant);
    *(s32 *)(arg0 + D_841911F4 * 4 + 1480) = D_84183D50;
}

extern void func_84111348(s32 arg0, s32 arg1);
void BattleAnim_Dispatch_023(u8 *arg0) {
    extern s32 SceneLoader_PollModelLoad(s32);
    extern void func_84112EDC(u8 *);

    if (SceneLoader_PollModelLoad(((ActivePokemon *)arg0)->unk_5C0) != 0) {
        func_84112EDC(arg0);
        ((ActivePokemon *)arg0)->unk_7E8 = 0;
        *(u8 *)(arg0 + 0x7F6) = 1;
        ((BattleCameraController *)D_841911E0)->unk_98 = 0;
        func_84111348((s32)arg0, 0);
        *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
    }
}

void BattleAnim_Dispatch_024(u8 *arg0) {
    if (((*(s8 *)((u8 *)(arg0) + (0x7F6))) != 0) && ((*(s16 *)((u8 *)(arg0) + (0x7E8))) == 4)) {
        func_841206D0(arg0);
        func_8411FEE8(0);
        (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
    }
}

extern void func_84108A10(u8 *);
extern void func_8411FEE8(s32);
void func_8411A964(u8 *arg0) {
    s32 first;
    s32 second;
    u8 saved;
    s32 result;

    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    *(u8 *)(arg0 + 0x7F6) = 0;
    func_8411FEE8(0x12C);
    first = func_8411E1F8((s32)arg0);
    ((ActivePokemon *)arg0)->unk_65C = *(u16 *)((u8 *)D_84193DD0 + (first << 4) + 0xC);
    func_84108A10(arg0);
    saved = (u8)func_8411E1F8((s32)arg0);
    second = func_8411E1F8((s32)arg0);
    result = Pokemon_IsShinyDvs(((unk_D_84193DD0 *)D_84193DD0)->unk_10[second].unk_04);
    func_84112FD0(*(u8 **)(arg0 + 0x5C0), ((ActivePokemon *)arg0)->unk_65C, *(Func80041FA0State *)((u8 *)D_84193DD0 + (saved << 4) + 0x18), result);
    func_841126C8((s32)arg0);
    *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
}

extern s32 SceneLoader_PollModelLoad(s32);
extern void func_8410890C(s32, s32);
void BattleAnim_Dispatch_163(u8 *arg0) {
    extern s32 SceneLoader_PollModelLoad(s32);
    extern void func_84112EDC(u8 *);
    extern void func_8410890C(s32, s32);
    s32 index;

    func_841139D0(func_8411E164(arg0));
    if (SceneLoader_PollModelLoad(((ActivePokemon *)arg0)->unk_5C0) != 0) {
        func_84112EDC(arg0);
        ((ActivePokemon *)arg0)->unk_7E8 = 0;
        *(u8 *)(arg0 + 0x7F6) = 1;
        index = func_8411E1F8((s32) arg0);
        if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_00 & 7) != 0) {
            func_8410890C(0x100, (s32) arg0);
        }
        *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
    }
}

extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_164(u8 *arg0) {
    if (((ActivePokemon *)arg0)->unk_7F6 != 0) {
        func_841139D0(func_8411E164((s32)arg0));
        if (((ActivePokemon *)arg0)->unk_7E8 == 4) {
            func_841206D0(arg0);
            func_8411FEE8(0);
            *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
        }
    }
}

extern void func_84113560(s32);
void BattleAnim_Dispatch_127(s32 arg0) {
    ((ActivePokemon *)arg0)->unk_618 = 1;
    func_84111C44();
    func_84113560(0x126);
    *(s32 *)((u8 *)(arg0 + (D_841911F4 * 4)) + 0x5C8) = D_84183D50;
}

extern void func_8410890C(s32, s32);
extern void func_84108A10(u8 *);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84111D64(u8 *, s32);
extern void func_84112564(s32);
extern void func_8411FEE8(s32);
void func_8411ABAC(u8 *arg0) {
    if (func_84113430((s32)arg0) == 0)
        return;
    func_841126C8((s32)arg0);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    func_8411FEE8(0x258);
    ((BattleCameraController *)D_841911E0)->unk_98 = *(u16 *)((u8 *)&D_84183C7C + ((Math_NextLcg() & 3) << 1));
    func_84111348((s32)arg0, 0x1B);
    Audio_PlayBattleSfx(6, 0, 0);
    switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
        case 0x20:
            ((BattleCameraController *)D_841911E0)->unk_98 = 0x11;
            func_84108A10(arg0);
            func_84112464(arg0);
            break;
        case 0x1E:
            func_84111D64(arg0, *(u8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x139C));
            break;
        case 0x1F:
            func_84108A10(arg0);
            func_84111D64(arg0, *(u8 *)((u8 *)((ActivePokemon *)arg0)->unk_2D4 + 0x139C));
            func_84112324(arg0);
            break;
        default:
            break;
    }
    func_84112564((s32)arg0);
    func_8410890C(0x126, (s32)arg0);
    *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
}

extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_129(s32 arg0) {
    if (func_841133EC(arg0) == 0) {
        if (((ActivePokemon *)arg0)->unk_7E8 == 0x46) {
            ((ActivePokemon *)arg0)->unk_7F4 = ((ActivePokemon *)arg0)->unk_7F4 & 0xFFFE;
            ((ActivePokemon *)arg0)->unk_7F4 = ((ActivePokemon *)arg0)->unk_7F4 & 0xFFFD;
            func_841206D0((u8 *)arg0);
            ((ActivePokemon *)arg0)->unk_7E8 = 0;
            func_8411FEE8(0);
            *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
        }
    }
}

void BattleAnim_Dispatch_101(u8 *arg0) {
    s8 temp_v0;

    temp_v0 = (*(s8 *)((u8 *)(arg0) + (0x7F6)));
    switch (temp_v0) {                              /* irregular */
    case 1:
        (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 2;
        return;
    case 2:
        func_84112158((s32) arg0, 0xFC);
        (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 3;
        return;
    case 3:
        if (ModelAnim_IsFinished(arg0) != 0) {
            func_841206D0(arg0);
            func_84112158((s32) arg0, 0xFB);
            func_8411FEE8(0);
        }
        return;
    }
}

void BattleAnim_Dispatch_099(u8 *arg0) {
    s32 first;
    s32 second;
    u8 saved;
    s32 result;
    first = func_8411E1F8((s32)arg0);
    ((ActivePokemon *)arg0)->unk_65C = *(u16 *)((u8 *)D_84193DD0 + (first << 4) + 0xC);
    saved = (u8)func_8411E1F8((s32)arg0);
    second = func_8411E1F8((s32)arg0);
    result = Pokemon_IsShinyDvs(((unk_D_84193DD0 *)D_84193DD0)->unk_10[second].unk_04);
    func_84112FD0(*(u8 **)(arg0 + 0x5C0), ((ActivePokemon *)arg0)->unk_65C,
                  *(Func80041FA0State *)((u8 *)D_84193DD0 + (saved << 4) + 0x18), result);
    *(u8 *)(arg0 + 0x7F6) = 3;
}

extern void Audio_PlayMoveSound(int, s16, s32, ...);
extern s32 SceneLoader_PollModelLoad(s32);
extern void func_84108728(u8, void *, s32);
extern void func_84111348(s32 arg0, s32 arg1);
extern s32 func_8411E164();
void func_8411AEA8(u8 *arg0) {
    u8 *entry;
    if (SceneLoader_PollModelLoad(*(s32 *)((u8 *)arg0 + 0x5c0))) {
        Audio_PlayMoveSound(arg0[0x618], *(s16 *)((u8 *)arg0 + 0x658), 0);
        func_84108728(arg0[0x618], arg0, func_8411E164((s32)arg0));
        func_841126C8((s32)arg0);
        func_84112EDC(arg0);
        entry = arg0[0x618] * 0x14 + *(u8 **)((u8 *)arg0 + 0x2d4);
        *(s16 *)((u8 *)arg0 + 0x628) = entry[-8];
        *(s16 *)((u8 *)arg0 + 0x62a) = entry[-7];
        *(s16 *)((u8 *)arg0 + 0x62c) = entry[-6];
        arg0[0x661] = entry[-5];
        *(s16 *)((u8 *)arg0 + 0x7e8) = 0;
        ((BattleCameraController *)D_841911E0)->unk_98 = 0;
        func_84111348((s32)arg0, 0);
        arg0[0x7F6] = 4;
    }
}

void func_8411AF6C(u8 *arg0) {
    u8 *entry;
    s32 index;
    if ((((ActivePokemon *)arg0)->unk_7EC & 1) == 0) {
        ((BattleCameraController *)D_841911E0)->unk_98 = 0;
        index = arg0[0x618] - 1;
        entry = (u8 *)((ActivePokemon *)arg0)->unk_2D4 + (index * 0x14);
        arg0[0x616] = entry[0];
        arg0[0x61F] = 0xFF;
        arg0[0x617] = entry[1];
        arg0[0x619] = entry[0xB];
        arg0[0x61A] = entry[0xA];
        arg0[0x61B] = entry[6];
        arg0[0x620] = entry[9];
        arg0[0x61C] = entry[2];
        arg0[0x61D] = entry[3];
        ((ActivePokemon *)arg0)->unk_628 = entry[0xC];
        ((ActivePokemon *)arg0)->unk_62A = entry[0xD];
        ((ActivePokemon *)arg0)->unk_62C = entry[0xE];
        arg0[0x661] = entry[0xF];
    }
}

void BattleAnim_Dispatch_092(u8 *arg0) {
    func_84111C44();
    (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 0;
    (*(u8 *)((u8 *)(arg0) + (0x618))) = (u8) (*(u8 *)((u8 *)(D_84193DD0) + (8)));
    func_841134A0(arg0);
    (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
}

extern void func_84111348(s32 arg0, s32 arg1);
extern void BattleAnim_SelectCameraPreset(u8 *, u16);
extern void func_84111D64(u8 *arg0, s32 arg1);
extern void func_8411FEE8(s32);
void func_8411B070(u8 *arg0) {
    if (func_84113430((s32)arg0)) {
        ((ActivePokemon *)arg0)->unk_7E8 = 0;
        func_8411AF6C(arg0);
        BattleAnim_SelectCameraPreset(D_841911E0, *(u16 *)(D_841849B6 + arg0[0x618] * 8));
        func_84111348((s32)arg0, 0);
        func_84111E50(arg0, ((ActivePokemon *)arg0)->unk_617);
        func_84111D64(arg0, ((ActivePokemon *)arg0)->unk_616);
        func_84111DB4(arg0, arg0[0x61B]);
        func_84111E80(arg0, arg0[0x61B]);
        if (arg0[0x61A] == 0) {
            ((ActivePokemon *)arg0)->unk_7E8 = arg0[0x61B] - 1;
            func_8411FEE8(500);
        } else {
            ((ActivePokemon *)arg0)->unk_7E8 = arg0[0x61B];
            func_8411FEE8(500);
        }
        arg0[0x7F6] = 1;
        *(s32 *)(arg0 + 0x5C8 + D_841911F4 * 4) = D_84183D50;
    }
}

extern void func_84111D64(u8 *, s32);
extern void func_84112564(s32);
void func_8411B160(u8 *arg0) {
    if (*(s8 *)((u8 *)arg0 + 0x619) == *(s16 *)((u8 *)arg0 + 0x7e8)) {
        arg0[0x7F6] = 2;
        if (((BattleCameraController *)D_841911E0)->unk_98 == 4)
            ((BattleCameraController *)D_841911E0)->unk_88 = 60.0f;
        func_84112564(arg0);
    }
    if (ModelAnim_IsFinished(arg0) != 0) {
        func_84111E50(arg0, (*(u8 **)((u8 *)arg0 + 0x2d4))[0x139D]);
        func_84111D64(arg0, (*(u8 **)((u8 *)arg0 + 0x2d4))[0x139C]);
    }
}

extern void func_8411AE08(u8 *);
extern void func_8411FEE8(s32);
extern void func_841206D0(u8 *);
void func_8411B1F4(u8 *arg0) {
    s8 status;
    status = ((ActivePokemon *)arg0)->unk_7F6;
    switch (status) {
    case 1:
        func_8411B160(arg0);
        break;
    case 2:
        func_8411AE08(arg0);
        break;
    case 3:
        func_8411AEA8(arg0);
        break;
    case 4:
        if (((ActivePokemon *)arg0)->unk_7E8 == 0x28) {
            func_841206D0(arg0);
            func_8411FEE8(0);
            *(u8 *)(arg0 + 0x7F6) = 5;
        }
        break;
    }
}

void BattleAnim_Dispatch_078(u8 *arg0)
{
  int new_var;
  new_var = 0xA4;
  *((s16 *) (((u8 *) arg0) + 0x7E8)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x7F6)) = 0;
  func_8411FEE8(0x64);
  *((s8 *) (((u8 *) arg0) + 0x618)) = new_var;
  func_84111C44();
  func_841134A0(arg0);
  *((s32 *) (((u8 *) (arg0 + (D_841911F4 * 4))) + 0x5C8)) = (s32) D_84183D50;
}

extern void BattleAnim_SelectCameraPreset(u8 *, u16);
extern void Announcer_HandleMoveEvent(s32, u8, s16, s32);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84112158(s32, s32);
void BattleAnim_Dispatch_079(u8 *arg0) {
    if (func_84113430((s32)arg0) == 0) {
        return;
    }
    func_841126C8((s32)arg0);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    func_84112158((s32)arg0, 0xFB);
    BattleAnim_SelectCameraPreset(D_841911E0,
        *(u16 *)((u8 *)D_841849B6 + (((ActivePokemon *)arg0)->unk_618 << 3)));
    func_84111348((s32)arg0, 0);
    ((ActivePokemon *)arg0)->unk_7F6 = 1;
    Announcer_HandleMoveEvent(func_8411E1F8((s32)arg0) & 0xFF,
        ((ActivePokemon *)arg0)->unk_618, ((ActivePokemon *)arg0)->displayObject.modelId, 0);
    *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
}

extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84112564(s32);
extern void func_8411EFE4(s32);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_080(u8 *arg0) {
    switch (((ActivePokemon *)arg0)->unk_7F6) {
    case 1:
        if (((ActivePokemon *)arg0)->unk_7E8 != 30) break;
        ((ActivePokemon *)arg0)->unk_7F6 = 2;
        func_84114600(arg0);
        break;
    case 2:
        ((ActivePokemon *)arg0)->unk_7E8 = 0;
        BattleAnim_LoadSpecialModel((s32)arg0);
        func_8411EFE4((s32)arg0);
        ((BattleCameraController *)D_841911E0)->unk_98 = 0;
        func_84111348((s32)arg0, 0);
        ((ActivePokemon *)arg0)->unk_7EA = 0;
        ((ActivePokemon *)arg0)->unk_7F6 = 3;
        func_84112564((s32)arg0);
        break;
    case 3:
        if (((ActivePokemon *)arg0)->unk_7E8 == 40) {
            func_8411FEE8(0);
            ((s32 *)(arg0 + 0x5C8))[D_841911F4] = D_84183D50;
        }
        break;
    }
}

extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_148(u8 *arg0) {
    extern void func_84108AF8(u8 *);

    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    *(u8 *)(arg0 + 0x7F6) = 0;
    func_8411FEE8(0x3E8);
    BattleAnim_LoadSpecialModel((s32)arg0);
    ((ActivePokemon *)arg0)->unk_618 = 0x90;
    func_84111C44();
    func_84108AF8(arg0);
    func_841134A0(arg0);
    *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
}

void BattleAnim_Dispatch_149(u8 *arg0) {
    func_841139D0(arg0);
    func_84113920(arg0);
    if (func_84113430((s32) arg0) != 0) {
        func_841126C8((s32) arg0);
        func_84112158((s32) arg0, 0xFB);
        (*(s16 *)((u8 *)(D_841911E0) + (0x98))) = 0;
        func_84111348((s32) arg0, 0);
        (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 1;
        (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
    }
}

extern void func_84108728(u8, void *, s32);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84112564(s32 arg0);
extern void func_84112580(s32 arg0);
extern void BattleAnim_RefreshSpeciesModel();
extern s32 func_8411E164();
extern void func_8411FEE8(s32);
void func_8411B5A8(u8 *arg0) {
    switch (((ActivePokemon *)arg0)->unk_7F6) {
    case 1:
        if (((ActivePokemon *)arg0)->unk_7E8 == 30) {
            arg0[0x7F6] = 2;
            func_84108728(0x90, arg0, func_8411E164((s32)arg0));
            Audio_PlayBattleSfx(0x2D, 0, 0);
        }
        break;
    case 2:
        ((ActivePokemon *)arg0)->unk_7E8 = 0;
        BattleAnim_RefreshSpeciesModel(arg0);
        ((BattleCameraController *)D_841911E0)->unk_98 = 0;
        func_84111348((s32)arg0, 0);
        ((ActivePokemon *)arg0)->unk_7EA = 0;
        arg0[0x7F6] = 3;
        func_84112564((s32)arg0);
        func_84112580((s32)arg0);
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8(arg0)].unk_00 == 0x20) {
            func_84112464(arg0);
        } else if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8(arg0)].unk_00 & 7) {
            func_84112324(arg0);
        }
        break;
    case 3:
        if (((ActivePokemon *)arg0)->unk_7E8 == 50) {
            func_8411FEE8(0);
            arg0[0x7F6] = 4;
        }
        break;
    }
    func_84113920(arg0);
}

void func_8411B710(u8 *arg0) {
    s32 index;
    if ((((ActivePokemon *)arg0)->unk_7EC & 1) == 0) {
        index = func_8411E1F8((s32)arg0);
        ((ActivePokemon *)arg0)->unk_65C = *(u16 *)((u8 *)(u32)D_84193DD0 + (index << 4) + 0xC);
    }
}

extern void func_8411FEE8(s32);
void func_8411B75C(u8 *arg0) {
    s32 reservation;
    u8 padding;
    u8 index;
    s32 value;
    func_8411B710((arg0[0x7F6] = 0, arg0));
    func_8411FEE8(0x12C);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    index = func_8411E1F8((s32)arg0);
    value = Pokemon_IsShinyDvs(*(u16 *)(((u8 (*)[0x10])D_84193DD0)[func_8411E1F8((s32)arg0)] + 0x14));
    func_84112FD0(*(u8 **)(arg0 + 0x5C0), ((ActivePokemon *)arg0)->unk_65C, *(Func80041FA0State *)(((u8 (*)[0x10])D_84193DD0)[index] + 0x18), value);
    *(s32 *)(arg0 + D_841911F4 * 4 + 0x5C8) = D_84183D50;
}

s32 SceneLoader_PollModelLoad(s32);
void BattleAnim_Dispatch_177(u8 *arg0) {
    if (SceneLoader_PollModelLoad((*(s32 *)((u8 *)(arg0) + (0x5C0)))) != 0) {
        func_841126C8((s32) arg0);
        func_841136E8(arg0);
        func_84112EDC(arg0);
        func_8411FEE8(0x384);
        (*(s16 *)((u8 *)(arg0) + (0x7EA))) = 0;
        (*(s16 *)((u8 *)(arg0) + (0x7E8))) = 0;
        (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 1;
        (*(s8 *)((u8 *)(arg0) + (0x1D))) = 0;
        func_8410890C(0x12C, (s32) arg0);
        (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
    }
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

void func_8411B898(u8 *arg0) {
    s8 temp_v0;
    u16 temp_v0_2;
    u16 temp_v0_3;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x7F6);
    switch (temp_v0) {                              /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        M2C_FIELD(arg0, s16 *, 0x7E8) = 0;
        M2C_FIELD(arg0, s8 *, 0x7F6) = 2;
        if (((BattleCameraController *)D_841911E0)->unk_98 != 0x21) {
            M2C_FIELD(arg0, s16 *, 0x7EA) = 0;
            ((BattleCameraController *)D_841911E0)->unk_98 = 0;
            func_84111348((s32) arg0, 0);
            return;
        }
        return;
    case 2:                                         /* switch 1 */
        if (M2C_FIELD(arg0, s16 *, 0x7E8) == 5) {
            temp_v0_2 = M2C_FIELD(D_84193DD0, u16 *, 4);
            switch (temp_v0_2) {                    /* switch 2; irregular */
            case 45:                                /* switch 2 */
                func_84112158((s32) arg0, 0xFB);
                break;
            case 46:                                /* switch 2 */
                func_84112464(arg0);
                break;
            case 47:                                /* switch 2 */
                func_84112324(arg0);
                break;
            }
            M2C_FIELD(arg0, s16 *, 0x7E8) = 0;
            M2C_FIELD(arg0, s8 *, 0x7F6) = 3;
            func_84112564((s32) arg0);
            return;
        }
        break;
    case 3:                                         /* switch 1 */
        temp_v0_3 = M2C_FIELD(D_84193DD0, u16 *, 4);
        switch (temp_v0_3) {                        /* switch 3; irregular */
        case 45:                                    /* switch 3 */
            if (M2C_FIELD(arg0, s16 *, 0x7E8) == 0x3C) {
                func_841206D0(arg0);
                func_8411FEE8(0);
                M2C_FIELD(arg0, s8 *, 0x7F6) = 6;
                return;
            }
            break;
        case 47:                                    /* switch 3 */
            if (M2C_FIELD(arg0, s16 *, 0x7E8) == 6) {
                func_8410890C(0x100, (s32) arg0);
            }
            func_84112418(arg0);
            if (M2C_FIELD(arg0, s16 *, 0x7E8) == 0x3C) {
                M2C_FIELD(arg0, u16 *, 0x7F4) = (u16) (M2C_FIELD(arg0, u16 *, 0x7F4) & 0xFFFE);
                func_841206D0(arg0);
                func_8411FEE8(0);
                M2C_FIELD(arg0, s8 *, 0x7F6) = 6;
                return;
            }
            break;
        case 46:                                    /* switch 3 */
            if (M2C_FIELD(arg0, s16 *, 0x7E8) == 6) {
                func_8410890C(0xFE, (s32) arg0);
            }
            if (M2C_FIELD(arg0, s16 *, 0x7E8) == 0x3C) {
                M2C_FIELD(arg0, u16 *, 0x7F4) = (u16) (M2C_FIELD(arg0, u16 *, 0x7F4) & 0xFFFD);
                func_841206D0(arg0);
                func_8411FEE8(0);
                M2C_FIELD(arg0, s8 *, 0x7F6) = 6;
            }
            break;
        }
        break;
    }
}

void func_8411BAB8(u8 *arg0) {
    s32 index;
    if ((((ActivePokemon *)arg0)->unk_7EC & 1) == 0) {
        index = func_8411E1F8((s32)arg0);
        ((ActivePokemon *)arg0)->unk_65C = *(u16 *)((u8 *)(u32)D_84193DD0 + (index << 4) + 0xC);
    }
}

extern void func_8411EE74(u8 *);
extern void func_84111248(void);
extern void func_8411FEE8(s32);
extern s32 func_8410C544(s32, s32, s16);
void BattleAnim_InitializePackedModelState(u8 *arg0) {
    extern u8 D_84183AA8[];
    s32 variant;
    struct {
        u16 format_input;
        u8 side;
    } model;
    func_84111C1C();
    func_841126C8((s32)arg0);
    func_8411EE74(arg0);
    arg0[2038] = 0;
    func_8411BAB8(arg0);
    func_8411FEE8(300);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    if (((BattleCameraController *)D_841911E0)->unk_98 != 33) {
        func_84111248();
        ((BattleCameraController *)D_841911E0)->unk_98 = *(u16 *)(D_84183AA8 + (Math_NextLcg() & 1) * 2);
        func_8410C544((s32)*(u8 **)D_841911E0, (s32)arg0, ((BattleCameraController *)D_841911E0)->unk_98);
    }
    model.side = func_8411E1F8((s32)arg0);
    model.format_input = ((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][2];
    variant = Pokemon_IsShinyDvs(model.format_input);
    func_84112FD0(*(u8 **)(arg0 + 1472), ((ActivePokemon *)arg0)->unk_65C,
        *(Func80041FA0State *)(((u8 (*)[16])(D_84193DD0 + 16))[model.side] + 8), variant);
    *(s32 *)(arg0 + D_841911F4 * 4 + 1480) = D_84183D50;
}

s32 SceneLoader_PollModelLoad(s32);
extern void func_84113560(s32);
void func_8411EE74(u8 *arg0);
void BattleAnim_Dispatch_086(u8 *arg0) {
    func_8411EE74(arg0);
    if (SceneLoader_PollModelLoad((*(s32 *)((u8 *)(arg0) + (0x5C0)))) != 0) {
        func_841126C8((s32) arg0);
        func_841136E8(arg0);
        func_84112EDC(arg0);
        func_8411FEE8(0x384);
        (*(s16 *)((u8 *)(arg0) + (0x7EA))) = 0;
        (*(s16 *)((u8 *)(arg0) + (0x7E8))) = 0;
        (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 1;
        func_841126C8((s32) arg0);
        (*(s8 *)((u8 *)(arg0) + (0x1D))) = 0;
        func_84113560(0x122);
        (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
        func_8411EE74(arg0);
    }
}

extern void func_8410C720(u8 *, u8 *, f32, f32, f32, s32);
extern void func_8410890C(s32, s32);
extern void func_8410B884(u8 *, void *, u8 *, s16);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84112158(s32 arg0, s32 arg1);
extern void func_84112564(s32 arg0);
extern void func_8411EE74();
extern void func_8411EF08(u8 *arg0);
extern void func_8411FEE8(s32);
extern void func_841206D0(u8 *);
void BattleAnim_UpdateCategoryCameraSequence(u8 *arg0) {
    s16 saved_camera;
    switch (((ActivePokemon *)arg0)->unk_7F6) {
    case 1:
        arg0[29] = 0;
        func_8411EE74(arg0);
        if (func_84113430((s32)arg0) != 0) {
            arg0[29] = 0;
            func_8411EF08(arg0);
            func_8410890C(290, (s32)arg0);
            Audio_PlayBattleSfx(5, 0, 0);
            ((ActivePokemon *)arg0)->unk_7E8 = 0;
            ((ActivePokemon *)arg0)->unk_7F6 = 2;
            ((BattleCameraController *)D_841911E0)->unk_44 = 0.0f;
            switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
            case 33: case 34: case 41: case 56:
                func_84112158((s32)arg0, 251);
                break;
            case 36: case 43: case 58:
                func_84112464(arg0);
                break;
            case 35: case 42: case 57:
                ModelAnim_ResumeEventTrack(arg0);
                func_84112324(arg0);
                break;
            }
        }
        break;
    case 2:
        saved_camera = ((BattleCameraController *)D_841911E0)->unk_98;
        if (((BattleCameraController *)D_841911E0)->unk_98 == 0) ((BattleCameraController *)D_841911E0)->unk_98 = 6;
        else ((BattleCameraController *)D_841911E0)->unk_98 = 0;
        if (((ActivePokemon *)arg0)->unk_7E8 == 1) {
            func_8410B884(*(u8 **)D_841911E0, arg0, D_841911E0, ((ActivePokemon *)arg0)->displayObject.unk_01E.y);
            ((BattleCameraController *)D_841911E0)->unk_3C = 0;
        }
        if (((ActivePokemon *)arg0)->unk_7E8 == 49) {
            if (Pokemon_IsShinyDvs(((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][2]) == 1) Audio_PlayBattleSfx(61, 0, 0);
            else Audio_PlayBattleSfx(60, 0, 0);
        }
        if (((ActivePokemon *)arg0)->unk_7E8 == 62) ((BattleCameraController *)D_841911E0)->unk_44 = 0.0f;
        if (((ActivePokemon *)arg0)->unk_7E8 < 62) func_8410C720(*(u8 **)D_841911E0, arg0, 50.0f, 70.0f, 0.0f, 0);
        else func_8410C720(*(u8 **)D_841911E0, arg0, 75.0f, 30.0f, 0.5f, 7281);
        ((BattleCameraController *)D_841911E0)->unk_98 = saved_camera;
        if (((ActivePokemon *)arg0)->unk_7E8 >= 97) {
            if (((BattleCameraController *)D_841911E0)->unk_98 != 33) {
                ((ActivePokemon *)arg0)->unk_7EA = 0;
                if (((BattleCameraController *)D_841911E0)->unk_98 == 0) ((BattleCameraController *)D_841911E0)->unk_98 = 6;
                else ((BattleCameraController *)D_841911E0)->unk_98 = 0;
                func_84111348((s32)arg0, 26);
            }
            ((ActivePokemon *)arg0)->unk_7F4 = 0;
            ((ActivePokemon *)arg0)->unk_7F6 = 3;
        }
        break;
    case 3:
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 33 || ((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 34 || ((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 41 || ((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 56) {
            func_84112158((s32)arg0, 252);
            Audio_PlayCry(((ActivePokemon *)arg0)->unk_658, 4);
        }
        ((ActivePokemon *)arg0)->unk_7E8 = 0;
        ((ActivePokemon *)arg0)->unk_7F6 = 4;
        func_84112564((s32)arg0);
        break;
    case 4:
        if (((ActivePokemon *)arg0)->unk_7E8 == 5) ((ActivePokemon *)arg0)->unk_7F6 = 5;
        break;
    case 5:
        switch (((unk_D_84193DD0 *)D_84193DD0)->unk_04) {
        case 33: case 34: case 41: case 56:
            if (ModelAnim_IsFinished(arg0)) {
                func_841206D0(arg0);
                func_8411FEE8(0);
                func_84112158((s32)arg0, 251);
                ((ActivePokemon *)arg0)->unk_7F6 = 6;
            }
            break;
        case 35: case 42: case 57:
            if (Pokemon_IsShinyDvs(((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][2]) == 1) {
                if (((ActivePokemon *)arg0)->unk_7E8 == 16) func_8410890C(256, (s32)arg0);
            } else {
                if (((ActivePokemon *)arg0)->unk_7E8 == 6) func_8410890C(256, (s32)arg0);
            }
            func_84112418(arg0);
            if (((ActivePokemon *)arg0)->unk_7E8 == 80) {
                ((ActivePokemon *)arg0)->unk_7F4 &= 0xFFFE;
                func_841206D0(arg0);
                func_8411FEE8(0);
                ((ActivePokemon *)arg0)->unk_7F6 = 6;
            }
            break;
        case 36: case 43: case 58:
            if (Pokemon_IsShinyDvs(((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][2]) == 1) {
                if (((ActivePokemon *)arg0)->unk_7E8 == 16) func_8410890C(254, (s32)arg0);
            } else {
                if (((ActivePokemon *)arg0)->unk_7E8 == 6) func_8410890C(254, (s32)arg0);
            }
            if (((ActivePokemon *)arg0)->unk_7E8 == 80) {
                ((ActivePokemon *)arg0)->unk_7F4 &= 0xFFFD;
                func_841206D0(arg0);
                func_8411FEE8(0);
                ((ActivePokemon *)arg0)->unk_7F6 = 6;
            }
            break;
        }
        break;
    }
}

extern void func_8410C720(u8 *, u8 *, f32, f32, f32, s32);

/* mkdraft:func_8411C1D4 begin */
extern void func_8410C720(u8 *, u8 *, f32, f32, f32, s32);


void func_8411C1D4(u8 *arg0, u8 *arg1, s32 arg2) {
    *(s16 *)(arg1 + 0x98) = 0;
    if (D_84191208->unk_7E8 == 1) {
        func_8410B884(*(u8 **)arg1, arg0, arg1, *(s16 *)(arg0 + 0x20));
    }
    if (D_84191208->unk_7E8 == arg2 - 0x23) {
        *(f32 *)(arg1 + 0x44) = 0.0f;
    }
    if (D_84191208->unk_7E8 < arg2 - 0x23) {
        func_8410C720(*(u8 **)arg1, arg0, 50.0f, 70.0f, 0.0f, 0);
    } else {
        func_8410C720(*(u8 **)arg1, arg0, 75.0f, 30.0f, 0.5f, 0x1C71);
    }
}
/* mkdraft:func_8411C1D4 end */

extern void func_841125A4(s32);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_169(s32 arg0) {
    func_841125A4(D_8419120C);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    *(u8 *)((u8 *)arg0 + 0x7F6) = 0;
    func_8411FEE8(0x320);
    *(s32 *)((u8 *)(arg0 + (D_841911F4 * 4)) + 0x5C8) = D_84183D50;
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

M2C_UNK func_8410C544(s32, s32, s16);               /* extern */

void func_8411C310(s32 arg0) {
    func_84112158(D_84191208, 0xFC);
    Audio_PlayCry(D_84191208->displayObject.modelId, 4);
    func_84112158(D_8419120C, 0xFB);
    D_84191208->unk_7EA = 0;
    D_8419120C->unk_7EA = 0;
    D_84191208->unk_7F6 = 1;
    ((BattleCameraController *)D_841911E0)->unk_98 = 0;
    func_84111348(arg0, 0x1A);
    ((BattleCameraController *)D_841911E4)->unk_98 = 0;
    func_8410C544((s32)(((BattleCameraController *)D_841911E4)->camera), D_8419120C, ((BattleCameraController *)D_841911E4)->unk_98);
    func_8411EF08((u8 *) arg0);
    M2C_FIELD(arg0, s8 *, 0x1D) = 0;
    func_8411EF20((u8 *) D_8419120C);
    func_8411EE74((u8 *) D_8419120C);
    func_84112564(arg0);
    M2C_FIELD((arg0 + (D_841911F4 * 4)), s32 *, 0x5C8) = (s32) D_84183D50;
}

extern void func_8410AE50(u8 *, s16, s16, s16, s16);
extern void func_8411C1D4(u8 *, u8 *, s32);
extern void func_8410890C(s32, s32);
extern void func_84108A10(u8 *);
extern s32 func_8410C544(s32, s32, s16);
extern void func_84111248(void);
extern void func_841112C8(void);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_84112158(s32 arg0, s32 arg1);
extern void func_84112564(s32 arg0);
extern void func_8411EE74();
extern void func_8411EF08(u8 *arg0);
extern void func_8411FEE8(s32);
void BattleAnim_UpdateSideTrackViewportTransition(u8 *arg0) {
    switch (((ActivePokemon *)arg0)->unk_7F6) {
    case 1:
        if (ModelAnim_IsFinished((u8 *)D_84191208)) {
            func_84112158(D_84191208, 251);
            func_841120AC((u8 *)D_8419120C, 251, 31);
            func_8410AE50(D_841911E0, 0, 0, 320, 240);
            func_8410AE50(D_841911E4, 320, 0, 0, 240);
            ((ActivePokemon *)arg0)->unk_7F6 = 2;
            func_84111C1C();
            func_84111348(D_84191208, 21);
            func_841113F8(D_8419120C, 22);
        }
        break;
    case 2:
        ((BattleCameraController *)D_841911E4)->unk_9E = Math_StepToS32(((BattleCameraController *)D_841911E4)->unk_9E, 320, 30, 30);
        ((BattleCameraController *)D_841911E4)->unk_9A = 320 - ((BattleCameraController *)D_841911E4)->unk_9E;
        ((BattleCameraController *)D_841911E0)->unk_9E = 320 - ((BattleCameraController *)D_841911E4)->unk_9E;
        if (((BattleCameraController *)D_841911E4)->unk_9E == 30) {
            func_8410890C(292, D_8419120C);
            if (Pokemon_IsShinyDvs(*(u16 *)(D_84193DD0 + 36)) == 1) Audio_PlayBattleSfx(61, 0, 0);
            else Audio_PlayBattleSfx(60, 0, 0);
        }
        if (((BattleCameraController *)D_841911E4)->unk_9E == 320) {
            func_841112C8();
            func_84111248();
            ((BattleCameraController *)D_841911E4)->unk_98 = 0;
            func_8410C544(*(s32 *)D_841911E4, D_8419120C, ((BattleCameraController *)D_841911E4)->unk_98);
            func_8411EE74(D_8419120C);
            func_8410B1CC();
            func_8411EE74(D_84191208);
            func_8411EF08(D_8419120C);
            D_8419120C->displayObject.materialAlpha = 0;
            ((ActivePokemon *)arg0)->unk_7E8 = 0;
            ((ActivePokemon *)arg0)->unk_7F6 = 3;
            func_8411FEE8(0);
        } else {
            func_8410B08C();
        }
        break;
    case 3:
        func_8411FEE8(800);
        ((ActivePokemon *)arg0)->unk_7E8 = 0;
        func_8411C1D4((u8 *)D_8419120C, D_841911E4, 40);
        ((ActivePokemon *)arg0)->unk_7F6 = 4;
        break;
    case 4:
        func_8411C1D4((u8 *)D_8419120C, D_841911E4, 40);
        if (((ActivePokemon *)arg0)->unk_7E8 == 40) {
            func_841113F8(D_8419120C, 26);
            ((BattleCameraController *)D_841911E0)->unk_98 = 0;
            func_84111348(D_8419120C, 26);
            func_84112158(D_8419120C, 252);
            Audio_PlayCry(D_8419120C->unk_658, 4);
            func_84112564(D_8419120C);
            func_8411FEE8(800);
            ((ActivePokemon *)arg0)->unk_7F6 = 5;
        }
        break;
    case 5:
        if (ModelAnim_IsFinished((u8 *)D_8419120C)) {
            func_84108A10((u8 *)D_84191208);
            func_84108A10((u8 *)D_8419120C);
            ((ActivePokemon *)arg0)->unk_7E8 = 0;
            func_8411FEE8(0);
            ((ActivePokemon *)arg0)->unk_7F6 = 6;
            func_84112158(D_8419120C, 251);
        }
        break;
    }
}

extern void func_8410C400(u8 *, void *, f32, f32, f32, s32);
extern void func_8410B884(u8 *arg0, void *arg1, u8 *arg2, s16 arg3);
void func_8411C7B8(void *arg0, void *arg1, s32 arg2) {
    *(s16 *)((u8 *)arg1 + 0x98) = 0;
    if (D_84191208->unk_7E8 == 1) {
        func_8410B884(*(u8 **)arg1, arg0, arg1, ((ActivePokemon *)arg0)->displayObject.unk_01E.y);
        *(s16 *)((u8 *)arg1 + 0x3C) = 0;
    }
    if (arg2 == D_84191208->unk_7E8) {
        *(f32 *)((u8 *)arg1 + 0x44) = 0.0f;
    }
    if (D_84191208->unk_7E8 < arg2) {
        func_8410C400(*(u8 **)arg1, arg0, 50.0f, 30.0f, 0.0f, 0);
    } else {
        func_8410C400(*(u8 **)arg1, arg0, 80.0f, 30.0f, 0.5f, 0x1C71);
    }
}

#define C8_PREFIX(A) func_841125A4(D_8419120C); *(s16 *)((u8 *)(A) + 0x7E8) = 0; *(u8 *)((u8 *)(A) + 0x7F6) = 0; func_8411FEE8(0x320); func_84113560(0x112); func_8410AF1C(); func_84111248(); func_8410C304(*(u8 **)D_841911E0, D_84191208, ((BattleCameraController *)D_841911E0)->unk_98); func_841112C8(); func_8410C304(*(u8 **)D_841911E4, D_8419120C, ((BattleCameraController *)D_841911E4)->unk_98);
#define C8_STORE(A) *(s32 *)((u8 *)(A) + (D_841911F4 * 4) + 0x5C8) = D_84183D50
void func_8411C8A0(s32 arg0) {
    func_841125A4(D_8419120C);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    *(u8 *)((u8 *)arg0 + 0x7F6) = 0;
    func_8411FEE8(0x320);
    func_84113560(0x112);
    func_8410AF1C();
    func_84111248();
    func_8410C304(*(u8 **)D_841911E0, D_84191208, ((BattleCameraController *)D_841911E0)->unk_98);
    func_841112C8();
    func_8410C304(*(u8 **)D_841911E4, D_8419120C, ((BattleCameraController *)D_841911E4)->unk_98);
    D_84191208->displayObject.unk_000.unk_01 &= 0xFFFE;
    *(u8 *)((u8 *)(u32)1 + (s32)D_8419120C) &= 0xFFFE;
    *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
}

void BattleAnim_Dispatch_184(s32 arg0) {
    if (func_84113430(arg0) != 0) {
        func_8410890C(0x112, arg0);
        (*(s16 *)((u8 *)(arg0) + (0x7E8))) = 0;
        (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 1;
        (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
    }
}

extern void func_8411C7B8(void *, void *, s32);
extern void func_8410B104(void);
extern void func_8411FEE8(s32);
void func_8411C9DC(u8 *arg0) {
    switch (((ActivePokemon *)arg0)->unk_7F6) {
        case 1:
            func_8411C7B8(D_84191208, D_841911E0, 0x78);
            func_8411C7B8(D_8419120C, D_841911E4, 0x78);
            if (((ActivePokemon *)arg0)->unk_7E8 >= 0x3C) {
                s32 value = Math_StepToS32(((BattleCameraController *)D_841911E0)->unk_A0, 0xF0, 4, 4);
                ((BattleCameraController *)D_841911E0)->unk_A0 = value;
                ((BattleCameraController *)D_841911E4)->unk_9C = ((BattleCameraController *)D_841911E0)->unk_A0;
                ((BattleCameraController *)D_841911E4)->unk_A0 = 0xF0 - ((BattleCameraController *)D_841911E0)->unk_A0;
                if (((BattleCameraController *)D_841911E0)->unk_A0 == 0xF0) {
                    func_8410B224();
                    ((ActivePokemon *)arg0)->unk_7F6 = 2;
                } else
                    func_8410B08C();
            }
            if (((ActivePokemon *)arg0)->unk_7E8 == 0) {
                Audio_PlayBattleSfx(4, 0, 0);
                Audio_PlayBattleSfx(4, 1, 0);
            }
            break;
        case 2:
            if (((ActivePokemon *)arg0)->unk_7E8 == 0x6B) {
                s32 i = func_8411E1F8((s32)arg0);
                if (Pokemon_IsShinyDvs(((unk_D_84193DD0 *)D_84193DD0)->unk_10[i].unk_04) == 1)
                    Audio_PlayBattleSfx(0x3D, 0, 0);
                else
                    Audio_PlayBattleSfx(0x3C, 0, 0);
            }
            func_8411C7B8(D_84191208, D_841911E0, 0x78);
            func_8411C7B8(D_8419120C, D_841911E4, 0x78);
            if (((ActivePokemon *)arg0)->unk_7E8 == 0xA0) {
                func_8410B104();
                func_8411FEE8(0);
                ((ActivePokemon *)arg0)->unk_7F6 = 3;
            }
            break;
    }
}

extern void func_841125A4(s32);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_239(s32 arg0) {
    func_841125A4(D_8419120C);
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    *(u8 *)((u8 *)arg0 + 0x7F6) = 0;
    func_8411FEE8(0x320);
    *(s32 *)((u8 *)(arg0 + (D_841911F4 * 4)) + 0x5C8) = D_84183D50;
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

void BattleAnim_LoadCameraTrackResource(u8);                     /* extern */

void func_8411CC2C(s32 arg0) {
    func_84112158(D_84191208, 0xFC);
    Audio_PlayCry(D_84191208->displayObject.modelId, 4);
    func_84112158(D_8419120C, 0xFB);
    D_84191208->unk_7EA = 0;
    D_8419120C->unk_7EA = 0;
    D_84191208->unk_7F6 = 1;
    ((BattleCameraController *)D_841911E0)->unk_98 = 0;
    func_84111348(arg0, 0x1A);
    func_841112C8();
    BattleAnim_LoadCameraTrackResource(4);
    func_8410C304((u8 *)(((BattleCameraController *)D_841911E4)->camera), D_8419120C, (s32) ((BattleCameraController *)D_841911E4)->unk_98);
    func_8411EF08((u8 *) arg0);
    M2C_FIELD(arg0, s8 *, 0x1D) = 0;
    func_8411EF20((u8 *) D_8419120C);
    func_8411EE74((u8 *) D_8419120C);
    func_84112564(arg0);
    M2C_FIELD((arg0 + (D_841911F4 * 4)), s32 *, 0x5C8) = (s32) D_84183D50;
}

extern void func_8410AE50(u8 *, s16, s16, s16, s16);
extern void func_8410890C(s32, s32);
extern void func_84108A10(u8 *);
extern void func_84111248(void);
extern void func_841112C8(void);
extern void func_84112158(s32 arg0, s32 arg1);
extern void func_84112564(s32 arg0);
extern void func_8411C7B8(void *arg0, void *arg1, s32 arg2);
extern void func_8411EE74();
extern void func_8411EF08(u8 *arg0);
extern void func_8411FEE8(s32);
void BattleAnim_UpdateSideViewportTransition(u8 *arg0) {
    switch (((ActivePokemon *)arg0)->unk_7F6) {
    case 1:
        if (ModelAnim_IsFinished((u8 *)D_84191208)) {
            func_84112158(D_84191208, 251);
            func_841120AC((u8 *)D_8419120C, 251, 31);
            func_8410AE50(D_841911E0, 0, 0, 320, 240);
            func_8410AE50(D_841911E4, 320, 0, 0, 240);
            ((ActivePokemon *)arg0)->unk_7F6 = 2;
            func_84111C1C();
        }
        break;
    case 2:
        ((BattleCameraController *)D_841911E4)->unk_9E = Math_StepToS32(((BattleCameraController *)D_841911E4)->unk_9E, 320, 30, 30);
        ((BattleCameraController *)D_841911E4)->unk_9A = 320 - ((BattleCameraController *)D_841911E4)->unk_9E;
        ((BattleCameraController *)D_841911E0)->unk_9E = 320 - ((BattleCameraController *)D_841911E4)->unk_9E;
        if (((BattleCameraController *)D_841911E4)->unk_9E == 320) {
            func_841112C8();
            func_84111248();
            func_8411EE74(D_8419120C);
            func_8410B1CC();
            func_8411EE74(D_84191208);
            func_8411EE74(D_8419120C);
            ((ActivePokemon *)arg0)->unk_7E8 = 0;
            ((ActivePokemon *)arg0)->unk_7F6 = 3;
            func_8411FEE8(0);
            func_8411C7B8((u8 *)D_8419120C, D_841911E4, 120);
            func_8410890C(299, D_8419120C);
            Audio_PlayBattleSfx(4, 1, 0);
        } else {
            func_8410B08C();
        }
        break;
    case 3:
        func_8411FEE8(180);
        func_8411C7B8((u8 *)D_8419120C, D_841911E4, 120);
        ((ActivePokemon *)arg0)->unk_7F6 = 4;
        break;
    case 4:
        if (((ActivePokemon *)arg0)->unk_7E8 == 107) {
            if (Pokemon_IsShinyDvs(((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8(D_8419120C)][2]) == 1) {
                Audio_PlayBattleSfx(61, 0, 0);
            } else {
                Audio_PlayBattleSfx(60, 0, 0);
            }
        }
        func_8411C7B8((u8 *)D_8419120C, D_841911E4, 120);
        if (((ActivePokemon *)arg0)->unk_7E8 == 160) {
            func_8411EF08(D_8419120C);
            D_8419120C->displayObject.materialAlpha = 0;
            func_841113F8(D_8419120C, 26);
            func_84112158(D_8419120C, 252);
            Audio_PlayCry(D_8419120C->unk_658, 4);
            func_84112564(D_8419120C);
            func_8411FEE8(800);
            ((ActivePokemon *)arg0)->unk_7F6 = 5;
        }
        break;
    case 5:
        if (ModelAnim_IsFinished((u8 *)D_8419120C)) {
            func_84108A10((u8 *)D_84191208);
            func_84108A10((u8 *)D_8419120C);
            ((ActivePokemon *)arg0)->unk_7E8 = 0;
            func_8411FEE8(0);
            ((ActivePokemon *)arg0)->unk_7F6 = 6;
            func_84112158(D_8419120C, 251);
        }
        break;
    }
}

extern void func_84111248();
extern void func_841125A4(s32);
extern void func_84113560(s32);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_232(s32 arg0) {
    func_841125A4(D_8419120C);
    func_841112C8();
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    *(u8 *)((u8 *)arg0 + 0x7F6) = 0;
    func_8411FEE8(0x320);
    func_84113560(0x12A);
    func_84111248();
    func_8410C304(*(u8 **)D_841911E0, D_84191208, ((BattleCameraController *)D_841911E0)->unk_98);
    D_84191208->displayObject.unk_000.unk_01 &= 0xFFFE;
    *(u8 *)((u8 *)(u32)1 + (s32)D_8419120C) &= 0xFFFE;
    *(s32 *)((u8 *)arg0 + (D_841911F4 * 4) + 0x5C8) = D_84183D50;
}

void BattleAnim_Dispatch_233(s32 arg0) {
    if (func_84113430(arg0) != 0) {
        (*(s16 *)((u8 *)(arg0) + (0x7E8))) = 0;
        (*(s8 *)((u8 *)(arg0) + (0x7F6))) = 1;
        (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
    }
}

extern void func_8410890C(s32, s32);
extern void func_8411C7B8(void *arg0, void *arg1, s32 arg2);
extern void func_8411FEE8(s32);
void BattleAnim_UpdateTimedEffectSequence(u8 *arg0) {
    switch (((ActivePokemon *)arg0)->unk_7F6) {
    case 1:
        func_8411C7B8((void *)D_84191208, D_841911E0, 220);
        if (((ActivePokemon *)arg0)->unk_7E8 == 100) {
            func_8410890C(298, (s32)arg0);
            Audio_PlayBattleSfx(4, 0, 0);
            arg0[2038] = 2;
        }
        break;
    case 2:
        if (((ActivePokemon *)arg0)->unk_7E8 == 207) {
            if (Pokemon_IsShinyDvs(((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][2]) == 1) {
                Audio_PlayBattleSfx(61, 0, 0);
            } else {
                Audio_PlayBattleSfx(60, 0, 0);
            }
        }
        func_8411C7B8((void *)D_84191208, D_841911E0, 220);
        if (((ActivePokemon *)arg0)->unk_7E8 == 260) {
            func_8411FEE8(0);
            arg0[2038] = 3;
        }
        break;
    }
}

void BattleAnim_Dispatch_204(u8 *arg0) {}

void BattleAnim_Dispatch_205(u8 *arg0) {}

extern void func_84108A10(u8 *);
extern void func_84111348(s32 arg0, s32 arg1);
extern s32 func_8411E164(s32 arg0);
extern void func_8411FEE8(s32);
void BattleAnim_Dispatch_211(u8 *arg0) {
    u8 *result;
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    arg0[0x7F6] = 0;
    func_8411FEE8(0x154);
    func_841126C8(arg0);
    arg0[1] |= 1;
    result = (u8 *)func_8411E164((s32)arg0);
    result[1] = (u8)(result[1] & 0xFFFE);
    func_84111C44();
    func_84112290(arg0);
    func_84108A10(arg0);
    ((ActivePokemon *)arg0)->unk_7EA = 0;
    func_84111348((s32)arg0, 0x18);
    Announcer_CommentOnBattleEnd();
    *(s32 *)(arg0 + D_841911F4 * 4 + 0x5C8) = D_84183D50;
}

extern void Vec3f_CalculateDistanceAngles(void *, void *, f32 *, s16 *, s16 *);
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
extern void func_84111348(s32 arg0, s32 arg1);
extern void func_8411FEE8(s32);
void func_8411D388(u8 *arg0) {
    f32 position[3];
    f32 distance;
    s16 angleY;
    s16 angleX;

    switch (((ActivePokemon *)arg0)->unk_7F6) {
    case 0:
        Camera_ComputeEyeFromAngles(D_841904DC, (u8 *)position, ((BattleCameraController *)D_841911E0)->unk_40, ((BattleCameraController *)D_841911E0)->unk_3C, ((BattleCameraController *)D_841911E0)->unk_3E);
        Vec3f_CalculateDistanceAngles((s32)D_841904D0, (s32)position, (s32 *)&distance, &angleY, &angleX);
        if ((distance <= 1.75f) && (((ActivePokemon *)arg0)->unk_7E8 >= 6)) {
            ((ActivePokemon *)arg0)->unk_7E8 = 0;
            ((ActivePokemon *)arg0)->unk_7F6 = 1;
            func_84111348((s32)arg0, 7);
        }
        break;
    case 1:
        if (((ActivePokemon *)arg0)->unk_7E8 == 50) {
            ((ActivePokemon *)arg0)->unk_7F6 = 2;
            func_8411FEE8(0);
        }
        break;
    }
}

void BattleAnim_Dispatch_008(u8 *arg0) {
    (*(s16 *)((u8 *)(arg0) + (0x7E8))) = 0;
    if (func_841139D0(arg0) == 0) {
        func_84112158((s32) arg0, 0xFC);
        Audio_PlayCry((*(s16 *)((u8 *)(arg0) + (0x658))), 2);
    }
    func_8411FEE8(0x12C);
    (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
}

void BattleAnim_Dispatch_009(u8 *arg0) {
    func_841139D0(arg0);
    if ((*(s16 *)((u8 *)(arg0) + (0x1A))) == 0xFC) {
        if ((*(s16 *)((u8 *)(arg0) + (0x7E8))) == 0x3C) {
            func_8411FEE8(0);
            (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
        }
    } else if ((ModelAnim_IsFinished(arg0) != 0) || ((*(s16 *)((u8 *)(arg0) + (0x7E8))) == 0x78)) {
        func_8411FEE8(0);
        (*(s32 *)((u8 *)((arg0 + (D_841911F4 * 4))) + (0x5C8))) = (s32) D_84183D50;
    }
}

extern void func_84111D64(u8 *, s32);
void BattleAnim_Dispatch_246(u8 *arg0) {
    ((ActivePokemon *)arg0)->unk_7E8 = 0;
    func_84111E50(arg0, -1);
    func_84111D64(arg0, *(s8 *)(D_84193FA0 + 0x7C));
    func_84111E80(arg0, 0);
    func_84111DB4(arg0, 0);
    *(s32 *)(arg0 + D_841911F4 * 4 + 0x5C8) = D_84183D50;
}

extern void func_84112158(s32, s32);
extern void func_841125F4(void *arg0, s32 arg1);
void BattleAnim_Dispatch_247(s32 arg0) {
    if (ModelAnim_IsFinished(arg0) != 0) {
        func_84112158(arg0, 0xFB);
        func_841206D0((u8 *)arg0);
        func_841125F4((void *)arg0, 0);
        ((ActivePokemon *)arg0)->unk_7E8 = 0;
    }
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

s32 BattleSetup_GetModeCode();                                /* extern */
s32 BattleSetup_GetBattleIndex();                                /* extern */
void BattleAnim_LoadCameraTrackResource(u8);                         /* extern */

void func_8411D65C(void) {
    s32 temp_v1;

    temp_v1 = BattleSetup_GetModeCode() & 0xFF00;
    switch (temp_v1) {                              /* irregular */
    case 0x300:
        if ((D_841910D8 >= 9) && (D_841910D8 < 0xD)) {
            BattleAnim_LoadCameraTrackResource(5);
            return;
        }
        if (BattleSetup_GetBattleIndex() == 0) {
            BattleAnim_LoadCameraTrackResource(5);
            return;
        }
        BattleAnim_LoadCameraTrackResource((Math_NextLcg() % 5U) & 0xFF);
        return;
    case 0x0:
        BattleAnim_LoadCameraTrackResource((Math_NextLcg() % 5U) & 0xFF);
        return;
    case 0x400:
        BattleAnim_LoadCameraTrackResource((Math_NextLcg() % 5U) & 0xFF);
        return;
    case 0x200:
        if ((D_841910D8 >= 0x17) && (D_841910D8 < 0x1D)) {
            BattleAnim_LoadCameraTrackResource((Math_NextLcg() % 5U) & 0xFF);
            return;
        }
        BattleAnim_LoadCameraTrackResource(5);
        return;
    case 0x600:
        BattleAnim_LoadCameraTrackResource(5);
        return;
    default:
        BattleAnim_LoadCameraTrackResource((Math_NextLcg() % 5U) & 0xFF);
        return;
    }
}

extern void SceneLoader_WaitModelLoad(s32);
extern void SceneLoader_InitResourceListRequest(s32 *, s32);
extern void func_841125A4(s32 arg0);
extern void func_8411EFE4(s32);
void BattleAnim_InitializeActorFromSide(u8 *arg0) {
    u16 *requested_species;
    s32 variant;
    u8 side;
    ((ActivePokemon *)arg0)->unk_5BC = 0;
    requested_species = (u16 *)(arg0 + 1628);
    *(s16 *)(arg0 + 1628) = ((ActivePokemon *)arg0)->unk_658 = ((s16 (*)[8])D_84193DD0)[func_8411E1F8((s32)arg0)][6];
    side = func_8411E1F8((s32)arg0);
    variant = Pokemon_IsShinyDvs(((u16 (*)[8])(D_84193DD0 + 16))[func_8411E1F8((s32)arg0)][2]);
    func_84112FD0(*(u8 **)(arg0 + 1472), *requested_species, *(Func80041FA0State *)(((u8 (*)[16])(D_84193DD0 + 16))[side] + 8), variant);
    SceneLoader_WaitModelLoad(((ActivePokemon *)arg0)->unk_5C0);
    func_8411281C(arg0);
    func_84113014(arg0);
    func_8411293C(arg0, arg0, 0);
    if ((s32)arg0 == (s32)D_84191208) *(s16 *)(D_84193FA0 + 116) = ((ActivePokemon *)arg0)->unk_658;
    *(s16 *)(D_84193FA0 + 118) = ((ActivePokemon *)arg0)->unk_658;
    func_84112704(arg0);
    func_841242C0();
    if (((ActivePokemon *)arg0)->unk_658 == 50 || ((ActivePokemon *)arg0)->unk_658 == 51) arg0[2] &= ~0x40;
    if ((s32)arg0 == (s32)D_84191208) func_841125A4(arg0);
    SceneLoader_InitResourceListRequest((s32 *)D_84193DD8, D_8419051C);
    func_8411EFE4((s32)arg0);
    func_841125A4(arg0);
    func_8411283C(arg0);
    ((ActivePokemon *)arg0)->unk_7EA = 0;
    arg0[1567] = 255;
    ((ActivePokemon *)arg0)->unk_7EC &= ~1;
    if ((s32)arg0 == (s32)D_84191208) D_84193FA0[52] = 1;
    else D_84193FA0[65] = 1;
}

void func_8411D9B4(void) {
    extern void BattleAnim_InitializeActorFromSide(u8 *);
    extern void func_8411D65C(void);

    *(u16 *)((u8 *)(*(u8 **)&D_84191208) + 0x7EC) = 0;
    *(u16 *)((u8 *)(*(u8 **)&D_8419120C) + 0x7EC) = 0;
    *(u16 *)((u8 *)(*(u8 **)&D_84191208) + 0x7F4) = 0;
    *(u16 *)((u8 *)(*(u8 **)&D_8419120C) + 0x7F4) = 0;
    BattleAnim_InitializeActorFromSide(*(u8 **)&D_84191208);
    BattleAnim_InitializeActorFromSide(*(u8 **)&D_8419120C);
    D_84190410 = 0;
    D_84190411 = 0;
    D_841911FA = 0;
    func_8411D65C();
}

void func_8411DA2C(u8 *arg0) {
    BattleAnim_RunObjectCallbacks(arg0);
}

/* mkdraft:func_8411DA4C begin */
extern void func_8411DA2C();

void func_8411DA4C(void) {
    D_84191208->unk_7EC &= ~1;
    D_8419120C->unk_7EC &= ~1;
    func_8411FF1C();
    func_8411DA2C((u8 *)D_84191208);
    func_8411DA2C((u8 *)D_8419120C);
    func_841120A4((u8 *)D_84191208);
    func_841120A4((u8 *)D_8419120C);
    func_8411FEFC();
    BattleAnim_ClearFinishedEventTrack((u8 *)D_84191208);
    BattleAnim_ClearFinishedEventTrack((u8 *)D_8419120C);
}
/* mkdraft:func_8411DA4C end */

extern void func_8411DA2C(u8 *arg0);
void BattleAnim_UpdateBothSideCallbacks(void) {
    D_84191208->unk_7EC |= 1;
    D_8419120C->unk_7EC |= 1;
    if (D_84190410 == 0) {
        func_841242D8();
        func_8411FF1C();
        func_8411DA2C((u8 *)D_84191208);
        func_8411DA2C((u8 *)D_8419120C);
        func_8411FEFC();
    } else {
        func_841242D8();
        func_8411FF1C();
        if (D_84190411 != 0) func_8411DA2C((u8 *)D_84191208);
        if (D_84190411 != 0) func_8411DA2C((u8 *)D_8419120C);
        func_841120A4((u8 *)D_84191208);
        func_841120A4((u8 *)D_8419120C);
        if (D_84190411 != 0) func_8411FEFC();
    }
    BattleAnim_ClearFinishedEventTrack((u8 *)D_84191208);
    BattleAnim_ClearFinishedEventTrack((u8 *)D_8419120C);
}

s32 func_8411DBF4(s32 arg0) {
    /* Case bodies are emitted in *source* order, not case-value order --
     * recovered from jtbl_841893D4's actual call targets: retail's switch
     * declares case 30 before case 3 and case 5. */
    switch (arg0) {
    case 0: BattleAnim_AllocateSideObjects(); break;
    case 1:
    case 2: func_8411DA4C(); break;
    case 30: BattleAnim_UpdateBothSideCallbacks(); break;
    case 3: func_8411D9B4(); break;
    case 5: n_alResampleParam(); break;
    }
    return 0;
}
